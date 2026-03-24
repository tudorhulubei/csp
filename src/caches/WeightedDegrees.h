// WeightedDegrees.h -- The interface to a cache of weighted degrees
// for variables.

/*
 * Copyright (C) 2005 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: WeightedDegrees.h,v 1.2 2006/05/06 20:57:22 tudor Exp $

#ifndef _CSP_CACHES_WeightedDegrees_H
#define _CSP_CACHES_WeightedDegrees_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(caches);


/**
 * A cache of weighted degrees for variables.  The weight of a
 * constraint is 1 plus the number of times that constraint has
 * failed.  The weighted degree of a variable is the sum of all the
 * weights of all the constraints involving that variable and at least
 * one other unassigned variable.
 */
/// Cache of weighted degrees for variables.
class CSP_API WeightedDegrees
{
  public:
    /// Constructor.
    WeightedDegrees() {}

    /**
     * Return the weighted degree of a given variable.  If the
     * variable's weighted degree is not yet in the cache, calculate
     * it and insert it there.
     *
     * @param variable the variable whose weighted degree is to be
     * calculated.
     * @return the degree of the given variable.
     */
    ulonglong weightedDegree(const Variable& variable);

    /**
     * Update the weighted degree of a given variable.
     *
     * @param variable the variable whose weighted degree is to
     * be updated.
     */
    void updateWeightedDegree(const Variable& variable);

    /// Clear the entire cache.
    void clear() { m_weightedDegrees.clear(); }

    /// Return `true' if the cache is empty, `false' otherwise.
    bool empty() { return m_weightedDegrees.empty(); }

  private:
    /// Copy constructor.  Not supported.
    WeightedDegrees(const WeightedDegrees&);

    /// Assignment operator.  Not supported.
    WeightedDegrees& operator=(const WeightedDegrees&);

    /// Type used for the data structure storing variable degrees.
    typedef hash_map<const Variable*, ulonglong> vd_type;

    /// Hash table used to store weighted degrees.
    vd_type m_weightedDegrees;
};


CSP_NAMESPACE_END(cache);
CSP_NAMESPACE_END(csp);


#endif // _CSP_CACHES_WeightedDegrees_H

// Local Variables:
// mode: C++
// End:
