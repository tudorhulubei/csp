// QuasiGroupMain.cc -- A command-line interface to the QuasiGroup problem.

/*
 * Copyright (C) 1997-1999, 2004-2006 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: QuasiGroupMain.cc,v 1.102 2006/12/01 03:29:41 tudor Exp $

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
#include <iostream>
#include <stdexcept>
#include "getopt.h"

#include "Conversions.h"
#include "CommonMain.h"
#include "Solver.h"
#include "QuasiGroup.h"


#define ILOG(level, message) CSP_LOG(L"QuasiGroup", level, message)


using namespace std;


// Note: This combination of variable ordering heuristics sometimes
// does better than min-domain/weighted-degree (no clue why!):
//
// max-domain-wipeouts-variable +
// dynamic-max-solution-probability-variable


enum
{
    COMMON_CSP_DEFINES,
    CSP_NOSYMMETRY,
    CSP_IDEMPOTENCY,
    CSP_HOLES,
    CSP_RANDOM_HOLES,
    CSP_BINARY,
    CSP_HYBRID,
    CSP_NARY,
    CSP_UNIFORM,
};


const wchar_t* g_help =
COMMON_HELP \
L"  -v, --variables=N       the problem's number of variables (4)\n"
L"  --no-symmetry           avoid symmetric solutions\n"
L"  --idempotent            idempotent quasi-groups only\n"
L"  --holes=N               quasi-groups with holes (0)\n"
L"  --random-holes          generate random rather than balanced holes\n"
L"  --binary                use a binary representation (default)\n"
L"  --n-ary                 use an n-ary all-diff representation\n"
L"  --hybrid=N              use a hybrid representation with N all-different\n"
L"                          constraints and binary constraints as needed\n"
L"  --uniform               for hybrid models, select the n-ary constraints\n"
L"                          uniformly (i.e. rows first, columns next),\n"
L"                          as opposed to random, which is the default\n";


struct option long_options[] =
{
    COMMON_LONG_OPTIONS
    { "variables", 1, 0, 'v' },
    { "no-symmetry", 0, 0, CSP_NOSYMMETRY },
    { "idempotent", 0, 0, CSP_IDEMPOTENCY },
    { "holes", 1, 0, CSP_HOLES },
    { "random-holes", 0, 0, CSP_RANDOM_HOLES },
    { "binary", 0, 0, CSP_BINARY },
    { "hybrid", 1, 0, CSP_HYBRID },
    { "n-ary", 0, 0, CSP_NARY },
    { "uniform", 0, 0, CSP_UNIFORM },
    { 0, 0, 0, '\0' },
};


/* Keep a global pointer to the `column-zero' heuristic in order to
   destroy it upon exit.  */
static QuasiGroup::ColumnZero* s_columnZeroHeuristic;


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
    if (name == L"column-zero-variable")
    {
        s_columnZeroHeuristic =
            new QuasiGroup::ColumnZero(
                solver, intervals, quality, equivalence);
        solver.registerHeuristic(*s_columnZeroHeuristic);
        return true;
    }

    return false;
}


bool
problemIsGoodForRefutationAnalysis(bool /*hasSolutions*/)
{
    return true;
}


csp::Problem*
clone(const csp::Problem& problem)
{
    return new QuasiGroup::Problem(
        dynamic_cast<const QuasiGroup::Problem&>(problem));
}


int
main(int argc, char* argv[])
{
    char stackMarker;

    int c;
    size_t nVariables = 4;
    // `true' if we want to allow the search to find symmetric solutions.
    bool symmetry = true;
    // `true' if we want idempotent quasi-groups only.
    bool idempotency = false;
    // The number of holes in the quasi-group.
    int holes = 0;
    // Generate random, rather than balanced holes.
    bool randomHoles = false;
    // The representation (default is binary).
    QuasiGroup::Problem::Representation representation =
        QuasiGroup::Problem::Binary;
    // The number of n-ary constraints in hybrid representations.
    int naryConstraints = -1;
    // The way n-ary constraints are selected in hybrid models.
    bool uniformHybridModel = false;

#ifdef _WIN32
    g_options.m_beginningOfHeap = reinterpret_cast<char*>(malloc(1));
    free(g_options.m_beginningOfHeap);
#else
    g_options.m_beginningOfHeap = reinterpret_cast<char*>(sbrk(0));
#endif

    g_options.m_beginningOfStack = &stackMarker;

    g_program = string2wstring(argv[0]);

    // This will enable the logging in the CSP library.
    csp::Log cspLog(g_program);
    csp::Log::registerPattern(L"QuasiGroup");
    configureLogging();

#ifdef _WIN32
    int processId = static_cast<int>(GetCurrentProcessId());
#else
    int processId = static_cast<int>(getpid());
#endif

    ILOG(Info,
         L"Quasi-Group Problem Solver, " <<
         csp::Product() << L" " << csp::Version() <<
         L" [PID=" << processId << L"]");

    while ((c = getopt_long(argc, argv, COMMON_GETOPT_STRING"v:",
                            long_options, 0)) != -1)
        switch (c)
        {
            COMMON_OPTIONS_CODE;

            case 'v':
                nVariables = arg2ul(L"Invalid number of variables");
                break;

            case CSP_NOSYMMETRY:
                symmetry = false;
                break;

            case CSP_IDEMPOTENCY:
                idempotency = true;
                break;

            case CSP_HOLES:
                holes = arg2ul(L"Invalid number of holes");
                if (holes < 0)
                {
                    ILOG(Error, L"Invalid number of holes");
                    return 13;
                }
                break;

            case CSP_RANDOM_HOLES:
                randomHoles = true;
                break;

            case CSP_BINARY:
                representation = QuasiGroup::Problem::Binary;
                naryConstraints = 0;
                break;

            case CSP_HYBRID:
                representation = QuasiGroup::Problem::Hybrid;
                naryConstraints = arg2ul(
                    L"Invalid number of n-ary constraints "
                    L"for the hybrid model");
                if (naryConstraints < 0)
                {
                    ILOG(Error,
                         L"Invalid number of n-ary constraints " <<
                         L"for the hybrid model");
                    return 13;
                }
                break;

            case CSP_NARY:
                representation = QuasiGroup::Problem::Nary;
                break;

            case CSP_UNIFORM:
                uniformHybridModel = true;
                break;

            case '?':
                usage();
                return 13;

            default:
                printUnknownCharacterError(c);
                return 13;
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

    if (naryConstraints == -1)
        switch (representation)
        {
            case QuasiGroup::Problem::Binary:
                naryConstraints = 0;
                break;

            case QuasiGroup::Problem::Hybrid:
                naryConstraints = nVariables;
                break;

            case QuasiGroup::Problem::Nary:
                naryConstraints = nVariables * 2;
                break;
        }

    QuasiGroup::Problem* problem = 0;

    try
    {
        csp::RandomSequence randomSequence(*g_randomizer);

        if (g_options.m_problemSourceFileStem == L"")
        {
            if (holes)
            {
                ILOG(Info,
                     L"QuasiGroupWithHoles(" << nVariables << L", " << holes <<
                     L", " << (randomHoles ? L"random" : L"balanced") <<
                     L" holes)...");
            }
            else
            {
                ILOG(Info, L"QuasiGroup(" << nVariables << L")...");
            }

            problem = new QuasiGroup::Problem(
                randomSequence, nVariables, representation, naryConstraints,
                uniformHybridModel, idempotency, symmetry,
                holes, !randomHoles);
        }
        else
        {
            wstring file = g_options.m_problemSourceFileStem + L"-problem.txt";
            ILOG(Info, L"QuasiGroup('" << file << L"')...");
            wifstream wifs(wstring2string(file).c_str());

            if (wifs)
                problem = new QuasiGroup::Problem(randomSequence, wifs);
            else
            {
                ILOG(Error, L"Can't open problem description file " << file);
                return 13;
            }
        }

        if (g_options.m_problemDestinationFileStem != L"")
        {
            wstring name =
                g_options.m_problemDestinationFileStem + L"-problem.txt";
            wofstream wofs(wstring2string(name).c_str());
            if (wofs)
                problem->save(wofs);
            else
            {
                ILOG(Error, L"Can't save problem to file " << name);
                return 13;
            }
        }

        if (g_options.m_solutionsSourceFileStem != L"")
        {
            ILOG(Warning, L"Loading of solutions not implemented!");
#if 0
            wstring file =
                g_options.m_solutionsSourceFileStem + L"-solutions.txt";
            wifstream wifs(wstring2string(file).c_str());
            problem->loadSolutions(wifs);
#endif
        }

        if (g_options.m_solutionsDestinationFileStem != L"")
        {
            wstring name =
                g_options.m_solutionsDestinationFileStem + L"-solutions.txt";
            g_options.m_solutionsDestinationStream =
                new wofstream(wstring2string(name).c_str());
            if (!g_options.m_solutionsDestinationStream)
            {
                ILOG(Error, L"Can't create solutions file" << name);
                return 13;
            }
        }

        SolverResult result;
        solver(g_options, true, *problem,
               genericSolutionCallback, 0,
               genericCompletionCallback,
               0, result);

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
        ILOG(Error, L"Exception: " << string2wstring(e.what()));
        return 13;
    }

    return 0;
}
