// Predefined.cc -- The `predefined' value ordering heuristic implementation.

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

// $Id: Predefined.cc,v 1.15 2006/05/07 17:07:15 tudor Exp $

#include <csp.h>
#include "Predefined.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(values);


#define ILOG(level, message)\
    CSP_LOG(L"csp::heuristics::values::Predefined", level, message)


Predefined::Predefined(
    Solver& solver,
    const vector<vector<id_t> >& ids,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence) :
    ValueOrderingHeuristic(L"Predefined (p)", solver, intervals),
    m_ids(ids),
    m_extraCalls(0)
{
    if (quality < 1 || equivalence > 0)
        ILOG(Warning, L"Quality/equivalence settings ignored");

    m_next.resize(ids.size());
}


void
Predefined::init(const vlist_type& uninstantiatedVariables)
{
    ValueOrderingHeuristic::init(uninstantiatedVariables);
    memset(&m_next[0], 0, sizeof(size_t) * m_next.size());
    m_extraCalls = 0;
}


void
Predefined::done()
{
#ifndef NDEBUG
    size_t maxDepth = m_ids.size();
    for (size_t d = 0; d < maxDepth; d++)
    {
        if (m_next[d] != m_ids[d].size())
        {
            size_t i = m_next[d];
            wostringstream wos;
            for (; i < m_ids[d].size(); i++)
                wos << L" " << m_ids[d][i];
            wstring leftovers = wos.str();
            ILOG(Error,
                 (m_ids[d].size() - m_next[d]) <<
                 L" values left at depth " << d << L":" << leftovers);
        }
        assert(m_next[d] == m_ids[d].size());
    }
#endif
}


void
Predefined::select(Domain& selectable, Domain& selected, Variable& variable)
{
    ILOG(Debug1, L"Selecting a value for variable " << variable.id() <<
         L" from [" << selectable << L"]");
    int depth = m_solver.depth();
    assert(!g_predictable || isSortedById(selectable));

    if (size_ge(m_ids, depth + 1))
    {
        vector<id_t>& ids = m_ids[depth];
        assert(size_cmp(m_next, depth) == 1);
        assert(size_cmp(ids, m_next[depth]) == 1);

        Value& value = selectable.value(ids[m_next[depth]]);
#ifndef NDEBUG
        if (&value == 0)
        {
            ILOG(Error,
                 L"Can't find value with id=" << ids[m_next[depth]] <<
                 L" among the list of selectable values in the domain of" <<
                 L" variable " << variable << L", which is " << selectable);
            assert(&value);
            abort();
        }
#endif
        Domain::iterator di =
            find(selectable.begin(), selectable.end(), &value);

        if (di != selectable.end())
        {
            selected.splice(selected.end(), selectable, di);
            m_next[depth]++;
        }
        else
        {
            ILOG(Error,
                 L"Can't find " << value <<
                 L" among the list of selectable values in the domain of" <<
                 L" variable " << variable << L", which is " << selectable);
            assert(di != selectable.end());
            abort();
        }
    }
    else
    {
        // FIXME: Is this here so that we can use GreedyVariableProcessing?
        assert(0);
        abort();
        // We simply return the first (and only) value in `selectable'.
        assert(size_eq(selectable, 1));
        selected.swap(selectable);
        m_extraCalls++;
    }

    m_selectionSizes[1]++;

    assert(!g_predictable || isSortedById(selectable));
    assert(!g_predictable || isSortedById(selected));
    assert(size_eq(selected, 1));
    ILOG(Debug1, L"    Selected value(s): " << selected);
}


long double
Predefined::score(Variable& /*variable*/, const Value& /*value*/)
{
    // There's no way and no need to implementing this.
    return 0;
}


CSP_NAMESPACE_END(values);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);
