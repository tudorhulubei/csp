// AC3d.h -- The AC-3d filter interface.

/*
 * Copyright (C) 1998,2004 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: AC3d.h,v 1.26 2006/09/17 21:02:18 tudor Exp $

#ifndef _CSP_FILTERS_AC3D_H
#define _CSP_FILTERS_AC3D_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(filters);


/**
 * The AC-3d filter for binary constraints.  See M.R.C. van Dongen's
 * paper "AC-3d an Efficient Arc-Consistency Algorithm with a Low
 * Space-Complexity", available from:
 * http://csweb.ucc.ie/~dongen/papers/4C/02/4C-01-2002.pdf.
 */
/// AC-3d filter for binary constraints.
class CSP_API AC3d :
    public Filter
{
  public:
    /**
     * Constructor.
     *
     * @param problem the problem to be solved.
     * @param retraction the retraction method to be used.
     */
    AC3d(Problem& problem, Retraction& retraction) :
        Filter(L"Arc Consistency 3d", L"AC-3d", problem, retraction) {}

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
    AC3d(const AC3d&);

    /// Assignment operator.  Not supported.
    AC3d& operator=(const AC3d&);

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
        Variable& variable0,
        Variable& variable1,
        Constraint& constraint);

    /**
     * Remove a _directed_ edge from the queue, if it's there.
     *
     * @param variable0 the tail of the directed edge.
     * @param variable1 the head of the directed edge.
     * @param constraint the constraint associated with the edge.
     * @return `true' if the edge was actually removed, `false'
     * if it couldn't be found.
     */
    bool removeIfInQueue(
        Variable& variable0,
        Variable& variable1,
        Constraint& constraint);

    /// Clear the queue of pending constraints.
    void clearQueue();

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
    void addActiveConstraintPairs(Variable& variable);

    /**
     * Prune the unsupported values from the domains of the variables
     * involved in a given binary constraint.
     *
     * @param constraint the constraint whose values are to be pruned.
     * @param diffs0 the `Domain' object where changes for the first
     * variable should be stored.
     * @param diffs1 the `Domain' object where changes for the second
     * variable should be stored.
     */
    void pruneBinaryConstraint(
        const Constraint& constraint,
        Variable& variable0,
        Variable& variable1,
        Domain& diffs0,
        Domain& diffs1);

    enum
    {
        Unsupported = -1,
        SingleSupportCheck = -2,
        DoubleSupportCheck = -3
    };

    int compareVariables(
        const Variable* variable0,
        const Variable* variable1) const;

    /**
     * Extract from the queue the best edge (according to the
     * constraint heuristic used).
     *
     * @param variable0 the first variable in the edge.
     * @param variable1 the second variable in the edge.
     * @param constraint the constraint involved.
     */
    void extractBestFromQueue(
        Variable*& variable0,
        Variable*& variable1,
        Constraint*& constraint);

    /// We keep this here to avoid constructor calls.
    Domain m_diffs0;

    /// We keep this here to avoid constructor calls.
    Domain m_diffs1;

    typedef hash_set<Constraint*> ch_type;
    typedef hash_map<Variable*, ch_type*> vh_type;
    typedef hash_map<const Variable*, size_t> ds_type;

    /// The queue of edges awaiting processing.
    vh_type m_queue;

    /// Hash table used to keep track of domain sizes, for speed.
    ds_type m_values;
};


CSP_NAMESPACE_END(filters);
CSP_NAMESPACE_END(csp);


#endif // _CSP_FILTERS_AC3D_H

// Local Variables:
// mode: C++
// End:
