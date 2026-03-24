// Branching.cc -- The `branching' value ordering heuristic implementation.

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

// $Id: Branching.cc,v 1.12 2009/05/06 05:33:52 tudor Exp $

#include <csp.h>
#include "Branching.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(values);


#define ILOG(level, message)\
    CSP_LOG(L"csp::heuristics::values::Branching", level, message)


bool
BranchingFactorEQ::operator()(
    const Value* value0,
    const Value* value1)
{
    // Save hash lookups if you can.
    size_t branchingFactor0 =
        (value0 == m_previousValue0) ?
        m_previousBranchingFactor0 :
        m_branchingFactors.branchingFactor(*value0);

    size_t branchingFactor1 =
        (value1 == m_previousValue1) ?
        m_previousBranchingFactor1 :
        m_branchingFactors.branchingFactor(*value1);

    assert(branchingFactor0 ==
           m_branchingFactors.branchingFactor(*value0));
    assert(branchingFactor1 ==
           m_branchingFactors.branchingFactor(*value1));

    m_previousValue0 = value0;
    m_previousValue1 = value1;
    m_previousBranchingFactor0 = branchingFactor0;
    m_previousBranchingFactor1 = branchingFactor1;

    return branchingFactor0 == branchingFactor1;
}


Branching::Branching(
    Solver& solver,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence,
    Preference preference,
    bool analysis) :
    ValueOrderingHeuristic(
        wstring((preference == Maximum) ? L"Maximum" : L"Minimum") +
        L" Branching (" +
        wstring((preference == Maximum) ? L"M" : L"m") + L"b)",
        solver, intervals, quality, equivalence, analysis),
    m_preference(preference),
    m_branchingFactors(
        solver,
        (preference == Maximum) ?
        caches::BranchingFactors::Maximum :
        caches::BranchingFactors::Minimum),
    m_compareLT(m_branchingFactors),
    m_compareGT(m_branchingFactors),
    m_compareEQ(m_branchingFactors)
{
}


void
Branching::dynamicInit(Variable& variable, Domain& selectable)
{
    m_branchingFactors.init(variable, selectable);
}


void
Branching::dynamicDone(Variable& /*variable*/)
{
    m_branchingFactors.done();
}


void
Branching::select(Domain& selectable, Domain& selected, Variable& variable)
{
    ILOG(Debug1, L"Selecting a value for variable " << variable.id() <<
         L" from [" << selectable << L"]");
    assert(!g_predictable || isSortedById(selectable));

    if (m_distance > 0)
    {
        dynamicInit(variable, selectable);
        m_branchingFactors.setVariable(variable);

        if (m_preference == Maximum)
            selectByDistance(variable, selectable, selected, m_compareGT);
        else
            selectByDistance(variable, selectable, selected, m_compareLT);

        dynamicDone(variable);
        return;
    }

    if (m_quality < 1 || m_equivalence > 0 || m_analysis)
    {
        dynamicInit(variable, selectable);
        m_branchingFactors.setVariable(variable);
        m_compareEQ.reset();

        if (m_preference == Maximum)
            advancedSelect(
                variable, selectable, selected, m_compareGT, m_compareEQ);
        else
            advancedSelect(
                variable, selectable, selected, m_compareLT, m_compareEQ);

        dynamicDone(variable);
        return;
    }

    size_t nSelected = 0;
    size_t worstBranchingFactor = (m_preference == Maximum) ? 0 : SIZE_T_MAX;
    size_t bestBranchingFactor = worstBranchingFactor;

    hash_map<const Value*, size_t> branchingFactors;
    variable.domain().swap(selectable);
    m_solver.branching(variable, branchingFactors, 2, true);
    variable.domain().swap(selectable);

    Domain::iterator i = selectable.begin();
    Domain::iterator e = selectable.end();
    for (Domain::iterator next; i != e; i = next)
    {
        next = i; ++next;
        assert(branchingFactors.find(*i) != branchingFactors.end());
        size_t branchingFactor = branchingFactors.find(*i)->second;

        bool better = (m_preference == Maximum) ?
            (branchingFactor > bestBranchingFactor) :
            (branchingFactor < bestBranchingFactor);

        if (better)
        {
            merge<Value>(selectable, selected);
            bestBranchingFactor = branchingFactor;
            merge<Value>(selected, selectable, i);
            nSelected = 1;
        }
        else if (branchingFactor == bestBranchingFactor)
        {
            merge<Value>(selected, selectable, i);
            nSelected++;
        }
    }

    if (bestBranchingFactor == worstBranchingFactor)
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
}


bool
Branching::better(const Value& value0, const Value& value1)
{
    return (m_preference == Maximum) ?
        m_compareGT(&value0, &value1) :
        m_compareLT(&value0, &value1);
}


bool
Branching::equal(const Value& value0, const Value& value1)
{
    return m_compareEQ(&value0, &value1);
}


void
Branching::sort(
    Domain& original,
    Domain& sorted,
    Variable& variable)
{
    m_branchingFactors.setVariable(variable);

    if (!m_branchingFactors.contains(variable))
    {
        // This is just in case the heuristic is dynamic (this one is)
        // and it doesn't currently have data computed for `variable'.

        // Remember that init() here expects the domain of `variable'
        // to be in a different object.  Kinda fucked up.
        ILOG(Debug,
             L"Variable " << variable <<
             L"[" << original << L"] not in cache");
        Domain domain;
        domain.swap(original);
        m_branchingFactors.init(variable, domain);
        domain.swap(original);
    }

    m_compareEQ.reset();

    if (m_preference == Maximum)
        ValueOrderingHeuristic::sort(
            original, sorted, variable, m_compareGT, m_compareEQ);
    else
        ValueOrderingHeuristic::sort(
            original, sorted, variable, m_compareLT, m_compareEQ);

    // Leave the number of conflicts for `variable' in the cache, it
    // doesn't really matter.
}


long double
Branching::score(Variable& variable, const Value& value)
{
    m_branchingFactors.setVariable(variable);

    if (!m_branchingFactors.contains(variable))
    {
        // This is just in case the heuristic is dynamic (this one is)
        // and it doesn't currently have data computed for `variable'.

        // Remember that init() here expects the domain of `variable'
        // to be in a different object.  Kinda fucked up.
        ILOG(Debug, L"Variable " << variable << L" not in cache");
        Domain domain;
        domain.swap(variable.domain());
        m_branchingFactors.init(variable, domain);
        domain.swap(variable.domain());
    }

    size_t branchingFactor = m_branchingFactors.branchingFactor(value);

    if (m_preference == Maximum)
        return branchingFactor;

    return
        branchingFactor ?
        static_cast<long double>(1) / branchingFactor : LDBL_MAX;
}


CSP_NAMESPACE_END(values);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);
