// Solver.cc -- Solve a problem with various algorithms.

/*
 * Copyright (C) 1997-1998,2003-2005 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Solver.cc,v 1.48 2007/03/07 15:05:48 tudor Exp $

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

#include "CommonMain.h"
#include "Print.h"
#include "Solver.h"
#include "Random.h"
#include "LastPathSelections.h"
#include "RefutationAnalyzer.h"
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


// Store the latest solution here, for the purpose of analyzing what
// comes after it in the search tree.
csp::Solution* s_lastSolution;
hash_map<const csp::Variable*, int> s_instantiationDepths;

// Store the solution found prior to the last solution here.  This is
// used when analyzing the mistakes occuring while moving upwards from
// a solution to the next in the search tree.
csp::Solution* s_oldLastSolution;
hash_map<const csp::Variable*, int> s_oldInstantiationDepths;


bool
weightDecayCallback(csp::Solver&, bool&)
{
    static int s_decayCounter = 0;
    s_decayCounter++;
    //wcout << ((s_decayCounter % 100) == 0) << endl;
    return ((s_decayCounter % 500) == 0);
}


static unsigned long
heapUsed()
{
#ifdef _WIN32
    char* endOfHeap = reinterpret_cast<char*>(malloc(1));
    free(endOfHeap);
#else
    char* endOfHeap = reinterpret_cast<char*>(sbrk(0));
#endif

    return (endOfHeap > g_options.m_beginningOfHeap) ?
        (endOfHeap - g_options.m_beginningOfHeap) :
        (g_options.m_beginningOfHeap - endOfHeap);
}


static unsigned long
stackUsed()
{
    char endOfStack;

    // We don't know exactly in what direction the stack grows...
    return (&endOfStack > g_options.m_beginningOfStack) ?
        (&endOfStack - g_options.m_beginningOfStack) :
        (g_options.m_beginningOfStack - &endOfStack);
}


// Keep track of the amount of memory used.
void
updateMemoryUsage()
{
    unsigned long heapUsage = heapUsed();
    unsigned long stackUsage = stackUsed();

    if (stackUsage > g_options.m_maxStackUsage)
        g_options.m_maxStackUsage = stackUsage;

    if (heapUsage > g_options.m_maxHeapUsage)
        g_options.m_maxHeapUsage = heapUsage;
}


/*
 * This function gets called every time a solution is found.  It
 * returns true if more solutions are required.
 */
bool
genericSolutionCallback(
    csp::Solver& solver,
    bool& countResources)
{
    const csp::Problem& problem = solver.problem();

    g_options.m_solution++;
    updateMemoryUsage();

    if (g_options.m_verify && !problem.isSolution())
    {
        wostringstream message;

        if (g_options.m_fancy)
            problem.printSolution(message);
        else
            problem.Problem::printSolution(message);

        message << endl << L"Invalid solution!";
        ILOG(Error, message.str());
        abort();
    }

    if (!g_options.m_quiet)
    {
        wostringstream message;

        message << L"Solution " << g_options.m_solution << L": ";

        if (g_options.m_fancy)
            problem.printSolution(message);
        else
            problem.Problem::printSolution(message);

        ILOG(Notice, message.str());
    }

    if (g_options.m_backdoor)
    {
        wostringstream message;
        message << L"  Backdoor "
                << L"(solution " << g_options.m_solution << L"): ";
        printBackdoor(message, solver);
        ILOG(Notice, message.str());
    }

    if (g_options.m_branchingAssignments)
    {
        wostringstream message;
        message << L"  Branching assignments "
                << L"(solution " << g_options.m_solution << L"): ";
        printBranchingAssignments(message, solver);
        ILOG(Notice, message.str());
    }

    if (g_options.m_heuristicMistakes)
    {
        wostringstream message;
        message << L"  Solution heuristic mistakes per depth "
                << L"(solution " << g_options.m_solution << L"):";
        printSolutionHeuristicMistakes(message, solver);
        ILOG(Notice, message.str());
    }

    if ((g_options.m_lastPathSelections) &&
        (g_options.m_solutionsRequested == CommonOptions::AllSolutions))
    {
        wostringstream message;
        message << L"  Leftovers per depth "
                << L"(WARNING: overlap w/ LPS possible!) "
                << L"(solution " << g_options.m_solution << L"): ";
        printLeftovers(message, solver);
        ILOG(Notice, message.str());
    }

    if (g_options.m_lastPathSelections)
    {
        wostringstream message;
        message << L"  Last path variable/value selections per depth "
                << L"(solution " << g_options.m_solution << L"): ";
        printLastPathSelections(message, solver);
        ILOG(Notice, message.str());
    }

    if (g_options.m_nodes)
    {
        wostringstream message;
        message << L"  Nodes per depth "
                << L"(solution " << g_options.m_solution << L"):";
        printNodes(message, solver);
        ILOG(Notice, message.str());
    }

    if (g_options.m_leaves)
    {
        wostringstream message;
        message << L"  Leaves per depth "
                << L"(solution " << g_options.m_solution << L"):";
        printLeaves(message, solver);
        ILOG(Notice, message.str());
    }

    if (g_options.m_refutationVariables)
    {
        wostringstream message;
        message << L"  Refutation variables for mistake points "
                << L"(solution " << g_options.m_solution << L"):";
        printRefutationVariables(message, solver);
        ILOG(Notice, message.str());
    }

    if (g_options.m_backtracks)
    {
        wostringstream message;
        message << L"  Backtracks per depth "
                << L"(solution " << g_options.m_solution << L"):";
        printBacktracks(message, solver);
        ILOG(Notice, message.str());
    }

    if (g_options.m_refutationAnalysis)
    {
        countResources = false;
        if (problemIsGoodForRefutationAnalysis(true))
        {
            // Save the latest and greatest solution.
            if (s_lastSolution)
            {
                delete s_oldLastSolution;
                s_oldInstantiationDepths.clear();

                s_oldLastSolution = s_lastSolution;
                s_oldInstantiationDepths = s_instantiationDepths;

                s_lastSolution = 0;
                s_instantiationDepths.clear();
            }

            vector<pair<const csp::Variable*, const csp::Value*> > assignments;
            csp::Problem& problem = solver.problem();
            csp::Problem::variable_iterator vi = problem.beginVariables();
            csp::Problem::variable_iterator vie = problem.endVariables();
            for (; vi != vie; ++vi)
            {
                const csp::Variable& variable = **vi;
                assignments.push_back(
                    pair<const csp::Variable*, const csp::Value*>(
                        &variable, &variable.value()));
                s_instantiationDepths.insert(
                    pair<const csp::Variable*, int>(
                        &variable, variable.instantiationDepth()));
            }
            s_lastSolution = new csp::Solution(assignments);

            currentSolutionAnalyzer(solver);
        }
        else
            ILOG(Warning,
                 L"Not searching for optimal refutations for "
                 L"underconstrained problem in overconstrained "
                 L"area, to save time");
    }

    if (g_options.m_solutionsDestinationStream)
        problem.saveSolution(*g_options.m_solutionsDestinationStream);

    // It is easier (although uglier) to implement this here.
    if (g_options.m_maxHeapUsage + g_options.m_maxStackUsage >
        g_options.m_kilobytes * 1024)
    {
        g_options.m_outOfMemory = true;
        return false;
    }

    return g_options.m_solution < g_options.m_solutionsRequested;
}


bool
genericCompletionCallback(
    csp::Solver& solver,
    bool& countResources)
{
    countResources = false;
    if (g_options.m_refutationAnalysis && (solver.solutions() > 0))
        printSolubleProblemRefutationAnalysisStatistics(solver);

    return true;
}


static void
activateFeatures(
    csp::Solver& solver,
    CommonOptions& options)
{
    solver.setStaticOptimismPercentage(
        options.m_staticOptimismPercentage);
    solver.setDynamicOptimismPercentage(
        options.m_dynamicOptimismPercentage);

    csp::BitFlags::Flags features = csp::Solver::NoFeatures;

    if (options.m_staticOptimismBucketing)
        features |= csp::Solver::StaticOptimismBucketing;
    if (options.m_dynamicOptimismBucketing)
        features |= csp::Solver::DynamicOptimismBucketing;
    if (options.m_greedySingletonInstantiation)
        features |= csp::Solver::GreedySingletonInstantiation;
    if (options.m_deactivateLooseConstraints)
        features |= csp::Solver::LooseConstraintsDeactivation;

    if (!solver.setFeatures(features))
    {
        ILOG(Error, L"Can't activate features");
        assert(0);
        abort();
    }
}


static void
activateStatistics(
    csp::Solver& solver,
    CommonOptions& options)
{
    csp::BitFlags::Flags statistics = csp::Solver::NoStatistics;

    if (options.m_averageUninstantiatedVariables)
        statistics |= csp::Solver::AverageUninstantiatedVariables;
    if (options.m_averageModifiedVariables)
        statistics |= csp::Solver::AverageModifiedVariables;
    if (options.m_averageDomainSize)
        statistics |= csp::Solver::AverageDomainSize;
    if (options.m_averageActiveConstraints)
        statistics |= csp::Solver::AverageActiveConstraints;
    if (options.m_averageVariableDegree)
        statistics |= csp::Solver::AverageVariableDegree;
    if (options.m_averageConstrainedness)
        statistics |= csp::Solver::AverageConstrainedness;
    if (options.m_averageConstraintDensity)
        statistics |= csp::Solver::AverageConstraintDensity;
    if (options.m_averageConstraintTightness)
        statistics |= csp::Solver::AverageConstraintTightness;
    if (options.m_averageLooseConstraints)
        statistics |= csp::Solver::AverageLooseConstraints;
    if (options.m_averageLeafDepth)
        statistics |= csp::Solver::AverageLeafDepth;
    if (options.m_nodes || options.m_backtracks)
        statistics |= csp::Solver::Nodes;
    if (options.m_leaves)
        statistics |= csp::Solver::Leaves;
    if (options.m_refutationVariables)
        statistics |= csp::Solver::RefutationVariables;
    if (options.m_extraPropagationStatistics)
        statistics |= csp::Solver::ExtraPropagationStatistics;
    if (options.m_variableSelectionCounters)
        statistics |= csp::Solver::VariableSelectionCounters;
    if (options.m_lastPathSelections)
        statistics |= csp::Solver::LastPathSelections;
    if (options.m_backdoor)
        statistics |= csp::Solver::Backdoor;
    if (options.m_branchingAssignments)
        statistics |= csp::Solver::BranchingAssignments;

    if (!solver.setStatistics(statistics))
    {
        ILOG(Error, L"Can't activate statistics");
        assert(0);
        abort();
    }
}


static long double
computeConstrainedness(csp::Solver& solver)
{
    csp::Problem& problem = solver.problem();
    csp::vlist_type variables;
    csp::Problem::variable_iterator vi = problem.beginVariables();
    for (; vi != problem.endVariables(); ++vi)
        variables.push_back(*vi);
    csp::Solver::ActiveVariablesSet avs;
    csp::Solver::ActiveConstraintsSet acs;
    solver.buildActiveSets(variables, avs, acs);
    return solver.constrainedness(avs, acs);
}


void
rapidRandomizedRestarts(
    CommonOptions& options,
    csp::Problem& problem,
    csp::Objective* objective,
    ulonglong& smallestRefutationNodes,
    int& smallestRefutationHeight,
    vector<csp::id_t>& smallestRefutationVariableIds)
{
    /// Try to refute this insoluble subtree several times and keep
    /// the best refutation.  We will use that as an initial lower
    /// bound instead of the actual refutation.  Starting with a
    /// better lower bound can save a lot of time.
    bool ra = options.m_refutationAnalysis;
    options.m_refutationAnalysis = false;
    CommonOptions tmp = options;
    tmp.m_timeLimit = csp::Solver::NoTimeLimit;
    tmp.m_heightLimit = csp::Solver::NoHeightLimit;
    if (options.m_raRrrNodeLimit)
        tmp.m_nodeLimit = smallestRefutationNodes;

    ILOG(Notice,
         L"Looking for a tighter upper bound (" <<
         tmp.m_raRapidRandomizedRestarts << L" failures allowed)...");

    size_t instance = 0;
    for (int useless = 0;
         useless < int(tmp.m_raRapidRandomizedRestarts);
         useless++, instance++)
    {
        extern wstring g_refutationInfo;

        // If we generate the search tree for the original problem,
        // generate also the search tree for the RRR refutations.
        if (g_options.m_searchTreeFileStem != L"")
            tmp.m_searchTreeFileStem =
                g_options.m_searchTreeFileStem +
                g_refutationInfo +
                L"-rrr" + longlong2wstring(instance);

        // If we generate the problem graph for the original problem,
        // generate also the problem graph for the RRR refutations.
        if (g_options.m_problemGraphFileStem != L"")
            tmp.m_problemGraphFileStem =
                g_options.m_problemGraphFileStem +
                g_refutationInfo +
                L"-rrr" + longlong2wstring(instance);
        
        SolverResult result;
        solver(tmp, false, problem, 0, 0, 0, objective, result);

        bool better =
            result.m_nodeLimitExceeded ?
            false : smallestRefutationNodes > result.m_nodes;
        if (better)
        {
            smallestRefutationNodes = result.m_nodes;
            smallestRefutationHeight = result.m_height;
            smallestRefutationVariableIds = result.m_refutationVariableIds;
            if (options.m_raRrrNodeLimit)
            {
                tmp.m_nodeLimit = smallestRefutationNodes;
                // If the node limit is not enforced, run exactly as
                // many instances as specified in
                // m_raRapidRandomizedRestarts, rather than continuing
                // until that number of instances were executed
                // without improvement.
                useless = -1;
            }
        }

        ILOG(Notice,
             L"Run " << instance + 1 <<
             L" (" << int(tmp.m_raRapidRandomizedRestarts) - useless - 1 <<
             L" left) nodes/height: " <<
             result.m_nodes << L"/" <<
             result.m_height <<
             (better ? L" *" : L"") <<
             (result.m_nodeLimitExceeded ?
              L" (node limit exceeded)" : L""));
    }

    ILOG(Notice,
         L"Minimum nodes/height: " <<
         smallestRefutationNodes << L"/" << smallestRefutationHeight);
    options.m_refutationAnalysis = ra;
}


/*
 * Solve the problem using the algorithms specified in the command
 * line.  Return the number of solutions found.
 *
 * This is called in 3 scenarios:
 *
 * - initial call to solve a problem, with options.m_refutationAnalysis
 * used to determine whether or not we require optimal refutation
 * analysis.
 * - as part of the rapid random restart sequence.
 * - as part of the refutation verification code.
 */
ulonglong
solver(
    CommonOptions& options,
    bool verbose,
    csp::Problem& problem,
    callback_type solutionCallback,
    callback_type evaluationCallback,
    callback_type completionCallback/*,*/
    /*callback_type weightDecayCallback*/,
    csp::Objective* objective,
    SolverResult& result)
{
    if (options.m_seed)
        g_randomizer->setSeed(options.m_seed);

    csp::Retraction& retraction =
        *createRetraction(problem, options);
    csp::Filter& filter =
        *createFilter(problem, retraction, options);
    csp::Branching& branching =
        *createBranching(problem, options);
    csp::Solver solver(
        problem, branching, filter, retraction, *g_randomizer);

    activateFeatures(solver, options);
    activateStatistics(solver, options);

    // When the fail-firstness analysis is on, we don't want the
    // filtration to enforce consistency at the beginning because if
    // non-AC filters are executed several times they may find more
    // stuff to throw out, causing the problem that will be fed to the
    // verification callback to be slightly different than the one for
    // which the analysis is perfomed.
    if (!filter.restoresGAC())
        solver.setConsistencyBeforeSearch(
            options.m_consistencyBeforeSearch);

    solver.setObjective(objective);
    solver.setSolutionCallback(solutionCallback);
    solver.setEvaluationCallback(evaluationCallback);
    solver.setCompletionCallback(completionCallback);
    //solver.setWeightDecayCallback(weightDecayCallback);

    solver.setTimeLimit(options.m_timeLimit);
    solver.setNodeLimit(options.m_nodeLimit);
    solver.setHeightLimit(options.m_heightLimit);

    if (options.m_problemGraphFileStem != L"")
        solver.scheduleProblemGraphGeneration(
            options.m_problemGraphFileStem,
            options.m_problemGraphGenerationDepth);
    if (options.m_searchTreeFileStem != L"")
        solver.scheduleSearchTreeGeneration(
            options.m_searchTreeFileStem,
            options.m_searchTreeGenerationDepth);

    registerHeuristics(options, solver);

    long double constrainedness = 1;
    
    if (options.m_constrainedness)
    {
        ILOG(Info, L"Computing constrainedness...");
        computeConstrainedness(solver);
    }

    options.m_solution = 0;
    options.m_outOfMemory = false;

    csp::Resources resources;
    result.m_timeLimitExceeded = false;
    result.m_nodeLimitExceeded = false;
    result.m_heightLimitExceeded = false;

    if (options.m_noProcessing)
    {
        if (verbose)
            ILOG(Info, L"No processing attempted");
    }
    else
    {
        if (options.m_consistencyOnly)
        {
            // Note: This is useful for trying out new filters on very
            // large problems, too large to search.
            if (verbose)
                ILOG(Info, L"Enforcing consistency...");
            csp::vlist_type variables;
            copy(problem.beginVariables(), problem.endVariables(),
                 back_inserter(variables));

            resources.start();
            problem.init();
            retraction.init();
            bool success = filter.init(variables);
            filter.done();
            retraction.done();
            problem.done();
            resources.stop();

            if (verbose)
                ILOG(Info,
                     (success ?
                      L"  Problem is consistent" :
                      L"  Problem is inconsistent"));
        }
        else
        {
            if (verbose)
                ILOG(Info, L"Searching...");

            ulonglong solutions = solver.search();
            resources = solver.resources();

            result.m_timeLimitExceeded = solver.timeLimitExceeded();
            result.m_nodeLimitExceeded = solver.nodeLimitExceeded();
            result.m_heightLimitExceeded = solver.heightLimitExceeded();

            if (solutions)
            {
                if (verbose)
                    ILOG(Info,
                         L"" << solutions << L" solution(s)" <<
                         (result.m_timeLimitExceeded ?
                          L" (timed out)" : L"") <<
                         (result.m_nodeLimitExceeded ?
                          L" (too many nodes)" : L"") <<
                         (result.m_heightLimitExceeded ?
                          L" (height limit exceeded)" : L""));
            }
            else
            {
                if (verbose)
                    ILOG(Info,
                         L"  No solutions" <<
                         (result.m_timeLimitExceeded ?
                          L" (timed out)" : L"") <<
                         (result.m_nodeLimitExceeded ?
                          L" (too many nodes)" : L"") <<
                         (result.m_heightLimitExceeded ?
                          L" (height limit exceeded)" : L""));

                if ((options.m_staticOptimismPercentage > 0) ||
                    (options.m_dynamicOptimismPercentage > 0))
                {
                    if (!options.m_secondSearchOff)
                    {
                        // Turn optimism off.
                        if (verbose)
                            ILOG(Info, L"Re-searching (optimism off)...");

                        solver.setStaticOptimismPercentage(0);
                        solver.setDynamicOptimismPercentage(0);

                        resources.resume();
                        if (solver.search() == 0)
                            if (verbose)
                                ILOG(Info,
                                     L"  No solutions" <<
                                     (result.m_timeLimitExceeded ?
                                      L" (timed out)" : L"") <<
                                     (result.m_nodeLimitExceeded ?
                                      L" (too many nodes)" : L"") <<
                                     (result.m_heightLimitExceeded ?
                                      L" (height limit exceeded)" : L""));
                        resources.stop();
                    }
                }

                if (verbose && options.m_refutationVariables)
                {
                    wostringstream message;
                    message << L"  Refutation variables:";
                    printRefutationVariables(message, solver);
                    ILOG(Notice, message.str());
                }

                if (options.m_refutationAnalysis)
                {
                    if (!result.m_timeLimitExceeded &&
                        !result.m_nodeLimitExceeded &&
                        !result.m_heightLimitExceeded)
                    {
                        if (problemIsGoodForRefutationAnalysis(false))
                            insolubleProblemAnalyzer(solver);
                        else
                        {
                            if (verbose)
                                ILOG(Warning,
                                     L"Not performing fail-firstness analysis "
                                     L"for overconstrained problem in "
                                     L"underconstrained area, to save time");
                        }
                    }
                    else
                    {
                        if (verbose)
                            ILOG(Error,
                                 L"Search exceeded time/node/height limits, "
                                 L"solubility unknown!" << endl <<
                                 L"Can't perform refutation analysis");
                    }
                }
            }

            result.m_ccks = solver.problem().totalCCKS();
            result.m_nodes = solver.totalNodes();
            result.m_height = solver.maximumSearchDepth() + 1;
            result.m_resources = solver.resources();

            solver.setStaticOptimismPercentage(
                options.m_staticOptimismPercentage);
            solver.setDynamicOptimismPercentage(
                options.m_dynamicOptimismPercentage);

            if (options.m_refutationAnalysis)
            {
                delete s_oldLastSolution;
                delete s_lastSolution;
                // These are statics, and sometimes we run things in a
                // loop (for instance for random problems), and we
                // want don't want these variables pointing to
                // deallocated data.
                s_oldLastSolution = 0;
                s_lastSolution = 0;
            }
        }
    }

    ulonglong nSolutions = solver.solutions();

    if (options.m_refutationVariables)
    {
        // We compute it here and return as part of results in case we
        // need it for printing the refutation variables during the
        // refutation verification stage.
        getMistakeRefutationVariableIds(
            false, solver.mistakePointRefutationVariables(0), 0,
            result.m_refutationVariableIds);
    }

    if (verbose)
    {
        wostringstream message;
        message << problem;
        printAlgorithm(message, branching, filter);
        printSolver(message, solver, resources);
        printBranching(message, branching);

        if (options.m_constrainedness)
            message << L"Constrainedness (Kappa): " << constrainedness << endl;

        if (options.m_refutationAnalysis)
            printRefutationAnalysis(message, options);

        message << filter << retraction;
        message << L"Solutions found: " << nSolutions;
        if (result.m_timeLimitExceeded)
            message << L" (timed out)";
        if (result.m_nodeLimitExceeded)
            message << L" (too many nodes)";
        if (result.m_heightLimitExceeded)
            message << L" (height limit exceeded)";
        if (options.m_outOfMemory)
            message << L" (memory limit exceeded)";
        if (options.m_solution >= options.m_solutionsRequested)
            message << L" (solutions limit reached)";
        message << endl;

        printUnitPerSecond(
            message,
            L"Constraint checks",
            solver.problem().totalCCKS(),
            resources.totalTime());
        message << endl;

        hash_map<size_t, ulonglong> dummy;
        printUnitPerSecond(
            message,
            L"Constraint propagations",
            solver.problem().totalPropagations(dummy),
            resources.totalTime());
        message << endl;

        printMemoryUsage(message);
        message << endl;

        message << resources;
        ILOG(Info, message.str());
    }

    if (options.m_beep && resources.totalTime().tv_sec >= options.m_beep)
        wcout << L"\x07" << flush;

    unregisterHeuristics(solver);

    delete &retraction;
    delete &filter;
    delete &branching;

    refutationAnalyzerDeallocateStatics();

    return nSolutions;
}
