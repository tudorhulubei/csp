// RandomIndexes.cc -- The implementation of a cache of random indexes.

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

// $Id: RandomIndexes.cc,v 1.3 2006/04/25 00:34:02 tudor Exp $

#include <csp.h>
#include "RandomIndexes.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(caches);


#define ILOG(level, message)\
    CSP_LOG(L"csp::caches::RandomIndexes", level, message)


void
RandomIndexes::init(const vlist_type& uninstantiatedVariables)
{
    ILOG(Debug, L"init()");
    m_variable = 0;

    Solver::ActiveVariablesSet avs;
    Solver::ActiveConstraintsSet acs;
    m_solver.buildActiveSets(uninstantiatedVariables, avs, acs);

    // Initialize the random indexes of all active variables.
    Solver::ActiveVariablesSet::const_iterator vi = avs.begin();
    Solver::ActiveVariablesSet::const_iterator vie = avs.end();
    for (; vi != vie; ++vi)
    {
        Variable& variable = **vi;
        const Domain& domain = variable.domain();
        const size_t size = domain.size();
        hash_map<const Value*, int>& ri = m_randomIndexes[&variable];
        Domain::const_iterator di = domain.begin();
        Domain::const_iterator die = domain.end();
        for (; di != die; ++di)
            ri[*di] = m_randomizer.next(size);
    }

#if 0
    vi = avs.begin();
    vie = avs.end();
    for (; vi != vie; ++vi)
    {
        const Variable& variable = **vi;
        const Domain& domain = variable.domain();
        hash_map<const Value*, int>& ri = m_randomIndexes[&variable];
        Domain::const_iterator di = domain.begin();
        Domain::const_iterator die = domain.end();
        for (; di != die; ++di)
        {
            const Value& value = **di;
            assert(ri.find(&value) != ri.end());
            ILOG(Debug, L"variable " << variable.id() << L" / " <<
                 L"value " << value.id() <<
                 L" / random_index " << ri[&value]);
        }
    }
#endif
}


void
RandomIndexes::init(const Variable& variable, Domain& domain)
{
    ILOG(Debug, L"init()");
    m_variable = &variable;

    // Initialize the random indexes for the given variable's values.
    const size_t size = domain.size();
    hash_map<const Value*, int>& ri = m_randomIndexes[&variable];
    Domain::const_iterator di = domain.begin();
    Domain::const_iterator die = domain.end();
    ILOG(Debug, L"SZ:" << m_randomIndexes.size());
    for (; di != die; ++di)
        ri[*di] = m_randomizer.next(size);

#if 0
    di = domain.begin();
    die = domain.end();
    for (; di != die; ++di)
    {
        const Value& value = **di;
        assert(ri.find(&value) != ri.end());
        ILOG(Debug, L"variable " << variable.id() << L" / " <<
             L"value " << value.id() <<
             L" / random_index " << ri[&value]);
    }
#endif
}


void
RandomIndexes::done()
{
    m_randomIndexes.clear();
}


size_t
RandomIndexes::randomIndex(const Value& value) const
{
    assert(m_variable);
    ri_type::const_iterator vi = m_randomIndexes.find(m_variable);
    assert(vi != m_randomIndexes.end());
    const hash_map<const Value*, int>& vh = (*vi).second;
    const hash_map<const Value*, int>::const_iterator rii = vh.find(&value);
    assert(rii != vh.end());
    return rii->second;
}


const hash_map<const Value*, int>&
RandomIndexes::randomIndexes(const Variable& variable) const
{
    ri_type::const_iterator vi = m_randomIndexes.find(&variable);
    assert(vi != m_randomIndexes.end());
    const hash_map<const Value*, int>& vh = (*vi).second;
    return vh;
}


CSP_NAMESPACE_END(caches);
CSP_NAMESPACE_END(csp);
