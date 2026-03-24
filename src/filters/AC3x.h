// AC3x.h -- The AC-3x filter interface.

/*
 * Copyright (C) 1998 Tudor Hulubei <tudor@hulubei.net>.
 *
 * This library is free software; you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as
 * published by the Free Software Foundation; either version 2, or (at
 * your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA,
 * 02111-1307, USA.
 */

// $Id: AC3x.h,v 1.16 2006/09/17 21:02:18 tudor Exp $

#ifndef _CSP_FILTERS_AC3X_H
#define _CSP_FILTERS_AC3X_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(filters);


/**
 * The AC-3x filter for binary constraints.
 *
 * When I first started implementing this algorithm I was trying to
 * improve AC-3, by considering the constraints as being bidirectional
 * (AC-3 considers the constraints as being unidirectional, that is,
 * the fact that `value0' in `variable0' is supported by `value1' in
 * `variable1' doesn't necessary mean that `value1' supports
 * `value0').  In theory (and most of the time even in practice), by
 * completely inspecting a constraint when you first see it, you can
 * avoid checking pairs of values multiple times.  Suppose you have
 * two variables: X(1,2,3) and Y(4,5,6).  First, we look for supports
 * for 1, 2 & 3 in Y.  Then, we look for supports for 4, 5 & 6 in X,
 * but at this point, the values in Y that were used as supports for
 * some values in X need not be checked anymore, since we already know
 * that those values are supported (the constraint is bidirectional).
 *
 * Moreover, when looking for supports for the values in X's domain,
 * we can keep track of the constraints that failed, so that when we
 * look for supports for the values in Y we don't try them again.
 *
 * One advantage of this algorithm is that it can cut the number of
 * constraint checks in the filter, but there are two drawbacks.
 * First, the amount of computation needed in order to keep track of
 * the pairs of values that gave been already tried for the current
 * constraint is significant.  Second, if there is no dwo for X, we
 * know that there will be none for Y either, but we still go ahead
 * and prune it anyway (again, knowing that we will succeed) even
 * though there are other constraints in the queue that might fail
 * (we're not respecting the fail-first principle here).  AC-3 places
 * the "symmetric" Y-X constraints in the tail of the queue, thus
 * processing them after all the other constraints (those that can
 * lead to failures).
 */
/// AC-3x filter for binary constraints.
class CSP_API AC3x :
    public Filter
{
  public:
    /**
     * Constructor.
     *
     * @param problem the problem to be solved.
     * @param retraction the retraction method to be used.
     * @param optimizeCC if `true', a heap will be used instead of a
     * queue, which is expensive and doesn't seem to be worth it.
     */
    AC3x(Problem& problem, Retraction& retraction, bool optimizeCC = false) :
        Filter(L"Arc Consistency 3x", L"AC-3x", problem, retraction) {
        m_optimizeCC = optimizeCC; }

    /**
     * Initialize the filter.
     *
     * @param uninstantiatedVariables the list of uninstantiated variables.
     * @param propagate `true' if propagate() should be called.
     * @return `true' if the initialization succeeded, `false' otherwise.
     */
    virtual bool init(
        const vlist_type& uninstantiatedVariables,
        bool propagate = true);

    /// Clean up the filter.
    virtual void done() { Filter::done(); }

    /**
     * See #csp::Filter::propagate() for details.
     *
     * @param uninstantiatedVariables the list of variables that are not
     * yet instantiated.
     * @param changes the set of modified variables and their changes.
     * @param keepChanges if `false', keep the results of the propagation
     * unconditionally.
     */
    virtual bool propagate(
        const vlist_type& uninstantiatedVariables,
        Constraint::Changes& changes,
        const bool keepChanges = true);

  private:
    /// Copy constructor.  Not supported.
    AC3x(const AC3x&);

    /// Assignment operator.  Not supported.
    AC3x& operator=(const AC3x&);

    /**
     * Check whether or not this filter restores generalized
     * arc-consistency.
     *
     * @return `true' because this filter restores arc-consistency
     * (GAC=AC because this filter works for binary constraints only).
     */
    virtual bool computeGACBehavior() const { return true; }

    /* Return `true' if the unary constraint `constraint' can be
       satisfied.  */
    bool pruneUnaryConstraint(Constraint& constraint);

    /* Make sure the domains of all the variables involved in the
       given constraint have support.  Return `true' on succes (no dwo),
       `false' otherwise.  */
    bool pruneBinaryConstraint(Constraint& c);

    /**
     * Add to the queue of constraints to be processed all the
     * constraints C(variable0,k) with k!=variable.
     */
    void addRelatedConstraints(Constraint& constraint, Variable& variable);

    /**
     * Add to the queue all the constraints in which the given
     * variable is involved.
     *
     * @param variable the variable whose constraints have to be
     * added to the queue.
     */
    void addActiveConstraints(const Variable& variable);

    /**
     * Initialize the queue, turning it into a heap if a heap
     * implementation is used.
     */
    void queueInit();

    /// Clear the queue, i.e. remove all the elements.
    void queueClear();

    /// Maintain the queue as a heap, if the heap implementation is used.
    void queueMaintain();

    /// Insert a constraint in the queue.
    void queuePush(Constraint& c);

    /// Remove the front element of the queue.
    void queuePop();

    /// Return `true' if the queue is empty.
    bool queueEmpty() const;

    /// Return the front element in the queue.
    Constraint& queueTop() const;

    /// We keep this here to avoid constructor calls.
    Domain m_diffs;

    // The queue of constraints to be processed.
    vector<Constraint*> m_heap;

    // The queue of constraints to be processed.
    deque<Constraint*> m_queue;

    /* Depending on whether or not this is true, we use `m_heap' or
       `m_queue'.  The use of `m_heap' will cut down the number of
       constraint checks, but it is expensive and in practice it
       doesn't seem to be worth the trouble, which is why it is
       turned off.  */
    bool m_optimizeCC;

    // `true' for constraints already in the queue.
    hash_set<const Constraint*> m_inQueue;
};


CSP_NAMESPACE_END(filters);
CSP_NAMESPACE_END(csp);


#endif // _CSP_FILTERS_AC3X_H

// Local Variables:
// mode: C++
// End:
