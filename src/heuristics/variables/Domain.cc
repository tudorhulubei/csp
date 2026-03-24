// Domain.cc -- The `minimum/maximum domain' variable ordering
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

// $Id: Domain.cc,v 1.17 2009/05/06 05:33:52 tudor Exp $

#include <csp.h>
#include "Domain.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(variables);


#define ILOG(level, message)\
    CSP_LOG(L"csp::heuristics::variables::Domain", level, message)


bool
DomainSizeEQ::operator()(
    Variable* variable0,
    Variable* variable1)
{
    // Save hash lookups if you can.
    size_t domainSize0 =
        (variable0 == m_previousVariable0) ?
        m_previousDomainSize0 :
        m_domainSizes.domainSize(*variable0);

    size_t domainSize1 =
        (variable1 == m_previousVariable1) ?
        m_previousDomainSize1 :
        m_domainSizes.domainSize(*variable1);

    assert(domainSize0 == variable0->values());
    assert(domainSize1 == variable1->values());
    assert(domainSize0 == m_domainSizes.domainSize(*variable0));
    assert(domainSize1 == m_domainSizes.domainSize(*variable1));

    m_previousVariable0 = variable0;
    m_previousVariable1 = variable1;
    m_previousDomainSize0 = domainSize0;
    m_previousDomainSize1 = domainSize1;

    return domainSize0 == domainSize1;
}


Domain::Domain(
    Solver& solver,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence,
    Preference preference) :
    VariableOrderingHeuristic(
        wstring((preference == Minimum) ? L"Minimum" : L"Maximum") +
        L" Domain (" +
        wstring((preference == Minimum) ? L"m" : L"M") + L"d)",
        solver,
        intervals,
        quality,
        equivalence),
    m_preference(preference),
    m_compareLT(m_domainSizes),
    m_compareGT(m_domainSizes),
    m_compareEQ(m_domainSizes)
{
}


void
Domain::select(vlist_type& selectable, vlist_type& selected)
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
    size_t worstDomainSize = (m_preference == Minimum) ? SIZE_T_MAX : 0;
    size_t bestDomainSize = worstDomainSize;

    vlist_iterator i = selectable.begin();
    vlist_iterator e = selectable.end();
    for (vlist_iterator next; i != e; i = next)
    {
        next = i; ++next;
#if 1
        size_t domainSize = (*i)->values();

        bool better = (m_preference == Minimum) ?
            (domainSize < bestDomainSize) :
            (domainSize > bestDomainSize);

        if (better)
        {
            merge<Variable>(selectable, selected);
            bestDomainSize = domainSize;
            merge<Variable>(selected, selectable, i);
            nSelected = 1;
        }
        else if (domainSize == bestDomainSize)
        {
            merge<Variable>(selected, selectable, i);
            nSelected++;
        }
#else
        // This alternative method is an attempt to avoid iterating
        // through the entire domain of values when it is not really
        // necessary.  For instance, if the current minimum domain
        // size is n, it will only count the first n elements in all
        // domains that come after the one that gave us the minimum.
        // Unfortunately, I couldn't notice any speedup.  No clue why!
        csp::Domain::const_iterator x;
        size_t counted;
        int r = size_cmp((*i)->domain(), bestDomainSize, counted, x);
        bool better = (m_preference == Minimum) ? (r == -1) : (r == 1);

        if (better)
        {
            merge<Variable>(selectable, selected);
            bestDomainSize = counted;

            if (m_preference == Maximum)
            {
                csp::Domain& d = (*i)->domain();
                for (csp::Domain::const_iterator j = x; j != d.end(); ++j)
                    bestDomainSize++;
            }

            merge<Variable>(selected, selectable, i);
            nSelected = 1;
            assert(bestDomainSize == (*i)->values());
        }
        else if (r == 0)
        {
            merge<Variable>(selected, selectable, i);
            nSelected++;
        }
#endif
    }

    m_selectionSizes[nSelected]++;

    // Neither 0 nor SIZE_T_MAX are possible.
    assert(bestDomainSize != worstDomainSize);

    assert(!g_predictable || isSortedById(selectable));
    assert(!g_predictable || isSortedById(selected));
    assert(!selected.empty());
}


CSP_NAMESPACE_END(variables);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);
