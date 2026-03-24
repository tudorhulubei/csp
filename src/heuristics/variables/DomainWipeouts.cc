// DomainWipeouts.cc -- The `maximum/minimum domain wipeouts' variable
// ordering heuristic implementation.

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

// $Id: DomainWipeouts.cc,v 1.13 2006/10/10 19:00:58 tudor Exp $

#include <csp.h>
#include "DomainWipeouts.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(variables);


#define ILOG(level, message)\
    CSP_LOG(L"csp::heuristics::variables::DomainWipeouts", level, message)


bool
DomainWipeoutsEQ::operator()(
    Variable* variable0,
    Variable* variable1)
{
    // Save hash lookups if you can.
    ulonglong dwos0 =
        (variable0 == m_previousVariable0) ?
        m_previousDomainWipeouts0 :
        variable0->domainWipeouts();

    ulonglong dwos1 =
        (variable1 == m_previousVariable1) ?
        m_previousDomainWipeouts1 :
        variable1->domainWipeouts();

    assert(dwos0 == variable0->domainWipeouts());
    assert(dwos1 == variable1->domainWipeouts());

    m_previousVariable0 = variable0;
    m_previousVariable1 = variable1;
    m_previousDomainWipeouts0 = dwos0;
    m_previousDomainWipeouts1 = dwos1;

    return dwos0 == dwos1;
}


DomainWipeouts::DomainWipeouts(
    Solver& solver,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence,
    Preference preference) :
    VariableOrderingHeuristic(
        wstring((preference == Maximum) ? L"Maximum" : L"Minimum") +
        L" Domain Wipe-Outs (" +
        wstring((preference == Maximum) ? L"M" : L"m") + L"dwos)",
        solver,
        intervals,
        quality,
        equivalence),
    m_preference(preference),
    m_compareLT(m_solver.filter()),
    m_compareGT(m_solver.filter()),
    m_compareEQ(m_solver.filter())
{
}


void
DomainWipeouts::select(vlist_type& selectable, vlist_type& selected)
{
    ILOG(Debug1, L"Selecting a variable from [" <<
         printIds(selectable) << L"]");
    assert(!g_predictable || isSortedById(selectable));

    if (m_quality < 1 || m_equivalence > 0)
    {
        m_compareEQ.reset();

        if (m_preference == Minimum)
            advancedSelect(selectable, selected, m_compareLT, m_compareEQ);
        else
            advancedSelect(selectable, selected, m_compareGT, m_compareEQ);

        return;
    }

    size_t nSelected = 0;
    ulonglong worstDomainWipeouts =
        (m_preference == Maximum) ? 0 : ULONGLONG_MAX;
    ulonglong bestDomainWipeouts = worstDomainWipeouts;

    vlist_iterator i = selectable.begin();
    vlist_iterator e = selectable.end();
    for (vlist_iterator next; i != e; i = next)
    {
        next = i; ++next;
        ulonglong dwos = (**i).domainWipeouts();

        if (dwos == 0)
            continue;

        bool better = (m_preference == Maximum) ?
            (dwos > bestDomainWipeouts) :
            (dwos < bestDomainWipeouts);

        if (better)
        {
            merge<Variable>(selectable, selected);
            bestDomainWipeouts = dwos;
            merge<Variable>(selected, selectable, i);
            nSelected = 1;
        }
        else if (dwos == bestDomainWipeouts)
        {
            merge<Variable>(selected, selectable, i);
            nSelected++;
        }
    }

    if (bestDomainWipeouts == worstDomainWipeouts)
    {
        assert(nSelected == 0);
        assert(selected.empty());
        nSelected += selectable.size();
        merge<Variable>(selected, selectable);
    }

    m_selectionSizes[nSelected]++;

    assert(!g_predictable || isSortedById(selectable));
    assert(!g_predictable || isSortedById(selected));
    assert(!selected.empty());
}


CSP_NAMESPACE_END(variables);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);
