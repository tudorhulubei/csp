// Print.cc -- Print routines.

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

// $Id: Print.cc,v 1.33 2009/05/06 05:33:52 tudor Exp $

// Always first header, it may be precompiled.
#include <mycsp.h>

#ifndef _MSC_VER
#ifdef CSP_HAVE_UNISTD_H
#include <unistd.h>
#endif
#endif // !_MSC_VER

#include <typeinfo>

#include "Types.h"
#include "CommonOptions.h"
#include "Print.h"
#include "Conversions.h"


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


extern CommonOptions g_options;


void
printUnitPerSecond(
    wostream& wos,
    const wstring& unit,
    ulonglong n,
    const timeval& tv)
{
    wos << unit << L" per second: ";

    long double uSeconds =
        static_cast<long double>(tv.tv_sec) * ULLN(1000000) + tv.tv_usec;

    if (uSeconds > 0)
        wos << (n * 1000000) / uSeconds;
    else
        wos << L"not available";
}


void
printMemoryUsage(wostream& wos)
{
    wos << L"Heap/Stack used: ";

    if (g_options.m_maxHeapUsage == 0)
        wos << L"not available/";
    else
        wos << g_options.m_maxHeapUsage / 1024 << L"Kb/";

    wos << g_options.m_maxStackUsage / 1024 << L"Kb";
}


void
printLastPathSelections(
    wostream& wos,
    const csp::Solver& solver)
{
    // Note that if the solver is used to solve an entire
    // problem, the reunion of the last sets (at each depth) in the
    // last path selections should contain all the variables in the
    // problem.
    if (csp::Log::outputToTTY())
        wos << endl;

    const lps_type& lps = solver.lastPathSelections();
    for (size_t i = 0, e = lps.size(); i < e; i++)
    {
        if (csp::Log::outputToTTY())
            wos << L"    ";
        wos << L"[" << i << L"|";
        const vlps_type& d = lps[i];
        vlps_type::const_iterator vi = d.begin();
        vlps_type::const_iterator vie = d.end();
        vlps_type::const_iterator next;
        for (; vi != vie; vi = next)
        {
            next = vi;
            ++next;
            const csp::Variable* variable = (*vi).m_variable;
            const csp::Domain* domain = (*vi).m_domain;
            if (variable && domain)
                wos << L" " << variable->id()
                    << L"={" << csp::printIds(*domain) << L"}";
            else
                if (next != vie)
                    wos << L",";
        }
        wos << L"]";

        if (i + 1 != e)
        {
            if (csp::Log::outputToTTY())
                wos << endl;
            else
                wos << L" ";
        }
    }
}


void
printLeftovers(
    wostream& wos,
    const csp::Solver& solver)
{
    if (csp::Log::outputToTTY())
        wos << endl;

    const vector<vector<csp::Solver::Leftover> >& leftovers =
        solver.leftovers();

    // Note that we're printing all the leftovers found at this stage,
    // but there will be overlapping with the mistakes (as per the
    // last path selections data structure).  An accurate printout of
    // the leftovers would have to reproduce the logic in
    // currentSolutionAnalyzer(), which is a bit too elaborate to
    // include in here, so we're basically being sloppy.
    size_t limit = 0;
    for (size_t i = leftovers.size(); i > limit; i--)
    {
        int depth = i - 1;
        size_t nLeftoversAtDepth = leftovers[depth].size();

        if (csp::Log::outputToTTY())
            wos << L"    ";
        wos << L"[" << i << L"|";

        if (nLeftoversAtDepth)
        {
            for (size_t j = 0; j < nLeftoversAtDepth; j++)
            {
                wos << L" " ;
                const csp::Solver::Leftover& leftover = leftovers[depth][j];

                // Prepare a string with the leftover assignments.
                for (size_t x = 0; x < leftover.m_assignments.size(); x++)
                {
                    if (x > 0)
                        wos << L" ";
                    wos << leftover.m_assignments[x].first->id() << L"={"
                        << csp::printIds(*leftover.m_assignments[x].second)
                        << L"}";
                }

                if (j + 1 != nLeftoversAtDepth)
                    wos << L",";
            }
        }

        wos << L"]";

        if (i - 1 != limit)
        {
            if (csp::Log::outputToTTY())
                wos << endl;
            else
                wos << L" ";
        }
    }
}


void
printBackdoor(
    wostream& wos,
    const csp::Solver& solver)
{
    const vvd_type& backdoor = solver.backdoor();
    vvd_type::const_iterator bi = backdoor.begin();
    vvd_type::const_iterator bie = backdoor.end();
    vvd_type::const_iterator next;
    for (; bi != bie; bi = next)
    {
        next = bi;
        ++next;
        wos << (*bi).first->id() << L"={"
            << csp::printIds(*(*bi).second) << L"}";
        if (next != bie)
            wos << L",";
    }
}


void
printBranchingAssignments(
    wostream& wos,
    const csp::Solver& solver)
{
    if (csp::Log::outputToTTY())
        wos << endl;

    typedef vector<vvd_type> vvvd_type;
    const vvvd_type& branchingAssignments = solver.branchingAssignments();

    int maxDepth = branchingAssignments.size() - 1;
    for (int d = 0; d <= maxDepth; d++)
    {
        if (branchingAssignments[d].empty())
            continue;

        if (csp::Log::outputToTTY())
            wos << L"    ";
        wos << L"[" << d << L"|";

        vvd_type::const_iterator bi = branchingAssignments[d].begin();
        vvd_type::const_iterator bie = branchingAssignments[d].end();
        vvd_type::const_iterator next;
        for (; bi != bie; bi = next)
        {
            next = bi;
            ++next;
            wos << L" " << (*bi).first->id()
                << L"={" << csp::printIds(*(*bi).second) << L"}";
            if (next != bie)
                wos << L",";
        }
        wos << L"]";

        if (d != maxDepth)
        {
            if (csp::Log::outputToTTY())
                wos << endl;
            else
                wos << L" ";
        }
    }
}


void
printSolutionHeuristicMistakes(
    wostream& wos,
    const csp::Solver& solver)
{
    ulonglong total = 0;
    const vector<ulonglong>& shm = solver.solutionHeuristicMistakes();
    for (int d = 0, de = solver.solutionDepth(); d <= de; d++)
    {
        ulonglong hm = shm[d];
        wos << L" " << hm;
        total += hm;
    }

    wos << endl;
    wos << L"  Total solution heuristic mistakes "
        << L"(solution " << g_options.m_solution << L"): " << total;
}


void
printNodes(
    wostream& wos,
    const csp::Solver& solver)
{
    ulonglong totalNodes = 0;
    int solutionDepth = solver.solutionDepth();
    int maximumSearchDepth = solver.maximumSearchDepth();

    if (maximumSearchDepth >= 0)
    {
        for (int d = 0; d <= maximumSearchDepth; d++)
        {
            ulonglong npd = solver.nodes(d);
            totalNodes += npd;
            wos << L" " << npd;
        }
        wos << endl;

        wos << L"  Total nodes "
            << L"(solution " << g_options.m_solution << L"): "
            << totalNodes << endl;

        wos << L"  Nodes per depth for mistake points "
            << L"(solution " << g_options.m_solution << L"):";

        for (int d = 0; d <= solutionDepth; d++)
        {
            const vector<vector<ulonglong> >& mpn =
                solver.mistakePointNodes(d);

            assert(!mpn.empty());
            for (size_t i = 0, ie = mpn.size(); i < ie; i++)
            {
                if (!mpn[i].empty())
                {
                    if (csp::Log::outputToTTY())
                        wos << endl;
                    if (csp::Log::outputToTTY())
                        wos << L"    ";
                    else
                        wos << L" ";

                    // We don't count the returns for the last selections.
                    wos << L"[" << d << L"|";
                    for (size_t j = 0, je = mpn[i].size(); j < je; j++)
                        wos << L" " << mpn[i][j];
                    wos << L"]";
                }
            }
        }
    }
}


void
printLeaves(
    wostream& wos,
    const csp::Solver& solver)
{
    ulonglong totalLeaves = 0;
    int solutionDepth = solver.solutionDepth();
    int maximumSearchDepth = solver.maximumSearchDepth();

    if (maximumSearchDepth)
    {
        for (int d = 0; d <= maximumSearchDepth; d++)
        {
            ulonglong npd = solver.leaves(d);
            totalLeaves += npd;
            wos << L" " << npd;
        }
        wos << endl;

        wos << L"  Total leaves "
            << L"(solution " << g_options.m_solution << L"): "
            << totalLeaves << endl;

        wos << L"  Leaves per depth for mistake points "
            << L"(solution " << g_options.m_solution << L"):";

        for (int d = 0; d <= solutionDepth; d++)
        {
            const vector<vector<ulonglong> >& mpn =
                solver.mistakePointLeaves(d);

            assert(mpn.size() > 0);
            for (size_t i = 0, ie = mpn.size(); i < ie; i++)
            {
                if (!mpn[i].empty())
                {
                    if (csp::Log::outputToTTY())
                        wos << endl;
                    if (csp::Log::outputToTTY())
                        wos << L"    ";
                    else
                        wos << L" ";

                    // We don't count the returns for the last selections.
                    wos << L"[" << d << L"|";
                    for (size_t j = 0, je = mpn[i].size(); j < je; j++)
                        wos << L" " << mpn[i][j];
                    wos << L"]";
                }
            }
        }
    }
}


void
printRefutationVariablesSorted(wostream& wos, csp::vhash_type unique)
{
    wos << L" {";
    csp::vlist_type sorted;
    copy(unique.begin(), unique.end(), back_inserter(sorted));
    wos << L"#=" << sorted.size() << L": ";
    sorted.sort(csp::id_less<const csp::Variable*>());
    csp::vlist_type::const_iterator vi = sorted.begin();
    csp::vlist_type::const_iterator vie = sorted.end();
    for (csp::vlist_type::const_iterator next; vi != vie; vi = next)
    {
        next = vi; ++next;
        wos << (**vi).id();
        if (next != vie)
            wos << L" ";
    }
    wos << L"}";
}


void
printRefutationVariables(
    wostream& wos,
    const csp::Solver& solver)
{
    bool soluble = (solver.solutions() > 0);

    int maximumSearchDepth =
        solver.maximumSearchDepth();
    int maximumMistakeDepth =
        solver.mistakePointRefutationVariablesDepths();

    if (maximumSearchDepth >= 0)
    {
        for (int d = 0; d < maximumMistakeDepth; d++)
        {
            const vector<vector<csp::vhash_type> >& mprvd =
                solver.mistakePointRefutationVariables(d);

            // Accumulate.
            if (soluble)
            {
                for (size_t i = 0, ie = mprvd.size(); i < ie; i++)
                {
                    if (mprvd[i].empty())
                        continue;

                    if (csp::Log::outputToTTY())
                        wos << endl;
                    if (csp::Log::outputToTTY())
                        wos << L"    ";
                    else
                        wos << L" ";

                    csp::vhash_type unique;
                    assert(!mprvd[i].empty());
                    wos << L"[" << d << L"|";
                    for (size_t j = 0, je = mprvd[i].size(); j < je; j++)
                    {
                        csp::vhash_type::const_iterator k, ke;
                        k = mprvd[i][j].begin();
                        ke = mprvd[i][j].end();
                        for (; k != ke; ++k)
                        {
                            csp::id_t id = (**k).id();
                            wos << L" " << id;
                            // Skip the first set of assignments for
                            // soluble problems, that's the one that led
                            // to the mistake.
                            if (j > 0 || !soluble)
                                unique.insert(*k);
                        }
                        if (j + 1 < je)
                            wos << L";";
                    }
                    wos << L"]";
                    printRefutationVariablesSorted(wos, unique);
                }
            }
            else
            {
                assert(maximumMistakeDepth == 1);

                csp::vhash_type unique;
                vector<csp::vhash_type> zero;
                for (size_t i = 0, ie = mprvd.size(); i < ie; i++)
                {
                    if (mprvd[i].empty())
                        continue;

                    zero.resize(max(zero.size(), mprvd[i].size()));
                    for (size_t j = 0, je = mprvd[i].size(); j < je; j++)
                    {
                        csp::vhash_type::const_iterator k, ke;
                        k = mprvd[i][j].begin();
                        ke = mprvd[i][j].end();
                        for (; k != ke; ++k)
                        {
                            zero[j].insert(*k);
                            unique.insert(*k);
                        }
                    }
                }

                // Now print.
                if (csp::Log::outputToTTY())
                    wos << endl;
                if (csp::Log::outputToTTY())
                    wos << L"    ";
                else
                    wos << L" ";

                wos << L"[0|";
                for (size_t j = 0, je = zero.size(); j < je; j++)
                {
                    csp::vhash_type::const_iterator k = zero[j].begin();
                    csp::vhash_type::const_iterator ke = zero[j].end();
                    for (; k != ke; ++k)
                    {
                        csp::id_t id = (**k).id();
                        wos << L" " << id;
                    }
                    if (j + 1 < je)
                        wos << L";";
                }
                wos << L"]";
                printRefutationVariablesSorted(wos, unique);
            }
        }
    }
}


void
printBacktracks(
    wostream& wos,
    const csp::Solver& solver)
{
    ulonglong totalBacktracks = 0;
    int solutionDepth = solver.solutionDepth();
    int maximumSearchDepth = solver.maximumSearchDepth();

    if (solver.maximumSearchDepth())
    {
        for (int d = 0; d < maximumSearchDepth; d++)
        {
            ulonglong b = solver.backtracks(d);
            totalBacktracks += b;
            wos << L" " << b;
        }
        wos << endl;

        wos << L"  Total backtracks "
            << L"(solution " << g_options.m_solution << L"): "
            << totalBacktracks << endl;

        wos << L"  Backtracks per depth for mistake points "
            << L"(solution " << g_options.m_solution << L"):";

        for (int d = 0; d <= solutionDepth; d++)
        {
            const vector<vector<ulonglong> >& mpn =
                solver.mistakePointNodes(d);

            // We only have access to the number of nodes.
            // See Solver::backtracks().
            assert(mpn.size() > 0);
            for (size_t i = 0, ie = mpn.size(); i < ie; i++)
            {
                // Avoid printing a 0 for the point where the search
                // becomes backtrack free.
                if ((mpn[i].size() == 2) && (i == ie - 1) && (mpn[i][1] == 1))
                    continue;

                if (mpn[i].size() >= 2)
                {
                    if (csp::Log::outputToTTY())
                        wos << endl;
                    if (csp::Log::outputToTTY())
                        wos << L"    ";
                    else
                        wos << L" ";

                    // We don't count the returns for the last selections.
                    wos << L"[" << d << L"|";
                    for (size_t j = 1, je = mpn[i].size(); j < je; j++)
                        wos << L" "
                            << ((i < ie - 1) ? mpn[i][j] : (mpn[i][j] - 1));
                    wos << L"]";
                }
            }
        }
    }
}


void
printAverageUninstantiatedVariables(
    wostream& wos,
    const csp::Solver& solver)
{
    wos << L"Average uninstantiated variables per depth:";
    const vector<long double>& auv =
        solver.averageUninstantiatedVariables();
    for (size_t i = 0, e = auv.size(); i < e; i++)
        wos << L" " << auv[i];
    wos << endl;
}


void
printAverageModifiedVariables(
    wostream& wos,
    const csp::Solver& solver)
{
    wos << L"Average modified variables per depth:";
    const vector<long double>& amv =
        solver.averageModifiedVariables();
    for (size_t i = 0, e = amv.size(); i < e; i++)
        wos << L" " << amv[i];
    wos << endl;
}


void
printAverageDomainSize(
    wostream& wos,
    const csp::Solver& solver)
{
    wos << L"Average domain size per depth:";
    const vector<long double>& ads =
        solver.averageDomainSize();
    for (size_t i = 0, e = ads.size(); i < e; i++)
        wos << L" " << ads[i];
    wos << endl;

    wos << L"Average minimum domain size per depth:";
    const vector<long double>& amds =
        solver.averageMinimumDomainSize();
    for (size_t i = 0, e = amds.size(); i < e; i++)
        wos << L" " << amds[i];
    wos << endl;

    wos << L"Average maximum domain size per depth:";
    const vector<long double>& aMds =
        solver.averageMaximumDomainSize();
    for (size_t i = 0, e = aMds.size(); i < e; i++)
        wos << L" " << aMds[i];
    wos << endl;
}


void
printAverageActiveConstraints(
    wostream& wos,
    const csp::Solver& solver)
{
    wos << L"Average active constraints per depth:";
    const vector<long double>& aac =
        solver.averageActiveConstraints();
    for (size_t i = 0, e = aac.size(); i < e; i++)
        wos << L" " << aac[i];
    wos << endl;
}


void
printAverageVariableDegree(
    wostream& wos,
    const csp::Solver& solver)
{
    wos << L"Average variable degree per depth:";
    const vector<long double>& avd =
        solver.averageVariableDegree();
    for (size_t i = 0, e = avd.size(); i < e; i++)
        wos << L" " << avd[i];
    wos << endl;
}


void
printAverageConstrainedness(
    wostream& wos,
    const csp::Solver& solver)
{
    wos << L"Average constrainedness (kappa) per depth:";
    const vector<long double>& ac =
        solver.averageConstrainedness();
    for (size_t i = 0, e = ac.size(); i < e; i++)
        wos << L" " << ac[i];
    wos << endl;
}


void
printAverageConstraintDensity(
    wostream& wos,
    const csp::Solver& solver)
{
    wos << L"Average constraint density per depth:";
    const vector<long double>& acd =
        solver.averageConstraintDensity();
    for (size_t i = 0, e = acd.size(); i < e; i++)
        wos << L" " << acd[i];
    wos << endl;
}


void
printAverageConstraintTightness(
    wostream& wos,
    const csp::Solver& solver)
{
    wos << L"Average constraint tightness per depth:";
    const vector<long double>& act =
        solver.averageConstraintTightness();
    for (size_t i = 0, e = act.size(); i < e; i++)
        wos << L" " << act[i];
    wos << endl;
}


void
printAverageLooseConstraints(
    wostream& wos,
    const csp::Solver& solver)
{
    wos << L"Average loose constraints per depth:";
    const vector<long double>& alc =
        solver.averageLooseConstraints();
    for (size_t i = 0, e = alc.size(); i < e; i++)
        wos << L" " << alc[i];
    wos << endl;
}


void
printExtraPropagationStatistics(
    wostream& wos,
    const csp::Solver& solver)
{
    const csp::PropagationStatistics& ps =
        solver.propagationStatistics();
    wos << L"Extra filtrations/failures: "
        << ps.extraPropagations() << L"/"
        << ps.extraPropagationFailures() << endl;

    if (ps.extraPropagations() > 0)
        wos << L"Useless extra filtrations: "
            << ps.extraUselessPropagations() << endl
            << L"Total extra value removals: "
            << ps.extraRemovals() << endl;
}


struct counterGreaterThan
{
    bool operator()(
        const pair<const csp::Variable*, ulonglong>& p0,
        const pair<const csp::Variable*, ulonglong>& p1)
    {
        return p0.second > p1.second;
    }
};


void
printVariableSelectionCounters(
    wostream& wos,
    const csp::Solver& solver)
{
    wos << L"Variable selection counters per depth:";
    if (csp::Log::outputToTTY())
        wos << endl;

    const vector<hash_map<csp::Variable*, ulonglong> >& vsc =
        solver.variableSelectionCounters();

    for (size_t i = 0, ie = vsc.size(); i < ie; i++)
    {
        if (csp::Log::outputToTTY())
            wos << L" ";
        wos << L" [" << i << L"|";
        const hash_map<csp::Variable*, ulonglong>& h = vsc[i];

        typedef vector<pair<csp::Variable*, ulonglong> > sc_type;
        sc_type sorted;
        copy(h.begin(), h.end(), back_inserter(sorted));
        sort(sorted.begin(), sorted.end(), counterGreaterThan());
        sc_type::const_iterator vi = sorted.begin();
        sc_type::const_iterator vie = sorted.end();
        for (; vi != vie; ++vi)
            wos << L" " << (*vi).first->id() << L":" << (*vi).second;
        wos << L"]";
        if (csp::Log::outputToTTY())
            wos << endl;
    }
    if (!csp::Log::outputToTTY())
        wos << endl;
}


void
printStatistics(
    wostream& wos,
    const csp::Solver& solver)
{
    const csp::BitFlags& statistics = solver.statistics();
    if (statistics.any(csp::Solver::AverageUninstantiatedVariables))
        printAverageUninstantiatedVariables(wos, solver);

    if (statistics.any(csp::Solver::AverageModifiedVariables))
        printAverageModifiedVariables(wos, solver);

    if (statistics.any(csp::Solver::AverageDomainSize))
        printAverageDomainSize(wos, solver);

    if (statistics.any(csp::Solver::AverageActiveConstraints))
        printAverageActiveConstraints(wos, solver);

    if (statistics.any(csp::Solver::AverageVariableDegree))
        printAverageVariableDegree(wos, solver);

    if (statistics.any(csp::Solver::AverageConstrainedness))
        printAverageConstrainedness(wos, solver);

    if (statistics.any(csp::Solver::AverageConstraintDensity))
        printAverageConstraintDensity(wos, solver);

    if (statistics.any(csp::Solver::AverageConstraintTightness))
        printAverageConstraintTightness(wos, solver);

    if (statistics.any(csp::Solver::AverageLooseConstraints))
        printAverageLooseConstraints(wos, solver);

    if (statistics.any(csp::Solver::ExtraPropagationStatistics))
        printExtraPropagationStatistics(wos, solver);

    if (statistics.any(csp::Solver::VariableSelectionCounters))
        printVariableSelectionCounters(wos, solver);
}


void
printBranching(
    wostream& wos,
    const csp::Branching& branching)
{
    wos << L"Branching method: " << branching.fullName()
        << L" (" << branching.shortName() << L")" << endl;
}


void
printHeuristic(
    wostream& wos,
    const csp::OrderingHeuristic& heuristic)
{
    wos << heuristic.name();

    wos << L":" << heuristic.quality();

    wos << L":";
    const vector<pair<double, double> > intervals = heuristic.intervals();
    for (size_t j = 0, je = intervals.size(); j < je; j++)
    {
        wos << intervals[j].first << L"-" << intervals[j].second;
        if (j < je - 1)
            wos << L",";
    }

    wos << L":" << heuristic.equivalence();

    if (typeid(heuristic) == typeid(csp::ValueOrderingHeuristic))
        wos << L":"
            << dynamic_cast<const csp::ValueOrderingHeuristic&>(
                heuristic).analysisFlag();
}


void
printHeuristic(
    wostream& wos,
    const Heuristic& heuristic)
{
    wos << heuristic.m_name;

    wos << L":" << heuristic.m_quality;

    wos << L":";
    const vector<pair<double, double> > intervals = heuristic.m_intervals;
    for (size_t j = 0, je = intervals.size(); j < je; j++)
    {
        wos << intervals[j].first << L"-" << intervals[j].second;
        if (j < je - 1)
            wos << L",";
    }

    wos << L":" << heuristic.m_equivalence;
}


void
printSolver(
    wostream& wos,
    const csp::Solver& solver,
    const csp::Resources& resources)
{
    size_t nVarOHs = solver.variableOrderingHeuristics();
    if (nVarOHs != 0)
    {
        wos << L"Variable ordering heuristics: ";
        for (size_t i = 0, ie = nVarOHs; i < ie; i++)
        {
            printHeuristic(wos, solver.variableOrderingHeuristic(i));
            if (i < ie - 1)
                wos << L", ";
        }
        wos << endl;

        for (size_t i = 0, ie = nVarOHs; i < ie; i++)
            wos << solver.variableOrderingHeuristic(i) << endl;
    }

    size_t nValOHs = solver.valueOrderingHeuristics();
    if (nValOHs != 0)
    {
        wos << L"Value ordering heuristics: ";
        for (size_t i = 0, ie = nValOHs; i < ie; i++)
        {
            printHeuristic(wos, solver.valueOrderingHeuristic(i));
            if (i < ie - 1)
                wos << L", ";
        }
        wos << endl;

        for (size_t i = 0, ie = nValOHs; i < ie; i++)
            wos << solver.valueOrderingHeuristic(i) << endl;
    }

    const csp::PropagationStatistics& ps =
        solver.propagationStatistics();

    wos << L"Filter propagations/failures: "
        << ps.propagations() << L"/"
        << ps.propagationFailures() << endl;

    int maximumSearchDepth = solver.maximumSearchDepth();

    wos << L"Maximum search depth: " << maximumSearchDepth << endl;

    ulonglong totalNodes = 0;
    if (g_options.m_nodes)
    {
        wos << L"Nodes per depth:";
        for (int i = 0; i <= maximumSearchDepth; i++)
        {
            ulonglong npd = solver.nodes(i);
            totalNodes += npd;
            wos << L" " << npd;
        }
        wos << endl;
        wos << L"Total nodes: " << totalNodes << endl;
        printUnitPerSecond(
            wos,
            L"Nodes",
            totalNodes,
            resources.totalTime());
        wos << endl;
    }

    if (g_options.m_leaves)
    {
        ulonglong totalLeaves = 0;
        wos << L"Leaves per depth:";
        for (int i = 0; i <= maximumSearchDepth; i++)
        {
            ulonglong lpd = solver.leaves(i);
            totalLeaves += lpd;
            wos << L" " << lpd;
        }
        wos << endl;
        wos << L"Total leaves: " << totalLeaves << endl;
        printUnitPerSecond(
            wos,
            L"Leaves",
            totalLeaves,
            resources.totalTime());
        wos << endl;
    }

    if (g_options.m_backtracks)
    {
        ulonglong totalBacktracks = 0;

        wos << L"Backtracks per depth:";
        if (maximumSearchDepth)
            for (int i = 0; i < maximumSearchDepth; i++)
            {
                ulonglong b = solver.backtracks(i);
                totalBacktracks += b;
                wos << L" " << b;
            }
        wos << endl;

        wos << L"Total backtracks: " << totalBacktracks << endl;
        printUnitPerSecond(
            wos,
            L"Backtracks",
            totalBacktracks,
            resources.totalTime());
        wos << endl;
    }

    ulonglong totalHeuristicMistakes = 0;
    const vector<ulonglong>& ghm = solver.globalHeuristicMistakes();
    wos << L"Total heuristic mistakes per depth:";
    for (size_t i = 0, e = ghm.size(); i < e; i++)
    {
        totalHeuristicMistakes += ghm[i];
        wos << L" " << ghm[i];
    }
    wos << endl;
    // Non-trivial insoluble problems should report 1 mistake.
    if ((solver.solutions() == 0) &&
        (totalHeuristicMistakes == 0) &&
        (totalNodes == 0))
        totalHeuristicMistakes = 1;
    wos << L"Total heuristic mistakes: " << totalHeuristicMistakes << endl;

    size_t nLeftovers = 0;
    wos << L"Total leftovers per depth:";
    const vector<vector<csp::Solver::Leftover> >& leftovers =
        solver.leftovers();
    for (size_t i = 0; i < leftovers.size(); i++)
    {
        nLeftovers += leftovers[i].size();
        wos << L" " << leftovers[i].size();
    }
    wos << endl;
    wos << L"Total leftovers: " << nLeftovers << endl;
    
    wos << L"Time limit (seconds): ";
    if (!solver.timeLimitEnabled())
        wos << L"unlimited";
    else
        wos << time2wstring(solver.timeLimit());
    wos << endl;

    wos << L"Node limit: ";
    if (!solver.nodeLimitEnabled())
        wos << L"unlimited";
    else
        wos << solver.nodeLimit();
    wos << endl;

    wos << L"Height limit: ";
    if (!solver.heightLimitEnabled())
        wos << L"unlimited";
    else
        wos << solver.heightLimit();
    wos << endl;

    wos << L"Constraint checks: "
        << solver.problem().totalCCKS()
        << endl;
    wos << L"Constraint check failures: "
        << solver.problem().failedCCKS()
        << endl;

    hash_map<size_t, ulonglong> propagations;
    wos << L"Constraint propagations: "
        << solver.problem().totalPropagations(propagations)
        << endl;

    wos << L"Constraint propagations per arity: ";
    hash_map<size_t, ulonglong>::const_iterator x;
    // This is *not* very clever, but speed is not an issue here.
    for (size_t i = 0, n = solver.problem().variables(); i <= n; i++)
    {
        x = propagations.find(i);
        if ((x != propagations.end()) && ((*x).second > 0))
            wos << (*x).first << L"/" << (*x).second << L" ";
    }
    wos << endl;

    wos << L"Constraint propagation failures: "
        << solver.problem().failedPropagations(propagations)
        << endl;

    wos << L"Constraint propagation failures per arity: ";
    // This is *not* very clever, but speed is not an issue here.
    for (size_t i = 0, n = solver.problem().variables(); i <= n; i++)
    {
        x = propagations.find(i);
        if ((x != propagations.end()) && ((*x).second > 0))
            wos << (*x).first << L"/" << (*x).second << L" ";
    }
    wos << endl;

    const csp::BitFlags& features = solver.features();

    wos << L"Static optimism percentage: "
        << solver.staticOptimismPercentage() << L"% (bucketing ";
    if (features.any(csp::Solver::StaticOptimismBucketing))
        wos << L"on";
    else
        wos << L"off";
    wos << L")" << endl;

    wos << L"Dynamic optimism percentage: "
        << solver.dynamicOptimismPercentage() << L"% (bucketing ";
    if (features.any(csp::Solver::DynamicOptimismBucketing))
        wos << L"on";
    else
        wos << L"off";
    wos << L")" << endl;

    wos << L"Greedy singleton instantiation: ";
    if (features.any(csp::Solver::GreedySingletonInstantiation))
        wos << L"on";
    else
        wos << L"off";
    wos << endl;

    wos << L"Loose constraints deactivation: ";
    if (features.any(csp::Solver::LooseConstraintsDeactivation))
        wos << L"on";
    else
        wos << L"off";
    wos << endl;

    const csp::Objective* objective = solver.objective();
    if (objective)
    {
        wos << L"Objective function '" << objective->name()
            << L"' calls/failures: "
            << objective->calls() << L"/" << objective->failures()
            << endl;
    }

    printStatistics(wos, solver);
}


void
printAlgorithm(
    wostream& wos,
    const csp::Branching& branching,
    const csp::Filter& filter)
{
    // Print the search algorithm name if the solver and filter
    // add up to a well known algorithm.  If not, print an abreviated
    // version of the combination.

    wos << L"Search algorithm: ";
    if (branching.shortName() == L"MC" &&
        filter.shortName() == L"AC-1")
        wos << L"Maintaining Arc Consistency 1 (MAC-1)";
    else if (branching.shortName() == L"MC" &&
             filter.shortName() == L"AC-3")
        wos << L"Maintaining Arc Consistency 3 (MAC-3)";
    else if (branching.shortName() == L"MC" &&
             filter.shortName() == L"AC-3d")
        wos << L"Maintaining Arc Consistency 3d (MAC-3d)";
    else if (branching.shortName() == L"MC" &&
             filter.shortName() == L"AC-3x")
        wos << L"Maintaining Arc Consistency 3x (MAC-3x)";
    else if (branching.shortName() == L"MC" &&
             filter.shortName() == L"AC-8")
        wos << L"Maintaining Arc Consistency 8 (MAC-8)";
    else if (branching.shortName() == L"MC" &&
             filter.shortName() == L"AC-2000")
        wos << L"Maintaining Arc Consistency 2000 (MAC-2000)";
    else if (branching.shortName() == L"MC" &&
             filter.shortName() == L"AC-2001")
        wos << L"Maintaining Arc Consistency 2001 (MAC-2001)";
    else if (branching.shortName() == L"K-Way" &&
             filter.shortName() == L"Dummy")
        wos << L"Generate And Test (G&T)";
    else if (branching.shortName() == L"K-Way" &&
             filter.shortName() == L"BC")
        wos << L"Backtracking (BT)";
    else if (branching.shortName() == L"K-Way" &&
             filter.shortName() == L"FP")
        wos << L"Forward Checking (FC)";
    else if (branching.shortName() == L"LC-MC" &&
             filter.shortName() == L"AC-1")
        wos << L"Local Changes w/ MAC 1 (LCMAC-1)";
    else if (branching.shortName() == L"LC-MC" &&
             filter.shortName() == L"AC-3")
        wos << L"Local Changes w/ MAC 3 (LCMAC-3)";
    else if (branching.shortName() == L"LC-MC" &&
             filter.shortName() == L"AC-3d")
        wos << L"Local Changes w/ MAC 3d (LCMAC-3d)";
    else if (branching.shortName() == L"LC-MC" &&
             filter.shortName() == L"AC-3x")
        wos << L"Local Changes w/ MAC 3x (LCMAC-3x)";
    else if (branching.shortName() == L"LC-MC" &&
             filter.shortName() == L"AC-8")
        wos << L"Local Changes w/ MAC 8 (LCMAC-8)";
    else if (branching.shortName() == L"LC-MC" &&
             filter.shortName() == L"AC-2000")
        wos << L"Local Changes w/ MAC 2000 (LCMAC-2000)";
    else if (branching.shortName() == L"LC-MC" &&
             filter.shortName() == L"AC-2001")
        wos << L"Local Changes w/ MAC 2001 (LCMAC-2001)";
    else
        wos << branching.fullName() + L" + " << filter.fullName()
            << L" (" << branching.shortName()
            << L"+" << filter.shortName() << L")";
    wos << endl;
}


void
printRefutationAnalysis(
    wostream& wos,
    const CommonOptions& options)
{
    assert(options.m_refutationAnalysis);

    wos << L"Refutation analysis time limit (seconds): ";
    if (csp::Resources::compare(
            options.m_raTimeLimit,
            csp::Solver::NoTimeLimit) == 0)
        wos << L"unlimited";
    else
        wos << time2wstring(options.m_raTimeLimit);
    wos << endl;

    wos << L"Refutation analysis depth limit: ";
    if (options.m_raDepthLimit == INT_MAX)
        wos << L"unlimited";
    else if (options.m_raDepthLimit == -1)
        wos << L"depth of the actual refutation";
    else
        wos << options.m_raDepthLimit;
    wos << endl;

    wos << L"Refutation analysis "
        << L"initial refutation size reduction: "
        << options.m_raInitialReduction << L"%"
        << endl
        << L"Refutation analysis "
        << L"new refutation size reduction: "
        << options.m_raReduction << L"%"
        << endl
        << L"Refutation analysis look-ahead level: "
        << options.m_raLookAheadLevel
        << endl
        << L"Refutation analysis lower bound look-ahead level: "
        << options.m_raLowerBoundLookAheadLevel
        << endl
        << L"Refutation analysis iterative deepening: "
        << (options.m_raIterativeDeepening ? L"on" : L"off")
        << endl
        << L"Refutation analysis restricted optimal refutations: "
        << (options.m_raRestrictedOptimalRefutations ? L"on" : L"off")
        << endl
        << L"Refutation analysis optimal refutation caching: "
        << (options.m_raOptimalRefutationCaching ? L"on" : L"off")
        << endl
        << L"Refutation analysis leftovers: "
        << ((options.m_solutionsRequested == CommonOptions::AllSolutions) ?
            L"on" : L"off")
        << endl
        << L"Refutation analysis optimism percentage: "
        << options.m_raOptimismPercentage << L"%"
        << endl
        << L"Refutation analysis "
        << L"dynamic upper bound threshold: ";

    if (options.m_raDynamicUpperBoundThreshold == SIZE_T_MAX)
        wos << L"off";
    else
        wos << L"on for (sub)problems over "
            << options.m_raDynamicUpperBoundThreshold
            << L" variables";

    wos << endl;

    wos << L"Refutation analysis rapid randomized restarts: ";
    if (options.m_raRapidRandomizedRestarts > 0)
        wos << options.m_raRapidRandomizedRestarts;
    else
        wos << L"off";
    wos << endl;

    wos << L"Refutation analysis flexibility: ";
    if (options.m_raFlexibility != -1)
        wos << options.m_raFlexibility;
    else
        wos << L"off";
    wos << endl;

    if (!options.m_raIstHeuristics.empty())
    {
        wos << L"Refutation analysis insoluble subtree heuristics:";
        size_t nHeuristics = options.m_raIstHeuristics.size();
        for (size_t i = 0; i < nHeuristics; i++)
        {
            wos << (i ? L", " : L" ");
            printHeuristic(wos, options.m_raIstHeuristics[i]);
        }
        wos << endl;
    }

    if (!options.m_raRrrHeuristics.empty())
    {
        wos << L"Pre-refutation analysis RRR heuristics:";
        size_t nHeuristics = options.m_raRrrHeuristics.size();
        for (size_t i = 0; i < nHeuristics; i++)
        {
            wos << (i ? L", " : L" ");
            printHeuristic(wos, options.m_raRrrHeuristics[i]);
        }
        wos << endl;
    }

    if (!options.m_raHeuristics.empty())
    {
        wos << L"Refutation analysis heuristics:";
        size_t nHeuristics = options.m_raHeuristics.size();
        for (size_t i = 0; i < nHeuristics; i++)
        {
            wos << (i ? L", " : L" ");
            printHeuristic(wos, options.m_raHeuristics[i]);
        }
        wos << endl;
    }
}
