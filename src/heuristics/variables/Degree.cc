// Degree.cc -- The `maximum/minimum degree' variable ordering
// heuristic implementation.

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

// $Id: Degree.cc,v 1.17 2009/05/06 05:33:52 tudor Exp $

#include <csp.h>
#include "Degree.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(variables);


#define ILOG(level, message)\
    CSP_LOG(L"csp::heuristics::variables::Degree", level, message)


bool
DegreeEQ::operator()(
    Variable* variable0,
    Variable* variable1)
{
    // Save hash lookups if you can.
    size_t degree0 =
        (variable0 == m_previousVariable0) ?
        m_previousDegree0 :
        m_degrees.degree(*variable0);

    size_t degree1 =
        (variable1 == m_previousVariable1) ?
        m_previousDegree1 :
        m_degrees.degree(*variable1);

    assert(degree0 == variable0->degree());
    assert(degree1 == variable1->degree());
    assert(degree0 == m_degrees.degree(*variable0));
    assert(degree1 == m_degrees.degree(*variable1));

    m_previousVariable0 = variable0;
    m_previousVariable1 = variable1;
    m_previousDegree0 = degree0;
    m_previousDegree1 = degree1;

    return degree0 == degree1;
}


Degree::Degree(
    Solver& solver,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence,
    Preference preference) :
    VariableOrderingHeuristic(
        wstring((preference == Maximum) ? L"Maximum" : L"Minimum") +
        L" Degree (" +
        wstring((preference == Maximum) ? L"M" : L"m") + L"x)",
        solver,
        intervals,
        quality,
        equivalence),
    m_preference(preference),
    m_compareLT(m_degrees),
    m_compareGT(m_degrees),
    m_compareEQ(m_degrees)
{
}


void
Degree::select(vlist_type& selectable, vlist_type& selected)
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
    size_t worstDegree = (m_preference == Maximum) ? 0 : SIZE_T_MAX;
    size_t bestDegree = worstDegree;

    vlist_iterator i = selectable.begin();
    vlist_iterator e = selectable.end();
    for (vlist_iterator next; i != e; i = next)
    {
        next = i; ++next;
        size_t degree = (*i)->degree();

        if (degree == 0)
            continue;

        bool better = (m_preference == Maximum) ?
            (degree > bestDegree) :
            (degree < bestDegree);

        if (better)
        {
            merge<Variable>(selectable, selected);
            bestDegree = degree;
            merge<Variable>(selected, selectable, i);
            nSelected = 1;
        }
        else if (degree == bestDegree)
        {
            merge<Variable>(selected, selectable, i);
            nSelected++;
        }
    }

    if (bestDegree == worstDegree)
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
