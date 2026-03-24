// CommonOptions.cc -- Implementation of the common command line options.

/*
 * Copyright (C) 1999-2005 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: CommonOptions.cc,v 1.26 2009/05/06 05:33:52 tudor Exp $

// Always first header, it may be precompiled.
#include <mycsp.h>

#include <stdexcept>
#include <cassert>
#include <cstdlib>
#include "getopt.h"

#ifndef _MSC_VER
#ifdef CSP_HAVE_UNISTD_H
#include <unistd.h>
#endif
#endif // !_MSC_VER


#include "Conversions.h"
#include "CommonOptions.h"


CommonOptions::CommonOptions() :
    m_seed(0),
    m_beep(0),
    m_quiet(false),
    m_staticOptimismPercentage(0),
    m_dynamicOptimismPercentage(0),
    m_staticOptimismBucketing(false),
    m_dynamicOptimismBucketing(false),
    m_secondSearchOff(false),
    m_greedySingletonInstantiation(false),
    m_deactivateLooseConstraints(false),
    m_averageUninstantiatedVariables(false),
    m_averageModifiedVariables(false),
    m_averageDomainSize(false),
    m_averageActiveConstraints(false),
    m_averageVariableDegree(false),
    m_constrainedness(false),
    m_averageConstrainedness(false),
    m_averageConstraintDensity(false),
    m_averageConstraintTightness(false),
    m_averageLooseConstraints(false),
    m_averageLeafDepth(false),
    m_nodes(false),
    m_leaves(false),
    m_refutationVariables(false),
    m_extraPropagationStatistics(false),
    m_variableSelectionCounters(false),
    m_lastPathSelections(false),
    m_backdoor(false),
    m_backtracks(false),
    m_branchingAssignments(false),
    m_heuristicMistakes(false),
    m_consistencyOnly(false),
    m_noProcessing(false),
    m_useIndentation(false),
    m_fancy(false),
    m_verify(false),
    m_problemGraphFileStem(L""),
    m_problemGraphGenerationDepth(0),
    m_searchTreeFileStem(L""),
    m_searchTreeGenerationDepth(0),
    m_solution(0),
    m_solutionsRequested(1),
    m_timeLimit(csp::Solver::NoTimeLimit),
    m_nodeLimit(csp::Solver::NoNodeLimit),
    m_heightLimit(csp::Solver::NoHeightLimit),
    m_refutationAnalysis(false),
    m_raTimeLimit(csp::Solver::NoTimeLimit),
    m_raDepthLimit(INT_MAX),
    m_raFlexibility(-1),
    m_raNodeLimit(ULONGLONG_MAX),
    m_raLookAheadLevel(2),
    m_raIterativeDeepening(true),
    m_raRapidRandomizedRestarts(0),
    m_raRefutationsLimit(ULONGLONG_MAX),
    m_raRefutationSizeGoal(1),
    m_raInitialReduction(0),
    m_raReduction(0),
    m_raProgressReportingDepthLimit(1),
    m_raLowerBoundLookAheadLevel(3),
    m_raDynamicUpperBoundThreshold(SIZE_T_MAX),
    m_raRestrictedOptimalRefutations(false),
    m_raRandomlyRestrictedOptimalRefutations(false),
    m_raOptimalRefutationCaching(false),
    m_raOptimismPercentage(0),
    m_consistencyBeforeSearch(true),
    m_kilobytes(LONG_MAX),
    m_outOfMemory(false),
    m_ac2000Ratio(.2),
    m_beginningOfStack(0),
    m_beginningOfHeap(0),
    m_maxHeapUsage(0),
    m_maxStackUsage(0),
    m_systemPRNG(false),
    m_problemSourceFileStem(L""),
    m_problemDestinationFileStem(L""),
    m_solutionsSourceFileStem(L""),
    m_solutionsDestinationFileStem(L""),
    m_solutionsDestinationStream(0),
    m_branching(BRANCHING_Binary),
    m_filter(FILTER_Propagate),
    m_retraction(RETRACTION_Chronological),
    m_raRrrNodeLimit(true),
    m_predefinedHeuristics(false)
{
}


CommonOptions::CommonOptions(const CommonOptions& options)
{
    *this = options;

    // Reset some of the fields.
    m_solution = 0;

    m_beginningOfStack = 0;
    m_beginningOfHeap = 0;
    m_maxHeapUsage = 0;
    m_maxStackUsage = 0;

    m_problemGraphFileStem = L"";
    m_problemGraphGenerationDepth = 0;
    m_searchTreeFileStem = L"";
    m_searchTreeGenerationDepth = 0;
    m_problemSourceFileStem = L"";
    m_problemDestinationFileStem = L"";
    m_solutionsSourceFileStem = L"";
    m_solutionsDestinationFileStem = L"";
    m_solutionsDestinationStream = 0;
}


void
CommonOptions::addBranching(const char* name)
{
    if (strcmp(name, "test") == 0) m_branching = BRANCHING_Test;
    else if (strcmp(name, "k-way") == 0) m_branching = BRANCHING_KWay;
    else if (strcmp(name, "lc") == 0) m_branching = BRANCHING_LC;
    else if (strcmp(name, "lc-mc") == 0) m_branching = BRANCHING_LCMC;
    else if (strcmp(name, "binary") == 0) m_branching = BRANCHING_Binary;
    else if (strcmp(name, "nc") == 0) m_branching = BRANCHING_NC;
    else
    {
        CSP_LOG(L"main", Error,
                L"Invalid branching method: " <<
                string2wstring(name));
        abort();
    }
}


void
CommonOptions::addFilter(const char* name)
{
    if (strcmp(optarg, "dummy") == 0) m_filter = FILTER_Dummy;
    else if (strcmp(optarg, "ac1") == 0) m_filter = FILTER_AC1;
    else if (strcmp(optarg, "ac3") == 0) m_filter = FILTER_AC3;
    else if (strcmp(optarg, "ac3d") == 0) m_filter = FILTER_AC3d;
    else if (strcmp(optarg, "ac3x") == 0) m_filter = FILTER_AC3x;
    else if (strcmp(optarg, "ac8") == 0) m_filter = FILTER_AC8;
    else if (strcmp(optarg, "ac2000") == 0) m_filter = FILTER_AC2000;
    else if (strcmp(optarg, "ac2001") == 0) m_filter = FILTER_AC2001;
    else if (strcmp(optarg, "bc") == 0) m_filter = FILTER_BC;
    else if (strcmp(optarg, "bm") == 0) m_filter = FILTER_BM;
    else if (strcmp(optarg, "fp") == 0) m_filter = FILTER_FP;
    else if (strcmp(optarg, "propagate") == 0) m_filter = FILTER_Propagate;
    else
    {
        CSP_LOG(L"main", Error,
                L"Invalid filter: " <<
                string2wstring(name));
        abort();
    }
}


void
CommonOptions::addHeuristic(
    const std::wstring& name,
    const double quality,
    const double equivalence,
    const std::vector<std::pair<double, double> > intervals,
    const bool analysis)
{
    Heuristic heuristic;
    heuristic.m_name = name;
    heuristic.m_quality = quality;
    heuristic.m_equivalence = equivalence;
    heuristic.m_intervals = intervals;
    heuristic.m_analysis = analysis;
    m_heuristics.push_back(heuristic);
}


void
CommonOptions::raAddIstHeuristic(
    const std::wstring& name,
    const double quality,
    const double equivalence,
    const std::vector<std::pair<double, double> > intervals)
{
    Heuristic heuristic;
    heuristic.m_name = name;
    heuristic.m_quality = quality;
    heuristic.m_equivalence = equivalence;
    heuristic.m_intervals = intervals;
    m_raIstHeuristics.push_back(heuristic);
}


void
CommonOptions::raAddRrrHeuristic(
    const std::wstring& name,
    const double quality,
    const double equivalence,
    const std::vector<std::pair<double, double> > intervals)
{
    Heuristic heuristic;
    heuristic.m_name = name;
    heuristic.m_quality = quality;
    heuristic.m_equivalence = equivalence;
    heuristic.m_intervals = intervals;
    m_raRrrHeuristics.push_back(heuristic);
}


void
CommonOptions::raAddHeuristic(
    const std::wstring& name,
    const double quality,
    const double equivalence,
    const std::vector<std::pair<double, double> > intervals)
{
    Heuristic heuristic;
    heuristic.m_name = name;
    heuristic.m_quality = quality;
    heuristic.m_equivalence = equivalence;
    heuristic.m_intervals = intervals;
    m_raHeuristics.push_back(heuristic);
}
