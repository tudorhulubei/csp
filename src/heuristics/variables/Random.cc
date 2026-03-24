// Random.cc -- The `random' variable ordering heuristic implementation.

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

// $Id: Random.cc,v 1.22 2006/04/25 00:34:03 tudor Exp $

#include <csp.h>
#include "Random.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(variables);


#define ILOG(level, message)\
    CSP_LOG(L"csp::heuristics::variables::Random", level, message)


Random::Random(
    Solver& solver,
    Randomizer& randomizer,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence) :
    VariableOrderingHeuristic(L"Random (r)", solver, intervals),
    m_randomizer(randomizer)
{
    if (quality < 1 || equivalence > 0)
        ILOG(Warning, L"Quality/equivalence settings ignored");
}


void
Random::select(vlist_type& selectable, vlist_type& selected)
{
    ILOG(Debug1, L"Selecting a variable from [" <<
         printIds(selectable) << L"]");
    assert(!g_predictable || isSortedById(selectable));
    assert(!selectable.empty());

    size_t size = selectable.size();

    vlist_iterator i = selectable.begin();
    vlist_iterator e = selectable.end();
    for (; i != e; ++i)
    {
        // Select this variable with a 1/size probability.
        if (m_randomizer.next(size) == 0)
        {
            selected.splice(selected.begin(), selectable, i);
            break;
        }
    }

    // If no variable was selected, select the first one.
    if (selected.empty())
        selected.splice(selected.begin(), selectable, selectable.begin());

    m_selectionSizes[1]++;

    assert(size_eq(selected, 1));
}


CSP_NAMESPACE_END(variables);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);
