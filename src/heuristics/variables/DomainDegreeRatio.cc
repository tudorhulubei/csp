// DomainDegreeRatio.cc -- The `minimum/maximum domain/degree'
// variable ordering heuristic implementation.

/*
 * Copyright (C) 1998,2003,2004 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: DomainDegreeRatio.cc,v 1.16 2006/10/10 19:00:58 tudor Exp $

#include <csp.h>
#include "DomainDegreeRatio.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(variables);


#define ILOG(level, message)\
    CSP_LOG(L"csp::heuristics::variables::DomainDegreeRatio", level, message)


bool
DomainDegreeRatioEQ::operator()(
    Variable* variable0,
    Variable* variable1)
{
    // Save hash lookups if you can.
    double ratio0 =
        (variable0 == m_previousVariable0) ?
        m_previousRatio0 :
        m_ratios.domainDegreeRatio(*variable0);

    double ratio1 =
        (variable1 == m_previousVariable1) ?
        m_previousRatio1 :
        m_ratios.domainDegreeRatio(*variable1);

    assert(ratio0 ==
           (variable0->degree() ?
            variable0->values() / double(variable0->degree()) :
            variable0->values() / 0.1));
    assert(ratio1 ==
           (variable1->degree() ?
            variable1->values() / double(variable1->degree()) :
            variable1->values() / 0.1));
    assert(ratio0 == m_ratios.domainDegreeRatio(*variable0));
    assert(ratio1 == m_ratios.domainDegreeRatio(*variable1));

    m_previousVariable0 = variable0;
    m_previousVariable1 = variable1;
    m_previousRatio0 = ratio0;
    m_previousRatio1 = ratio1;

    return ratio0 == ratio1;
}


DomainDegreeRatio::DomainDegreeRatio(
    Solver& solver,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence,
    Preference preference) :
    VariableOrderingHeuristic(
        wstring((preference == Minimum) ? L"Minimum" : L"Maximum") +
        L" Domain/Degree (" +
        wstring((preference == Minimum) ? L"m" : L"M") + L"d/d)",
        solver,
        intervals,
        quality,
        equivalence),
    m_preference(preference),
    m_compareLT(m_ratios),
    m_compareGT(m_ratios),
    m_compareEQ(m_ratios)
{
}


void
DomainDegreeRatio::select(vlist_type& selectable, vlist_type& selected)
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
    double worstDomainDegreeRatio = (m_preference == Minimum) ? DBL_MAX : 0;
    double bestDomainDegreeRatio = worstDomainDegreeRatio;

    vlist_iterator i = selectable.begin();
    vlist_iterator e = selectable.end();
    for (vlist_iterator next; i != e; i = next)
    {
        next = i; ++next;
        size_t degree = (*i)->degree();
        size_t values = (*i)->values();
        double domainDegreeRatio =
            degree ? values / (double)degree : values / 0.1;

        bool better = (m_preference == Minimum) ?
            (domainDegreeRatio < bestDomainDegreeRatio) :
            (domainDegreeRatio > bestDomainDegreeRatio);

        if (better)
        {
            merge<Variable>(selectable, selected);
            bestDomainDegreeRatio = domainDegreeRatio;
            merge<Variable>(selected, selectable, i);
            nSelected = 1;
        }
        else if (domainDegreeRatio == bestDomainDegreeRatio)
        {
            merge<Variable>(selected, selectable, i);
            nSelected++;
        }
    }

    if (bestDomainDegreeRatio == worstDomainDegreeRatio)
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
