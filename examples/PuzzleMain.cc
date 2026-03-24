// PuzzleMain.cc -- A command-line interface to the Puzzle problem.

/*
 * Copyright (C) 2003-2004 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: PuzzleMain.cc,v 1.65 2006/12/21 19:37:29 tudor Exp $

// Always first header, it may be precompiled.
#include <mycsp.h>

#ifndef _MSC_VER
#ifdef CSP_HAVE_UNISTD_H
#include <unistd.h>
#endif
#endif // !_MSC_VER

#include <climits>
#include <sys/types.h>
#include <iostream>
#include <string>
#include <stdexcept>
#include "getopt.h"

#include "Conversions.h"
#include "CommonMain.h"
#include "Solver.h"
#include "Puzzle.h"


#define ILOG(level, message) CSP_LOG(L"Puzzle", level, message)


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


enum
{
    COMMON_CSP_DEFINES
};


const wchar_t* g_help =\
COMMON_HELP \
L"    none\n";


struct option long_options[] =
{
    COMMON_LONG_OPTIONS
    //{ "variables", 1, 0, 'v' },
    { 0, 0, 0, '\0' },
};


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
    csp::Solver&,
    const wstring&,
    const vector<pair<double, double> >&,
    double,
    double)
{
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
    return new Puzzle::Problem(
        dynamic_cast<const Puzzle::Problem&>(problem));
}


int
main(int argc, char* argv[])
{
    char stackMarker;

    int c;
    size_t nVariables = 8;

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
    csp::Log::registerPattern(L"Puzzle");
    configureLogging();

#ifdef _WIN32
    int processId = static_cast<int>(GetCurrentProcessId());
#else
    int processId = static_cast<int>(getpid());
#endif

    ILOG(Info,
         L"Puzzle Problem Solver, " <<
         csp::Product() << L" " << csp::Version() <<
         L" [PID=" << processId << L"]");

    while ((c = getopt_long(argc, argv, COMMON_GETOPT_STRING"v:",
                            long_options, 0)) != -1)
        switch (c)
        {
            COMMON_OPTIONS_CODE;
#if 0
            // We only do the 8-puzzle.
            case 'v':
                nVariables = arg2ul(L"Invalid number of variables");
                break;
#endif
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

    try
    {
        ILOG(Info, L"Puzzle(" << nVariables << L")...");
        csp::RandomSequence randomSequence(*g_randomizer);
        Puzzle::Problem problem(randomSequence/*, nVariables*/);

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

        if (g_options.m_problemDestinationFileStem != L"")
        {
            wstring name =
                g_options.m_problemDestinationFileStem + L"-problem.txt";
            wofstream wofs(wstring2string(name).c_str());
            if (wofs)
                problem.save(wofs);
            else
            {
                ILOG(Error, L"Can't save problem to file " << name);
                return 13;
            }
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
        solver(g_options, true, problem,
               genericSolutionCallback, 0,
               genericCompletionCallback,
               0, result);

        // This makes scripting easier.
        ILOG(Info, L"End of instance");

        delete g_options.m_solutionsDestinationStream;
        g_options.m_solutionsDestinationStream = 0;
    }
    catch (invalid_argument& e)
    {
        delete g_options.m_solutionsDestinationStream;
        g_options.m_solutionsDestinationStream = 0;
        ILOG(Error, L"Exception: " << string2wstring(e.what()));
        return 13;
    }

    return 0;
}
