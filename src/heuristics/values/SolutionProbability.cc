// SolutionProbability.cc -- The `maximum/minimum solution probability'
// value ordering heuristic implementation.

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

// $Id: SolutionProbability.cc,v 1.29 2006/09/04 18:08:26 tudor Exp $

#include <csp.h>
#include "SolutionProbability.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(values);


#define ILOG(level, message)\
    CSP_LOG(L"csp::heuristics::values::SolutionProbability", level, message)


#ifdef SP_VAL_LOOK_AROUND
#define CreateReal(x, n, p) mpf_class x(n, p)
#else
#define CreateReal(x, n, p) long double x(n)
#endif


bool
SolutionProbabilityLT::operator()(const Value* value0, const Value* value1)
{
    CreateReal(
        p0,
        m_heuristic->valueSubproblemSolutionProbability(
            *m_variable, const_cast<Value&>(*value0), *m_avs, *m_acs),
        1024);
    CreateReal(
        p1,
        m_heuristic->valueSubproblemSolutionProbability(
            *m_variable, const_cast<Value&>(*value1), *m_avs, *m_acs),
        1024);

    return p0 < p1;
}


bool
SolutionProbabilityGT::operator()(const Value* value0, const Value* value1)
{
    CreateReal(
        p0,
        m_heuristic->valueSubproblemSolutionProbability(
            *m_variable, const_cast<Value&>(*value0), *m_avs, *m_acs),
        1024);
    CreateReal(
        p1,
        m_heuristic->valueSubproblemSolutionProbability(
            *m_variable, const_cast<Value&>(*value1), *m_avs, *m_acs),
        1024);

    return p0 > p1;
}


bool
SolutionProbabilityEQ::operator()(const Value* value0, const Value* value1)
{
    // Save hash lookups if you can.
    CreateReal(
        solutionProbability0,
        (value0 == m_previousValue0) ?
        m_previousSolutionProbability0 :
        m_heuristic->valueSubproblemSolutionProbability(
            *m_variable, const_cast<Value&>(*value0), *m_avs, *m_acs),
        1024);
    CreateReal(
        solutionProbability1,
        (value1 == m_previousValue1) ?
        m_previousSolutionProbability1 :
        m_heuristic->valueSubproblemSolutionProbability(
            *m_variable, const_cast<Value&>(*value1), *m_avs, *m_acs),
        1024);

    assert(solutionProbability0 ==
           m_heuristic->valueSubproblemSolutionProbability(
               *m_variable, const_cast<Value&>(*value0), *m_avs, *m_acs));
    assert(solutionProbability1 ==
           m_heuristic->valueSubproblemSolutionProbability(
               *m_variable, const_cast<Value&>(*value1), *m_avs, *m_acs));

    m_previousValue0 = value0;
    m_previousValue1 = value1;
    m_previousSolutionProbability0 = solutionProbability0;
    m_previousSolutionProbability1 = solutionProbability1;

    return (solutionProbability0 == solutionProbability1);
}


SolutionProbability::SolutionProbability(
    Solver& solver,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence,
    Preference preference,
    bool analysis) :
    ValueOrderingHeuristic(
        wstring((preference == Maximum) ? L"Maximum" : L"Minimum") +
        L" Solution Probability (" +
        wstring((preference == Maximum) ? L"M" : L"m") + L"sp)",
        solver,
        intervals,
        quality,
        equivalence,
        analysis),
    m_preference(preference),
    m_precision(0) // (double(5) / 100)
{
}


void
SolutionProbability::clearCaches()
{
    vs_type::iterator vsi = m_valueProbabilities.begin();
    vs_type::iterator vsie = m_valueProbabilities.end();
    for (; vsi != vsie; ++vsi)
        delete vsi->second;

    m_valueProbabilities.clear();
    m_values.clear();
}


void
SolutionProbability::computeProbabilities(
    const Solver::ActiveConstraintsSet& acs,
    const Solver::ActiveVariablesSet&
#ifdef SP_VAL_LOOK_AROUND
    avs
#endif
        )
{
#ifdef SP_VAL_LOOK_AROUND
    computeMaxTuples(acs);
    computeValueProbabilities(avs);
#endif

    Solver::ActiveConstraintsSet::const_iterator ci = acs.begin();
    Solver::ActiveConstraintsSet::const_iterator cie = acs.end();
    for (; ci != cie; ++ci)
    {
        CreateReal(cp, constraintProbability(**ci), 512);
        cp_type::iterator cpi = m_constraintProbabilities.find(*ci);
        if (cpi != m_constraintProbabilities.end())
            cpi->second = cp;
        else
            m_constraintProbabilities.insert(
                pair<const Constraint*, Real>(*ci, cp));
        assert(cp == m_constraintProbabilities.find(*ci)->second);
    }
}


ulonglong
SolutionProbability::maxTuples(
    const Constraint& constraint) const
{
    // Compute the constraint's maximum theoretical number of tuples.
    // Store the domain sizes in the hash, to avoid recomputing it in
    // the future.
    ulonglong x = ULLN(1);

    Constraint::variable_iterator i = constraint.beginVariables();
    Constraint::variable_iterator e = constraint.endVariables();
    for (; i != e; ++i)
        x *= m_values.domainSize(**i);

    return x;
}


void
SolutionProbability::computeMaxTuples(
    const Solver::ActiveConstraintsSet& acs)
{
    // Compute the maximum number of tuples for each constraint.
    Solver::ActiveConstraintsSet::const_iterator ci = acs.begin();
    Solver::ActiveConstraintsSet::const_iterator cie = acs.end();
    for (; ci != cie; ++ci)
    {
        ulonglong mt = maxTuples(**ci);

        mt_type::iterator mti = m_maxTuples.find(*ci);
        if (mti != m_maxTuples.end())
            mti->second = mt;
        else
            m_maxTuples.insert(
                pair<const Constraint*, ulonglong>(*ci, mt));
        assert(mt == m_maxTuples.find(*ci)->second);
    }
}


void
SolutionProbability::computeValueProbabilities(
    const Solver::ActiveVariablesSet& avs)
{
    Solver::ActiveVariablesSet::const_iterator vi = avs.begin();
    Solver::ActiveVariablesSet::const_iterator vie = avs.end();
    for (; vi != vie; ++vi)
    {
        Variable& variable = **vi;
        vp_type* allSupports = new vp_type;

        Domain::const_iterator di = variable.beginValues();
        Domain::const_iterator die = variable.endValues();
        for (; di != die; ++di)
        {
            const Value& value = **di;

            CreateReal(vp, 1, 512);

            Variable::constraint_iterator ci = variable.beginConstraints();
            Variable::constraint_iterator cie = variable.endConstraints();
            for (; ci != cie; ++ci)
            {
                // Find the supports on that constraint.
                Constraint& constraint = **ci;
                Variable& pair = constraint.pair(variable);
                ulonglong mt = m_maxTuples.find(&constraint)->second;

                size_t n = 0;
                Domain::const_iterator pi = pair.beginValues();
                Domain::const_iterator pie = pair.endValues();
                for (; pi != pie; ++pi)
                    if (constraint.tryOut(variable, **di, pair, **pi))
                        n++;

                vp *= (static_cast<double>(n) / mt);
            }

            allSupports->insert(
                std::pair<const Value*, Real>(&value, vp));
        }

        assert(m_valueProbabilities.find(&variable) ==
               m_valueProbabilities.end());
        m_valueProbabilities.insert(
            std::pair<const Variable*, vp_type*>(
                &variable, allSupports));
    }
}


SolutionProbability::Real
SolutionProbability::constraintProbability(
    const Constraint& constraint) const
{
    CreateReal(probability, 0, 512);

#ifdef SP_VAL_LOOK_AROUND
    Constraint::variable_iterator vi = constraint.beginVariables();
    Variable& variable0 = **vi++;
    Variable& variable1 = **vi;

    vp_type& c0 = *m_valueProbabilities.find(&variable0)->second;
    vp_type& c1 = *m_valueProbabilities.find(&variable1)->second;
    assert(!c0.empty());
    assert(!c1.empty());

    Domain::const_iterator di0 = variable0.beginValues();
    Domain::const_iterator di0e = variable0.endValues();
    for (; di0 != di0e; ++di0)
    {
        Domain::const_iterator di1 = variable1.beginValues();
        Domain::const_iterator di1e = variable1.endValues();
        for (; di1 != di1e; ++di1)
        {
            if (constraint.tryOut(variable0, **di0, variable1, **di1))
            {
                // Hash table entries may be missing if we're not
                // using a filter that restores arc consistency.
                vp_type::const_iterator c0i = c0.find(*di0);
                if (c0i == c0.end())
                    continue;

                vp_type::const_iterator c1i = c1.find(*di1);
                if (c1i == c1.end())
                    continue;

                assert(0 <= c0i->second && c0i->second <= 1);
                assert(0 <= c1i->second && c1i->second <= 1);
                probability += c0i->second * c1i->second;
            }
        }
    }

    ILOG(Debug, constraint << L" has probability " << probability.get_d());
#else
    assert(maxTuples(constraint) == constraint.maxTuples());
    probability =
        double(constraint.consistentTuples()) /
        maxTuples(constraint);
#endif

    assert(0 <= probability && probability <= 1);
    return probability;
}


SolutionProbability::Real
SolutionProbability::subproblemSolutionProbability(
    const Solver::ActiveConstraintsSet& acs) const
{
    CreateReal(probability, 1, 1024);

    Solver::ActiveConstraintsSet::const_iterator ci = acs.begin();
    Solver::ActiveConstraintsSet::const_iterator cie = acs.end();
    for (; ci != cie; ++ci)
    {
        cp_type::const_iterator cpi = m_constraintProbabilities.find(*ci);
        assert(cpi != m_constraintProbabilities.end());
        assert(0 <= cpi->second && cpi->second <= 1);
        probability *= cpi->second;
    }

    return probability;
}


SolutionProbability::Real
SolutionProbability::valueSubproblemSolutionProbability(
    Variable& variable,
    Value& value,
    const Solver::ActiveVariablesSet& avs,
    const Solver::ActiveConstraintsSet& acs)
{
    // The filter used by the solver.
    Filter& filter = m_solver.filter();

    // The list of uninstantiated variables in the solver.
    const vlist_type& uninstantiatedVariables =
        m_solver.uninstantiatedVariables();

    Domain& domain = variable.domain();
    domain.push_back(&value);
    filter.saveState(uninstantiatedVariables);

    // The only thing that gets modified is `variable'.
    Constraint::Changes changes;
    Domain* diffs = 0;
    if (filter.diffsRequired())
    {
        // The filter requires it - compute the exact changes.
        diffs = new Domain(m_domain);
        Domain::iterator x = find(diffs->begin(), diffs->end(), &value);
        assert(x != domain.end());
        diffs->erase(x);
    }
    changes.insert(pair<Variable*, Domain*>(&variable, diffs));
    bool success = filter.propagate(uninstantiatedVariables, changes, true);

    if (!success)
    {
        // FIXME: What if we select them, so that we can remove
        // them quicker in the solver?
        filter.restoreState(uninstantiatedVariables);
        domain.pop_back();
        // We want to avoid having the same "probability" for all
        // values that cause propagation failures, so that sorting
        // them according to their probability is still possible.
        CreateReal(probability, -1 - value.id(), 1024);
        return probability;
    }

    // The old values are not good anymore, due to the filtration.
    clearCaches();

    // FIXME: Could we take into account the fact that maybe the
    // filtration didn't change all the constraints?

    // Compute solution probability.
    computeProbabilities(acs, avs);
    CreateReal(probability, subproblemSolutionProbability(acs), 1024);
    filter.restoreState(uninstantiatedVariables);
    domain.pop_back();
    return probability;
}


void
SolutionProbability::select(
    Domain& selectable,
    Domain& selected,
    Variable& variable)
{
    ILOG(Debug1, L"Selecting a value for variable " << variable.id() <<
         L" from [" << selectable << L"]");
    assert(!g_predictable || isSortedById(selectable));

    assert(m_values.empty());
    assert(m_domain.empty());
    copy(selectable.begin(), selectable.end(), back_inserter(m_domain));

    // The list of uninstantiated variables in the solver.
    const vlist_type& uninstantiatedVariables =
        m_solver.uninstantiatedVariables();

    Solver::ActiveVariablesSet avs;
    Solver::ActiveConstraintsSet acs;
    assert(member(uninstantiatedVariables, variable));
    m_solver.buildActiveSets(uninstantiatedVariables, avs, acs);

    if (m_distance > 0)
    {
        if (m_preference == Maximum)
        {
            m_compareGT.init(variable, m_domain, *this, avs, acs);
            selectByDistance(variable, selectable, selected, m_compareGT);
        }
        else
        {
            m_compareLT.init(variable, m_domain, *this, avs, acs);
            selectByDistance(variable, selectable, selected, m_compareLT);
        }

        m_domain.clear();
        return;
    }

    if (m_quality < 1 || m_equivalence > 0 || m_analysis)
    {
        m_compareEQ.init(variable, m_domain, *this, avs, acs);
        m_compareEQ.reset();

        if (m_preference == Maximum)
        {
            m_compareGT.init(variable, m_domain, *this, avs, acs);
            advancedSelect(
                variable, selectable, selected, m_compareGT, m_compareEQ);
        }
        else
        {
            m_compareLT.init(variable, m_domain, *this, avs, acs);
            advancedSelect(
                variable, selectable, selected, m_compareLT, m_compareEQ);
        }

        m_domain.clear();
        return;
    }

    size_t nSelected = 0;
    CreateReal(worstProbability, (m_preference == Maximum) ? 0 : 1, 1024);
    CreateReal(bestProbability, worstProbability, 1024);

    Domain::iterator i = selectable.begin();
    Domain::iterator e = selectable.end();
    for (Domain::iterator next; i != e; i = next)
    {
        next = i; ++next;

        CreateReal(
            probability,
            valueSubproblemSolutionProbability(
                variable, **i, avs, acs), 1024);

        CreateReal(fraction, bestProbability * m_precision, 1024);

        bool better = (m_preference == Maximum) ?
            (probability > bestProbability + fraction) :
            (probability < bestProbability - fraction);

        if (better)
        {
            merge<Value>(selectable, selected);
            bestProbability = probability;
            merge<Value>(selected, selectable, i);
            nSelected = 1;
        }
        else if (((m_preference == Maximum) &&
                  (bestProbability <= probability) &&
                  (probability <= bestProbability + fraction)) ||
                 ((m_preference == Minimum) &&
                  (bestProbability - fraction <= probability) &&
                  (probability <= bestProbability)))
        {
            merge<Value>(selected, selectable, i);
            nSelected++;
        }
    }

    if (bestProbability == worstProbability)
    {
        // I don't think these asserts are correct here, because
        // having all probabilities equal ~0 is possible.

        //assert((m_preference == Minimum) || nSelected == 0);
        //assert((m_preference == Minimum) || selected.empty());
        nSelected += selectable.size();
        merge<Value>(selected, selectable);
    }

    m_selectionSizes[nSelected]++;

    assert(variable.domain().empty());

    clearCaches();
    assert(!g_predictable || isSortedById(selectable));
    assert(!g_predictable || isSortedById(selected));
    assert(!selected.empty());
    ILOG(Debug1, L"    Selected value(s): " << selected);
    m_domain.clear();
}


bool
SolutionProbability::better(const Value& value0, const Value& value1)
{
    return (m_preference == Maximum) ?
        m_compareGT(&value0, &value1) :
        m_compareLT(&value0, &value1);
}


bool
SolutionProbability::equal(const Value& value0, const Value& value1)
{
    return m_compareEQ(&value0, &value1);
}


void
SolutionProbability::sort(
    Domain& original,
    Domain& sorted,
    Variable& variable)
{
    const vlist_type& uninstantiatedVariables =
        m_solver.uninstantiatedVariables();

    Solver::ActiveVariablesSet avs;
    Solver::ActiveConstraintsSet acs;
    assert(member(uninstantiatedVariables, variable));
    m_solver.buildActiveSets(uninstantiatedVariables, avs, acs);

    m_compareEQ.init(variable, m_domain, *this, avs, acs);
    m_compareEQ.reset();

    if (m_preference == Maximum)
    {
        m_compareGT.init(variable, m_domain, *this, avs, acs);
        ValueOrderingHeuristic::sort(
            original, sorted, variable, m_compareGT, m_compareEQ);
    }
    else
    {
        m_compareLT.init(variable, m_domain, *this, avs, acs);
        ValueOrderingHeuristic::sort(
            original, sorted, variable, m_compareLT, m_compareEQ);
    }
}


long double
SolutionProbability::score(Variable& variable, const Value& value)
{
    const vlist_type& uninstantiatedVariables =
        m_solver.uninstantiatedVariables();

    Solver::ActiveVariablesSet avs;
    Solver::ActiveConstraintsSet acs;
    assert(member(uninstantiatedVariables, variable));
    m_solver.buildActiveSets(uninstantiatedVariables, avs, acs);

    Domain tmp;
    tmp.swap(variable.domain());
    CreateReal(
        r,
        valueSubproblemSolutionProbability(
            variable, const_cast<Value&>(value), avs, acs),
        1024);
    tmp.swap(variable.domain());

    long double solutionProbability = static_cast<long double>(r);

    if (m_preference == Maximum)
        return solutionProbability;

    return (solutionProbability > 0) ? 1 / solutionProbability : LDBL_MAX;
}


CSP_NAMESPACE_END(values);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);
