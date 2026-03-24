// MinDomainSizes.cc -- The implementation of the cache of
// post-propagation minimum domain sizes.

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

// $Id: MinDomainSizes.cc,v 1.5 2006/05/07 17:07:15 tudor Exp $

#include <csp.h>
#include "MinDomainSizes.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(caches);


#define ILOG(level, message)\
    CSP_LOG(L"csp::caches::MinDomainSizes", level, message)


void
MinDomainSizes::init(const vlist_type& uninstantiatedVariables)
{
    ILOG(Debug, L"init()");
    m_variable = 0;

    Solver::ActiveVariablesSet avs;
    Solver::ActiveConstraintsSet acs;
    m_solver.buildActiveSets(uninstantiatedVariables, avs, acs);

    // Compute post-propagation minimum domain sizes for all active
    // variables' values.
    Solver::ActiveVariablesSet::const_iterator vi = avs.begin();
    Solver::ActiveVariablesSet::const_iterator vie = avs.end();
    for (; vi != vie; ++vi)
    {
        Variable& variable = **vi;
        m_solver.postPropagationDomainSizes(
            variable, m_minDomainSizes[&variable], true);
    }

#if 0
    vi = avs.begin();
    vie = avs.end();
    for (; vi != vie; ++vi)
    {
        const Variable& variable = **vi;
        const Domain& domain = variable.domain();
        hash_map<const Value*, size_t>& mds = m_minDomainSizes[&variable];
        Domain::const_iterator di = domain.begin();
        Domain::const_iterator die = domain.end();
        for (; di != die; ++di)
        {
            Value& value = **di;
            assert(mds.find(&value) != mds.end());
            ILOG(Debug, L"variable " << variable.id() << L" / " <<
                 L"value " << value.id() <<
                 L" / min_domain_size " << mds[&value]);
        }
    }
#endif
}


void
MinDomainSizes::init(Variable& variable, Domain& domain)
{
    ILOG(Debug, L"init()");
    m_variable = &variable;

    // Compute post-propagation minimum domain sizes for the given
    // variable's values.
    hash_map<const Value*, size_t>& mds = m_minDomainSizes[&variable];
    variable.domain().swap(domain);
    m_solver.postPropagationDomainSizes(variable, mds, true);
    variable.domain().swap(domain);

#if 0
    Domain::const_iterator di = domain.begin();
    Domain::const_iterator die = domain.end();
    for (; di != die; ++di)
    {
        Value& value = **di;
        assert(mds.find(&value) != mds.end());
        ILOG(Debug, L"variable " << variable.id() << L" / " <<
             L"value " << value.id() <<
             L" / min_domain_size " << mds[&value]);
    }
#endif
}


void
MinDomainSizes::done()
{
    m_minDomainSizes.clear();
}


size_t
MinDomainSizes::minDomainSize(const Value& value) const
{
    assert(m_variable);
    mds_type::const_iterator vi = m_minDomainSizes.find(m_variable);
    assert(vi != m_minDomainSizes.end());
    const hash_map<const Value*, size_t>& vh = (*vi).second;
    const hash_map<const Value*, size_t>::const_iterator mdsi =
        vh.find(&value);
    assert(mdsi != vh.end());
    return mdsi->second;
}


const hash_map<const Value*, size_t>&
MinDomainSizes::minDomainSizes(const Variable& variable) const
{
    mds_type::const_iterator vi = m_minDomainSizes.find(&variable);
    assert(vi != m_minDomainSizes.end());
    const hash_map<const Value*, size_t>& vh = (*vi).second;
    return vh;
}


CSP_NAMESPACE_END(caches);
CSP_NAMESPACE_END(csp);
