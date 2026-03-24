// ConflictCounts.h -- The interface to a cache of conflict counts.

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

/*
 * NOTE: This is an interal header file.
 * You should not attempt to use it directly.
 */

// $Id: ConflictCounts.h,v 1.3 2006/05/06 20:57:22 tudor Exp $

#ifndef _CSP_CACHES_ConflictCounts_H
#define _CSP_CACHES_ConflictCounts_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(caches);


/**
 * A cache of conflict counts for values.
 */
/// Cache of conflict counts for values.
class CSP_API ConflictCounts
{
  public:
    /**
     * Constructor.
     *
     * @param solver the solver being used.
     */
    ConflictCounts(const Solver& solver) :
        m_solver(solver),
        m_variable(0) {}

    /// Calculate all the conflict counts.
    void init(const vlist_type& uninstantiatedVariables);

    /**
     * Calculate the conflict counts for the values in the domain of
     * the given variable.
     *
     * @param variable the variable whose values are to be considered.
     * @param domain the variable's domain (not available as
     * variable.domain(), as per the logic in Solver::selectValue()).
     */
    void init(const Variable& variable, Domain& domain);

    /// Clean up the cache.
    void done();

    /**
     * Set the variable whose values are to be looked at.
     *
     * @param variable the variable whose values are to be looked at.
     */
    void setVariable(const Variable& variable)
    {
        m_variable = &variable;
    }

    /**
     * Return the conflict count of a given value.
     *
     * @param value the value whose conflict count is to be
     * calculated.
     * @return the conflict count of the given value.
     */
    size_t conflictCount(const Value& value) const;

    /**
     * Return the map of conflict counts for the values belonging to
     * the domain of a given variable.
     *
     * @param variable the variable whose values we're interested in.
     * @return a hash table of conflict counts.
     */
    const hash_map<const Value*, int>& conflictCounts(
        const Variable& variable) const;

    /**
     * Check whether or not the cache contains data for the values of
     * a given variable.
     *
     * @param variable the variable to be looked up.
     * @return `true' if the cache contains conflict counts for
     * variable's values, `false' otherwise.
     */
    bool contains(const Variable& variable) const
    {
        return m_conflictCounts.find(&variable) != m_conflictCounts.end();
    }

    /// Clear the entire cache.
    void clear() { m_conflictCounts.clear(); }

    /// Return `true' if the cache is empty, `false' otherwise.
    bool empty() { return m_conflictCounts.empty(); }

  private:
    /// Copy constructor.  Not supported.
    ConflictCounts(const ConflictCounts&);

    /// Assignment operator.  Not supported.
    ConflictCounts& operator=(const ConflictCounts&);

    /**
     * Compute the number of conflicts for the variables involved in a
     * constraint.
     *
     * @param constraint the constraint for which the number of
     * conflicts is to be computed.
     */
    void compute2(const Constraint& constraint);

    /**
     * Compute the number of conflicts for a variable involved in a
     * constraint.
     *
     * @param constraint the constraint to which the variable we're
     * interested in belongs.
     * @param variable the variable we're interested in.
     * @param domain variable's domain.
     */
    void compute(
        const Constraint& constraint,
        const Variable& variable,
        Domain& domain);

    /// Typedef for the data structure storing conflict counts.
    typedef hash_map<const Variable*, hash_map<const Value*, int> > cc_type;

    /// The `Solver' object used by this cache.
    const Solver& m_solver;

    /// Hash table storing conflict counts.
    cc_type m_conflictCounts;

    /// The current variable.
    const Variable* m_variable;
};


CSP_NAMESPACE_END(caches);
CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_ConflictCounts_H

// Local Variables:
// mode: C++
// End:
