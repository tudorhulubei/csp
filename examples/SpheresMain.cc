// SpheresMain.cc -- A command-line interface to the Spheres problem.

/*
 * Copyright (C) 2006 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: SpheresMain.cc,v 1.14 2006/12/21 19:37:29 tudor Exp $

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
#include <xml/xml.h>
#include "getopt.h"

#include "Conversions.h"
#include "CommonMain.h"
#include "Solver.h"
#include "Spheres.h"
//#include "DomainWeightedDegreeRatio.h"


#define ILOG(level, message) CSP_LOG(L"Spheres", level, message)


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
    COMMON_CSP_DEFINES,
    CSP_MODULE,
    CSP_SCENARIO,
    CSP_OBJECTIVE_FUNCTION,
};


const wchar_t* g_help =\
COMMON_HELP \
L"  --module=M              the name of an XML file containing a module\n"
L"  --scenario=S            the name of an XML file containing a scenario\n"
L"  --objective-function    objective function\n";


struct option long_options[] =
{
    COMMON_LONG_OPTIONS
    { "module", 1, 0, CSP_MODULE },
    { "scenario", 1, 0, CSP_SCENARIO },
    { "objective-function", 0, 0, CSP_OBJECTIVE_FUNCTION },
    { 0, 0, 0, '\0' },
};

/* Keep a global pointer to the `min/max-variable-score' heuristic in
   order to destroy it upon exit.  */
static Spheres::Score* s_scoreHeuristic;
//static Spheres::DomainWeightedDegreeRatio* s_spheresHeuristic;


bool
registerProblemSpecificHeuristics(
    csp::Solver& solver,
    const wstring& name,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence)
{
    if (name == L"min-score-variable")
    {
        s_scoreHeuristic =
            new Spheres::Score(
                solver,
                intervals,
                quality,
                equivalence,
                Spheres::Score::Minimum);
        solver.registerHeuristic(*s_scoreHeuristic);
        return true;
    }

    if (name == L"max-score-variable")
    {
        s_scoreHeuristic =
            new Spheres::Score(
                solver,
                intervals,
                quality,
                equivalence,
                Spheres::Score::Maximum);
        solver.registerHeuristic(*s_scoreHeuristic);
        return true;
    }
#if 0
    if (name == L"min-spheres-variable")
    {
        s_spheresHeuristic =
            new Spheres::DomainWeightedDegreeRatio(
                solver,
                intervals,
                quality,
                equivalence,
                Spheres::DomainWeightedDegreeRatio::Minimum);
        solver.registerHeuristic(*s_spheresHeuristic);
        return true;
    }

    if (name == L"max-spheres-variable")
    {
        s_spheresHeuristic =
            new Spheres::DomainWeightedDegreeRatio(
                solver,
                intervals,
                quality,
                equivalence,
                Spheres::DomainWeightedDegreeRatio::Maximum);
        solver.registerHeuristic(*s_spheresHeuristic);
        return true;
    }
#endif
    return false;
}


static Spheres::Objective* s_objective;
static void* s_objectiveState;


void
initializeObjectiveState()
{
    s_objectiveState = 0;
}


void
restoreObjectiveState(csp::Objective* objective)
{
    Spheres::Objective* spheresObjective =
        dynamic_cast<Spheres::Objective*>(objective);

    if (s_objectiveState)
        spheresObjective->restoreState(s_objectiveState);
    else
        spheresObjective->updateThreshold(0);
}


void
saveObjectiveState(csp::Objective* objective)
{
    if (s_objectiveState)
        objective->clearState(s_objectiveState);
    s_objectiveState = objective->getState();
}


bool
spheresSolutionCallback(
    csp::Solver& solver,
    bool& countResources)
{
    bool result = genericSolutionCallback(solver, countResources);
    Spheres::Objective* objective =
        dynamic_cast<Spheres::Objective*>(solver.objective());

    // If an objective function exists, call it.  This must be called
    // last in the callback, after the refutations corresponding to
    // the mistakes encountered before finding this solution have been
    // analyzed!
    if (objective)
    {
        Spheres::Problem& problem =
            dynamic_cast<Spheres::Problem&>(solver.problem());

        double threshold = problem.maxProbability();

        // NOTE: Without the use of the wstring, the ILOG simply won't
        // print anything.  GLIBC problem?
        wostringstream wos;
        wos << L"New solution found.  Updating threshold to "
            << setprecision(32) << threshold;
        wstring message = wos.str();
        ILOG(Notice, message);

        assert(objective == s_objective);

        objective->updateThreshold(threshold);
        saveObjectiveState(objective);
    }

    return result;
}


bool
problemIsGoodForRefutationAnalysis(bool /*hasSolutions*/)
{
    return true;
}


csp::Problem*
clone(const csp::Problem& problem)
{
    return new Spheres::Problem(
        dynamic_cast<const Spheres::Problem&>(problem));
}


int
main(int argc, char* argv[])
{
    char stackMarker;
    wstring moduleFile = L"";
    wstring scenarioFile = L"";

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
    csp::Log::registerPattern(L"Spheres");
    configureLogging();

    // This will enable the logging in the XML library.
    xml::Log xmlLog(g_program);
    xml::Log::registerPattern(L"Spheres");
    xml::Log::setLevel(xml::Notice);
    xml::Log::setPreambleFlags(
        xml::LogAll & ~(xml::LogThreadId | xml::LogProcessId));
    xml::Log::registerPattern(L"main");

#ifdef _WIN32
    int processId = static_cast<int>(GetCurrentProcessId());
#else
    int processId = static_cast<int>(getpid());
#endif

    ILOG(Info,
         L"Spheres Problem Solver, " <<
         csp::Product() << L" " << csp::Version() <<
         L" [PID=" << processId << L"]");

    while ((c = getopt_long(argc, argv, COMMON_GETOPT_STRING"v:",
                            long_options, 0)) != -1)
        switch (c)
        {
            COMMON_OPTIONS_CODE;

            case '?':
                usage();
                return 13;

            case CSP_MODULE:
                moduleFile = string2wstring(optarg);
                break;

            case CSP_SCENARIO:
                scenarioFile = string2wstring(optarg);
                break;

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
        ILOG(Info, L"Spheres()...");
        csp::RandomSequence randomSequence(*g_randomizer);
        Spheres::Problem problem(randomSequence, moduleFile, scenarioFile);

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
            s_objective = new Spheres::Objective(L"Maximum Probability");
        SolverResult result;
        solver(g_options, true, problem,
               spheresSolutionCallback, 0,
               genericCompletionCallback,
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
