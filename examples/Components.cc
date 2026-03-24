// Components.cc -- Create and register components of search algorithms.

/*
 * Copyright (C) 2004-2005 Tudor Hulubei <tudor@hulubei.net>.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as
 * published by the Free Software Foundation; either version 2, or (at
 * your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA,
 * 02111-1307, USA.
 */

// $Id: Components.cc,v 1.16 2006/10/19 06:55:29 tudor Exp $

// Always first header, it may be precompiled.
#include <mycsp.h>

#ifndef _MSC_VER
#ifdef CSP_HAVE_UNISTD_H
#include <unistd.h>
#endif
#endif // !_MSC_VER

#include <climits>
#include <cerrno>
#include <sys/types.h>
#include <stdexcept>
#include <iostream>
#include <vector>

// The filters.
#include "filters/Dummy.h"
#include "filters/BC.h"
#include "filters/FP.h"
#include "filters/AC1.h"
#include "filters/AC3.h"
#include "filters/AC3d.h"
#include "filters/AC3x.h"
#include "filters/AC8.h"
#include "filters/AC2000.h"
#include "filters/AC2001.h"
#include "filters/Propagate.h"

// The branching methods.
#include "branchings/KWay.h"
#include "branchings/Test.h"
#include "branchings/LC.h"
#include "branchings/LCMC.h"
#include "branchings/Binary.h"
#include "branchings/NC.h"

// The retraction algorithms.
#include "retractions/Chronological.h"
#include "retractions/CBJ.h"

// The constraint ordering heuristics.
#include "heuristics/constraints/Lexical.h"
#include "heuristics/constraints/Random.h"

// The variable ordering heuristics.
#include "heuristics/variables/Lexical.h"
#include "heuristics/variables/Random.h"
#include "heuristics/variables/Domain.h"
#include "heuristics/variables/Degree.h"
#include "heuristics/variables/Impact.h"
#include "heuristics/variables/Branching.h"
#include "heuristics/variables/Predefined.h"
#include "heuristics/variables/DomainDegreeRatio.h"
#include "heuristics/variables/DomainWeightedDegreeRatio.h"
#include "heuristics/variables/DomainWipeouts.h"
#include "heuristics/variables/SolutionProbability.h"
#include "heuristics/variables/WeightedDegree.h"

// The value ordering heuristics.
#include "heuristics/values/Lexical.h"
#include "heuristics/values/Random.h"
#include "heuristics/values/Branching.h"
#include "heuristics/values/Failures.h"
#include "heuristics/values/MinDomain.h"
#include "heuristics/values/Predefined.h"
#include "heuristics/values/Conflicts.h"
#include "heuristics/values/SolutionProbability.h"

#include "CommonOptions.h"
#include "Components.h"


#define ILOG(level, message) CSP_LOG(L"main", level, message)


// Avoid the std:: madness!
using namespace std;

// GNU C++ defines the hash_* classes in the __gnu_cxx namespace.
#ifdef __GNUG__
using namespace __gnu_cxx;
#endif

// Visual C++ .Net 2003 defines the hash_* classes in the stdext namespace.
#if defined(_MSC_VER) && (_MSC_VER >= 1310)
using namespace stdext;
#endif


static void
registerPredefinedHeuristics(
    CommonOptions& options,
    csp::Solver& solver)
{
    vector<pair<double, double> > intervals;
    using namespace csp::heuristics;

    variables::Predefined& predefinedVariableOH =
        *new variables::Predefined(
            solver, options.m_predefinedVariables, intervals);
    values::Predefined& predefinedValueOH =
        *new values::Predefined(
            solver, options.m_predefinedValues, intervals);

    solver.registerHeuristic(predefinedVariableOH, false);
    predefinedVariableOH.init(solver.uninstantiatedVariables());

    solver.registerHeuristic(predefinedValueOH, false);
    predefinedValueOH.init(solver.uninstantiatedVariables());
}


void
registerHeuristics(CommonOptions& options, csp::Solver& solver)
{
    using namespace csp::heuristics;

    if (options.m_predefinedHeuristics)
    {
        registerPredefinedHeuristics(options, solver);
        return;
    }

    for (size_t h = 0; h < options.m_heuristics.size(); h++)
    {
        wstring& name = options.m_heuristics[h].m_name;
        double quality = options.m_heuristics[h].m_quality;
        vector<pair<double, double> > intervals =
            options.m_heuristics[h].m_intervals;
        bool analysis = options.m_heuristics[h].m_analysis;
        double equivalence = options.m_heuristics[h].m_equivalence;

        if (analysis && solver.problem().solutions() == 0)
        {
            ILOG(Warning, L"No solutions loaded; analysis flag ignored");
            analysis = false;
        }

        if (analysis &&
            name != L"lexical-value" &&
            name != L"random-value" &&
            name != L"max-solution-probability-value" &&
            name != L"min-solution-probability-value" &&
            name != L"static-min-conflicts-value" &&
            name != L"dynamic-min-conflicts-value" &&
            name != L"static-max-conflicts-value" &&
            name != L"dynamic-max-conflicts-value" &&
            name != L"max-branching-value" &&
            name != L"min-branching-value" &&
            name != L"max-min-domain-value" &&
            name != L"min-min-domain-value")
            ILOG(Warning, L"Heuristic analysis not supported for " << name);

        bool registered = false;
        extern csp::Randomizer* g_randomizer;

        // General purpose heuristic?
        if (name == L"lexical-variable")
            registered = solver.registerHeuristic(
                *new variables::Lexical(
                    solver, intervals, quality, equivalence));
        else if (name == L"random-variable")
            registered = solver.registerHeuristic(
                *new variables::Random(
                    solver, *g_randomizer, intervals, quality, equivalence));
        else if (name == L"min-domain-variable")
            registered = solver.registerHeuristic(
                *new variables::Domain(
                    solver, intervals, quality, equivalence,
                    variables::Domain::Minimum));
        else if (name == L"max-domain-variable")
            registered = solver.registerHeuristic(
                *new variables::Domain(
                    solver, intervals, quality, equivalence,
                    variables::Domain::Maximum));
        else if (name == L"min-degree-variable")
            registered = solver.registerHeuristic(
                *new variables::Degree(
                    solver, intervals, quality, equivalence,
                    variables::Degree::Minimum));
        else if (name == L"max-degree-variable")
            registered = solver.registerHeuristic(
                *new variables::Degree(
                    solver, intervals, quality, equivalence,
                    variables::Degree::Maximum));
        else if (name == L"min-weighted-degree-variable")
            registered = solver.registerHeuristic(
                *new variables::WeightedDegree(
                    solver, intervals, quality, equivalence,
                    variables::WeightedDegree::Minimum));
        else if (name == L"max-weighted-degree-variable")
            registered = solver.registerHeuristic(
                *new variables::WeightedDegree(
                    solver, intervals, quality, equivalence,
                    variables::WeightedDegree::Maximum));
        else if (name == L"min-branching-variable")
            registered = solver.registerHeuristic(
                *new variables::Branching(
                    solver, intervals, quality, equivalence,
                    variables::Branching::Minimum));
        else if (name == L"max-branching-variable")
            registered = solver.registerHeuristic(
                *new variables::Branching(
                    solver, intervals, quality, equivalence,
                    variables::Branching::Maximum));
        else if (name == L"static-max-impact-variable")
            registered = solver.registerHeuristic(
                *new variables::Impact(
                    solver, intervals, quality, equivalence,
                    variables::Impact::Maximum, false));
        else if (name == L"dynamic-max-impact-variable")
            registered = solver.registerHeuristic(
                *new variables::Impact(
                    solver, intervals, quality, equivalence,
                    variables::Impact::Maximum, true));
        else if (name == L"static-min-impact-variable")
            registered = solver.registerHeuristic(
                *new variables::Impact(
                    solver, intervals, quality, equivalence,
                    variables::Impact::Minimum, false));
        else if (name == L"dynamic-min-impact-variable")
            registered = solver.registerHeuristic(
                *new variables::Impact(
                    solver, intervals, quality, equivalence,
                    variables::Impact::Minimum, true));
        else if (name == L"min-domain/degree-variable")
            registered = solver.registerHeuristic(
                *new variables::DomainDegreeRatio(
                    solver, intervals, quality, equivalence,
                    variables::DomainDegreeRatio::Minimum));
        else if (name == L"max-domain/degree-variable")
            registered = solver.registerHeuristic(
                *new variables::DomainDegreeRatio(
                    solver, intervals, quality, equivalence,
                    variables::DomainDegreeRatio::Maximum));
        else if (name == L"min-domain/weighted-degree-variable")
            registered = solver.registerHeuristic(
                *new variables::DomainWeightedDegreeRatio(
                    solver, intervals, quality, equivalence,
                    variables::DomainWeightedDegreeRatio::Minimum));
        else if (name == L"max-domain/weighted-degree-variable")
            registered = solver.registerHeuristic(
                *new variables::DomainWeightedDegreeRatio(
                    solver, intervals, quality, equivalence,
                    variables::DomainWeightedDegreeRatio::Maximum));
        else if (name == L"max-domain-wipeouts-variable")
            registered = solver.registerHeuristic(
                *new variables::DomainWipeouts(
                    solver, intervals, quality, equivalence,
                    variables::DomainWipeouts::Maximum));
        else if (name == L"min-domain-wipeouts-variable")
            registered = solver.registerHeuristic(
                *new variables::DomainWipeouts(
                    solver, intervals, quality, equivalence,
                    variables::DomainWipeouts::Minimum));
        else if (name == L"static-max-solution-probability-variable")
            registered = solver.registerHeuristic(
                *new variables::SolutionProbability(
                    solver, intervals, quality, equivalence,
                    variables::SolutionProbability::Maximum, false));
        else if (name == L"dynamic-max-solution-probability-variable")
            registered = solver.registerHeuristic(
                *new variables::SolutionProbability(
                    solver, intervals, quality, equivalence,
                    variables::SolutionProbability::Maximum, true));
        else if (name == L"static-min-solution-probability-variable")
            registered = solver.registerHeuristic(
                *new variables::SolutionProbability(
                    solver, intervals, quality, equivalence,
                    variables::SolutionProbability::Minimum, false));
        else if (name == L"dynamic-min-solution-probability-variable")
            registered = solver.registerHeuristic(
                *new variables::SolutionProbability(
                    solver, intervals, quality, equivalence,
                    variables::SolutionProbability::Minimum, true));
        else if (name == L"lexical-value")
            registered = solver.registerHeuristic(
                *new values::Lexical(
                    solver, intervals, quality, equivalence, analysis));
        else if (name == L"random-value")
            registered = solver.registerHeuristic(
                *new values::Random(
                    solver, *g_randomizer, intervals, quality, equivalence,
                    analysis));
        else if (name == L"static-min-conflicts-value")
            registered = solver.registerHeuristic(
                *new values::Conflicts(
                    solver, intervals, quality, equivalence,
                    values::Conflicts::Minimum, false, analysis));
        else if (name == L"dynamic-min-conflicts-value")
            registered = solver.registerHeuristic(
                *new values::Conflicts(
                    solver, intervals, quality, equivalence,
                    values::Conflicts::Minimum, true, analysis));
        else if (name == L"static-max-conflicts-value")
            registered = solver.registerHeuristic(
                *new values::Conflicts(
                    solver, intervals, quality, equivalence,
                    values::Conflicts::Maximum, false, analysis));
        else if (name == L"dynamic-max-conflicts-value")
            registered = solver.registerHeuristic(
                *new values::Conflicts(
                    solver, intervals, quality, equivalence,
                    values::Conflicts::Maximum, true, analysis));
        else if (name == L"min-failures-value")
            registered = solver.registerHeuristic(
                *new values::Failures(
                    solver, intervals, quality, equivalence,
                    values::Failures::Minimum, analysis));
        else if (name == L"max-failures-value")
            registered = solver.registerHeuristic(
                *new values::Failures(
                    solver, intervals, quality, equivalence,
                    values::Failures::Maximum, analysis));
        else if (name == L"max-solution-probability-value")
            registered = solver.registerHeuristic(
                *new values::SolutionProbability(
                    solver, intervals, quality, equivalence,
                    values::SolutionProbability::Maximum, analysis));
        else if (name == L"min-solution-probability-value")
            registered = solver.registerHeuristic(
                *new values::SolutionProbability(
                    solver, intervals, quality, equivalence,
                    values::SolutionProbability::Minimum, analysis));
        else if (name == L"max-branching-value")
            registered = solver.registerHeuristic(
                *new values::Branching(
                    solver, intervals, quality, equivalence,
                    values::Branching::Maximum, analysis));
        else if (name == L"min-branching-value")
            registered = solver.registerHeuristic(
                *new values::Branching(
                    solver, intervals, quality, equivalence,
                    values::Branching::Minimum, analysis));
        else if (name == L"max-min-domain-value")
            registered = solver.registerHeuristic(
                *new values::MinDomain(
                    solver, intervals, quality, equivalence,
                    values::MinDomain::Maximum, analysis));
        else if (name == L"min-min-domain-value")
            registered = solver.registerHeuristic(
                *new values::MinDomain(
                    solver, intervals, quality, equivalence,
                    values::MinDomain::Minimum, analysis));
        else
        {
            // Problem specific heuristic?
            registered = registerProblemSpecificHeuristics(
                solver, name, intervals, quality, equivalence);
            if (!registered)
                ILOG(Warning, solver.problem().name() <<
                     L": unsupported heuristic: " << name);
        }

        if (!registered)
            ILOG(Warning, L"Error registering `" << name << L"'");
    }
}


void
unregisterHeuristics(csp::Solver& solver)
{
    for (size_t j = 0; j < solver.variableOrderingHeuristics(); j++)
        delete &solver.variableOrderingHeuristic(j);

    for (size_t j = 0; j < solver.valueOrderingHeuristics(); j++)
        delete &solver.valueOrderingHeuristic(j);
}


csp::Retraction*
createRetraction(
    csp::Problem& problem,
    CommonOptions& options)
{
    using namespace csp::retractions;

    csp::Retraction* retraction = 0;

    switch (options.m_retraction)
    {
        case RETRACTION_Chronological:
            retraction = new Chronological(problem);
            break;
        case RETRACTION_CBJ:
            retraction = new CBJ(problem);
            break;
        default:
          throw invalid_argument(
              string(__FUNCTION__) +
              "(): unknown retraction method");
    }

    return retraction;
}


csp::Filter*
createFilter(
    csp::Problem& problem,
    csp::Retraction& retraction,
    CommonOptions& options)
{
    using namespace csp::filters;

    csp::Filter* filter = 0;

    switch (options.m_filter)
    {
        case FILTER_Dummy:
            filter = new Dummy(problem, retraction);
            break;
        case FILTER_Propagate:
            filter = new Propagate(problem, retraction);
            break;
        case FILTER_BC:
            filter = new BC(problem, retraction);
            break;
        case FILTER_FP:
            filter = new FP(problem, retraction);
            break;
        case FILTER_AC1:
            filter = new AC1(problem, retraction);
            break;
        case FILTER_AC3:
            filter = new AC3(problem, retraction);
            break;
        case FILTER_AC3d:
            filter = new AC3d(problem, retraction);
            break;
        case FILTER_AC3x:
            filter = new AC3x(problem, retraction);
            break;
        case FILTER_AC8:
            filter = new AC8(problem, retraction);
            break;
        case FILTER_AC2000:
            filter = new AC2000(problem, retraction, options.m_ac2000Ratio);
            break;
        case FILTER_AC2001:
            filter = new AC2001(problem, retraction);
            break;
        default:
          throw invalid_argument(
              string(__FUNCTION__) +
              "(): unknown filter");
    }

    return filter;
}


csp::Branching*
createBranching(
    csp::Problem& problem,
    CommonOptions& options)
{
    using namespace csp::branchings;

    csp::Branching* branching = 0;

    switch (options.m_branching)
    {
        case BRANCHING_Test:
          branching = new Test(problem);
          break;
        case BRANCHING_Binary:
          branching = new Binary(problem);
          break;
        case BRANCHING_KWay:
          branching = new KWay(problem);
          break;
        case BRANCHING_LC:
          branching = new LC(problem);
          break;
        case BRANCHING_LCMC:
          branching = new LCMC(problem);
          break;
        case BRANCHING_NC:
          branching = new NC(problem);
          break;
        default:
          throw invalid_argument(
              string(__FUNCTION__) +
              "(): unknown branching method");
    }

    return branching;
}
