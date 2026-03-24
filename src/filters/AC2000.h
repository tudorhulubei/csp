// AC2000.h -- The AC-2000 filter interface.

/*
 * Copyright (C) 2003-2004 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: AC2000.h,v 1.25 2006/09/17 21:02:18 tudor Exp $

#ifndef _CSP_FILTERS_AC2000_H
#define _CSP_FILTERS_AC2000_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(filters);


/**
 * The AC-2000 filter for binary constraints.  Based on AC-8, but
 * improves slightly upon it by keeping track of the most recently
 * pruned values and only checking for supports for value if at least
 * one such support has been removed from the other variable involved
 * in the constraint.  See "Refining the Basic Constraint Propagation
 * Algorithm" by Christian Bessiere and Jean-Charles Regin.
 */
/// AC-2001 filter for binary constraints.
class CSP_API AC2000 :
    public Filter
{
  public:
    /**
     * Constructor.
     *
     * @param problem the problem to be solved.
     * @param retraction the retraction method to be used.
     * @param ratio only check for lost supports in the list of
     * removed values if |delta| < ratio * |domain|.
     */
    AC2000(Problem& problem, Retraction& retraction, double ratio = 0.2) :
        Filter(L"Arc Consistency 2000", L"AC-2000", problem, retraction),
        m_ratio(ratio) {}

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
    AC2000(const AC2000&);

    /// Assignment operator.  Not supported.
    AC2000& operator=(const AC2000&);

    /**
     * Check whether or not this filter restores generalized
     * arc-consistency.
     *
     * @return `true' because this filter restores arc-consistency
     * (GAC=AC because this filter works for binary constraints only).
     */
    virtual bool computeGACBehavior() const { return true; }

    /**
     * Insert a variable in the queue.
     *
     * @param variable the variable to be inserted.
     */
    void insertInQueue(Variable& variable);

    /**
     * Remove a variable from the queue.
     *
     * @param variable the variable to be removed.
     */
    void removeFromQueue(Variable& variable);

    /**
     * Check whether or not a variable is in the queue.
     *
     * @param variable the variable to be looked up.
     * @return `true' if the edge is in the queue.
     */
    bool isInQueue(const Variable& variable);

    /**
     * Move from the domain of a given variable into `diffs' all the
     * values that are `inconsistent' with the given constraint.
     *
     * @param variable the variable whose domain is to be pruned.
     * @param constraint the constraint to be checked.
     * @param diffs the `Domain' object where changes should be stored.
     * @param delta a `Domain' object storing values recently removed
     * from the domain of this variable's pair on the given constraint.
     * @param lazy if `true', `delta' should be looked at before
     * checking the actual constraint (if `delta' doesn't contain supports
     * for a certain value, then the constraint is not checked).
     */
    void prune(
        Variable& variable,
        const Constraint& constraint,
        Domain& diffs,
        Domain& delta,
        bool lazy);

    /**
     * Look in a subdomain of the variable's pair (on a given constraint)
     * for a support for a given value.
     *
     * @param variable the variable to which the value belongs.
     * @param value the value to be checked for lost supports.
     * @param pair variable's pair on the constraint to be used in the check.
     * @param constraint the constraint to be used in the check.
     * @param delta a `Domain' object containing values recently removed from
     * the domain of `pair'.
     * @return the support, if found, 0 otherwise.
     */
    Value* findSupportInDomain(
        Variable& variable,
        Value& value,
        const Constraint& constraint,
        Variable& pair,
        Domain& subDomain);

    /// Clear the hash table of deltas.
    void clearDeltas();

    /// We keep this here to avoid constructor calls.
    Domain m_diffs;

    /// The queue of constraints to be processed.
    deque<Variable*> m_queue;

    /// Fast lookups for the variables in the queue.
    hash_set<const Variable*> m_inQueue;

    /// Type used for the data structure storing the most recently
    /// pruned values.
    typedef hash_map<const Variable*, Domain*> dhash_type;

    /// Keep track of the most recently pruned values.
    dhash_type m_deltas;

    /**
     * Only check for lost supports in the list of removed values if
     * |delta| < ratio * |domain|!
     */
    double m_ratio;
};


CSP_NAMESPACE_END(filters);
CSP_NAMESPACE_END(csp);


#endif // _CSP_FILTERS_AC2000_H

// Local Variables:
// mode: C++
// End:
