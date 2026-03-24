// WeightedDegree.cc -- The `maximum/minimum weighted degree' variable
// ordering heuristic implementation.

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

// $Id: WeightedDegree.cc,v 1.8 2009/05/06 05:33:52 tudor Exp $

#include <csp.h>
#include "WeightedDegree.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(variables);


#define ILOG(level, message)\
    CSP_LOG(L"csp::heuristics::variables::WeightedDegree", level, message)


bool
WeightedDegreeEQ::operator()(
    Variable* variable0,
    Variable* variable1)
{
    // Save hash lookups if you can.
    ulonglong weightedDegree0 =
        (variable0 == m_previousVariable0) ?
        m_previousWeightedDegree0 :
        m_weightedDegrees.weightedDegree(*variable0);

    ulonglong weightedDegree1 =
        (variable1 == m_previousVariable1) ?
        m_previousWeightedDegree1 :
        m_weightedDegrees.weightedDegree(*variable1);

    assert(weightedDegree0 == variable0->weightedDegree());
    assert(weightedDegree1 == variable1->weightedDegree());
    assert(weightedDegree0 == m_weightedDegrees.weightedDegree(*variable0));
    assert(weightedDegree1 == m_weightedDegrees.weightedDegree(*variable1));

    m_previousVariable0 = variable0;
    m_previousVariable1 = variable1;
    m_previousWeightedDegree0 = weightedDegree0;
    m_previousWeightedDegree1 = weightedDegree1;

    return weightedDegree0 == weightedDegree1;
}


WeightedDegree::WeightedDegree(
    Solver& solver,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence,
    Preference preference) :
    VariableOrderingHeuristic(
        wstring((preference == Maximum) ? L"Maximum" : L"Minimum") +
        L" WeightedDegree (" +
        wstring((preference == Maximum) ? L"M" : L"m") + L"wx)",
        solver,
        intervals,
        quality,
        equivalence),
    m_preference(preference),
    m_compareLT(m_weightedDegrees),
    m_compareGT(m_weightedDegrees),
    m_compareEQ(m_weightedDegrees)
{
}


void
WeightedDegree::select(vlist_type& selectable, vlist_type& selected)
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

        clearCache();
        return;
    }

    size_t nSelected = 0;
    ulonglong worstWeightedDegree =
        (m_preference == Maximum) ? 0 : ULONGLONG_MAX;
    ulonglong bestWeightedDegree = worstWeightedDegree;

    vlist_iterator i = selectable.begin();
    vlist_iterator e = selectable.end();
    for (vlist_iterator next; i != e; i = next)
    {
        next = i; ++next;
        ulonglong weightedDegree = (*i)->weightedDegree();

        if (weightedDegree == 0)
            continue;

        bool better = (m_preference == Maximum) ?
            (weightedDegree > bestWeightedDegree) :
            (weightedDegree < bestWeightedDegree);

        if (better)
        {
            merge<Variable>(selectable, selected);
            bestWeightedDegree = weightedDegree;
            merge<Variable>(selected, selectable, i);
            nSelected = 1;
        }
        else if (weightedDegree == bestWeightedDegree)
        {
            merge<Variable>(selected, selectable, i);
            nSelected++;
        }
    }

    if (bestWeightedDegree == worstWeightedDegree)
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
