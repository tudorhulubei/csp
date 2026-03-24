// Branching.cc -- The `minimum/maximum branching' variable ordering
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

// $Id: Branching.cc,v 1.8 2009/05/06 05:33:52 tudor Exp $

#include <csp.h>
#include "Branching.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(variables);


#define ILOG(level, message)\
    CSP_LOG(L"csp::heuristics::variables::Branching", level, message)


Branching::Branching(
    Solver& solver,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence,
    Preference preference) :
    VariableOrderingHeuristic(
        wstring((preference == Minimum) ? L"Minimum" : L"Maximum") +
        L" Branching (" +
        wstring((preference == Minimum) ? L"m" : L"M") + L"b)",
        solver,
        intervals),
    m_preference(preference)
{
    if (quality < 1 || equivalence > 0)
        ILOG(Warning, L"Quality/equivalence settings ignored");
}


void
Branching::select(vlist_type& selectable, vlist_type& selected)
{
    ILOG(Debug1, L"Selecting a variable from [" <<
         printIds(selectable) << L"]");
    assert(!g_predictable || isSortedById(selectable));

    size_t nSelected = 0;
    size_t worstBranching = (m_preference == Minimum) ? SIZE_T_MAX : 0;
    size_t bestBranching = worstBranching;

    hash_map<const Value*, size_t> costs;
    vlist_iterator i = selectable.begin();
    vlist_iterator e = selectable.end();
    for (vlist_iterator next; i != e; i = next)
    {
        next = i; ++next;
        size_t branching =
            m_solver.branching(**i, costs, 2, m_preference == Minimum);

        bool better = (m_preference == Minimum) ?
            (branching < bestBranching) :
            (branching > bestBranching);

        if (better)
        {
            merge<Variable>(selectable, selected);
            bestBranching = branching;
            merge<Variable>(selected, selectable, i);
            nSelected = 1;
        }
        else if (branching == bestBranching)
        {
            merge<Variable>(selected, selectable, i);
            nSelected++;
        }
    }

    m_selectionSizes[nSelected]++;

    // Neither 0 nor SIZE_T_MAX are possible.
    assert(bestBranching != worstBranching);

    assert(!g_predictable || isSortedById(selectable));
    assert(!g_predictable || isSortedById(selected));
    assert(!selected.empty());
}


CSP_NAMESPACE_END(variables);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);
