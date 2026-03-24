// AC3.h -- The AC-3 filter interface.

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

// $Id: AC3.h,v 1.50 2006/09/17 21:02:18 tudor Exp $

#ifndef _CSP_FILTERS_AC3_H
#define _CSP_FILTERS_AC3_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(filters);


/**
 * The AC-3 filter for binary constraints.  Ok performance, reliable,
 * well understood in the community.
 */
/// AC-3 filter for binary constraints.
class CSP_API AC3 :
    public Filter
{
  public:
    /**
     * Constructor.
     *
     * @param problem the problem to be solved.
     * @param retraction the retraction method to be used.
     */
    AC3(Problem& problem, Retraction& retraction) :
        Filter(L"Arc Consistency 3", L"AC-3", problem, retraction) {}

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

    virtual wostream& print(wostream& wos) const;

  private:
    /// Copy constructor.  Not supported.
    AC3(const AC3&);

    /// Assignment operator.  Not supported.
    AC3& operator=(const AC3&);

    /**
     * Check whether or not this filter restores generalized
     * arc-consistency.
     *
     * @return `true' because this filter restores arc-consistency
     * (GAC=AC because this filter works for binary constraints only).
     */
    virtual bool computeGACBehavior() const { return true; }

    /**
     * Insert a _directed_ edge in the queue.
     *
     * @param variable0 the tail of the directed edge.
     * @param variable1 the head of the directed edge.
     * @param constraint the constraint associated with the edge.
     */
    void insertInQueue(
        const Variable& variable0,
        const Variable& variable1,
        Constraint& constraint);

    /**
     * Remove the first _directed_ edge from the queue.
     *
     * @param variable0 the tail of the directed edge.
     * @param variable1 the head of the directed edge.
     * @param constraint the constraint associated with the edge.
     */
    void popFromQueue(
        const Variable& variable0,
        const Variable& variable1,
        const Constraint& constraint);

    /**
     * Check whether or not a _directed_ edge is in the queue.
     *
     * @param variable0 the tail of the directed edge.
     * @param variable1 the head of the directed edge.
     * @param constraint the constraint associated with the edge.
     * @return `true' if the edge is in the queue.
     */
    bool isInQueue(
        const Variable& variable0,
        const Variable& variable1,
        const Constraint& constraint);

    /**
     * Add to the queue of constraints to be processed all the
     * constraints C(variable,k)!=unwanted.
     */
    void addRelatedConstraints(Variable& variable, const Constraint& unwanted);

    /**
     * Add to the queue all the directed edges that have the given
     * variable as their head or tail.
     *
     * @param variable the variable to be used as edge head or tail.
     */
    void addActiveConstraintPairs(const Variable& variable);

    /// We keep this here to avoid constructor calls.
    Domain m_diffs;

    struct Edge
    {
        /// The constraint associated with this edge.
        Constraint* m_constraint;

        /// `true' if this is the reversed version of the edge.
        bool m_reversed;
    };

    /// The queue of constraints to be processed.
    deque<Edge> m_queue;

    /**
     * Fast lookups for the constraints associated with graph edges.
     * Direct edges (defined as &tail <= &head) are inserted here.
     */
    hash_set<const Constraint*> m_inQueueAsIJ;

    /**
     * Fast lookups for the constraints associated with graph edges.
     * Reversed edges (defined as &tail > &head) are inserted here.
     */
    hash_set<const Constraint*> m_inQueueAsJI;
};


CSP_NAMESPACE_END(filters);
CSP_NAMESPACE_END(csp);


#endif // _CSP_FILTERS_AC3_H

// Local Variables:
// mode: C++
// End:
