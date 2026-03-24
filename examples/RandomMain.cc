// RandomMain.cc -- A command-line interface to the Random problem generator.

/*
 * Copyright (C) 1997-1999,2003-2005 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: RandomMain.cc,v 1.146 2006/10/19 17:22:05 tudor Exp $

// Always first header, it may be precompiled.
#include <mycsp.h>

#ifndef _MSC_VER
#ifdef CSP_HAVE_UNISTD_H
#include <unistd.h>
#endif
#endif // !_MSC_VER

#include <climits>
#include <cfloat>
#include <cerrno>
#include <sys/stat.h>
#include <sys/types.h>
#include <iostream>
#include <stdexcept>
#include "getopt.h"

#include "Conversions.h"
#include "CommonMain.h"
#include "Solver.h"
#include "Print.h"
#include "Random.h"
#include "RefutationAnalyzer.h"


#ifdef _MSC_VER
#include <direct.h>
#define sys_mkdir(directory, mode) _mkdir(directory)
#else // !_MSC_VER
#define sys_mkdir(directory, mode) mkdir(directory, 0755)
#endif // !_MSC_VER


#define ILOG(level, message) CSP_LOG(L"Random", level, message)
#define EXCESS_RUNS_FACTOR 10


using namespace std;


enum
{
    COMMON_CSP_DEFINES,
    CSP_MODEL,
    CSP_FLAWED,
    CSP_NON_STANDARD_DENSITY,
    CSP_FAKE_OVERCONSTRAINED,
    CSP_RUNS,
    CSP_IDENSITY,
    CSP_FDENSITY,
    CSP_DSTEP,
    CSP_ITIGHTNESS,
    CSP_FTIGHTNESS,
    CSP_TSTEP,
    CSP_WEAK_SPOTS,
    CSP_WEAK_SPOT_C,
    CSP_SAME_INSTANCE,
    CSP_MIN_ACCEPTABLE,
    CSP_MAX_ACCEPTABLE,
    CSP_LOOK_AHEAD,
    CSP_VALID_ONLY,
    CSP_DISTRIBUTION,
    CSP_CROSSOVER_POINT,
};


const wchar_t* g_help =
COMMON_HELP \
L"  --runs=N                the number of times the problem should be\n"
L"                          executed (1); see also --same-instance.\n"
L"  -v, --variables=N       the problem's number of variables (4).\n"
L"  -L, --loop              loop, trying to find hard problems.\n"
L"  -S, --domain-size=S     the problem's domain size (2).\n"
L"  --weak-spots=WS         create `ws' weak spots in the problem (0).\n"
L"  --weak-spot-c=C         `c' constraints per variable in weak spots (0).\n"
L"  --same-instance         use the same instance for all runs; see --runs.\n"
L"  --model                 the random number generator model [A|B|C|D] (B)\n"
L"                          (see 'Random Constraint Satisfaction: Flaws and\n"
L"                          Structure' by Ian P. Gent, Ewan MacIntyre,\n"
L"                          Patrick Prosser, Barbara Smith and Toby Walsh).\n"
L"  --flawed                generate flawed random problems\n"
L"                          (see the same paper as for `--model').\n"
L"  --non-standard-density  use a non standard definition of density, i.e.\n"
L"                          the one that always generats connected graphs.\n"
L"  -D, --density=D         the problem's density (0.5).\n"
L"  -T, --tightness=T       the problem's tightness (0.5).\n"
L"\n The following options are valid only if the --loop (or -l) command line\n"
L" switch is given.  Note that you can select a fixed density or tightness\n"
L" by using --density/--tightness instead, or by using equal initial/final\n"
L" values.\n\n"
L"  --initial-density=ID    start at density `id' (0.1).\n"
L"  --final-density=FD      stop at density `fd' (0.9).\n"
L"  --density-step=DS       the density step to `ds' (0.1).\n"
L"  --initial-tightness=IT  start at tightness `id' (0.1).\n"
L"  --final-tightness=FT    stop at tightness `fd' (0.9).\n"
L"  --tightness-step=TS     set the tightness step to `ts' (0.1).\n"
L"  --min-acceptable=MA     minimum acceptable weight in [0-1] (0).\n"
L"  --max-acceptable=MA     maximum acceptable weight in [0-1] (1).\n"
L"  --look-ahead            look at the problem's achievable weight (false).\n"
L"  --valid-only            accept only valid solutions.\n"
L"  --distribution          output statistics about solution distribution.\n"
L"  --fake-overconstrained  fake search in overconstrained problems\n"
L"                          (useful when studying optimism).\n"
L"  --crossover-point=CP    enforce a phase transition at the crossover\n"
L"                          point specified here (this must be in the\n"
L"                          phase transition area.\n";


struct option long_options[] =
{
    COMMON_LONG_OPTIONS
    { "runs", 1, 0, CSP_RUNS },
    { "variables", 1, 0, 'v' },
    { "domain-size", 1, 0, 'S' },
    { "density", 1, 0, 'D' },
    { "tightness", 1, 0, 'T' },
    { "loop", 0, 0, 'L' },
    { "initial-density", 1, 0, CSP_IDENSITY },
    { "final-density", 1, 0, CSP_FDENSITY },
    { "density-step", 1, 0, CSP_DSTEP },
    { "initial-tightness", 1, 0, CSP_ITIGHTNESS },
    { "final-tightness", 1, 0, CSP_FTIGHTNESS },
    { "tightness-step", 1, 0, CSP_TSTEP },
    { "weak-spots", 1, 0, CSP_WEAK_SPOTS },
    { "weak-spot-c", 1, 0, CSP_WEAK_SPOT_C },
    { "same-instance", 0, 0, CSP_SAME_INSTANCE },
    { "min-acceptable", 1, 0, CSP_MIN_ACCEPTABLE },
    { "max-acceptable", 1, 0, CSP_MAX_ACCEPTABLE },
    { "look-ahead", 0, 0, CSP_LOOK_AHEAD },
    { "valid-only", 0, 0, CSP_VALID_ONLY },
    { "distribution", 0, 0, CSP_DISTRIBUTION },
    { "model", 1, 0, CSP_MODEL },
    { "flawed", 0, 0, CSP_FLAWED },
    { "non-standard-density", 0, 0, CSP_NON_STANDARD_DENSITY },
    { "fake-overconstrained", 0, 0, CSP_FAKE_OVERCONSTRAINED },
    { "crossover-point", 1, 0, CSP_CROSSOVER_POINT },
    { 0, 0, 0, '\0' },
};


// Loop in order to find hard problems.
static bool s_loop = false;

// Run each problem `r' times.
static unsigned s_runs = 1;

// If true, use the same problem instance for all the runs.
static bool s_sameInstance = false;

// The type of random number generator to use (see Random.h).
static wstring s_model = L"B";

// `true' if we should generate flawed problems (see Random.h).
static bool s_flawed = false;

// `true' if we should use a non-standard definition of density
// (i.e. the one that always generates connected graphs).
static bool s_nonStandardDensity = false;

// Once the loop enters the overconstrained area, skip search, but provide
// valid (albeit bogus) output data.  That's in case we don't care to spend
// the time and search those problems w/o solutions (for instance when we
// study optimism).
static bool s_fakeOverconstrained = false;

// Enforce the phase transition at this point (density or tightness),
// if between 0 and 1.  This is useful only when running the same
// experiment on several computers, for instance in a cluster, and
// expect to be able to later on merge the results.  Merging can only
// be done if the phase transition happens at the exact same point in
// all the experiments.  The crossover point must be precomputed in a
// separate experiment.
static double s_crossoverPoint = -1;

// `true' if the problem that has just been generated is in the
// underconstrained area, `false' otherwise.  Irrelevant when
// crossoverPoint is not in the [0,1] range.
static bool s_underconstrained = true;

// The number of weak spots in random problems.
static size_t s_weakSpots = 0;

// The number of constraints in weak spots in random problems.
static size_t s_weakSpotConstraints = 0;

/* The minimum and maximum acceptable solution Weight (scaled to
   [0-1]).  */
static double s_minAcceptableScaledWeight = 0;
static double s_maxAcceptableScaledWeight = 100;

// Use weight search.  Activated by `--m*-acceptable'.
static bool s_weightSearch = false;

// Minimum and maximum weights so far (for various solutions).
static double s_minScaledWeightSoFar = DBL_MAX;
static double s_maxScaledWeightSoFar = 0;

/* How many solutions we found in the same interval, that is, without
   enlarging it.  */
static int s_timesInSameInterval = 0;

// The number of valid solutions found so far.
static size_t s_validSolutions = 0;

// Look at the problem's achievable weight.
static bool s_lookAhead = false;

// Accept only valid solutions.
static bool s_validOnly = false;

/* These are used when computing solution distribution statistics.
   Note that we base everything on percents (0-100 = 101).  */
static bool s_distribution = false;
static const int s_granularity = 10000;
static vector<double> s_distributionData;
static int s_distributionCells = s_granularity + 1;

/* Keep a global pointer to the `acceptable-weight-value' heuristic in
   order to control its `ignored' flag and destroy it upon exit.  */
static Random::AcceptableWeight* s_acceptableWeightHeuristic;


void
initializeObjectiveState()
{
}


void
restoreObjectiveState(csp::Objective* /*objective*/)
{
}


void
saveObjectiveState(csp::Objective* /*objective*/)
{
}


bool
registerProblemSpecificHeuristics(
    csp::Solver& solver,
    const wstring& name,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence)
{
    if (name == L"acceptable-weight-value")
    {
        s_acceptableWeightHeuristic =
            new Random::AcceptableWeight(
                solver, intervals, quality, equivalence);
        solver.registerHeuristic(*s_acceptableWeightHeuristic);
        return true;
    }

    return false;
}


bool
randomSolutionCallback(
    csp::Solver& solver,
    bool& countResources)
{
    void updateMemoryUsage();
    const csp::Problem& problem = solver.problem();

    if (g_options.m_verify && !problem.isSolution())
    {
        wostringstream message;

        if (g_options.m_fancy)
            problem.printSolution(message);
        else
            problem.Problem::printSolution(message);

        message << L"Invalid solution!";
        ILOG(Error, message.str());
        abort();
    }

    g_options.m_solution++;
    updateMemoryUsage();

    const Random::Problem& randomProblem =
        static_cast<const Random::Problem&>(problem);
    double weight = randomProblem.weight();
    double minWeight = randomProblem.minWeight();
    double maxWeight = randomProblem.maxWeight();
    double scaledWeight = (weight - minWeight) / (maxWeight - minWeight);

    if (s_distribution)
        s_distributionData[int(scaledWeight * s_granularity)]++;

    bool changed = false;
    if (scaledWeight < s_minScaledWeightSoFar)
    {
        s_minScaledWeightSoFar = scaledWeight;
        changed = true;
    }

    if (scaledWeight > s_maxScaledWeightSoFar)
    {
        s_maxScaledWeightSoFar = scaledWeight;
        changed = true;
    }

    if (!s_validOnly &&
        !g_options.m_quiet &&
        (changed || (g_options.m_solution % 10000) == 0))
    {
        wostringstream message;
        message << L"Solution " << g_options.m_solution
                << L": weight=" << weight
                << L" (" << scaledWeight << L"%)"
                << L" [" << s_minScaledWeightSoFar << L"%-"
                << s_maxScaledWeightSoFar << L"%]";
        if (changed)
            message << L" *";
        message << endl;
        ILOG(Info, message.str());
    }

    if (changed && s_acceptableWeightHeuristic)
    {
        ILOG(Debug, L"Ok, the interval has changed.");
        s_timesInSameInterval = 0;
        s_acceptableWeightHeuristic->setIgnoredFlag(false);
    }
    else
        s_timesInSameInterval++;

    if ((weight >= randomProblem.minAcceptableWeight()) &&
        (weight <= randomProblem.maxAcceptableWeight()))
    {
        s_validSolutions++;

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
            message << L"  Branching variables "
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
                currentSolutionAnalyzer(solver);
            else
                ILOG(Warning,
                     L"Not performing fail-firstness analysis for "
                     L"underconstrained problem in overconstrained "
                     L"area, to save time");
        }

        if (g_options.m_solutionsDestinationStream)
            randomProblem.saveSolution(
                *g_options.m_solutionsDestinationStream);
    }
    else
        if (s_validOnly && s_acceptableWeightHeuristic &&
            (s_timesInSameInterval > 500))
        {
            // acceptableWeightHeuristic->setIgnoredFlag(true);
            // ILOG(Debug, L"The interval remains unchanged - heuristic off.");
        }

    // It is easier (although uglier) to implement this here.
    if (g_options.m_maxHeapUsage + g_options.m_maxStackUsage >
        g_options.m_kilobytes * 1024)
    {
        g_options.m_outOfMemory = true;
        return false;
    }

    return s_validOnly ?
        s_validSolutions < g_options.m_solutionsRequested :
        g_options.m_solution < g_options.m_solutionsRequested;
}


bool
randomEvaluationCallback(csp::Solver& solver, bool&)
{
    const Random::Problem& randomProblem =
        static_cast<const Random::Problem&>(solver.problem());

    double weight = randomProblem.currentWeight();
    double minAchievableWeight = weight + randomProblem.minFutureWeight();
    double maxAchievableWeight = weight + randomProblem.maxFutureWeight();

    if (minAchievableWeight > randomProblem.maxAcceptableWeight() ||
        maxAchievableWeight < randomProblem.minAcceptableWeight())
        return false;

    return true;
}


bool
problemIsGoodForRefutationAnalysis(bool hasSolutions)
{
    if (s_crossoverPoint < 0 || 1 < s_crossoverPoint)
        return true;

    return !(s_underconstrained ^ hasSolutions);
}


csp::Problem*
clone(const csp::Problem& problem)
{
    return new Random::Problem(
        dynamic_cast<const Random::Problem&>(problem));
}


int
main(int argc, char* argv[])
{
    char stackMarker;

    int c;
    size_t nVariables = 4;
    size_t domainSize = 2;
    double density = 0.5;
    double tightness = 0.5;

    double iDensity = 0.1;
    double fDensity = 0.9;
    double dStep = 0.1;

    double iTightness = 0.1;
    double fTightness = 0.9;
    double tStep = 0.1;

    bool densityGiven = false;
    bool iDensityGiven = false;
    bool fDensityGiven = false;
    bool dStepGiven = false;

    bool tightnessGiven = false;
    bool iTightnessGiven = false;
    bool fTightnessGiven = false;
    bool tStepGiven = false;

    bool fakeOverconstrainedGiven = false;

    bool weakSpotsGiven = false;
    bool weakSpotConstraintsGiven = false;

    bool domainSizeGiven = false;
    unsigned int* seeds = 0;


#ifdef _WIN32
    g_options.m_beginningOfHeap = reinterpret_cast<char*>(malloc(1));
    free(g_options.m_beginningOfHeap);
#else
    g_options.m_beginningOfHeap = reinterpret_cast<char*>(sbrk(0));
#endif

    g_options.m_beginningOfStack = &stackMarker;

    g_program = string2wstring(argv[0]);

    // This will enable the logging in the CSP library.
    csp::Log xmlLog(g_program);
    csp::Log::registerPattern(L"XmlTest");
    configureLogging();

#ifdef _WIN32
    int processId = static_cast<int>(GetCurrentProcessId());
#else
    int processId = static_cast<int>(getpid());
#endif

    ILOG(Info,
         L"Random Problem Solver, " <<
         csp::Product() << L" " << csp::Version() <<
         L" [PID=" << processId << L"]");

    while ((c = getopt_long(argc, argv, COMMON_GETOPT_STRING"v:ls::S:D:T:",
                            long_options, 0)) != -1)
        switch (c)
        {
            COMMON_OPTIONS_CODE;

            case 'v':
                nVariables = arg2ul(L"Invalid number of variables");
                break;

            case CSP_RUNS:
                // Run each problem several times with the same parameters.
                s_runs = arg2ul(L"Invalid number of runs");
                break;

            case 'L':
                s_loop = true;

                if (g_options.m_problemSourceFileStem != L"")
                {
                    g_options.m_problemSourceFileStem = L"";
                    ILOG(Warning, L"--load-problem switch disabled");
                }

                break;

            case 'S':
                // The Random problem's domain size.
                domainSize = arg2ul(L"Invalid domain size");
                domainSizeGiven = true;
                break;

            case CSP_MODEL:
                s_model = string2wstring(optarg);
                break;

            case CSP_FLAWED:
                s_flawed = true;
                break;

            case CSP_NON_STANDARD_DENSITY:
                s_nonStandardDensity = true;
                break;

            case CSP_FAKE_OVERCONSTRAINED:
                s_fakeOverconstrained = true;
                fakeOverconstrainedGiven = true;
                break;

            case 'D':
                // The Random problem's density.
                density = arg2d(L"invalid density");
                densityGiven = true;
                break;

            case 'T':
                // The Random problem's tightness.
                tightness = arg2d(L"invalid tightness");
                tightnessGiven = true;
                break;

            case CSP_IDENSITY:
                iDensity = arg2d(L"invalid initial density");

                if (iDensity < 0 || 1 < iDensity)
                {
                    ILOG(Error, L"Invalid initial density: " << iDensity);
                    return 13;
                }

                iDensityGiven = true;
                break;

            case CSP_FDENSITY:
                fDensity = arg2d(L"invalid final density");

                if (fDensity < 0 || 1 < fDensity)
                {
                    ILOG(Error, L"Invalid final density: " << fDensity);
                    return 13;
                }

                fDensityGiven = true;
                break;

            case CSP_DSTEP:
                dStep = arg2d(L"invalid density step");

                if (dStep <= 0 || 1 < dStep)
                {
                    ILOG(Error, L"Invalid density step: " << dStep);
                    return 13;
                }

                dStepGiven = true;
                break;

            case CSP_ITIGHTNESS:
                iTightness = arg2d(L"invalid initial tightness");

                if (iTightness < 0 || 1 <= iTightness)
                {
                    ILOG(Error, L"Invalid initial tightness: " << iTightness);
                    return 13;
                }

                iTightnessGiven = true;
                break;

            case CSP_FTIGHTNESS:
                fTightness = arg2d(L"invalid final tightness");

                if (fTightness < 0 || 1 <= fTightness)
                {
                    ILOG(Error, L"Invalid final tightness: " << fTightness);
                    return 13;
                }

                fTightnessGiven = true;
                break;

            case CSP_TSTEP:
                tStep = arg2d(L"invalid tightness step");

                if (tStep <= 0 || 1 < tStep)
                {
                    ILOG(Error, L"Invalid tightness step: " << tStep);
                    return 13;
                }

                tStepGiven = true;
                break;

            case CSP_WEAK_SPOTS:
                s_weakSpots = arg2ul(L"Invalid number of weak spots");
                weakSpotsGiven = true;
                break;

            case CSP_WEAK_SPOT_C:
                s_weakSpotConstraints =
                    arg2ul(L"Invalid number of weak spot constraints");
                weakSpotConstraintsGiven = true;
                break;

            case CSP_SAME_INSTANCE:
                s_sameInstance = true;
                break;

            case CSP_MIN_ACCEPTABLE:
                s_minAcceptableScaledWeight =
                    arg2d(L"invalid minimum acceptable scaled weight");
                if (s_minAcceptableScaledWeight < 0 ||
                    s_minAcceptableScaledWeight > 1)
                {
                    ILOG(Warning,
                         L"Invalid minimum acceptable scaled weight," <<
                         L" set to 0");
                    s_minAcceptableScaledWeight = 0;
                }
                s_weightSearch = true;
                break;

            case CSP_MAX_ACCEPTABLE:
                s_maxAcceptableScaledWeight =
                    arg2d(L"invalid maximum acceptable scaled weight");
                if (s_maxAcceptableScaledWeight < 0 ||
                    s_maxAcceptableScaledWeight > 1)
                {
                    ILOG(Warning,
                         L"invalid maximum acceptable scaled weight," <<
                         L" set to 1");
                    s_maxAcceptableScaledWeight = 1;
                }
                s_weightSearch = true;
                break;

            case CSP_LOOK_AHEAD:
                s_lookAhead = true;
                break;

            case CSP_VALID_ONLY:
                s_validOnly = true;
                break;

            case CSP_DISTRIBUTION:
                s_distribution = true;
                break;

          case CSP_CROSSOVER_POINT:
                s_crossoverPoint = arg2d(L"invalid crossover point");

                if (s_crossoverPoint < 0 || 1 < s_crossoverPoint)
                {
                    ILOG(Error,
                         L"Invalid crossover point: " << s_crossoverPoint);
                    return 13;
                }

                break;

            case '?':
                usage();
                return 13;

            default:
                printUnknownCharacterError(c);
                return 13;
        }

    // I guess the order of the flags is what decides this...  See above.
    if (g_options.m_problemSourceFileStem != L"" && s_loop)
    {
        s_loop = false;
        ILOG(Warning, L"--loop switch disabled");
    }

    csp::Randomizer randomizer(g_options.m_systemPRNG);
    g_randomizer = &randomizer;
    g_randomizer->setSeed(g_seed);
    ILOG(Info, L"RNG Seed: " << g_seed);
    ILOG(Info, L"Engine Seed: " << g_options.m_seed);

    csp::Log::setIndentationState(g_options.m_useIndentation);

    switch (sanityChecks(argc, argv))
    {
        case -1: return 0;
        case 1: return 13;
    }

    if (s_minAcceptableScaledWeight > s_maxAcceptableScaledWeight)
    {
        ILOG(Error, L"minimum acceptable scaled weight > maximum");
        return 13;
    }

    if (!s_weightSearch && s_lookAhead)
        ILOG(Warning, L"--look-ahead switch ignored");

    if (!s_weightSearch && s_validOnly)
        ILOG(Warning, L"--valid-only switch ignored");

    if (!s_weightSearch && s_distribution)
        ILOG(Warning, L"--distribution switch ignored");

    try
    {
        if (!s_loop)
        {
            if (iDensityGiven || fDensityGiven || dStepGiven ||
                iTightnessGiven || fTightnessGiven || tStepGiven ||
                fakeOverconstrainedGiven)
                ILOG(Warning, L"`--loop' related options ignored");

            // Silly trick to avoid looping...
            iDensity = fDensity = density; dStep = 1;
            iTightness = fTightness = tightness; tStep = 1;
        }
        else
        {
            if (densityGiven)
            {
                if (iDensityGiven)
                    ILOG(Warning, L"`--initial-density' option ignored");

                if (fDensityGiven)
                    ILOG(Warning, L"`--final-density' option ignored");

                iDensity = fDensity = density;
                dStep = 1;
            }

            if (tightnessGiven)
            {
                if (iTightnessGiven)
                    ILOG(Warning, L"`--initial-tightness' option ignored");

                if (fTightnessGiven)
                    ILOG(Warning, L"`--final-tightness' option ignored");

                iTightness = fTightness = tightness;
                tStep = 1;
            }
        }

        wstring originalProblemGraphFileStem =
            g_options.m_problemGraphFileStem;
        wstring originalSearchTreeFileStem =
            g_options.m_searchTreeFileStem;

        seeds = new unsigned int[EXCESS_RUNS_FACTOR * s_runs];
        for (size_t i = 0; i < EXCESS_RUNS_FACTOR * s_runs; i++)
            seeds[i] = g_randomizer->next(INT_MAX);

        unsigned int iteration = 0;
        for (double d = iDensity; d <= fDensity + 0.000001; d += dStep)
        {
            for (double t = iTightness; t <= fTightness + 0.000001; t += tStep)
            {
                ulonglong successes = 0;
                for (size_t r = 0; ; r++)
                {
                    if (0 <= s_crossoverPoint && s_crossoverPoint <= 1)
                    {
                        if (tStepGiven && dStepGiven)
                        {
                            ILOG(Warning,
                                 L"`--crossover-point' option ignored");
                            s_crossoverPoint = -1;
                        }
                        else
                        {
                            s_underconstrained =
                                dStepGiven ?
                                (d <= s_crossoverPoint + 0.000001) :
                                (t <= s_crossoverPoint + 0.000001);
                        }
                    }

                    if (r >= s_runs)
                    {
                        // Conditions for breaking the loop:
                        //
                        // 1. A specific crossover point is not enforced.
                        //
                        //    In this case we want to make sure that
                        //    all `runs' are the same, they either
                        //    find or don't find a solution.  Since
                        //    we're normally iterating from
                        //    underconstrained to overconstrained
                        //    problems, we're gonna implement the
                        //    following strategy: if we find at least
                        //    one instance that has solutions, we're
                        //    gonna stay in this loop until we find at
                        //    least `s_runs' instances that have
                        //    solutions or at least `s_runs' instances
                        //    that don't.  Scripts have to filter out
                        //    the output to keep only the correct
                        //    instances.
                        //
                        // 2. A crossover point is enforced.
                        //
                        //    If the problem is underconstrained and
                        //    we're before the crossover point, stop
                        //    after s_runs successes.  Otherwise, stop
                        //    after s_runs failures.

                        if (0 <= s_crossoverPoint && s_crossoverPoint <= 1)
                        {
                            if (s_underconstrained)
                            {
                                if (successes == s_runs)
                                    break;
                            }
                            else
                            {
                                if (r - successes >= s_runs)
                                    break;
                            }

                            // If too many runs, the crossover point
                            // may have been set incorrectly.  Report
                            // error and abort.
                            if (r > EXCESS_RUNS_FACTOR * s_runs)
                            {
                                ILOG(Error,
                                     L"Too many runs (" << (r - 1) <<
                                     L"), check the crossover point");
                                abort();
                            }
                        }
                        else
                            if ((successes == s_runs) ||
                                (successes == 0) ||
                                (r - successes >= s_runs))
                                break;
                    }

                    Random::Problem* problem = 0;

                    try
                    {
                        wstring flawlessText =
                            s_flawed ? L"flawed" : L"flawless";

                        if (s_sameInstance)
                            g_randomizer->setSeed(g_seed);
                        else
                        {
                            // In order to generate exactly the same
                            // instances in different runs (w/o
                            // depending on whether or not we used
                            // random numbers during search), we have
                            // to set the seed before generating each
                            // instance.
                            g_randomizer->setSeed(g_seed + iteration++);
                        }

                        csp::RandomSequence randomSequence(*g_randomizer);

                        if (g_options.m_problemSourceFileStem == L"")
                        {
                            ILOG(Info,
                                 L"Random(" << nVariables << L", " <<
                                 domainSize << L", " << d << L", " <<
                                 t << L", " << s_weakSpots << L", " <<
                                 s_weakSpotConstraints << L", " <<
                                 s_model << L", " << flawlessText <<
                                 L")... [" << r << L"/" << s_runs <<
                                 L", " << successes << L"]");
                            problem =
                                new Random::Problem(
                                    randomSequence,
                                    s_model, s_flawed, s_weightSearch,
                                    nVariables, domainSize,
                                    d, t, s_nonStandardDensity,
                                    s_weakSpots, s_weakSpotConstraints);
                        }
                        else
                        {
                            wstring file =
                                g_options.m_problemSourceFileStem + L".txt";
                            ILOG(Info,
                                 L"Random('" << file <<
                                 L"')... [" << r << L"/" << s_runs <<
                                 L", " << successes << L"]");
                            wifstream wifs(wstring2string(file).c_str());

                            if (wifs)
                                problem =
                                    new Random::Problem(randomSequence, wifs);
                            else
                            {
                                ILOG(Error,
                                     L"Can't open problem description file " <<
                                     file);
                                return 13;
                            }
                        }

                        // We only want the problem generation to be
                        // performed using the same seed.  Re-randomize.
                        if (s_sameInstance)
                            g_randomizer->setSeed(seeds[r]);

                        if (g_options.m_problemDestinationFileStem != L"")
                        {
                            ostringstream mark;
                            if (s_loop)
                            {
                                mark << "/"
                                     << setw(10) << left << setfill('0')
                                     << setprecision(8) << d
                                     << "-"
                                     << setw(10) << left << setfill('0')
                                     << setprecision(8) << t;
                                wstring dir =
                                    g_options.m_problemDestinationFileStem +
                                    string2wstring(mark.str());
                                sys_mkdir(wstring2string(dir).c_str(), 0755);
                                mark << "/problem-"
                                     << setw(8) << right << setfill('0')
                                     << r;
                            }
                            else
                            {
                                mark << "problem-"
                                     << setw(10) << left << setfill('0')
                                     << setprecision(8) << d
                                     << "-"
                                     << setw(10) << left << setfill('0')
                                     << setprecision(8) << t
                                     << "-"
                                     << setw(8) << right << setfill('0')
                                     << r;
                            }

                            wstring name =
                                g_options.m_problemDestinationFileStem +
                                string2wstring(mark.str()) + L".txt";
                            wofstream wofs(wstring2string(name).c_str());
                            if (wofs)
                                problem->save(wofs);
                            else
                            {
                                ILOG(Error,
                                     L"Can't save problem to file " << name);
                                return 13;
                            }
                        }

                        if (g_options.m_solutionsSourceFileStem != L"")
                        {
                            wstring file =
                                g_options.m_solutionsSourceFileStem +
                                L".txt";
                            wifstream wifs(wstring2string(file).c_str());
                            if (wifs)
                                problem->loadSolutions(wifs);
                            else
                            {
                                ILOG(Error,
                                     L"Can't open solutions file " << file);
                                return 13;
                            }
                        }

                        if (g_options.m_solutionsDestinationFileStem != L"")
                        {
                            ostringstream mark;
                            if (s_loop)
                            {
                                mark << "/"
                                     << setw(10) << left << setfill('0')
                                     << setprecision(8) << d
                                     << "-"
                                     << setw(10) << left << setfill('0')
                                     << setprecision(8) << t;
                                wstring dir =
                                    g_options.m_solutionsDestinationFileStem +
                                    string2wstring(mark.str());
                                sys_mkdir(wstring2string(dir).c_str(), 0755);
                                mark << "/solutions-"
                                     << setw(8) << right << setfill('0')
                                     << r;
                            }
                            else
                            {
                                mark << "solutions-"
                                     << setw(10) << left << setfill('0')
                                     << setprecision(8) << d
                                     << "-"
                                     << setw(10) << left << setfill('0')
                                     << setprecision(8) << t
                                     << "-"
                                     << setw(8) << right << setfill('0')
                                     << r;
                            }

                            wstring name =
                                g_options.m_solutionsDestinationFileStem +
                                string2wstring(mark.str()) + L".txt";
                            g_options.m_solutionsDestinationStream =
                                new wofstream(wstring2string(name).c_str());
                            if (!g_options.m_solutionsDestinationStream)
                            {
                                ILOG(Error,
                                     L"Can't create solutions file" << name);
                                return 13;
                            }
                        }

                        if (originalProblemGraphFileStem != L"")
                        {
                            ostringstream mark;
                            if (s_loop)
                            {
                                mark << "/"
                                     << setw(10) << left << setfill('0')
                                     << setprecision(8) << d
                                     << "-"
                                     << setw(10) << left << setfill('0')
                                     << setprecision(8) << t;
                                wstring dir =
                                    originalProblemGraphFileStem +
                                    string2wstring(mark.str());
                                sys_mkdir(wstring2string(dir).c_str(), 0755);
                                mark << "/graph-"
                                     << setw(8) << right << setfill('0')
                                     << r;
                            }
                            else
                            {
                                mark << "graph-"
                                     << setw(10) << left << setfill('0')
                                     << setprecision(8) << d
                                     << "-"
                                     << setw(10) << left << setfill('0')
                                     << setprecision(8) << t
                                     << "-"
                                     << setw(8) << right << setfill('0')
                                     << r;
                            }

                            g_options.m_problemGraphFileStem =
                                originalProblemGraphFileStem +
                                string2wstring(mark.str());
                        }

                        if (originalSearchTreeFileStem != L"")
                        {
                            ostringstream mark;
                            if (s_loop)
                            {
                                mark << "/"
                                     << setw(10) << left << setfill('0')
                                     << setprecision(8) << d
                                     << "-"
                                     << setw(10) << left << setfill('0')
                                     << setprecision(8) << t;
                                wstring dir =
                                    originalSearchTreeFileStem +
                                    string2wstring(mark.str());
                                sys_mkdir(wstring2string(dir).c_str(), 0755);
                                mark << "/tree-"
                                     << setw(8) << right << setfill('0')
                                     << r;
                            }
                            else
                            {
                                mark << "tree-"
                                     << setw(10) << left << setfill('0')
                                     << setprecision(8) << d
                                     << "-"
                                     << setw(10) << left << setfill('0')
                                     << setprecision(8) << t
                                     << "-"
                                     << setw(8) << right << setfill('0')
                                     << r;
                            }

                            g_options.m_searchTreeFileStem =
                                originalSearchTreeFileStem +
                                string2wstring(mark.str());
                        }

                        if (s_weightSearch)
                        {
                            double minWeight = problem->minWeight();
                            double maxWeight = problem->maxWeight();
                            assert(minWeight <= maxWeight);

                            s_timesInSameInterval = 0;

                            wostringstream message;
                            message.precision(16);
                            message.setf(ios::fixed, ios::floatfield);

                            message << L"Minimum weight: "
                                    << minWeight << endl;
                            message << L"Maximum weight: "
                                    << maxWeight << endl;

                            message << L"Minimum acceptable scaled weight: "
                                    << s_minAcceptableScaledWeight << endl;
                            message << L"Maximum acceptable scaled weight: "
                                    << s_maxAcceptableScaledWeight << endl;

                            problem->setMinAcceptableWeight(
                                min(maxWeight,
                                    max(minWeight,
                                        (s_minAcceptableScaledWeight *
                                         (maxWeight - minWeight)) +
                                        minWeight)));
                            problem->setMaxAcceptableWeight(
                                max(minWeight,
                                    min(maxWeight,
                                        (s_maxAcceptableScaledWeight *
                                         (maxWeight - minWeight)) +
                                        minWeight)));

                            message << L"Minimum acceptable weight: "
                                    << problem->minAcceptableWeight() << endl;
                            message << L"Maximum acceptable weight: "
                                    << problem->maxAcceptableWeight();
                            ILOG(Info, message.str());

                            if (s_distribution)
                                s_distributionData.resize(
                                    s_distributionCells, 0);

                            SolverResult result;
                            successes +=
                                (solver(
                                     g_options,
                                     true,
                                     *problem,
                                     randomSolutionCallback,
                                     s_lookAhead ?
                                     randomEvaluationCallback : 0,
                                     genericCompletionCallback,
                                     0,
                                     result) != 0);

                            ILOG(Info,
                                 L"Valid solutions: " << s_validSolutions);

                            if (s_distribution)
                            {
                                wostringstream message;
                                message << L"Distribution data:" << endl;
                                for (int i = 0; i < s_distributionCells; i++)
                                    message << L"Solutions at "
                                            << double(i) / s_granularity
                                            << L": " << s_distributionData[i]
                                            << endl;
                                s_distributionData.resize(0);
                                ILOG(Info, message.str());
                            }
                        }
                        else
                        {
                            SolverResult result;
                            successes +=
                                solver(
                                    g_options, true, *problem,
                                    genericSolutionCallback, 0,
                                    genericCompletionCallback,
                                    0, result) != 0;
                        }

                        // This makes scripting easier.
                        ILOG(Info, L"End of instance");

                        delete g_options.m_solutionsDestinationStream;
                        g_options.m_solutionsDestinationStream = 0;
                        delete problem;
                        problem = 0;
                    }
                    catch (invalid_argument& e)
                    {
                        delete g_options.m_solutionsDestinationStream;
                        g_options.m_solutionsDestinationStream = 0;
                        delete problem;
                        problem = 0;
                        ILOG(Error, L"Exception: " <<
                             string2wstring(e.what()));
                        return 13;
                    }
                    catch (out_of_range& e)
                    {
                        delete g_options.m_solutionsDestinationStream;
                        g_options.m_solutionsDestinationStream = 0;
                        delete problem;
                        problem = 0;
                        ILOG(Error, L"Exception: " <<
                             string2wstring(e.what()));
                        return 13;
                    }
                }

                // Once we're past the crossover point, we want to be
                // able to skip the search altogether (but still
                // output some fake data so that we don't confuse the
                // scripts).  This is useful when studying behavior in
                // the underconstrained area.
                if (s_fakeOverconstrained && (successes < s_runs))
                    g_options.m_noProcessing = true;
            }
        }

        delete[] seeds;
    }
    catch (invalid_argument& e)
    {
        ILOG(Error, L"Exception: " << string2wstring(e.what()));
        return 13;
    }

    return 0;
}
