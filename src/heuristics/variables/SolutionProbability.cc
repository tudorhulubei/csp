// SolutionProbability.cc -- The `maximum solution probability'
// variable ordering heuristic implementation.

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

// $Id: SolutionProbability.cc,v 1.25 2006/10/10 19:00:58 tudor Exp $

#include <csp.h>
#include "SolutionProbability.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(variables);


#define ILOG(level, message)\
    CSP_LOG(L"csp::heuristics::variables::SolutionProbability", level, message)


#ifdef SP_VAR_LOOK_AROUND
#define CreateReal(x, n, p) mpf_class x(n, p)
#else
#define CreateReal(x, n, p) long double x(n)
#endif


SolutionProbability::SolutionProbability(
    Solver& solver,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence,
    Preference preference,
    bool dynamic) :
    VariableOrderingHeuristic(
        wstring(dynamic ? L"Dynamic" : L"Static") + L" " +
        wstring((preference == Maximum) ? L"Maximum" : L"Minimum") +
        L" Solution Probability (" +
        wstring(dynamic ? L"d" : L"s") +
        wstring((preference == Maximum) ? L"M" : L"m") +
        L"sp)", solver, intervals),
    m_preference(preference),
    m_dynamic(dynamic),
    m_precision(0) // (double(5) / 100)
{
    if (quality < 1 || equivalence > 0)
        ILOG(Warning, L"Quality/equivalence settings ignored (for now)");

    if (dynamic)
        return;

    // Static precision.  We're dealing with smaller numbers
    // throughout the search.
    // m_precision = double(25) / 100;
    Problem& problem = m_solver.problem();
    Solver::ActiveConstraintsSet acs;
    copy(problem.beginConstraints(),
         problem.endConstraints(),
         inserter(acs, acs.end()));
    Solver::ActiveVariablesSet avs;
    copy(problem.beginVariables(),
         problem.endVariables(),
         inserter(avs, avs.end()));
    assert(avs.size() == problem.variables());

    computeProbabilities(acs, avs);
}


void
SolutionProbability::clearCache()
{
    vs_type::iterator vsi = m_valueProbabilities.begin();
    vs_type::iterator vsie = m_valueProbabilities.end();
    for (; vsi != vsie; ++vsi)
        delete vsi->second;

    m_valueProbabilities.clear();
    m_domainSizes.clear();
}


void
SolutionProbability::computeProbabilities(
    const Solver::ActiveConstraintsSet& acs,
    const Solver::ActiveVariablesSet&
#ifdef SP_VAR_LOOK_AROUND
    avs
#endif
        )
{
#ifdef SP_VAR_LOOK_AROUND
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
    const Constraint& constraint)
{
    // Compute the constraint's maximum theoretical number of tuples.
    // Store the domain sizes in the hash, to avoid recomputing it in
    // the future.
    ulonglong x = ULLN(1);

    Constraint::variable_iterator i = constraint.beginVariables();
    Constraint::variable_iterator e = constraint.endVariables();
    for (; i != e; ++i)
        x *= m_domainSizes.domainSize(**i);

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
    const Constraint& constraint)
{
    CreateReal(probability, 0, 512);

#ifdef SP_VAR_LOOK_AROUND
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
SolutionProbability::multiplyProbabilities(const Variable& variable) const
{
    CreateReal(probability, 1, 1024);

    // Remove all of variable's active constraints from acs.
    FastVector<Constraint*>::const_iterator ci = variable.beginConstraints();
    FastVector<Constraint*>::const_iterator cie = variable.endConstraints();
    for (; ci != cie; ++ci)
    {
        cp_type::const_iterator cpi = m_constraintProbabilities.find(*ci);
        assert(cpi != m_constraintProbabilities.end());
        assert(0 <= cpi->second && cpi->second <= 1);
        probability *= cpi->second;
    }

    return probability;
}


void
SolutionProbability::select(vlist_type& selectable, vlist_type& selected)
{
    ILOG(Debug1, L"Selecting a variable from [" <<
         printIds(selectable) << L"]");
    assert(!g_predictable || isSortedById(selectable));

    Solver::ActiveVariablesSet avs;
    Solver::ActiveConstraintsSet acs;
    m_solver.buildActiveSets(selectable, avs, acs);

    if (m_dynamic)
    {
        assert(m_domainSizes.empty());
        computeProbabilities(acs, avs);
    }

    size_t nSelected = 0;
    CreateReal(worstProbability, (m_preference == Maximum) ? 0 : 1, 1024);
    CreateReal(bestProbability, worstProbability, 1024);
    CreateReal(
        completeSubproblemProbability,
        subproblemSolutionProbability(acs), 1024);

    vlist_iterator i = selectable.begin();
    vlist_iterator e = selectable.end();
    for (vlist_iterator next; i != e; i = next)
    {
        next = i; ++next;

        const Variable& variable = **i;

        if (variable.degree() == 0)
            continue;

        // Compute the product of the probabilities of all active
        // constraints in which this variable is involved.
        // Divide the probability of the complete subproblem by it.
        CreateReal(probability,
                   completeSubproblemProbability /
                   multiplyProbabilities(variable), 1024);

        CreateReal(fraction, bestProbability * m_precision, 1024);
        bool better = (m_preference == Maximum) ?
            (probability > bestProbability + fraction) :
            (probability < bestProbability - fraction);

        if (better)
        {
            merge<Variable>(selectable, selected);
            bestProbability = probability;
            merge<Variable>(selected, selectable, i);
            nSelected = 1;
        }
        else if (((m_preference == Maximum) &&
                  (bestProbability <= probability) &&
                  (probability <= bestProbability + fraction)) ||
                 ((m_preference == Minimum) &&
                  (bestProbability - fraction <= probability) &&
                  (probability <= bestProbability)))
        {
            merge<Variable>(selected, selectable, i);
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
        merge<Variable>(selected, selectable);
    }

    m_selectionSizes[nSelected]++;

    clearCache();
    assert(!g_predictable || isSortedById(selectable));
    assert(!g_predictable || isSortedById(selected));
    assert(!selected.empty());
}


CSP_NAMESPACE_END(variables);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);
