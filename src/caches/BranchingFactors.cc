// BranchingFactors.cc -- The implementation of the cache of branching
// factors.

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

// $Id: BranchingFactors.cc,v 1.4 2006/05/07 17:07:15 tudor Exp $

#include <csp.h>
#include "BranchingFactors.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(caches);


#define ILOG(level, message)\
    CSP_LOG(L"csp::caches::BranchingFactors", level, message)


void
BranchingFactors::init(const vlist_type& uninstantiatedVariables)
{
    ILOG(Debug, L"init()");
    m_variable = 0;

    Solver::ActiveVariablesSet avs;
    Solver::ActiveConstraintsSet acs;
    m_solver.buildActiveSets(uninstantiatedVariables, avs, acs);

    // Compute branching factors for all active variables' values.
    Solver::ActiveVariablesSet::const_iterator vi = avs.begin();
    Solver::ActiveVariablesSet::const_iterator vie = avs.end();
    for (; vi != vie; ++vi)
    {
        Variable& variable = **vi;
        m_solver.branching(
            variable, m_branchingFactors[&variable], 2, true);
    }

#if 0
    vi = avs.begin();
    vie = avs.end();
    for (; vi != vie; ++vi)
    {
        const Variable& variable = **vi;
        const Domain& domain = variable.domain();
        hash_map<const Value*, size_t>& bf = m_branchingFactors[&variable];
        Domain::const_iterator di = domain.begin();
        Domain::const_iterator die = domain.end();
        for (; di != die; ++di)
        {
            Value& value = **di;
            assert(bf.find(&value) != bf.end());
            ILOG(Debug, L"variable " << variable.id() << L" / " <<
                 L"value " << value.id() <<
                 L" / branching_factor " << bf[&value]);
        }
    }
#endif
}


void
BranchingFactors::init(Variable& variable, Domain& domain)
{
    ILOG(Debug, L"init()");
    m_variable = &variable;

    // Compute branching factors for the given variable's values.
    hash_map<const Value*, size_t>& bf = m_branchingFactors[&variable];
    variable.domain().swap(domain);
    m_solver.branching(variable, bf, 2, true);
    variable.domain().swap(domain);

#if 0
    Domain::const_iterator di = domain.begin();
    Domain::const_iterator die = domain.end();
    for (; di != die; ++di)
    {
        Value& value = **di;
        assert(bf.find(&value) != bf.end());
        ILOG(Debug, L"variable " << variable.id() << L" / " <<
             L"value " << value.id() <<
             L" / branching_factors " << bf[&value]);
    }
#endif
}


void
BranchingFactors::done()
{
    m_branchingFactors.clear();
}


size_t
BranchingFactors::branchingFactor(const Value& value) const
{
    assert(m_variable);
    bf_type::const_iterator vi = m_branchingFactors.find(m_variable);
    assert(vi != m_branchingFactors.end());
    const hash_map<const Value*, size_t>& vh = (*vi).second;
    const hash_map<const Value*, size_t>::const_iterator bfi = vh.find(&value);
    assert(bfi != vh.end());
    return bfi->second;
}


const hash_map<const Value*, size_t>&
BranchingFactors::branchingFactors(const Variable& variable) const
{
    bf_type::const_iterator vi = m_branchingFactors.find(&variable);
    assert(vi != m_branchingFactors.end());
    const hash_map<const Value*, size_t>& vh = (*vi).second;
    return vh;
}


CSP_NAMESPACE_END(caches);
CSP_NAMESPACE_END(csp);
