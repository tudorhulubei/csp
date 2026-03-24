// AC2001.h -- The AC-2001 filter interface.

/*
 * Copyright (C) 2004 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: AC2001.h,v 1.25 2006/09/17 21:02:18 tudor Exp $

#ifndef _CSP_FILTERS_AC2001_H
#define _CSP_FILTERS_AC2001_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(filters);


/**
 * The AC-2001 filter for binary constraints.  Based on AC-8, but
 * improves slightly upon it by keeping an extra integer to remember
 * the last support checked.  See "Refining the Basic Constraint
 * Propagation Algorithm" by Christian Bessiere and Jean-Charles
 * Regin.
 */
/// AC-2001 filter for binary constraints.
class CSP_API AC2001 :
    public Filter
{
  public:
    /**
     * Constructor.
     *
     * @param problem the problem to be solved.
     * @param retraction the retraction method to be used.
     */
    AC2001(Problem& problem, Retraction& retraction) :
        Filter(L"Arc Consistency 2001", L"AC-2001", problem, retraction) {}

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
    AC2001(const AC2001&);

    /// Assignment operator.  Not supported.
    AC2001& operator=(const AC2001&);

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
     */
    void prune(
        Variable& variable,
        const Constraint& constraint,
        Domain& diffs);

    /**
     * Given a value from the domain of a variable and a constraint
     * in which that variable is involved, this function looks for
     * a support on that constraint.  This is done by temporary setting
     * the domain of this variable to `value' and the domain of its
     * pair, in turn, to all its values.
     *
     * @param variable the variable for whose value we search a support.
     * @param value the value to be requiring a support.
     * @param constraint the constraint related to this variable.
     * @param pair the pair of this variable on the given constraint,
     * for efficiency reasons.
     * @return pointer to a value in pair's domain supporting `value',
     * or 0 if no such value exists.
     */
    Value* findSupport(
        Variable& variable,
        Value& value,
        const Constraint& constraint,
        Variable& pair);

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

    /// Clear the hash table of last known supports.
    void clearSupports();

    /// Clear the hash table of domain copies.
    void clearDomains();

    /// We keep this here to avoid constructor calls.
    Domain m_diffs;

    /// The queue of constraints to be processed.
    deque<Variable*> m_queue;

    /// Fast lookups for the variables in the queue.
    hash_set<const Variable*> m_inQueue;

    typedef hash_map<const Value*, Value*> shash_type;
    typedef hash_map<const Constraint*, shash_type*> phash_type;
    typedef hash_map<const Variable*, phash_type*> thash_type;
    typedef hash_map<const Variable*, Domain*> dhash_type;

    /**
     * This data structure contains for each value in each variable
     * the set of last known supports in the domain of every other
     * variable.  Note that during propagation only those values for
     * which a support will be required will end up having their
     * support inserted here.  Also note that by defining the last
     * support for a value (Last(Xi, vi, Xj), phash in our data
     * structures) in terms of two variables, the original algorithm
     * doesn't account for the case where there are several
     * constraints between the same pair of variables.  We keep track
     * of the last support through a <variable,constraint> pair
     * instead.
     */
    thash_type m_supports;

    /**
     * Copy of the domains of all the variables upon entry in
     * propagate().
     */
    dhash_type m_domains;
};


CSP_NAMESPACE_END(filters);
CSP_NAMESPACE_END(csp);


#endif // _CSP_FILTERS_AC2001_H

// Local Variables:
// mode: C++
// End:
