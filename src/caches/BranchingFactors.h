// BranchingFactors.h -- The interface to a cache of branching factors.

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

// $Id: BranchingFactors.h,v 1.5 2006/05/06 21:09:26 tudor Exp $

#ifndef _CSP_CACHES_BranchingFactors_H
#define _CSP_CACHES_BranchingFactors_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(caches);


/**
 * A cache that remembers branching factors for values.
 */
/// Cache of branching factors for values.
class CSP_API BranchingFactors
{
  public:
    /// Possible preferences.
    enum Preference
    {
        /// Prefer the smallest branching factor.
        Minimum,

        /// Prefer the biggest branching factor.
        Maximum
    };

    /**
     * Constructor.
     *
     * @param solver the solver being used.
     * @param preference the preferences for branching factors
     * (Minimum/Maximum).
     */
    BranchingFactors(
        Solver& solver,
        Preference preference = Minimum) :
        m_solver(solver),
        m_preference(preference),
        m_variable(0) {}

    /// Calculate the branching factors for all the variables.
    void init(const vlist_type& uninstantiatedVariables);

    /**
     * Calculate the branching factors for the values in the domain of
     * the given variable.
     *
     * @param variable the variable whose values are to be considered.
     * @param domain the variable's domain (not available as
     * variable.domain(), as per the logic in Solver::selectValue()).
     */
    void init(Variable& variable, Domain& domain);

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
     * Return the branching factor of a given value.
     *
     * @param value the value whose branching factor is to be calculated.
     * @return the branching factor of the given value.
     */
    size_t branchingFactor(const Value& value) const;

    /**
     * Return the map of branching factors for the values belonging to
     * the domain of a given variable.
     *
     * @param variable the variable whose values we're interested in.
     * @return a hash table of branching factors.
     */
    const hash_map<const Value*, size_t>& branchingFactors(
        const Variable& variable) const;

    /**
     * Check whether or not the cache contains data for the values of
     * a given variable.
     *
     * @param variable the variable to be looked up.
     * @return `true' if the cache contains branching factors for
     * variable's values, `false' otherwise.
     */
    bool contains(const Variable& variable) const
    {
        return m_branchingFactors.find(&variable) != m_branchingFactors.end();
    }

    /// Clear the entire cache.
    void clear() { m_branchingFactors.clear(); }

    /// Return `true' if the cache is empty, `false' otherwise.
    bool empty() { return m_branchingFactors.empty(); }

  private:
    /// Copy constructor.  Not supported.
    BranchingFactors(const BranchingFactors&);

    /// Assignment operator.  Not supported.
    BranchingFactors& operator=(const BranchingFactors&);

    /// Typedef for the data structure storing branching factors.
    typedef hash_map<const Variable*, hash_map<const Value*, size_t> > bf_type;

    /// The `Solver' object used by this cache.
    Solver& m_solver;

    /// The branching factor preference.
    Preference m_preference;

    /// Hash table storing branching factors.
    bf_type m_branchingFactors;

    /// The current variable.
    const Variable* m_variable;
};


CSP_NAMESPACE_END(caches);
CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_BranchingFactors_H

// Local Variables:
// mode: C++
// End:
