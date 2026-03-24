// Failures.cc -- The `minimum/maximum failures' value ordering
// heuristic implementation.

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

// $Id: Failures.cc,v 1.10 2006/05/08 01:44:47 tudor Exp $

#include <csp.h>
#include "Failures.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(values);


#define ILOG(level, message)\
    CSP_LOG(L"csp::heuristics::values::Failures", level, message)


Failures::Failures(
    Solver& solver,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence,
    Preference preference,
    bool analysis) :
    ValueOrderingHeuristic(
        wstring((preference == Minimum) ? L"Minimum" : L"Maximum") +
        L" Failures (" +
        wstring((preference == Minimum) ? L"m" : L"M") + L"f)",
        solver, intervals, quality, equivalence, analysis),
    m_preference(preference)
{
    ILOG(Error, L"Not implemented.");
    assert(0);
    abort();
}


void
Failures::select(Domain& selectable, Domain& selected, Variable& variable)
{
    ILOG(Debug1, L"Selecting a value for variable " << variable.id() <<
         L" from [" << selectable << L"]");
#ifndef NDEBUG
    Domain::const_iterator di = selectable.begin();
    Domain::const_iterator die = selectable.end();
    for (; di != die; ++di)
        ILOG(Debug, (**di).id() << L" = " << (**di).failures());
#endif
    assert(!g_predictable || isSortedById(selectable));

    if (m_distance > 0)
    {
        if (m_preference == Minimum)
            selectByDistance(variable, selectable, selected, m_compareLT);
        else
            selectByDistance(variable, selectable, selected, m_compareGT);

        return;
    }

    if (m_quality < 1 || m_equivalence > 0 || m_analysis)
    {
        if (m_preference == Minimum)
            advancedSelect(
                variable, selectable, selected, m_compareLT, m_compareEQ);
        else
            advancedSelect(
                variable, selectable, selected, m_compareGT, m_compareEQ);

        return;
    }

    size_t nSelected = 0;
    ulonglong worstFailureCount =
        (m_preference == Minimum) ? ULONGLONG_MAX : 0;
    ulonglong bestFailureCount = worstFailureCount;

    Domain::iterator i = selectable.begin();
    Domain::iterator e = selectable.end();
    for (Domain::iterator next; i != e; i = next)
    {
        next = i; ++next;
        ulonglong failureCount = (*i)->failures();

        bool better = (m_preference == Minimum) ?
            (failureCount < bestFailureCount) :
            (failureCount > bestFailureCount);

        if (better)
        {
            merge<Value>(selectable, selected);
            bestFailureCount = failureCount;
            merge<Value>(selected, selectable, i);
            nSelected = 1;
        }
        else if (failureCount == bestFailureCount)
        {
            merge<Value>(selected, selectable, i);
            nSelected++;
        }
    }

    if (bestFailureCount == worstFailureCount)
    {
        assert((m_preference == Maximum) || nSelected == 0);
        assert((m_preference == Maximum) || selected.empty());
        nSelected += selectable.size();
        merge<Value>(selected, selectable);
    }

    m_selectionSizes[nSelected]++;

    assert(!g_predictable || isSortedById(selectable));
    assert(!g_predictable || isSortedById(selected));
    assert(!selected.empty());
    ILOG(Debug1, L"    Selected value(s): " << selected);

#if 0
    wostringstream wos;
    vector<Value*> vv;
    vv.resize(selected.size());
    copy(selected.begin(), selected.end(), vv.begin());
    wstring scores(printScores(wos, variable, vv).str());
    ILOG(Error, L"    With score(s): " << scores);
#endif
}


bool
Failures::better(const Value& value0, const Value& value1)
{
    return (m_preference == Minimum) ?
        m_compareLT(&value0, &value1) :
        m_compareGT(&value0, &value1);
}


bool
Failures::equal(const Value& value0, const Value& value1)
{
    return m_compareEQ(&value0, &value1);
}


void
Failures::sort(
    Domain& original,
    Domain& sorted,
    Variable& variable)
{
    if (m_preference == Minimum)
        ValueOrderingHeuristic::sort(
            original, sorted, variable, m_compareLT, m_compareEQ);
    else
        ValueOrderingHeuristic::sort(
            original, sorted, variable, m_compareGT, m_compareEQ);
}


long double
Failures::score(Variable& /*variable*/, const Value& value)
{
    ulonglong failures = value.failures();

    if (m_preference == Maximum)
        return static_cast<long double>(failures);

    return failures ? static_cast<long double>(1) / failures : LDBL_MAX;
}


CSP_NAMESPACE_END(values);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);
