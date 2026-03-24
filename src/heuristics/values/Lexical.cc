// Lexical.cc -- The `lexical' value ordering heuristic implementation.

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

// $Id: Lexical.cc,v 1.26 2006/04/25 00:34:03 tudor Exp $

#include <csp.h>
#include "Lexical.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(values);


#define ILOG(level, message)\
    CSP_LOG(L"csp::heuristics::values::Lexical", level, message)


Lexical::Lexical(
    Solver& solver,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence,
    bool analysis) :
    ValueOrderingHeuristic(
        L"Lexical (l)", solver, intervals, quality, equivalence, analysis)
{
}


void
Lexical::select(Domain& selectable, Domain& selected, Variable& variable)
{
    ILOG(Debug1, L"Selecting a value for variable " << variable.id() <<
         L" from [" << selectable << L"]");
    assert(!g_predictable || isSortedById(selectable));

    if (m_distance > 0)
    {
        selectByDistance(variable, selectable, selected, m_compareLT);
        return;
    }

    if (m_quality < 1 || m_equivalence > 0 || m_analysis)
    {
        advancedSelect(
            variable, selectable, selected, m_compareLT, m_compareEQ);
        return;
    }

    id_t minId = ID_MAX;

    Domain::iterator i = selectable.begin();
    Domain::iterator e = selectable.end();
    for (Domain::iterator next; i != e; i = next)
    {
        next = i; ++next;
        id_t id = (*i)->id();

        // IDs are supposed to be unique.
        assert(id != minId || minId == ID_MAX);

        if (id <= minId)
        {
            selectable.splice(selectable.begin(), selected);
            minId = id;
            selected.splice(selected.end(), selectable, i);
        }
    }

    m_selectionSizes[1]++;

    assert(!g_predictable || isSortedById(selectable));
    assert(!g_predictable || isSortedById(selected));
    assert(size_eq(selected, 1));
    ILOG(Debug1, L"    Selected value(s): " << selected);
}


bool
Lexical::better(const Value& value0, const Value& value1)
{
    return m_compareLT(&value0, &value1);
}


bool
Lexical::equal(const Value& value0, const Value& value1)
{
    return m_compareEQ(&value0, &value1);
}


void
Lexical::sort(
    Domain& original,
    Domain& sorted,
    Variable& variable)
{
    ValueOrderingHeuristic::sort(
        original, sorted, variable, m_compareLT, m_compareEQ);
}


long double
Lexical::score(Variable& /*variable*/, const Value& value)
{
    id_t id = value.id();
    return id ? static_cast<long double>(1) / id : ID_MAX;
}


CSP_NAMESPACE_END(values);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);
