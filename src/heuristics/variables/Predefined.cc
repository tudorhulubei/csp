// Predefined.cc -- The `predefined' variable ordering heuristic
// implementation.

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

// $Id: Predefined.cc,v 1.15 2006/08/10 17:51:03 tudor Exp $

#include <csp.h>
#include "Predefined.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(variables);


#define ILOG(level, message)\
    CSP_LOG(L"csp::heuristics::variables::Predefined", level, message)


Predefined::Predefined(
    Solver& solver,
    const vector<vector<id_t> >& ids,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence) :
    VariableOrderingHeuristic(L"Predefined (p)", solver, intervals),
    m_ids(ids)
{
    if (quality < 1 || equivalence > 0)
        ILOG(Warning, L"Quality/equivalence settings ignored");
    assert(!ids.empty());

    m_next.resize(ids.size());
}


void
Predefined::init(const vlist_type& uninstantiatedVariables)
{
    VariableOrderingHeuristic::init(uninstantiatedVariables);
    memset(&m_next[0], 0, sizeof(size_t) * m_next.size());
}


void
Predefined::done()
{
#ifndef NDEBUG
    size_t maxDepth = m_ids.size();
    for (size_t d = 0; d < maxDepth; d++)
        assert(m_next[d] == m_ids[d].size());
#endif
}


bool
Predefined::allSingletons(const vlist_type& selectable) const
{
    // This checks that if the current depth exceeds the number of
    // variables for which we have predefined assignments, the only
    // variables left are singletons.  We allow this so that we can
    // use the Solver's GreedyVariableProcessing feature.  This
    // should only be used for debugging purposes.
    vlist_type::const_iterator i = selectable.begin();
    vlist_type::const_iterator e = selectable.end();
    for (; i != e; ++i)
        if (size_gt((**i).domain(), 1))
        {
            ILOG(Error, L"variable " << **i << L" is not a singleton");
            return false;
        }

    return true;
}


void
Predefined::select(vlist_type& selectable, vlist_type& selected)
{
    ILOG(Debug1, L"Selecting a variable from [" <<
         printIds(selectable) << L"]");

    int depth = m_solver.depth();
    Problem& problem = m_solver.problem();

    assert(!g_predictable || isSortedById(selectable));

    if (size_ge(m_ids, depth + 1))
    {
        vector<id_t>& ids = m_ids[depth];
        assert(!ids.empty());
        assert(size_cmp(m_next, depth) == 1);
        assert(size_cmp(ids, m_next[depth]) == 1);

        Variable& variable = problem.variable(ids[m_next[depth]]);

#ifndef NDEBUG
        if (&variable == 0)
        {
            ILOG(Error,
                 L"Can't find variable with id=" << ids[m_next[depth]] <<
                 L" among the list of selectable variables");
            assert(&variable);
            abort();
        }
#endif

        vlist_iterator si = find(
            selectable.begin(), selectable.end(), &variable);

        if (si != selectable.end())
        {
            selected.splice(selected.end(), selectable, si);
            m_next[depth]++;
        }
        else
        {
            ILOG(Error,
                 L"Can't find " << variable <<
                 L" among the list of selectable variables");
            assert(si != selectable.end());
            abort();
        }
    }
    else
    {
        // See the comment in allSingletons().
        // We simply return the first variable in `selectable'.
        //assert(allSingletons(selectable));
        selected.splice(selected.end(), selectable, selectable.begin());
    }

    m_selectionSizes[1]++;

    assert(!g_predictable || isSortedById(selectable));
    assert(!g_predictable || isSortedById(selected));
    assert(size_eq(selected, 1));
}


CSP_NAMESPACE_END(values);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);
