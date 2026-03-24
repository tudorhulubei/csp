// DomainDegreeRatios.h -- The interface to a cache of domain/degree
// ratios.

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

// $Id: DomainDegreeRatios.h,v 1.2 2006/05/06 20:57:22 tudor Exp $

#ifndef _CSP_CACHES_DomainDegreeRatios_H
#define _CSP_CACHES_DomainDegreeRatios_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(caches);


/**
 * A cache of domain/degree ratios.
 */
/// Cache of domain/degree ratios.
class CSP_API DomainDegreeRatios
{
  public:
    /// Constructor.
    DomainDegreeRatios() {}

    /**
     * Return the domain/degree ratio of a given variable.  If the variable's
     * ratio is not yet in the cache, calculate it and insert it there.
     *
     * @param variable the variable whose domain/degree ratio is to be
     * calculated.
     * @return the domain/degree ratio of the given variable.
     */
    double domainDegreeRatio(const Variable& variable);

    /**
     * Update the domain/degree ratio of a given variable.
     *
     * @param variable the variable whose domain/degree ratio is to be updated.
     */
    void updateDomainDegreeRatio(const Variable& variable);

    /// Clear the entire cache.
    void clear() { m_ratios.clear(); }

    /// Return `true' if the cache is empty, `false' otherwise.
    bool empty() { return m_ratios.empty(); }

  private:
    /// Copy constructor.  Not supported.
    DomainDegreeRatios(const DomainDegreeRatios&);

    /// Assignment operator.  Not supported.
    DomainDegreeRatios& operator=(const DomainDegreeRatios&);

    /// Type used for the data structure storing domain/degree ratios.
    typedef hash_map<const Variable*, double> dd_type;

    /// Hash table used to store domain/degree ratios.
    dd_type m_ratios;
};


CSP_NAMESPACE_END(caches);
CSP_NAMESPACE_END(csp);


#endif // _CSP_CACHES_DomainDegreeRatios_H

// Local Variables:
// mode: C++
// End:
