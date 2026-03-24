// MinDomain.cc -- The `maximum/minimum post-propagation minimum
// domain size' value ordering heuristic implementation.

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

// $Id: MinDomain.cc,v 1.11 2009/05/06 05:33:52 tudor Exp $

#include <csp.h>
#include "MinDomain.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(values);


#define ILOG(level, message)\
    CSP_LOG(L"csp::heuristics::values::MinDomain", level, message)


bool
MinDomainSizeEQ::operator()(
    const Value* value0,
    const Value* value1)
{
    // Save hash lookups if you can.
    size_t minDomainSize0 =
        (value0 == m_previousValue0) ?
        m_previousMinDomainSize0 :
        m_minDomainSizes.minDomainSize(*value0);

    size_t minDomainSize1 =
        (value1 == m_previousValue1) ?
        m_previousMinDomainSize1 :
        m_minDomainSizes.minDomainSize(*value1);

    assert(minDomainSize0 ==
           m_minDomainSizes.minDomainSize(*value0));
    assert(minDomainSize1 ==
           m_minDomainSizes.minDomainSize(*value1));

    m_previousValue0 = value0;
    m_previousValue1 = value1;
    m_previousMinDomainSize0 = minDomainSize0;
    m_previousMinDomainSize1 = minDomainSize1;

    return minDomainSize0 == minDomainSize1;
}


MinDomain::MinDomain(
    Solver& solver,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence,
    Preference preference,
    bool analysis) :
    ValueOrderingHeuristic(
        wstring((preference == Minimum) ? L"Minimum" : L"Maximum") +
        L" Post-Propagation Minimum Domain (" +
        wstring((preference == Minimum) ? L"m" : L"M") + L"md)",
        solver, intervals, quality, equivalence, analysis),
    m_preference(preference),
    m_minDomainSizes(solver),
    m_compareLT(m_minDomainSizes),
    m_compareGT(m_minDomainSizes),
    m_compareEQ(m_minDomainSizes)
{
}


void
MinDomain::dynamicInit(Variable& variable, Domain& selectable)
{
    m_minDomainSizes.init(variable, selectable);
}


void
MinDomain::dynamicDone(Variable& /*variable*/)
{
    m_minDomainSizes.done();
}


void
MinDomain::select(Domain& selectable, Domain& selected, Variable& variable)
{
    ILOG(Debug1, L"Selecting a value for variable " << variable.id() <<
         L" from [" << selectable << L"]");
    assert(!g_predictable || isSortedById(selectable));

    if (m_distance > 0)
    {
        dynamicInit(variable, selectable);
        m_minDomainSizes.setVariable(variable);

        if (m_preference == Maximum)
            selectByDistance(variable, selectable, selected, m_compareGT);
        else
            selectByDistance(variable, selectable, selected, m_compareLT);

        dynamicDone(variable);
        return;
    }

    if (m_quality < 1 || m_equivalence > 0 || m_analysis)
    {
        dynamicInit(variable, selectable);
        m_minDomainSizes.setVariable(variable);
        m_compareEQ.reset();

        if (m_preference == Maximum)
            advancedSelect(
                variable, selectable, selected, m_compareGT, m_compareEQ);
        else
            advancedSelect(
                variable, selectable, selected, m_compareLT, m_compareEQ);

        dynamicDone(variable);
        return;
    }

    size_t nSelected = 0;
    size_t worstMinDomainSize = (m_preference == Minimum) ? SIZE_T_MAX : 0;
    size_t bestMinDomainSize = worstMinDomainSize;

    hash_map<const Value*, size_t> domainSizes;
    variable.domain().swap(selectable);
    m_solver.postPropagationDomainSizes(variable, domainSizes, true);
    variable.domain().swap(selectable);

    Domain::iterator i = selectable.begin();
    Domain::iterator e = selectable.end();
    for (Domain::iterator next; i != e; i = next)
    {
        next = i; ++next;
        assert(domainSizes.find(*i) != domainSizes.end());
        size_t domainSize = domainSizes.find(*i)->second;

        bool better = (m_preference == Maximum) ?
            (domainSize > bestMinDomainSize) :
            (domainSize < bestMinDomainSize);

        if (better)
        {
            merge<Value>(selectable, selected);
            bestMinDomainSize = domainSize;
            merge<Value>(selected, selectable, i);
            nSelected = 1;
        }
        else if (domainSize == bestMinDomainSize)
        {
            merge<Value>(selected, selectable, i);
            nSelected++;
        }
    }

    if (bestMinDomainSize == worstMinDomainSize)
    {
        assert((m_preference == Minimum) || nSelected == 0);
        assert((m_preference == Minimum) || selected.empty());
        nSelected += selectable.size();
        merge<Value>(selected, selectable);
    }

    m_selectionSizes[nSelected]++;

    assert(!g_predictable || isSortedById(selectable));
    assert(!g_predictable || isSortedById(selected));
    assert(!selected.empty());
    ILOG(Debug1, L"    Selected value(s): " << selected);
}


bool
MinDomain::better(const Value& value0, const Value& value1)
{
    return (m_preference == Minimum) ?
        m_compareLT(&value0, &value1):
        m_compareGT(&value0, &value1);
}


bool
MinDomain::equal(const Value& value0, const Value& value1)
{
    return m_compareEQ(&value0, &value1);
}


void
MinDomain::sort(
    Domain& original,
    Domain& sorted,
    Variable& variable)
{
    m_minDomainSizes.setVariable(variable);

    if (!m_minDomainSizes.contains(variable))
    {
        // This is just in case the heuristic is dynamic (this one is)
        // and it doesn't currently have data computed for `variable'.

        // Remember that init() here expects the domain of `variable'
        // to be in a different object.  Kinda fucked up.
        ILOG(Debug,
             L"Variable " << variable <<
             L"[" << original << L"] not in cache");
        Domain domain;
        domain.swap(original);
        m_minDomainSizes.init(variable, domain);
        domain.swap(original);
    }

    m_compareEQ.reset();

    if (m_preference == Minimum)
        ValueOrderingHeuristic::sort(
            original, sorted, variable, m_compareLT, m_compareEQ);
    else
        ValueOrderingHeuristic::sort(
            original, sorted, variable, m_compareGT, m_compareEQ);

    // Leave the number of conflicts for `variable' in the cache, it
    // doesn't really matter.
}


long double
MinDomain::score(Variable& variable, const Value& value)
{
    m_minDomainSizes.setVariable(variable);

    if (!m_minDomainSizes.contains(variable))
    {
        // This is just in case the heuristic is dynamic (this one is)
        // and it doesn't currently have data computed for `variable'.

        // Remember that init() here expects the domain of `variable'
        // to be in a different object.  Kinda fucked up.
        ILOG(Debug, L"Variable " << variable << L" not in cache");
        Domain domain;
        domain.swap(variable.domain());
        m_minDomainSizes.init(variable, domain);
        domain.swap(variable.domain());
    }

    size_t minDomainSize = m_minDomainSizes.minDomainSize(value);

    if (m_preference == Maximum)
        return minDomainSize;

    return
        minDomainSize ?
        static_cast<long double>(1) / minDomainSize : LDBL_MAX;
}


CSP_NAMESPACE_END(values);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);
