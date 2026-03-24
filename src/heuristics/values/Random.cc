// Random.cc -- The `random' value ordering heuristic implementation.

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

// $Id: Random.cc,v 1.28 2006/04/25 00:34:03 tudor Exp $

#include <csp.h>
#include "Random.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(values);


#define ILOG(level, message)\
    CSP_LOG(L"csp::heuristics::constraints::Random", level, message)


bool
RandomIndexEQ::operator()(
    const Value* value0,
    const Value* value1)
{
    // Save hash lookups if you can.
    size_t randomIndex0 =
        (value0 == m_previousValue0) ?
        m_previousRandomIndex0 :
        m_randomIndexes.randomIndex(*value0);

    size_t randomIndex1 =
        (value1 == m_previousValue1) ?
        m_previousRandomIndex1 :
        m_randomIndexes.randomIndex(*value1);

    assert(randomIndex0 ==
           m_randomIndexes.randomIndex(*value0));
    assert(randomIndex1 ==
           m_randomIndexes.randomIndex(*value1));

    m_previousValue0 = value0;
    m_previousValue1 = value1;
    m_previousRandomIndex0 = randomIndex0;
    m_previousRandomIndex1 = randomIndex1;

    return randomIndex0 == randomIndex1;
}


Random::Random(
    Solver& solver,
    Randomizer& randomizer,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence,
    bool analysis) :
    ValueOrderingHeuristic(
        L"Random (r)", solver, intervals, quality, equivalence, analysis),
    m_compareLT(m_randomIndexes),
    m_compareGT(m_randomIndexes),
    m_compareEQ(m_randomIndexes),
    m_randomizer(randomizer),
    m_randomIndexes(solver, m_randomizer)
{
}


void
Random::dynamicInit(Variable& variable, Domain& selectable)
{
    m_randomIndexes.init(variable, selectable);
}


void
Random::dynamicDone(Variable& /*variable*/)
{
    m_randomIndexes.done();
}


void
Random::select(Domain& selectable, Domain& selected, Variable& variable)
{
    ILOG(Debug1, L"Selecting a value for variable " << variable.id() <<
         L" from [" << selectable << L"]");
    assert(!g_predictable || isSortedById(selectable));

    if (m_distance > 0)
    {
        dynamicInit(variable, selectable);
        m_randomIndexes.setVariable(variable);
        selectByDistance(variable, selectable, selected, m_compareLT);
        dynamicDone(variable);
        return;
    }

    if (m_quality < 1 || m_equivalence > 0 || m_analysis)
    {
        dynamicInit(variable, selectable);
        m_randomIndexes.setVariable(variable);
        m_compareEQ.reset();
        advancedSelect(
            variable, selectable, selected, m_compareLT, m_compareEQ);
        dynamicDone(variable);
        return;
    }

    size_t size = selectable.size();

    Domain::iterator i = selectable.begin();
    Domain::iterator e = selectable.end();
    for (; i != e; ++i)
    {
        // Select this value with a 1/size probability.
        if (m_randomizer.next(size) == 0)
        {
            selected.splice(selected.begin(), selectable, i);
            break;
        }
    }

    // If no value was selected, select the first one.
    if (selected.empty())
        selected.splice(selected.begin(), selectable, selectable.begin());

    m_selectionSizes[1]++;

    assert(size_eq(selected, 1));
    ILOG(Debug1, L"    Selected value(s): " << selected);
}


bool
Random::better(const Value& value0, const Value& value1)
{
    return m_compareLT(&value0, &value1);
}


bool
Random::equal(const Value& value0, const Value& value1)
{
    return m_compareEQ(&value0, &value1);
}


void
Random::sort(
    Domain& original,
    Domain& sorted,
    Variable& variable)
{
    m_randomIndexes.setVariable(variable);

    if (!m_randomIndexes.contains(variable))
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
        m_randomIndexes.init(variable, domain);
        domain.swap(original);
    }

    m_compareEQ.reset();

    ValueOrderingHeuristic::sort(
        original, sorted, variable, m_compareLT, m_compareEQ);

    // Leave the random indexes for `variable' in the cache, it doesn't
    // really matter.
}


long double
Random::score(Variable& variable, const Value& value)
{
    m_randomIndexes.setVariable(variable);

    if (!m_randomIndexes.contains(variable))
    {
        // This is just in case the heuristic is dynamic (this one is)
        // and it doesn't currently have data computed for `variable'.

        // Remember that init() here expects the domain of `variable'
        // to be in a different object.  Kinda fucked up.
        ILOG(Debug, L"Variable " << variable << L" not in cache");
        Domain domain;
        domain.swap(variable.domain());
        m_randomIndexes.init(variable, domain);
        domain.swap(variable.domain());
    }

    size_t randomIndex = m_randomIndexes.randomIndex(value);
    return randomIndex ? static_cast<long double>(1) / randomIndex : LDBL_MAX;
}


CSP_NAMESPACE_END(values);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);
