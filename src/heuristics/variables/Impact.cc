// Impact.cc -- The `maximum/minimum impact' variable ordering
// heuristic implementation.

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

// $Id: Impact.cc,v 1.11 2009/05/06 05:33:52 tudor Exp $

#include <csp.h>
#include "Impact.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(variables);


#define ILOG(level, message)\
    CSP_LOG(L"csp::heuristics::variables::Impact", level, message)


static size_t
totalConflictCount(
    caches::ConflictCounts& conflictCounts,
    const Variable& variable)
{
    conflictCounts.setVariable(variable);
    size_t count = 0;
    const Domain& domain = variable.domain();
    Domain::const_iterator i = domain.begin();
    Domain::const_iterator ie = domain.end();
    for (; i != ie; ++i)
        count += conflictCounts.conflictCount(**i);
    return count;
}


bool
ImpactLT::operator()(
    Variable* variable0,
    Variable* variable1)
{
    size_t impact0 = totalConflictCount(m_conflictCounts, *variable0);
    size_t impact1 = totalConflictCount(m_conflictCounts, *variable1);
    return impact0 < impact1;
}


bool
ImpactGT::operator()(
    Variable* variable0,
    Variable* variable1)
{
    size_t impact0 = totalConflictCount(m_conflictCounts, *variable0);
    size_t impact1 = totalConflictCount(m_conflictCounts, *variable1);
    return impact0 > impact1;
}


bool
ImpactEQ::operator()(
    Variable* variable0,
    Variable* variable1)
{
    // Save hash lookups if you can.
    size_t impact0 =
        (variable0 == m_previousVariable0) ?
        m_previousTotalConflictCount0 :
        totalConflictCount(m_conflictCounts, *variable0);

    size_t impact1 =
        (variable1 == m_previousVariable1) ?
        m_previousTotalConflictCount1 :
        totalConflictCount(m_conflictCounts, *variable1);

    assert(impact0 == totalConflictCount(m_conflictCounts, *variable0));
    assert(impact1 == totalConflictCount(m_conflictCounts, *variable1));

    m_previousVariable0 = variable0;
    m_previousVariable1 = variable1;
    m_previousTotalConflictCount0 = impact0;
    m_previousTotalConflictCount1 = impact1;

    return impact0 == impact1;
}


Impact::Impact(
    Solver& solver,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence,
    Preference preference,
    bool dynamic) :
    VariableOrderingHeuristic(
        wstring(dynamic ? L"Dynamic" : L"Static") + L" " +
        wstring((preference == Maximum) ? L"Maximum" : L"Minimum") +
        L" Impact (" +
        wstring(dynamic ? L"d" : L"s") +
        wstring((preference == Maximum) ? L"M" : L"m") + L"b)",
        solver,
        intervals,
        quality,
        equivalence),
    m_preference(preference),
    m_dynamic(dynamic),
    m_conflictCounts(solver),
    m_compareLT(m_conflictCounts),
    m_compareGT(m_conflictCounts),
    m_compareEQ(m_conflictCounts)
{
}


Impact::~Impact()
{
    m_conflictCounts.clear();
}


void
Impact::init(const vlist_type& uninstantiatedVariables)
{
    VariableOrderingHeuristic::init(uninstantiatedVariables);

    if (!m_dynamic)
        m_conflictCounts.init(uninstantiatedVariables);
}


void
Impact::done()
{
    if (!m_dynamic)
        m_conflictCounts.done();
}


void
Impact::select(vlist_type& selectable, vlist_type& selected)
{
    ILOG(Debug1, L"Selecting a variable from [" <<
         printIds(selectable) << L"]");
    assert(!g_predictable || isSortedById(selectable));

    if (m_dynamic)
        m_conflictCounts.init(selectable);

    if (m_quality < 1 || m_equivalence > 0)
    {
        m_compareEQ.reset();

        if (m_preference == Minimum)
            advancedSelect(selectable, selected, m_compareLT, m_compareEQ);
        else
            advancedSelect(selectable, selected, m_compareGT, m_compareEQ);

        if (m_dynamic)
        {
            m_conflictCounts.done();
            // The previous line already did this:
            // clearCache();
        }

        return;
    }

    size_t nSelected = 0;
    size_t worstImpact = (m_preference == Maximum) ? 0 : SIZE_T_MAX;
    size_t bestImpact = worstImpact;

    vlist_iterator i = selectable.begin();
    vlist_iterator e = selectable.end();
    for (vlist_iterator next; i != e; i = next)
    {
        next = i; ++next;
        size_t impact = totalConflictCount(m_conflictCounts, **i);

        if (impact == 0)
            continue;

        bool better = (m_preference == Maximum) ?
            (impact > bestImpact) :
            (impact < bestImpact);

        if (better)
        {
            merge<Variable>(selectable, selected);
            bestImpact = impact;
            merge<Variable>(selected, selectable, i);
            nSelected = 1;
        }
        else if (impact == bestImpact)
        {
            merge<Variable>(selected, selectable, i);
            nSelected++;
        }
    }

    if (bestImpact == worstImpact)
    {
        assert(nSelected == 0);
        assert(selected.empty());
        nSelected += selectable.size();
        merge<Variable>(selected, selectable);
    }

    // Clear the cache of conflicts, as we're using it all the time,
    // not just when messing with the quality and the equivalence.
    if (m_dynamic)
        m_conflictCounts.done();

    m_selectionSizes[nSelected]++;

    assert(!g_predictable || isSortedById(selectable));
    assert(!g_predictable || isSortedById(selected));
    assert(!selected.empty());
}


CSP_NAMESPACE_END(variables);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);
