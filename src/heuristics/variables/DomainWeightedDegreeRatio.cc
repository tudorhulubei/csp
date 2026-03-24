// DomainWeightedDegreeRatio.cc -- The `minimum/maximum
// domain/(weighted degree)' variable ordering heuristic
// implementation.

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

// $Id: DomainWeightedDegreeRatio.cc,v 1.9 2006/10/18 19:08:34 tudor Exp $

#include <csp.h>
#include "DomainWeightedDegreeRatio.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(variables);


#define ILOG(level, message)\
    CSP_LOG(L"csp::heuristics::variables::DomainWeightedDegreeRatio",\
            level, message)


bool
DomainWeightedDegreeRatioEQ::operator()(
    Variable* variable0,
    Variable* variable1)
{
    // Save hash lookups if you can.
    double ratio0 =
        (variable0 == m_previousVariable0) ?
        m_previousRatio0 :
        m_ratios.domainWeightedDegreeRatio(*variable0);

    double ratio1 =
        (variable1 == m_previousVariable1) ?
        m_previousRatio1 :
        m_ratios.domainWeightedDegreeRatio(*variable1);

    assert(ratio0 ==
           (variable0->weightedDegree() ?
            variable0->values() / double(variable0->weightedDegree()) :
            variable0->values() / 0.1));
    assert(ratio1 ==
           (variable1->weightedDegree() ?
            variable1->values() / double(variable1->weightedDegree()) :
            variable1->values() / 0.1));
    assert(ratio0 == m_ratios.domainWeightedDegreeRatio(*variable0));
    assert(ratio1 == m_ratios.domainWeightedDegreeRatio(*variable1));

    m_previousVariable0 = variable0;
    m_previousVariable1 = variable1;
    m_previousRatio0 = ratio0;
    m_previousRatio1 = ratio1;

    return ratio0 == ratio1;
}


DomainWeightedDegreeRatio::DomainWeightedDegreeRatio(
    Solver& solver,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence,
    Preference preference) :
    VariableOrderingHeuristic(
        wstring((preference == Minimum) ? L"Minimum" : L"Maximum") +
        L" Domain/WeightedDegree (" +
        wstring((preference == Minimum) ? L"m" : L"M") + L"d/wd)",
        solver,
        intervals,
        quality,
        equivalence),
    m_preference(preference),
    m_compareLT(m_values),
    m_compareGT(m_values),
    m_compareEQ(m_values)
{
}


void
DomainWeightedDegreeRatio::select(vlist_type& selectable, vlist_type& selected)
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
    double worstDomainWeightedDegreeRatio =
        (m_preference == Minimum) ? DBL_MAX : 0;
    double bestDomainWeightedDegreeRatio = worstDomainWeightedDegreeRatio;

    vlist_iterator i = selectable.begin();
    vlist_iterator e = selectable.end();
    for (vlist_iterator next; i != e; i = next)
    {
        next = i; ++next;
        ulonglong weightedDegree = (*i)->weightedDegree();
        size_t values = (*i)->values();
        double domainWeightedDegreeRatio =
            weightedDegree ? values / (double)weightedDegree : values / 0.1;

        bool better = (m_preference == Minimum) ?
            (domainWeightedDegreeRatio < bestDomainWeightedDegreeRatio) :
            (domainWeightedDegreeRatio > bestDomainWeightedDegreeRatio);

        if (better)
        {
            merge<Variable>(selectable, selected);
            bestDomainWeightedDegreeRatio = domainWeightedDegreeRatio;
            merge<Variable>(selected, selectable, i);
            nSelected = 1;
        }
        else if (domainWeightedDegreeRatio == bestDomainWeightedDegreeRatio)
        {
            merge<Variable>(selected, selectable, i);
            nSelected++;
        }
    }

    if (bestDomainWeightedDegreeRatio == worstDomainWeightedDegreeRatio)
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
