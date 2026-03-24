// RandomIndexes.h -- The interface to a cache of random indexes.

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

// $Id: RandomIndexes.h,v 1.3 2006/05/06 20:57:22 tudor Exp $

#ifndef _CSP_CACHES_RandomIndexes_H
#define _CSP_CACHES_RandomIndexes_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(caches);


/**
 * A cache of random indexes for values.
 */
/// Cache of random indexes for values.
class CSP_API RandomIndexes
{
  public:
    /**
     * Constructor.
     *
     * @param solver the solver being used.
     * @param randomizer the object implementing random numbers.
     */
    RandomIndexes(const Solver& solver, Randomizer& randomizer) :
        m_solver(solver),
        m_variable(0),
        m_randomizer(randomizer) {}

    /// Calculate all the random indexes.
    void init(const vlist_type& uninstantiatedVariables);

    /**
     * Calculate the random indexes for the values in the domain of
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
     * Set the variable whose values are to be compared.
     *
     * @param variable the variable whose values are to be compared.
     */
    void setVariable(const Variable& variable)
    {
        m_variable = &variable;
    }

    /**
     * Return the random index of a given value.
     *
     * @param value the value whose random index is to be calculated.
     * @return the random index of the given value.
     */
    size_t randomIndex(const Value& value) const;

    /**
     * Return the map of random indexes for the values belonging to
     * the domain of a given variable.
     *
     * @param variable the variable whose values we're interested in.
     * @return a hash table of random indexes.
     */
    const hash_map<const Value*, int>& randomIndexes(
        const Variable& variable) const;

    /**
     * Check whether or not the cache contains data for the values of
     * a given variable.
     *
     * @param variable the variable to be looked up.
     * @return `true' if the cache contains random indexes for
     * variable's values, `false' otherwise.
     */
    bool contains(const Variable& variable) const
    {
        return m_randomIndexes.find(&variable) != m_randomIndexes.end();
    }

    /// Clear the entire cache.
    void clear() { m_randomIndexes.clear(); }

    /// Return `true' if the cache is empty, `false' otherwise.
    bool empty() { return m_randomIndexes.empty(); }

  private:
    /// Copy constructor.  Not supported.
    RandomIndexes(const RandomIndexes&);

    /// Assignment operator.  Not supported.
    RandomIndexes& operator=(const RandomIndexes&);

    /// Typedef for the data structure storing random indexes.
    typedef hash_map<const Variable*, hash_map<const Value*, int> > ri_type;

    /// The `Solver' object used by this cache.
    const Solver& m_solver;

    /// Hash table storing random indexes.
    ri_type m_randomIndexes;

    /// The current variable.
    const Variable* m_variable;

    /// The randomizer to be used to generate pseudo-random integers.
    Randomizer& m_randomizer;
};


CSP_NAMESPACE_END(caches);
CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_RandomIndexes_H

// Local Variables:
// mode: C++
// End:
