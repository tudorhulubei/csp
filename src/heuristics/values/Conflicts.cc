// Conflicts.cc -- The `minimum/maximum conflicts' value ordering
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

// $Id: Conflicts.cc,v 1.12 2009/05/06 05:33:52 tudor Exp $

#include <csp.h>
#include "Conflicts.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(values);


#define ILOG(level, message)\
    CSP_LOG(L"csp::heuristics::values::Conflicts", level, message)


bool
ConflictCountEQ::operator()(
    const Value* value0,
    const Value* value1)
{
    // Save hash lookups if you can.
    size_t conflictCount0 =
        (value0 == m_previousValue0) ?
        m_previousConflictCount0 :
        m_conflictCounts.conflictCount(*value0);

    size_t conflictCount1 =
        (value1 == m_previousValue1) ?
        m_previousConflictCount1 :
        m_conflictCounts.conflictCount(*value1);

    assert(conflictCount0 ==
           m_conflictCounts.conflictCount(*value0));
    assert(conflictCount1 ==
           m_conflictCounts.conflictCount(*value1));

    m_previousValue0 = value0;
    m_previousValue1 = value1;
    m_previousConflictCount0 = conflictCount0;
    m_previousConflictCount1 = conflictCount1;

    return conflictCount0 == conflictCount1;
}


Conflicts::Conflicts(
    Solver& solver,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence,
    Preference preference,
    bool dynamic,
    bool analysis) :
    ValueOrderingHeuristic(
        wstring(dynamic ? L"Dynamic" : L"Static") + L" " +
        wstring((preference == Minimum) ? L"Minimum" : L"Maximum") +
        L" Conflicts (" +
        wstring(dynamic ? L"d" : L"s") +
        wstring((preference == Minimum) ? L"m" : L"M") + L"c)",
        solver, intervals, quality, equivalence, analysis),
    m_preference(preference),
    m_dynamic(dynamic),
    m_conflictCounts(solver),
    m_compareLT(m_conflictCounts),
    m_compareGT(m_conflictCounts),
    m_compareEQ(m_conflictCounts)
{
}


Conflicts::~Conflicts()
{
    m_conflictCounts.clear();
}


void
Conflicts::init(const vlist_type& uninstantiatedVariables)
{
    ValueOrderingHeuristic::init(uninstantiatedVariables);

    if (!m_dynamic)
        m_conflictCounts.init(uninstantiatedVariables);
}


void
Conflicts::done()
{
    if (!m_dynamic)
        m_conflictCounts.done();
}


void
Conflicts::dynamicInit(Variable& variable, Domain& selectable)
{
    if (m_dynamic)
        m_conflictCounts.init(variable, selectable);
}


void
Conflicts::dynamicDone(Variable& /*variable*/)
{
    if (m_dynamic)
        m_conflictCounts.done();
}


void
Conflicts::select(Domain& selectable, Domain& selected, Variable& variable)
{
    ILOG(Debug1, L"Selecting a value for variable " << variable.id() <<
         L" from [" << selectable << L"]");
    assert(!g_predictable || isSortedById(selectable));

    dynamicInit(variable, selectable);

    if (m_distance > 0)
    {
        m_conflictCounts.setVariable(variable);

        if (m_preference == Minimum)
            selectByDistance(variable, selectable, selected, m_compareLT);
        else
            selectByDistance(variable, selectable, selected, m_compareGT);

        dynamicDone(variable);
        return;
    }

    if (m_quality < 1 || m_equivalence > 0 || m_analysis)
    {
        m_conflictCounts.setVariable(variable);
        m_compareEQ.reset();

        if (m_preference == Minimum)
            advancedSelect(
                variable, selectable, selected, m_compareLT, m_compareEQ);
        else
            advancedSelect(
                variable, selectable, selected, m_compareGT, m_compareEQ);

        dynamicDone(variable);
        return;
    }

    size_t nSelected = 0;
    size_t worstConflictCount = (m_preference == Minimum) ? SIZE_T_MAX : 0;
    size_t bestConflictCount = worstConflictCount;
    const hash_map<const Value*, int>& vcc =
        m_conflictCounts.conflictCounts(variable);

    Domain::iterator i = selectable.begin();
    Domain::iterator e = selectable.end();
    for (Domain::iterator next; i != e; i = next)
    {
        next = i; ++next;
        assert(vcc.find(*i) != vcc.end());
        size_t conflictCount = vcc.find(*i)->second;

        bool better = (m_preference == Minimum) ?
            (conflictCount < bestConflictCount) :
            (conflictCount > bestConflictCount);

        if (better)
        {
            merge<Value>(selectable, selected);
            bestConflictCount = conflictCount;
            merge<Value>(selected, selectable, i);
            nSelected = 1;
        }
        else if (conflictCount == bestConflictCount)
        {
            merge<Value>(selected, selectable, i);
            nSelected++;
        }
    }

    if (bestConflictCount == worstConflictCount)
    {
        assert((m_preference == Maximum) || nSelected == 0);
        assert((m_preference == Maximum) || selected.empty());
        nSelected += selectable.size();
        merge<Value>(selected, selectable);
    }

    m_selectionSizes[nSelected]++;

    dynamicDone(variable);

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
Conflicts::better(const Value& value0, const Value& value1)
{
    return (m_preference == Minimum) ?
        m_compareLT(&value0, &value1) :
        m_compareGT(&value0, &value1);
}


bool
Conflicts::equal(const Value& value0, const Value& value1)
{
    return m_compareEQ(&value0, &value1);
}


void
Conflicts::sort(
    Domain& original,
    Domain& sorted,
    Variable& variable)
{
    m_conflictCounts.setVariable(variable);

    if (!m_conflictCounts.contains(variable))
    {
        // This is just in case the heuristic is dynamic and it
        // doesn't currently have data computed for `variable'.

        // Remember that init() here expects the domain of `variable'
        // to be in a different object.  Kinda fucked up.
        ILOG(Debug,
             L"Variable " << variable <<
             L"[" << original << L"] not in cache");
        Domain domain;
        domain.swap(original);
        m_conflictCounts.init(variable, domain);
        domain.swap(original);
    }

    m_compareEQ.reset();

    if (m_preference == Minimum)
        ValueOrderingHeuristic::sort(
            original, sorted, variable, m_compareLT, m_compareEQ);
    else
        ValueOrderingHeuristic::sort(
            original, sorted, variable, m_compareGT, m_compareEQ);

    // Leave the number of conflicts for `variable' in the cache, it
    // doesn't really matter.
}


long double
Conflicts::score(Variable& variable, const Value& value)
{
    m_conflictCounts.setVariable(variable);

    if (!m_conflictCounts.contains(variable))
    {
        // This is just in case the heuristic is dynamic and it
        // doesn't currently have data computed for `variable'.

        // Remember that init() here expects the domain of `variable'
        // to be in a different object.  Kinda fucked up.
        ILOG(Debug, L"Variable " << variable << L" not in cache");
        Domain domain;
        domain.swap(variable.domain());
        m_conflictCounts.init(variable, domain);
        domain.swap(variable.domain());
    }

    size_t conflictCounts = m_conflictCounts.conflictCount(value);

    if (m_preference == Maximum)
        return conflictCounts;

    return
        conflictCounts ?
        static_cast<long double>(1) / conflictCounts : LDBL_MAX;
}


CSP_NAMESPACE_END(values);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);
