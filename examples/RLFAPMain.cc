// RLFAPMain.cc: A command-line interface to the RLFAP problem.

/*
 * Copyright (C) 2004-2005 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: RLFAPMain.cc,v 1.51 2006/12/21 19:37:29 tudor Exp $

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
#include "RLFAP.h"


#define ILOG(level, message) CSP_LOG(L"RLFAP", level, message)


using namespace std;


enum
{
    COMMON_CSP_DEFINES,
    CSP_DATA_DIRECTORY,
    CSP_OBJECTIVE_FUNCTION,
};


const wchar_t* g_help =\
COMMON_HELP \
L"  --data-directory        the location of the var.txt, dom.txt & ctr.txt\n"\
L"                          files (\".\").  Search Google for 'FullRLFAP'.\n"\
L"  --objective-function    objective function\n";


struct option long_options[] =
{
    COMMON_LONG_OPTIONS
    //{ "variables", 1, 0, 'v' },
    { "data-directory", 1, 0, CSP_DATA_DIRECTORY },
    { "objective-function", 0, 0, CSP_OBJECTIVE_FUNCTION },
    { 0, 0, 0, '\0' },
};


static RLFAP::Objective* s_objective;
static void* s_objectiveState;


void
initializeObjectiveState()
{
    s_objectiveState = 0;
}


void
restoreObjectiveState(csp::Objective* objective)
{
    RLFAP::Objective* rlfapObjective =
        dynamic_cast<RLFAP::Objective*>(objective);

    if (s_objectiveState)
        rlfapObjective->restoreState(s_objectiveState);
    else
        rlfapObjective->updateThreshold(0);
}


void
saveObjectiveState(csp::Objective* objective)
{
    if (s_objectiveState)
        objective->clearState(s_objectiveState);
    s_objectiveState = objective->getState();
}


bool
rlfapSolutionCallback(
    csp::Solver& solver,
    bool& countResources)
{
    bool result = genericSolutionCallback(solver, countResources);

    // If an objective function exists, call it.  This must be called
    // last in the callback, after the refutations corresponding to
    // the mistakes encountered before finding this solution have been
    // analyzed!
    if (solver.objective())
    {
        int threshold = s_objective->minimumLargestValue();

        // NOTE: Without the use of the wstring, the ILOG simply won't
        // print anything.  GLIBC problem?
        wostringstream wos;
        wos << L"New solution found.  Updating threshold to "
            << setprecision(32) << threshold;
        wstring message = wos.str();
        ILOG(Notice, message);

        assert(dynamic_cast<RLFAP::Objective*>(solver.objective()) ==
               s_objective);

        s_objective->updateThreshold(threshold);
    }

    return result;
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
    return new RLFAP::Problem(
        dynamic_cast<const RLFAP::Problem&>(problem));
}


int
main(int argc, char* argv[])
{
    char stackMarker;
    wstring dataDirectory = L".";

    int c;
    bool objectiveFunction = false;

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
    csp::Log::registerPattern(L"RLFAP");
    configureLogging();

#ifdef _WIN32
    int processId = static_cast<int>(GetCurrentProcessId());
#else
    int processId = static_cast<int>(getpid());
#endif

    ILOG(Info,
         L"RLFAP Problem Solver, " <<
         csp::Product() << L" " << csp::Version() <<
         L" [PID=" << processId << L"]");

    while ((c = getopt_long(argc, argv, COMMON_GETOPT_STRING"v:",
                            long_options, 0)) != -1)
        switch (c)
        {
            COMMON_OPTIONS_CODE;
#if 0
            // We don't generate problems, we read from files.
            case 'v':
                nVariables = arg2ul(L"Invalid number of variables");
                break;
#endif
            case CSP_DATA_DIRECTORY:
                dataDirectory = string2wstring(optarg);
                break;

            case '?':
                usage();
                return 13;

            case CSP_OBJECTIVE_FUNCTION:
                objectiveFunction = true;
                break;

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
        ILOG(Info, L"RLFAP()...");

        csp::RandomSequence randomSequence(*g_randomizer);
        RLFAP::Problem problem(randomSequence, dataDirectory);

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

        if (objectiveFunction)
            s_objective = new RLFAP::Objective(L"Minimum Frequency");
        SolverResult result;
        solver(g_options, true, problem,
               rlfapSolutionCallback, 0, genericCompletionCallback,
               s_objective, result);
        if (objectiveFunction)
        {
            if (s_objectiveState)
                s_objective->clearState(s_objectiveState);
            delete s_objective;
            s_objective = 0;
        }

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
