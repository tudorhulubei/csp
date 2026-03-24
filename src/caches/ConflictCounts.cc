// ConflictCounts.cc -- The implementation of a cache of conflict
// counts.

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

// $Id: ConflictCounts.cc,v 1.4 2006/05/07 22:31:41 tudor Exp $

#include <csp.h>
#include "ConflictCounts.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(caches);


#define ILOG(level, message)\
    CSP_LOG(L"csp::caches::ConflictCounts", level, message)


void
ConflictCounts::init(const vlist_type& uninstantiatedVariables)
{
    ILOG(Debug, L"init()");
    m_variable = 0;

    Solver::ActiveVariablesSet avs;
    Solver::ActiveConstraintsSet acs;
    m_solver.buildActiveSets(uninstantiatedVariables, avs, acs);

    // Initialize all counters to 0.
    Solver::ActiveVariablesSet::const_iterator vi = avs.begin();
    Solver::ActiveVariablesSet::const_iterator vie = avs.end();
    for (; vi != vie; ++vi)
    {
        Variable& variable = **vi;
        const Domain& domain = variable.domain();
        hash_map<const Value*, int>& cc = m_conflictCounts[&variable];
        Domain::const_iterator di = domain.begin();
        Domain::const_iterator die = domain.end();
        for (; di != die; ++di)
            cc[*di] = 0;
    }

    // Compute the counters.
    Solver::ActiveConstraintsSet::const_iterator ci = acs.begin();
    Solver::ActiveConstraintsSet::const_iterator cie = acs.end();
    for (; ci != cie; ++ci)
        if ((*ci)->isBinary())
            compute2(**ci);

#if 0
    vi = avs.begin();
    vie = avs.end();
    for (; vi != vie; ++vi)
    {
        const Variable& variable = **vi;
        const Domain& domain = variable.domain();
        hash_map<const Value*, int>& cc = m_conflictCounts[&variable];
        Domain::const_iterator di = domain.begin();
        Domain::const_iterator die = domain.end();
        for (; di != die; ++di)
        {
            const Value& value = **di;
            assert(cc.find(&value) != cc.end());
            ILOG(Debug, L"variable " << variable.id() << L" / " <<
                 L"value " << value.id() <<
                 L" / conflicts " << cc[&value]);
        }
    }
#endif
}


void
ConflictCounts::init(const Variable& variable, Domain& domain)
{
    ILOG(Debug, L"init()");
    m_variable = &variable;

    // Initialize the given variable's counters to 0.
    hash_map<const Value*, int>& cc = m_conflictCounts[&variable];
    Domain::const_iterator di = domain.begin();
    Domain::const_iterator die = domain.end();
    for (; di != die; ++di)
        cc[*di] = 0;

    // Compute the counters.
    Variable::constraint_iterator ci = variable.beginConstraints();
    Variable::constraint_iterator cie = variable.endConstraints();
    for (; ci != cie; ++ci)
        if ((*ci)->isBinary())
            compute(**ci, variable, domain);

#if 0
    di = domain.begin();
    die = domain.end();
    for (; di != die; ++di)
    {
        const Value& value = **di;
        assert(cc.find(&value) != cc.end());
        ILOG(Debug, L"variable " << variable.id() << L" / " <<
             L"value " << value.id() <<
             L" / conflicts " << cc[&value]);
    }
#endif
}


void
ConflictCounts::done()
{
    m_conflictCounts.clear();
}


void
ConflictCounts::compute2(const Constraint& constraint)
{
    Constraint::variable_iterator vi = constraint.beginVariables();

    Variable& v0 = **vi++;
    Variable& v1 = **vi;

    assert(&v0 != &v1);

    Domain& d0 = v0.domain();
    Domain& d1 = v1.domain();
    Domain tmp0; tmp0.swap(d0);
    Domain tmp1; tmp1.swap(d1);

    hash_map<const Value*, int>& cc0 = m_conflictCounts[&v0];
    hash_map<const Value*, int>& cc1 = m_conflictCounts[&v1];

    Domain::const_iterator i = tmp0.begin();
    Domain::const_iterator ie = tmp0.end();
    for (; i != ie; ++i)
    {
        d0.push_back(*i);

        Domain::const_iterator j = tmp1.begin();
        Domain::const_iterator je = tmp1.end();
        for (; j != je; ++j)
        {
            d1.push_back(*j);
            if (!constraint.isSatisfied())
            {
                cc0[*i]++;
                cc1[*j]++;
            }
            d1.pop_back();
        }

        d0.pop_back();
    }

    d0.swap(tmp0);
    d1.swap(tmp1);
}


void
ConflictCounts::compute(
    const Constraint& constraint,
    const Variable& variable,
    Domain& domain)
{
    Constraint::variable_iterator vi = constraint.beginVariables();
    hash_map<const Value*, int>& cc = m_conflictCounts[&variable];

    Variable& v0 = **vi++;
    Variable& v1 = **vi;

    assert(&v0 != &v1);

    // Remember that at the time value ordering heuristics are called,
    // the content of the current variable's domain has been moved
    // into `domain', and the actual Domain object hooked to the
    // variable is currently empty.

    // Make sure we're not iterating through an empty domain.
    bool is0 = (&v0 == &variable);
    Domain& d0 = is0 ? domain : v0.domain();
    Domain& d1 = !is0 ? domain : v1.domain();

    // Try the constraint with the domains properly set up.
    Domain& ad0 = v0.domain();
    Domain& ad1 = v1.domain();

    Domain tmp0; tmp0.swap(d0);
    Domain tmp1; tmp1.swap(d1);

    Domain::const_iterator i = tmp0.begin();
    Domain::const_iterator ie = tmp0.end();
    for (; i != ie; ++i)
    {
        ad0.push_back(*i);

        Domain::const_iterator j = tmp1.begin();
        Domain::const_iterator je = tmp1.end();
        for (; j != je; ++j)
        {
            ad1.push_back(*j);
            if (!constraint.isSatisfied())
                cc[*(is0 ? i : j)]++;
            ad1.pop_back();
        }

        ad0.pop_back();
    }

    d0.swap(tmp0);
    d1.swap(tmp1);
}


size_t
ConflictCounts::conflictCount(const Value& value) const
{
    assert(m_variable);
    cc_type::const_iterator vi = m_conflictCounts.find(m_variable);
    assert(vi != m_conflictCounts.end());
    const hash_map<const Value*, int>& vh = (*vi).second;
    const hash_map<const Value*, int>::const_iterator cci = vh.find(&value);
    ILOG(Debug, L"variable=" << *m_variable << L" value=" << value);
    assert(cci != vh.end());
    return cci->second;
}


const hash_map<const Value*, int>&
ConflictCounts::conflictCounts(const Variable& variable) const
{
    cc_type::const_iterator vi = m_conflictCounts.find(&variable);
    assert(vi != m_conflictCounts.end());
    const hash_map<const Value*, int>& vh = (*vi).second;
    return vh;
}


CSP_NAMESPACE_END(caches);
CSP_NAMESPACE_END(csp);
