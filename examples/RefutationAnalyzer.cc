// RefutationAnalyzer.cc -- Code dealing with refutation analysis.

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

// $Id: RefutationAnalyzer.cc,v 1.81 2009/05/06 05:33:52 tudor Exp $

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

#include "branchings/RefutationAnalysis.h"

#include "CommonOptions.h"
#include "Types.h"
#include "Print.h"
#include "Solver.h"
#include "LastPathSelections.h"
#include "RefutationAnalyzer.h"
#include "Conversions.h"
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


typedef hash_map<csp::Variable*, csp::Domain*> domains_type;


extern CommonOptions g_options;
ulonglong g_mistake;
wstring g_refutationInfo;
OverallRefutationAnalysisResult g_oraResult;

// FIXME: This would prevent MT code.  Fix, if easy.
static lps_type s_previousLPS;


void
refutationAnalyzer(
    CommonOptions& options,
    csp::Problem& problem,
    vector<csp::id_t>& refutationVariableIds,
    csp::Objective* objective,
    RefutationAnalysisResult& result);


void
refutationAnalyzerDeallocateStatics()
{
    lpsDeallocate(s_previousLPS);
}


void
printStatistics(
    wstring type,
    ulonglong index,
    int depth = 0,
    wstring badAssignments = L"")
{
    wostringstream message;

    message << type << L" " << index
            << L", occurrence_depth=" << depth;

    if (badAssignments != L"")
        message << L" (" << badAssignments << L")";

    message << L", singletons=N/A"
            << L", tree_size=N/A"
            << L", minimum_domain_size=N/A"
            << L", maximum_domain_size=N/A"
            << L", average_domain_size=N/A"
            << L", average_degree=N/A";

    ILOG(Notice, message.str());
}


template<class InputIterator>
void
printStatistics(
    wstring type,
    ulonglong index,
    InputIterator begin,
    InputIterator end,
    int depth = 0,
    wstring badAssignments = L"")
{
    size_t nVariables = 0;
    size_t minDomainSize = SIZE_T_MAX;
    size_t maxDomainSize = 0;
    size_t nSingletons = 0;
    long double treeSize = 1;
    long double averageDegree = 0;
    long double averageDomainSize = 0;

    for (InputIterator vi = begin; vi != end; ++vi)
    {
        csp::Variable& variable = **vi;
        size_t domainSize = variable.values();
        if (domainSize == 1)
            nSingletons++;
        treeSize *= domainSize;
        if (domainSize < minDomainSize)
            minDomainSize = domainSize;
        if (domainSize > maxDomainSize)
            maxDomainSize = domainSize;
        averageDegree += variable.degree();
        averageDomainSize += domainSize;
        nVariables++;
    }
    averageDegree /= nVariables;
    averageDomainSize /= nVariables;

    wostringstream message;

    message << type << L" " << index
            << L", occurrence_depth=" << depth;

    if (badAssignments != L"")
        message << L" (" << badAssignments << L")";

    message << L", singletons=" << nSingletons
            << L", tree_size=" << treeSize
            << L", minimum_domain_size=" << minDomainSize
            << L", maximum_domain_size=" << maxDomainSize
            << L", average_domain_size=" << averageDomainSize
            << L", average_degree=" << averageDegree;

    ILOG(Notice, message.str());
}


void
createDuplicateOriginalDomains(csp::Problem& problem, domains_type& domains)
{
    // Store the original domains of all the variables in the
    // problem copy here.  We use the ids of the values in the
    // domains in lastPathSelections() to find the addresses
    // of the values in the domains of the variables in the
    // problem copy.
    csp::Problem::variable_iterator k = problem.beginVariables();
    csp::Problem::variable_iterator ke = problem.endVariables();
    for (; k != ke; ++k)
        domains.insert(
            pair<csp::Variable*, csp::Domain*>(
                *k, new csp::Domain((**k).domain())));
}


void
restoreOriginalDomains(csp::Problem& problem, domains_type& domains)
{
    // Restore the domains of all the variables to their original
    // values, so that all values are properly deallocated.
    csp::Problem::variable_iterator k = problem.beginVariables();
    csp::Problem::variable_iterator ke = problem.endVariables();
    for (; k != ke; ++k)
    {
        csp::Variable& variable = **k;
        csp::Domain& originalDomain = *(domains.find(&variable)->second);
        variable.domain().swap(originalDomain);
    }
}


void
clearDuplicateOriginalDomains(domains_type& domains)
{
    domains_type::iterator di = domains.begin();
    domains_type::iterator die = domains.end();
    for (; di != die; ++di)
        delete (*di).second;
}


static void
raSetHeuristics(CommonOptions& options)
{
    if (options.m_raHeuristics.empty())
    {
        ILOG(Notice,
             L"The refutation analysis will use the "
             L"same heuristics as in the actual search");
        return;
    }

    wostringstream message;
    message << L"Activating the refutation analysis heuristics:";

    // Add here heuristics for use in the refutation analysis.
    options.clearHeuristics();

    size_t nHeuristics = options.m_raHeuristics.size();
    for (size_t i = 0; i < nHeuristics; i++)
    {
        message << ((i == 0) ? L" " : L", ");
        printHeuristic(message, options.m_raHeuristics[i]);
        options.addHeuristic(
            options.m_raHeuristics[i].m_name,
            options.m_raHeuristics[i].m_quality,
            options.m_raHeuristics[i].m_equivalence,
            options.m_raHeuristics[i].m_intervals);
    }

    ILOG(Notice, message.str());
}


static void
raSetIstHeuristics(CommonOptions& options)
{
    if (options.m_raIstHeuristics.empty())
        return;

    wostringstream message;
    message << L"Activating the insoluble subtree heuristics:";

    // Add insoluble subtree heuristics here for use in the refutation
    // analysis.
    options.clearHeuristics();

    size_t nHeuristics = options.m_raIstHeuristics.size();
    for (size_t i = 0; i < nHeuristics; i++)
    {
        message << ((i == 0) ? L" " : L", ");
        printHeuristic(message, options.m_raIstHeuristics[i]);
        options.addHeuristic(
            options.m_raIstHeuristics[i].m_name,
            options.m_raIstHeuristics[i].m_quality,
            options.m_raIstHeuristics[i].m_equivalence,
            options.m_raIstHeuristics[i].m_intervals);
    }

    ILOG(Notice, message.str());
}


static void
raSetRrrHeuristics(CommonOptions& options)
{
    if (options.m_raRrrHeuristics.empty())
    {
        ILOG(Notice,
             L"The pre-refutation analysis RRR will use the "
             L"same heuristics as in the actual search");
        return;
    }

    wostringstream message;
    message << L"Activating the pre-refutation analysis RRR heuristics:";

    // Add here heuristics for use in the pre-refutation analysis
    // rapid random restart strategy (which looks for a lower upper
    // bound on the refutation size).
    options.clearHeuristics();

    size_t nHeuristics = options.m_raRrrHeuristics.size();
    for (size_t i = 0; i < nHeuristics; i++)
    {
        message << ((i == 0) ? L" " : L", ");
        printHeuristic(message, options.m_raRrrHeuristics[i]);
        options.addHeuristic(
            options.m_raRrrHeuristics[i].m_name,
            options.m_raRrrHeuristics[i].m_quality,
            options.m_raRrrHeuristics[i].m_equivalence,
            options.m_raRrrHeuristics[i].m_intervals);
    }

    ILOG(Notice, message.str());
}


static bool
isPredefinedVariable(CommonOptions& options, const csp::Variable& variable)
{
    int maxDepth = options.m_predefinedVariables.size();
    for (int d = 0; d < maxDepth; d++)
    {
        size_t n = options.m_predefinedVariables[d].size();
        for (size_t i = 0; i < n; i++)
            if (variable.id() == options.m_predefinedVariables[d][i])
                return true;
    }

    return false;
}


static void
preInstantiateSingletons(
    csp::Problem& problem,
    csp::vlist_type& uninstantiatedVariables)
{
    ILOG(Debug, L"Pre-instantiating singletons...");

    csp::Problem::variable_iterator vi = problem.beginVariables();
    csp::Problem::variable_iterator vie = problem.endVariables();
    for (; vi != vie; ++vi)
    {
        csp::Variable& variable = **vi;
        if (find(uninstantiatedVariables.begin(),
                 uninstantiatedVariables.end(),
                 &variable) ==
            uninstantiatedVariables.end())
        {
            assert(csp::size_eq(variable.domain(), 1));
            variable.preInstantiate();
        }
    }
}


static void
uninstantiatePreInstantiatedSingletons(csp::Problem& problem)
{
    ILOG(Debug, L"Uninstantiating pre-instantiated singletons...");

    // This is required in case filtration wasn't successful.
    // Otherwise, the search will uninstantiate them.
    csp::Problem::variable_iterator vi = problem.beginVariables();
    csp::Problem::variable_iterator vie = problem.endVariables();
    for (; vi != vie; ++vi)
    {
        csp::Variable& variable = **vi;
        if (variable.isInstantiated())
            variable.postUninstantiate();
    }
}


static void
updateProblemConstraints(csp::Problem& problem)
{
    // Notify the constraints of the changes to the domains of the
    // variables involved.
    csp::Problem::constraint_iterator ci = problem.beginConstraints();
    csp::Problem::constraint_iterator cie = problem.endConstraints();
    for (; ci != cie; ++ci)
        (**ci).update();
}


void
getMistakeRefutationVariableIds(
    bool soluble,
    const vrv_type& mprvd,
    int mistake,
    vector<csp::id_t>& refutationVariableIds)
{
    csp::vlist_type tmp;

    if (soluble)
    {
        // We start from 1 here, because the first set of variables
        // are those whose assignments caused the mistake.
        assert(!mprvd[mistake].empty());
        for (size_t i = 1; i < mprvd[mistake].size(); i++)
            copy(mprvd[mistake][i].begin(),
                 mprvd[mistake][i].end(),
                 back_inserter(tmp));
    }
    else
    {
        // We're looking at an insoluble problem, so all variables
        // have to be counted.
        for (size_t m = 0; m < mprvd.size(); m++)
            for (size_t i = 0; i < mprvd[m].size(); i++)
                copy(mprvd[m][i].begin(),
                     mprvd[m][i].end(),
                     back_inserter(tmp));
    }

    // Remove duplicates.
    csp::vhash_type unique;
    copy(tmp.begin(), tmp.end(), inserter(unique, unique.begin()));

    refutationVariableIds.clear();
    csp::vhash_type::const_iterator k = unique.begin();
    csp::vhash_type::const_iterator ke = unique.end();
    for (; k != ke; ++k)
        refutationVariableIds.push_back((**k).id());

    // Sort, for eyeballing convenience.
    sort(refutationVariableIds.begin(), refutationVariableIds.end());
}


void
getLeftoverRefutationVariableIds(
    const csp::vhash_type& leftoverVariables,
    vector<csp::id_t>& refutationVariableIds)
{
    refutationVariableIds.clear();
    csp::vhash_type::const_iterator k = leftoverVariables.begin();
    csp::vhash_type::const_iterator ke = leftoverVariables.end();
    for (; k != ke; ++k)
        refutationVariableIds.push_back((**k).id());

    // Sort, for eyeballing convenience.
    sort(refutationVariableIds.begin(), refutationVariableIds.end());
}


void
getShorterRefutationVariableIds(
    const vector<vector<csp::id_t> >& shorterRefutationVariables,
    vector<csp::id_t>& refutationVariableIds)
{
    hash_set<csp::id_t> unique;

    for (size_t i = 0; i < shorterRefutationVariables.size(); i++)
        for (size_t j = 0; j < shorterRefutationVariables[i].size(); j++)
            unique.insert(shorterRefutationVariables[i][j]);

    refutationVariableIds.clear();
    hash_set<csp::id_t>::const_iterator k = unique.begin();
    hash_set<csp::id_t>::const_iterator ke = unique.end();
    for (; k != ke; ++k)
        refutationVariableIds.push_back(*k);

    // Sort, for eyeballing convenience.
    sort(refutationVariableIds.begin(), refutationVariableIds.end());
}


/*
 * This callback is invoked to check the validity of a refutation
 * obtained during the refutation analysis.  If the new refutation is
 * better than the previous one, this callback must update the upper
 * bounds.
 */
bool
genericRefutationCallback(csp::Solver& solver, bool&)
{
    CommonOptions options(g_options);

    // No timeouts allowed here.
    options.m_timeLimit = csp::Solver::NoTimeLimit;

    // Note that this makes a copy of the original problem.  That's
    // not what we want, we need the current subproblem, as the
    // solver currently knows it.  We'll have to trim it down.
    csp::Problem& problem = *clone(solver.problem());

    domains_type domains;
    createDuplicateOriginalDomains(problem, domains);

    // Get the definition of the refutation that was just found.
    csp::branchings::RefutationAnalysis& branching =
        dynamic_cast<csp::branchings::RefutationAnalysis&>(
            solver.branching());
    branching.currentRefutation(
        options.m_predefinedVariables,
        options.m_predefinedValues);

#ifndef NDEBUG
    ILOG(Debug0, L"Predefined Order:");
    for (int d = 0; d < (int)options.m_predefinedVariables.size(); d++)
    {
        wostringstream message;
        size_t size = options.m_predefinedVariables[d].size();
        for (size_t i = 0; i < size; i++)
            message << L" " << options.m_predefinedVariables[d][i];
        if (size)
            ILOG(Debug0, L"    Variables (" << d << L"):" << message.str());
    }
    for (int d = 0; d < (int)options.m_predefinedValues.size(); d++)
    {
        wostringstream message;
        size_t size = options.m_predefinedValues[d].size();
        for (size_t i = 0; i < size; i++)
            message << L" " << options.m_predefinedValues[d][i];
        if (size)
            ILOG(Debug0, L"    Values (" << d << L"):" << message.str());
    }
    ILOG(Debug0, L"End Of Predefined Order");
#endif

    csp::Solver::ActiveVariablesSet avs;
    csp::Solver::ActiveConstraintsSet acs;
    solver.buildActiveSets(solver.uninstantiatedVariables(), avs, acs);

    // We need to pre-instantiate all the variables that are not in
    // avs and are not predefined.  We can't remove them, because when
    // objective functions are used the probabilities/weights are
    // associated with tuples, and if at least one variable involved
    // in the constraint is still uninstantiated, we need the
    // constraint to determine, based on the value that will
    // eventually be assigned to that last variable, what is the
    // contribution of that constraint to the objective function
    // formula.  The easiest thing to do is to not remove any
    // variables and just trim their domains (and mark them as
    // pre-instantiated so that search will know to skip them).

    list<csp::Variable*> preInstantiatedVariables;
    csp::Problem::variable_iterator vi = problem.beginVariables();
    for (csp::Problem::variable_iterator next;
         vi != problem.endVariables(); vi = next)
    {
        next = vi; ++next;

        // Look for a variable with a matching id in avs.
        csp::Variable& variable = **vi;
        csp::id_t id = variable.id();
        csp::Variable& activeVariable = solver.problem().variable(id);
        bool isActive = csp::memberById(avs, variable);

        // Reduce the variable's domain appropriately.
        csp::Domain& domain = variable.domain();
        csp::Domain::iterator next2;
        for (csp::Domain::iterator di = domain.begin();
             di != domain.end(); di = next2)
        {
            next2 = di; ++next2;

            // If not found in activeDomain, remove.  We shouldn't
            // delete values here, as that may screw up constraints
            // (e.g. Table) that build auxiliary data structures based
            // on the values in the initial domain.
            if (!csp::memberById(activeVariable.domain(), **di))
                domain.erase(di);
        }

        // Not found in avs or predefined.
        if (activeVariable.isPreInstantiated() ||
            (!isActive && !isPredefinedVariable(options, variable)))
        {
            variable.preInstantiate();
            preInstantiatedVariables.push_back(&variable);
        }
    }

    /*
     * We can't use branch() to check a refutation, because individual
     * branching methods may operate in ways that are incompatible
     * with the Predefined heuristics.  For instance, binary branching
     * selects another variable after each value tried, but if the
     * same variable is to be used, it will not show up several times
     * (consecutively) in the Predefined variable ordering heuristic,
     * and that is so because branchForRefutationAnalysis() simply
     * isn't written that way (and can't be).  We use k-way.
     */
    options.m_branching = BRANCHING_KWay;

    // Make sure the only heuristics used are the predefined ones.
    options.m_predefinedHeuristics = true;

    // If we generate the search tree for the original problem,
    // generate also the search tree for the shorter refutations.
    if (g_options.m_searchTreeFileStem != L"")
        options.m_searchTreeFileStem =
            g_options.m_searchTreeFileStem + g_refutationInfo;

    // If we generate the problem graph for the original problem,
    // generate also the problem graph for the shorter refutations.
    if (g_options.m_problemGraphFileStem != L"")
        options.m_problemGraphFileStem =
            g_options.m_problemGraphFileStem + g_refutationInfo;

    options.m_refutationAnalysis = false;
    options.m_consistencyBeforeSearch = false;

    /// Greedy singleton instantation is disabled during the
    /// refutation analysis and should thus be disabled here as well.
    /// Automatically selecting singletons may prune more than was
    /// pruned during the refutation analysis for non-AC filters,
    /// causing a de-synchronization with the order saved in the
    /// predefined heuristics.
    options.m_greedySingletonInstantiation = false;

    SolverResult result;
    csp::Objective* objective =
        solver.objective() ? solver.objective()->clone() : 0;
    if (objective)
    {
        objective->connect(problem);
        restoreObjectiveState(objective);
    }
    ::solver(options, false, problem, 0, 0, 0, objective, result);
    if (objective)
        objective->disconnect();

    ulonglong nodes = branching.shortestRefutationNodes();

    list<csp::Variable*>::const_iterator pvi =
        preInstantiatedVariables.begin();
    list<csp::Variable*>::const_iterator pvie =
        preInstantiatedVariables.end();
    for (; pvi != pvie; ++pvi)
        (**pvi).postUninstantiate();

    restoreOriginalDomains(problem, domains);
    clearDuplicateOriginalDomains(domains);

    bool better = (result.m_nodes < nodes);

    if (better)
    {
        // Set the new upper bounds based on this refutation.
        branching.recordRefutationParameters(
            result.m_ccks,
            result.m_nodes,
            result.m_resources,
            result.m_height);
        branching.setRefutationNodesUpperBound(
            static_cast<ulonglong>(
                (result.m_nodes *
                 (100 - options.m_raReduction)) / 100));
        ILOG(Notice,
             L"  Shorter refutation found; " <<
             L"nodes/height/lower_bound: " <<
             result.m_nodes << L"/" <<
             result.m_height << L"/" <<
             branching.refutationSizeLowerBound(0));

        if (options.m_refutationVariables)
            ILOG(Notice,
                 L"  Shorter refutation's variables (" <<
                 result.m_refutationVariableIds.size() << L"): " <<
                 csp::printIdList(result.m_refutationVariableIds));
    }

    delete objective;
    delete &problem;
    return better;
}


static void
trimToLastSolution(
    const csp::Problem& originalProblem,
    csp::Problem& problem,
    int depth,
    csp::vlist_type& uninstantiatedVariables,
    bool analyzingLeftovers)
{
    // Used when analyzing leftovers.
    extern csp::Solution* s_lastSolution;
    extern hash_map<const csp::Variable*, int> s_instantiationDepths;

    // Used when analyzing mistakes occuring on paths leading upwards.
    extern csp::Solution* s_oldLastSolution;
    extern hash_map<const csp::Variable*, int> s_oldInstantiationDepths;

    csp::Solution*& solution =
        analyzingLeftovers ? s_lastSolution : s_oldLastSolution;
    hash_map<const csp::Variable*, int>& instantiationDepths =
        analyzingLeftovers ? s_instantiationDepths : s_oldInstantiationDepths;

    // Replace the domain of each variable instantiated below
    // `depth' with the value to which the variable was
    // instantiated in the last solution.  At the same time,
    // compute the list of uninstantiated variables.
    csp::Problem::variable_iterator vi = problem.beginVariables();
    csp::Problem::variable_iterator vie = problem.endVariables();
    for (; vi != vie; ++vi)
    {
        csp::Variable& variable = **vi;
        const csp::Variable& mirrorVariable =
            originalProblem.variable(variable.id());
        int instantiationDepth = instantiationDepths[&mirrorVariable];
        if (instantiationDepth < depth)
        {
            csp::Domain diffs;
            csp::id_t id = solution->lookup(mirrorVariable)->id();
            csp::Domain& domain = variable.domain();
            csp::Domain::iterator di = domain.begin();
            csp::Domain::iterator die = domain.end();
            for (csp::Domain::iterator next; di != die; di = next)
            {
                next = di; ++next;
                if ((*di)->id() != id)
                    diffs.splice(diffs.end(), domain, di);
            }

            // This assert is only valid for k-way.
            //assert(size_eq(domain, 1));

            if (csp::size_gt(domain, 1))
                uninstantiatedVariables.push_back(&variable);
        }
        else
            uninstantiatedVariables.push_back(&variable);
    }
}


static void
redoLeftoverAssignments(
    csp::Problem& problem,
    const csp::Solver::Leftover& leftover)
{
    // Leftover assignments.
    for (size_t i = 0; i < leftover.m_assignments.size(); i++)
    {
        csp::id_t id = leftover.m_assignments[i].first->id();
        csp::Variable& variable = problem.variable(id);
        csp::Domain& selection = *leftover.m_assignments[i].second;

        csp::Domain diffs;
        csp::Domain& domain = variable.domain();
        csp::Domain::iterator di = domain.begin();
        csp::Domain::iterator die = domain.end();
        csp::Domain::iterator next;
        for (; di != die; di = next)
        {
            next = di; ++next;
            if (!csp::memberById(selection, **di))
                diffs.splice(diffs.end(), domain, di);
        }
    }
}


template<class InputIterator>
static void
sortDomainsIfPredictable(InputIterator begin, InputIterator end)
{
    // If the predictable flag is set, sort the domains.
    if (csp::g_predictable)
        for_each(begin, end, mem_fun(&csp::Variable::sortDomain));
}


void
printTrivialRefutationAnalysisResults(CommonOptions& options)
{
    ILOG(Notice, L"Initial refutation's nodes/height: 0/0");
    if (options.m_refutationVariables)
        ILOG(Notice, L"Initial refutation's variables (0):");
    ILOG(Notice, L"Actual refutation's nodes/height: 0/0");
    if (options.m_refutationVariables)
        ILOG(Notice, L"Actual refutation's variables (0):");
    ILOG(Notice, L"Shortest refutation's nodes/height: 0/0");
    if (options.m_refutationVariables)
        ILOG(Notice, L"Shortest refutation's variables (0):");
    ILOG(Notice,
         L"Refutation improvement ratios " <<
         L"(nodes/height): 1/1");
    ILOG(Notice, L"Refutation size lower bound: 0");
    ILOG(Notice, L"Shortest refutation is optimal");
}


ulonglong
leftoversAnalyzer(
    csp::Solver& solver,
    int minimumDepth,
    ulonglong startingNumber)
{
    int count = 0;
    bool analyzingLeftovers = (minimumDepth == -1);

    // Analyze the section of the search tree between the last
    // solution found and the end of the search space, if such a
    // section exists.  Also, when a depth limit is given, this can
    // analyze the mistakes encountered on the way up when moving from
    // one solution to the next (something which cannot be covered
    // based on the last path selections).  See
    // currentSolutionAnalyzer() for details.

    if (analyzingLeftovers)
        g_oraResult.init();

    const csp::Problem& originalProblem = solver.problem();

    CommonOptions options(g_options);

    const vector<vector<csp::Solver::Leftover> >& leftovers =
        solver.leftovers();

    size_t limit = minimumDepth + 1;
    for (size_t i = leftovers.size(); i > limit; i--)
    {
        int depth = i - 1;

        for (size_t j = 0; j < leftovers[depth].size(); j++, count++)
        {
            const csp::Solver::Leftover& leftover = leftovers[depth][j];

            // Prepare a string with the leftover assignments.
            wostringstream wos;
            for (size_t x = 0; x < leftover.m_assignments.size(); x++)
            {
                if (x > 0)
                    wos << L" ";
                wos << leftover.m_assignments[x].first->id() << L"={"
                    << csp::printIds(*leftover.m_assignments[x].second)
                    << L"}";
            }
            wstring badAssignments = wos.str();

            if (leftover.m_nodes == leftover.m_assignments.size())
            {
                // Trivial leftover.
                g_oraResult.m_totalHeightRatio += 1;
                printStatistics(
                    analyzingLeftovers ? L"Leftover" : L"Mistake",
                    startingNumber + count,
                    depth, badAssignments);
                printTrivialRefutationAnalysisResults(options);
                continue;
            }

            csp::Problem& problem = *clone(originalProblem);
            csp::vlist_type uninstantiatedVariables;

            domains_type domains;
            createDuplicateOriginalDomains(problem, domains);

            trimToLastSolution(
                originalProblem, problem, depth,
                uninstantiatedVariables, analyzingLeftovers);
            redoLeftoverAssignments(problem, leftover);
            updateProblemConstraints(problem);

            // Solve the leftover problem.
            csp::vlist_type variables;
            copy(problem.beginVariables(),
                 problem.endVariables(),
                 back_inserter(variables));

            sortDomainsIfPredictable(variables.begin(), variables.end());

            preInstantiateSingletons(problem, uninstantiatedVariables);

            csp::Retraction& retraction = *createRetraction(problem, options);
            csp::Filter& filter = *createFilter(problem, retraction, options);

            filter.saveState(variables);

            problem.init();
            retraction.init();
            csp::Resources propagationResources;
            csp::Objective* objective = 0;
            if (solver.objective())
            {
                objective = solver.objective()->clone();
                objective->connect(problem);
                restoreObjectiveState(objective);
            }
            bool filterSuccess = filter.init(variables);
            bool objectiveSuccess = !objective || objective->isSatisfied();
            bool success = filterSuccess && objectiveSuccess;
            propagationResources.stop();
            filter.done();
            if (objective)
                objective->disconnect();
            retraction.done();
            problem.done();

            // Compute the tree size and the min/max domain size.
            printStatistics(
                analyzingLeftovers ? L"Leftover" : L"Mistake",
                startingNumber + count,
                variables.begin(),
                variables.end(),
                depth, badAssignments);

            if (!success)
            {
                ILOG(Error, L"Inconsistent sub-problem detected!");
                abort();
            }

            // Remember, the leftover data structure includes the
            // assignment that caused it, so we need to substract
            // them here.
            ulonglong actualRefutationNodes =
                leftover.m_nodes - leftover.m_assignments.size();
            int actualRefutationHeight = leftover.m_height - 1;

            ILOG(Notice,
                 L"Initial refutation's nodes/height: " <<
                 actualRefutationNodes << L"/" <<
                 actualRefutationHeight);

            vector<csp::id_t> refutationVariableIds;
            if (options.m_refutationVariables)
            {
                getLeftoverRefutationVariableIds(
                    leftover.m_variables,
                    refutationVariableIds);
                ILOG(Notice,
                     L"Initial refutation's variables (" <<
                     refutationVariableIds.size() << L"): " <<
                     printIdList(refutationVariableIds));
            }

            sortDomainsIfPredictable(
                problem.beginVariables(), problem.endVariables());

            if (!options.m_raIstHeuristics.empty())
            {
                /*
                 * We might be interested in generating mistake
                 * points with one heuristic (say min-domain), but
                 * compare against some other heuristic inside the
                 * insoluble subtree rooted at those mistake
                 * points.  For instance, when we analyze
                 * min-domain, we find that compared to the
                 * optimal refutation for a certain subtree it is
                 * 2 times slower.  We might also want to know how
                 * bad can we do in those insoluble subtrees.
                 * Running the search again using the
                 * anti-heuristic is the easiest thing to do.
                 * However, we have to keep in mind that the
                 * anti-heuristic may generate completely
                 * different mistake points, making the analysis
                 * irrelevant.  This is why here we have the
                 * option of only switching to the anti-heuristic
                 * _inside_ the insoluble subtrees, making sure
                 * that we're actually comparing the optimal
                 * refutation, the heuristic refutation and the
                 * anti-heuristic refutation on the same subtrees.
                 */
                raSetIstHeuristics(options);

                options.m_refutationAnalysis = false;
                SolverResult result;
                if (objective)
                {
                    objective->connect(problem);
                    restoreObjectiveState(objective);
                }
                ::solver(
                    options, false, problem, 0, 0, 0, objective, result);
                if (objective)
                    objective->disconnect();
                actualRefutationNodes = result.m_nodes;
                actualRefutationHeight = result.m_height;
                refutationVariableIds = result.m_refutationVariableIds;
                options.m_refutationAnalysis = true;
            }

            ILOG(Notice,
                 L"Actual refutation's nodes/height: " <<
                 actualRefutationNodes << L"/" <<
                 actualRefutationHeight);
            if (options.m_refutationVariables)
                ILOG(Notice,
                     L"Actual refutation's variables (" <<
                     refutationVariableIds.size() << L"): " <<
                     printIdList(refutationVariableIds));

            g_oraResult.m_totalActualRefutationNodes += actualRefutationNodes;

            g_refutationInfo =
                analyzingLeftovers ? L"-leftover" : L"-mistake" +
                longlong2wstring(startingNumber + count);

            ulonglong smallestRefutationNodes = actualRefutationNodes;
            int smallestRefutationHeight = actualRefutationHeight;
            vector<csp::id_t> smallestRefutationVariableIds = refutationVariableIds;
            if (options.m_raRapidRandomizedRestarts)
            {
                if (objective)
                {
                    objective->connect(problem);
                    restoreObjectiveState(objective);
                }
                raSetRrrHeuristics(options);
                rapidRandomizedRestarts(
                    options, problem, objective,
                    smallestRefutationNodes,
                    smallestRefutationHeight,
                    smallestRefutationVariableIds);
                if (objective)
                    objective->disconnect();
            }

            options.m_raNodeLimit = smallestRefutationNodes;

            // Run the refutation analysis.
            int previousDepthLimit = options.m_raDepthLimit;
            timeval previousTimeLimit = options.m_raTimeLimit;

            bool useActualRefutationHeight =
                (options.m_raDepthLimit == -1);
            if (useActualRefutationHeight)
                options.m_raDepthLimit = smallestRefutationHeight;

            options.m_timeLimit = options.m_raTimeLimit;

            raSetHeuristics(options);

            if (objective)
            {
                objective->connect(problem);
                restoreObjectiveState(objective);
            }

            RefutationAnalysisResult result;
            refutationAnalyzer(
                options, problem, refutationVariableIds,
                objective, result);

            if (objective)
                objective->disconnect();

            options.m_raTimeLimit = previousTimeLimit;
            options.m_raDepthLimit = previousDepthLimit;

            bool isOptimal = result.m_shortestRefutation.m_isOptimal;

            // Finalize the results.
            if (result.m_shortestRefutation.m_nodes)
            {
                smallestRefutationNodes =
                    result.m_shortestRefutation.m_nodes;
                smallestRefutationHeight =
                    result.m_shortestRefutation.m_height;
                if (options.m_refutationVariables)
                    getShorterRefutationVariableIds(
                        result.m_shortestRefutation.m_variables,
                        smallestRefutationVariableIds);
            }

            double nodesRatio =
                actualRefutationNodes ?
                (double(smallestRefutationNodes) /
                 double(actualRefutationNodes)) : 1;
            double heightRatio =
                (actualRefutationHeight == 0) ? 1 :
                double(smallestRefutationHeight) /
                double(actualRefutationHeight);

            g_oraResult.m_totalShortestRefutationNodes +=
                smallestRefutationNodes;
            g_oraResult.m_totalHeightRatio += heightRatio;
            g_oraResult.m_totalRefutationLowerBound +=
                ((result.m_shortestRefutation.m_lowerBound == 0) ?
                 result.m_initialRefutationLowerBound :
                 result.m_shortestRefutation.m_lowerBound);

            ILOG(Notice,
                 L"Shortest refutation's nodes/height: " <<
                 smallestRefutationNodes << L"/" <<
                 smallestRefutationHeight);
            if (options.m_refutationVariables)
                ILOG(Notice,
                     L"Shortest refutation's variables (" <<
                     smallestRefutationVariableIds.size() << L"): " <<
                     printIdList(smallestRefutationVariableIds));
            ILOG(Notice,
                 L"Refutation improvement ratios " <<
                 L"(nodes/height): " <<
                 nodesRatio << L"/" << heightRatio);
            ILOG(Notice,
                 L"Refutation size lower bound: " <<
                 ((result.m_shortestRefutation.m_lowerBound == 0) ?
                  result.m_initialRefutationLowerBound :
                  result.m_shortestRefutation.m_lowerBound));
            ILOG(Notice,
                 L"Shortest refutation " <<
                 (isOptimal ? L"is " : L"may be sub") <<
                 L"optimal");

            g_oraResult.m_isOptimalOverall =
                g_oraResult.m_isOptimalOverall && isOptimal;

            filter.restoreState(variables);
            uninstantiatePreInstantiatedSingletons(problem);

            restoreOriginalDomains(problem, domains);
            clearDuplicateOriginalDomains(domains);

            delete objective;
            delete &filter;
            delete &retraction;
            delete &problem;
        }
    }

    return count;
}


static void
adjustVariable(
    csp::Problem& problem,
    const domains_type& domains,
    const csp::Variable& lpsVariable,
    const csp::Domain& lpsDomain)
{
    csp::Variable& variable = problem.variable(lpsVariable.id());
    domains_type::const_iterator x = domains.find(&variable);
    assert(x != domains.end());
    csp::Domain& originalDomain = *(*x).second;

    // Put in domain only the values in lpsDomain.  Find
    // the corresponding value in the variable belonging to
    // the problem copy by matching its id with the ids of
    // the values in the domain copies stored in "domains".
    csp::Domain& domain = variable.domain();

    // We have to make a fresh copy because variable's domain may
    // already be instantiated to the value corresponding to the
    // previous mistake point at this level.
    domain = originalDomain;

    // Not the most efficient way, but this is not time critical.
    // Copy to diff the values corresponding to lpsDomain.
    csp::Domain diffs;
    csp::Domain::const_iterator cdi = lpsDomain.begin();
    csp::Domain::const_iterator cdie = lpsDomain.end();
    for (; cdi != cdie; ++cdi)
    {
        csp::Value& value = originalDomain.value((*cdi)->id());
        diffs.push_back(&value);
        domain.remove(&value);
    }

    // Swap.
    domain.swap(diffs);
}



static ulonglong
mistakePointTreeNodes(
    const csp::Solver& solver,
    int originatingDepth,
    size_t mistake)
{
    ulonglong nodes = 0;
    const vector<vector<ulonglong> >& mpn =
        solver.mistakePointNodes(originatingDepth);

    assert(mistake < mpn.size());
    assert(!mpn[mistake].empty());
    for (size_t d = 0, de = mpn[mistake].size(); d < de; d++)
        nodes += mpn[mistake][d];

    // Substract one, we don't want to count the root of the mistake
    // tree (which is an assignment we can't do anything about).
    return nodes - 1;
}


static int
mistakePointTreeHeight(
    const csp::Solver& solver,
    int originatingDepth,
    size_t mistake)
{
    const vector<vector<ulonglong> >& mpn =
        solver.mistakePointNodes(originatingDepth);

    assert(mistake < mpn.size());
    assert(!mpn[mistake].empty());

    // Substract one, we don't want to count the level introduced by
    // the root of the mistake tree (which is an assignment we can't
    // do anything about).
    return mpn[mistake].size() - 1;
}


void
analyzeMistake(
    csp::Solver& solver,
    CommonOptions& options,
    int depth,
    int mistakeIndex,
    vector<const csp::Variable*> pastVariables,
    vector<const csp::Domain*> pastDomains,
    vector<const csp::Variable*> currentVariables,
    vector<const csp::Domain*> currentDomains)
{
    const csp::Problem& originalProblem = solver.problem();
    const vrv_type* mprvd = options.m_refutationVariables ?
        &solver.mistakePointRefutationVariables(depth) : 0;

    wostringstream wos;
    for (size_t x = 0; x < currentVariables.size(); x++)
    {
        if (x > 0)
            wos << L" ";
        wos << currentVariables[x]->id() << L"={"
            << csp::printIds(*currentDomains[x]) << L"}";
    }
    wstring badAssignments = wos.str();

    vector<csp::id_t> refutationVariableIds;
    if (options.m_refutationVariables)
    {
        getMistakeRefutationVariableIds(
            true, *mprvd, mistakeIndex, refutationVariableIds);

        // FIXME: We should be able to do this even when we're not
        // keeping track of the variables involved in the refutation.
        // This is a terrible hack that should be fixed by
        // implementing LastPathSelection in a way similar to
        // Leftovers.  Not absolutely necessary now, but whenever this
        // gets implemented, it can be done by implementing *in
        // parallel* the alternative data structure and gradually
        // transitioning to it once ready.
        if (refutationVariableIds.empty())
        {
            // Trivial mistake.
            g_oraResult.m_totalHeightRatio += 1;
            printStatistics(L"Mistake", g_mistake, depth, badAssignments);
            printTrivialRefutationAnalysisResults(options);
            return;
        }
    }

    // The clone must contain all the variables in the
    // original problem, with their original domains!  We are
    // here at a point in the search where the problem's
    // variables have had their domains instantiated to the
    // values making up the solution, so re-creating the
    // configuration in place at a mistake point can only be
    // done if we start off from the original problem
    // configuration.
    csp::Problem& problem = *clone(originalProblem);

    domains_type domains;
    createDuplicateOriginalDomains(problem, domains);

    // Adjust all the variables in pastVariables &
    // currentVariables so that we can filter the problem
    // taking into consideration the values that have been
    // assigned to them.
    for (size_t x = 0; x < pastVariables.size(); x++)
        adjustVariable(
            problem, domains,
            *pastVariables[x], *pastDomains[x]);
    for (size_t x = 0; x < currentVariables.size(); x++)
        adjustVariable(
            problem, domains,
            *currentVariables[x], *currentDomains[x]);

    updateProblemConstraints(problem);

    csp::vlist_type variables;
    copy(problem.beginVariables(),
         problem.endVariables(),
         back_inserter(variables));

    sortDomainsIfPredictable(variables.begin(), variables.end());

    csp::Retraction& retraction = *createRetraction(problem, options);
    csp::Filter& filter = *createFilter(problem, retraction, options);

    filter.saveState(variables);

    // Compute the list of uninstantiated variables.  This is made of
    // past and current variables with domain sizes greater than 1 and
    // future variables (irrespective of domain size).
    csp::vlist_type uninstantiatedVariables;
    csp::vlist_const_iterator vi;
    for (vi = variables.begin(); vi != variables.end(); ++vi)
    {
        csp::Variable& variable = **vi;
        const csp::Variable& originalVariable =
            originalProblem.variable(variable.id());
        bool pastOrCurrent =
            csp::member(pastVariables, originalVariable) ||
            csp::member(currentVariables, originalVariable);

        // These asserts are only valid for k-way.
        //assert(!(csp::member(pastVariables, originalVariable) &&
        //         csp::size_gt(variable.domain(), 1)));
        //assert(!(csp::member(currentVariables, originalVariable) &&
        //         csp::size_gt(variable.domain(), 1)));

        if (!pastOrCurrent || csp::size_gt(variable.domain(), 1))
            uninstantiatedVariables.push_back(&variable);
    }

    preInstantiateSingletons(problem, uninstantiatedVariables);

    problem.init();
    retraction.init();
    csp::Resources propagationResources;
    csp::Objective* objective = 0;
    if (solver.objective())
    {
        objective = solver.objective()->clone();
        objective->connect(problem);
        restoreObjectiveState(objective);
    }
    bool filterSuccess = filter.init(variables);
    bool objectiveSuccess = !objective || objective->isSatisfied();
    bool success = filterSuccess && objectiveSuccess;
    propagationResources.stop();
    filter.done();
    if (objective)
        objective->disconnect();
    retraction.done();
    problem.done();

    // Compute the tree size and the min/max domain size.
    printStatistics(
        L"Mistake",
        g_mistake,
        uninstantiatedVariables.begin(),
        uninstantiatedVariables.end(),
        depth, badAssignments);

    // Clean up the list of uncertain variables, they're no
    // longer uncertain - we know they're not gonna be part of
    // the list of instantiated variables past this point
    // since this is a mistake point.
    currentVariables.clear();
    currentDomains.clear();

    // Find out the initial upper bounds.
    ulonglong actualRefutationNodes =
        mistakePointTreeNodes(solver, depth, mistakeIndex);
    int actualRefutationHeight =
        mistakePointTreeHeight(solver, depth, mistakeIndex);

    // actualRefutationNodes and actualRefutationHeight *can*
    // be 0 as a result of various limits being exceeded upon
    // entry in csp::Solver::search().  Same if there is an
    // objective function failure.  Nodes are not counted in
    // csp::Solver::search() if we immediately exit because we
    // exceed some resource or fail in the objective function.
    // That's why these can be 0.
    if ((actualRefutationNodes == 0) || (actualRefutationHeight == 0))
        success = false;

    if (success)
    {
        /* When we're preparing a (sub)problem for refutation
         * analysis, we're making a copy of the initial problem,
         * preInstantiating the variables that have already been
         * instantiated in the original problem at this stage (as per
         * the last path selections info), and running the refutation
         * analysis on the resulting problem.
         *
         * The upper bound is initially set to be the number
         * of nodes in the refutation as found by the original
         * algorithm.  As the exhaustive search for a better
         * refutation progresses, the upper bound is updated
         * to be the number of nodes in the best refutation so
         * far.  Note that even though the upper bound is
         * computed based on the number of _nodes_, it is
         * enforced on the number of _assignments_.  The
         * number of assignments is always smaller than the
         * number of nodes, so that's ok.  It is relatively
         * hard to match the 2 numbers, since nodes in a
         * search tree include all leaves, including AC
         * failures, nodes that exist for the sole purpose of
         * automatic selection of singletons, etc.
         */

        ILOG(Notice,
             L"Initial refutation's nodes/height: " <<
             actualRefutationNodes << L"/" <<
             actualRefutationHeight);

        if (options.m_refutationVariables)
            ILOG(Notice,
                 L"Initial refutation's variables (" <<
                 refutationVariableIds.size() << L"): " <<
                 printIdList(refutationVariableIds));

        sortDomainsIfPredictable(
            problem.beginVariables(), problem.endVariables());

        if (!options.m_raIstHeuristics.empty())
        {
            /*
             * We might be interested in generating mistake points
             * with one heuristic (say min-domain), but compare
             * against some other heuristic inside the insoluble
             * subtree rooted at those mistake points.  For instance,
             * when we analyze min-domain, we find that compared to
             * the optimal refutation for a certain subtree it is 2
             * times slower.  We might also want to know how bad can
             * we do in those insoluble subtrees.  Running the search
             * again using the anti-heuristic is the easiest thing to
             * do.  However, we have to keep in mind that the
             * anti-heuristic may generate completely different
             * mistake points, making the analysis irrelevant.  This
             * is why here we have the option of only switching to the
             * anti-heuristic _inside_ the insoluble subtrees, making
             * sure that we're actually comparing the optimal
             * refutation, the heuristic refutation and the
             * anti-heuristic refutation on the same subtrees.
             */
            raSetIstHeuristics(options);

            options.m_refutationAnalysis = false;
            SolverResult result;
            if (objective)
            {
                objective->connect(problem);
                restoreObjectiveState(objective);
            }
            ::solver(options, false, problem, 0, 0, 0, objective, result);
            if (objective)
                objective->disconnect();
            actualRefutationNodes = result.m_nodes;
            actualRefutationHeight = result.m_height;
            refutationVariableIds = result.m_refutationVariableIds;
            options.m_refutationAnalysis = true;
        }

        ILOG(Notice,
             L"Actual refutation's nodes/height: " <<
             actualRefutationNodes << L"/" <<
             actualRefutationHeight);

        if (options.m_refutationVariables)
            ILOG(Notice,
                 L"Actual refutation's variables (" <<
                 refutationVariableIds.size() << L"): " <<
                 printIdList(refutationVariableIds));

        g_oraResult.m_totalActualRefutationNodes += actualRefutationNodes;

        g_refutationInfo = L"-mistake" + longlong2wstring(g_mistake);

        // Try to find a tighter upper bound.
        ulonglong smallestRefutationNodes = actualRefutationNodes;
        int smallestRefutationHeight = actualRefutationHeight;
        vector<csp::id_t> smallestRefutationVariableIds = refutationVariableIds;
        if (options.m_raRapidRandomizedRestarts)
        {
            if (objective)
            {
                objective->connect(problem);
                restoreObjectiveState(objective);
            }
            raSetRrrHeuristics(options);
            rapidRandomizedRestarts(
                options, problem, objective,
                smallestRefutationNodes,
                smallestRefutationHeight,
                smallestRefutationVariableIds);
            if (objective)
                objective->disconnect();
        }

        options.m_raNodeLimit = smallestRefutationNodes;

        // Run the refutation analysis.
        int previousDepthLimit = options.m_raDepthLimit;
        timeval previousTimeLimit = options.m_raTimeLimit;

        bool useActualRefutationHeight =
            (options.m_raDepthLimit == -1);
        if (useActualRefutationHeight)
            options.m_raDepthLimit = smallestRefutationHeight;

        options.m_timeLimit = options.m_raTimeLimit;

        raSetHeuristics(options);

        if (objective)
        {
            objective->connect(problem);
            restoreObjectiveState(objective);
        }

        RefutationAnalysisResult result;
        refutationAnalyzer(
            options,
            problem,
            refutationVariableIds,
            objective,
            result);

        if (objective)
            objective->disconnect();

        options.m_raTimeLimit = previousTimeLimit;
        options.m_raDepthLimit = previousDepthLimit;

        bool isOptimal = result.m_shortestRefutation.m_isOptimal;

        // Finalize the results.
        if (result.m_shortestRefutation.m_nodes)
        {
            smallestRefutationNodes =
                result.m_shortestRefutation.m_nodes;
            smallestRefutationHeight =
                result.m_shortestRefutation.m_height;
            if (options.m_refutationVariables)
                getShorterRefutationVariableIds(
                    result.m_shortestRefutation.m_variables,
                    smallestRefutationVariableIds);
        }

        double nodesRatio =
            actualRefutationNodes ?
            (double(smallestRefutationNodes) /
             double(actualRefutationNodes)) : 1;
        double heightRatio =
            (actualRefutationHeight == 0) ? 1 :
            double(smallestRefutationHeight) /
            double(actualRefutationHeight);

        g_oraResult.m_totalShortestRefutationNodes +=
            smallestRefutationNodes;
        g_oraResult.m_totalHeightRatio += heightRatio;
        g_oraResult.m_totalRefutationLowerBound +=
            ((result.m_shortestRefutation.m_lowerBound == 0) ?
             result.m_initialRefutationLowerBound :
             result.m_shortestRefutation.m_lowerBound);

        ILOG(Notice,
             L"Shortest refutation's nodes/height: " <<
             smallestRefutationNodes << L"/" <<
             smallestRefutationHeight);
        if (options.m_refutationVariables)
            ILOG(Notice,
                 L"Shortest refutation's variables (" <<
                 smallestRefutationVariableIds.size() << L"): " <<
                 printIdList(smallestRefutationVariableIds));
        ILOG(Notice,
             L"Refutation improvement ratios " <<
             L"(nodes/height): " <<
             nodesRatio << L"/" << heightRatio);
        ILOG(Notice,
             L"Refutation size lower bound: " <<
             ((result.m_shortestRefutation.m_lowerBound == 0) ?
              result.m_initialRefutationLowerBound :
              result.m_shortestRefutation.m_lowerBound));
        ILOG(Notice,
             L"Shortest refutation " <<
             (isOptimal ? L"is " : L"may be sub") <<
             L"optimal");

        g_oraResult.m_isOptimalOverall =
            g_oraResult.m_isOptimalOverall && isOptimal;
    }
    else
    {
        // FIXME: This else branch should go away once we can
        // unconditionally detect and skip trivial mistakes early in
        // this function!
        g_oraResult.m_totalHeightRatio += 1;
        printTrivialRefutationAnalysisResults(options);
    }

    //done:
    filter.restoreState(variables);
    sortDomainsIfPredictable(variables.begin(), variables.end());
    uninstantiatePreInstantiatedSingletons(problem);

    restoreOriginalDomains(problem, domains);
    clearDuplicateOriginalDomains(domains);

    delete objective;
    delete &filter;
    delete &retraction;
    delete &problem;
}


void
printOverallRefutationAnalysisResults(const wstring& type, ulonglong n)
{
    wstring forType;

    if (type == L"insoluble-mistakes")
    {
        forType = L" for mistakes";
        assert(n == 1);
    }
    else if (type == L"insoluble-leftovers")
    {
        forType = L" for leftovers";
        assert(n == 0);
    }
    else if (type == L"insoluble-overall")
    {
        forType = L"";
        assert(n == 1);
    }
    else if (type == L"soluble-mistakes")
    {
        forType = L" for mistakes";
        //assert(n > 0);
    }
    else if (type == L"soluble-leftovers")
    {
        forType = L" for leftovers";
        // n can be 0, as we don't always look for leftovers.
    }
    else if (type == L"soluble-overall")
    {
        forType = L"";
        //assert(n > 0);
    }
    else
    {
        ILOG(Error, L"Unknown analysis type: " << type);
        assert(0);
        abort();
    }

    double overallNodesRatio =
        g_oraResult.m_totalActualRefutationNodes ?
        (double(g_oraResult.m_totalShortestRefutationNodes) /
         double(g_oraResult.m_totalActualRefutationNodes)) : 1;
    double overallHeightRatio = n ? g_oraResult.m_totalHeightRatio / n : 1;

    ILOG(Notice,
         L"Overall actual refutation nodes" << forType << L": " <<
         g_oraResult.m_totalActualRefutationNodes);
    ILOG(Notice,
         L"Overall shortest refutation nodes" << forType << L": " <<
         g_oraResult.m_totalShortestRefutationNodes);
    ILOG(Notice,
         L"Overall refutation improvement ratios" << forType << L" " <<
         L"(nodes/height): " <<
         overallNodesRatio << L"/" <<
         overallHeightRatio);
    ILOG(Notice,
         L"Overall refutation size lower bound" << forType << L": " <<
         g_oraResult.m_totalRefutationLowerBound);
    ILOG(Notice,
         L"Overall shortest refutation" << forType << L" " <<
         (g_oraResult.m_isOptimalOverall ? L"is " : L"may be sub") <<
         L"optimal");
}



// This is called every time a new solution is found.
void
currentSolutionAnalyzer(csp::Solver& solver)
{
    if (!solver.statistics().all(csp::Solver::LastPathSelections))
    {
        ILOG(Error,
             L"Last path selection statistics were not turned on; "
             L"can't perform refutation analysis");
        return;
    }

    ILOG(Info, L"Refutation analysis of current solution started...");

    bool firstSolution = (solver.solutions() == 1);

    if (firstSolution)
    {
        g_oraResult.init();

        // Make sure there is no prior global objective state for the
        // last solution found.  We need to start fresh.
        initializeObjectiveState();

        // Reset the mistake counter.
        g_mistake = 0;
    }

    // This boolean will be set to `false' at the first difference
    // between lps and previousLPS encountered.  For as long as lps
    // and previousLPS are the same, we process the variables (so we
    // know how to reduce their domains), but we discard mistake
    // points, because they have already been seen when previousLPS
    // *was* lps.  When we find the first solution, inSync is
    // obviously false, since previousLPS is empty.
    bool inSync = !firstSolution;
    assert(inSync == !s_previousLPS.empty());

    CommonOptions options(g_options);

    const lps_type& completeLPS = solver.lastPathSelections();
    lps_type lps;
    lpsCopy(lps, completeLPS);

    // Keep track of the variables that have been instantiated before
    // the current mistake point so that we take them out of the
    // problem before attempting to analyze the insoluble subproblem
    // corresponding to that mistake point.
    vector<const csp::Variable*> pastVariables;
    vector<const csp::Domain*> pastDomains;
    vector<const csp::Variable*> currentVariables;
    vector<const csp::Domain*> currentDomains;
    vlps_type::const_iterator vi, vie, pvi, pvie, pnext;
    ulonglong solutionMistakes = 0;

    for (size_t depth = 0, e = lps.size(); depth < e; depth++)
    {
        // Index of the mistake *at this depth*.
        int mistakeIndex = 0;
        const vlps_type& lpsd = lps[depth];
        vi = lpsd.begin(), vie = lpsd.end();
        assert(!inSync || (depth < s_previousLPS.size()));

        if (inSync)
        {
            // We drag the pointers to the previous set of last path
            // selections (lps) along if no differences have been
            // found yet between the previous and the current lps.
            const vlps_type& plpsd = s_previousLPS[depth];
            pvi = plpsd.begin(), pvie = plpsd.end();
        }

        for (vlps_type::const_iterator next; vi != vie; vi = next, pvi = pnext)
        {
            next = vi; ++next;

            if (inSync)
            {
                pnext = pvi;

                // No differences were found in any of the previous
                // steps, let's check what happens in this one.
                if (pvi == pvie)
                {
                    assert (vi != vie); // See condition of the for(;;).
                    // We must be over a <0,0> marker.  Mistake point
                    // starts here and continues until the next <0,0>
                    // marker, which may be at a higher depth.
                    assert((*vi).m_variable == 0 && (*vi).m_domain == 0);
                    currentVariables.clear();
                    currentDomains.clear();
                    mistakeIndex++;
                    inSync = false;

                    // Must first analyze info from leftovers, as the
                    // mistakes encountered on the way up when moving
                    // from one solution to the next cannot be found
                    // in the last path selections (but can be found
                    // in the leftovers).
                    ILOG(Notice,
                         L"Looking at mistakes w/ depth > " << depth <<
                         L"...");
                    ulonglong nUpwardsMistakes =
                        leftoversAnalyzer(solver, depth, g_mistake + 1);
                    g_mistake += nUpwardsMistakes;
                    solutionMistakes += nUpwardsMistakes;
                    ILOG(Notice,
                         L"Looking at mistakes w/ depth > " << depth <<
                         L"... done");
                }
                else
                {
                    // Neither lps (previous or current) has reached
                    // the end at this depth yet.  Assert equality.
                    assert(((*vi).m_variable == (*pvi).m_variable));
                    assert(((*vi).m_domain == 0 && (*pvi).m_domain == 0) ||
                           (*(*vi).m_domain == *(*pvi).m_domain));
                    ++pnext;

                    if ((*vi).m_variable || (*vi).m_domain)
                    {
                        // Append a new assignment.
                        currentVariables.push_back((*vi).m_variable);
                        currentDomains.push_back((*vi).m_domain);
                    }
                    else
                    {
                        // On a <0,0> marker.  Discard current assignments.
                        currentVariables.clear();
                        currentDomains.clear();
                        mistakeIndex++;
                    }
                }

                continue;
            }
            else
            {
                // Keep accumulating until a <0,0> marker is encountered.
                if ((*vi).m_variable || (*vi).m_domain)
                {
                    currentVariables.push_back((*vi).m_variable);
                    currentDomains.push_back((*vi).m_domain);
                    continue;
                }

                // A marker has been found, which means we found a
                // mistake point, so we allow the corresponding
                // refutation analysis to proceed.
            }

            assert(!inSync);
            assert(!(*vi).m_variable && !(*vi).m_domain);
            g_mistake++;
            solutionMistakes++;

            analyzeMistake(
                solver, options, depth, mistakeIndex,
                pastVariables, pastDomains,
                currentVariables, currentDomains);

            mistakeIndex++;
            currentVariables.clear();
            currentDomains.clear();
        }

        copy(currentVariables.begin(),
             currentVariables.end(),
             back_inserter(pastVariables));
        copy(currentDomains.begin(),
             currentDomains.end(),
             back_inserter(pastDomains));
        currentVariables.clear();
        currentDomains.clear();
    }

    // Deallocate the working copy.
    lpsDeallocate(lps);

    // Save completeLPS in previousLPS.
    lpsCopy(s_previousLPS, completeLPS);

    wstring s = (solutionMistakes == 1) ? L"" : L"s";
    ILOG(Info,
         L"Refutation analysis of current solution completed (" <<
         solutionMistakes << L" new mistake" << s << L")");
}


void
insolubleProblemAnalyzer(csp::Solver& solver)
{
    ILOG(Info, L"Refutation analysis of insoluble problem started...");

    if (solver.solutions())
    {
        ILOG(Error,
             L"Unexpected solution found!" << endl <<
             L"Refutation analysis aborted");
        return;
    }

    g_oraResult.init();

    // Make sure there is no prior global objective state for the
    // last solution found.  We need to start fresh.
    initializeObjectiveState();

    CommonOptions options(g_options);

    // Find out the initial upper bounds.
    ulonglong actualRefutationNodes = solver.totalNodes();
    int actualRefutationHeight = solver.maximumSearchDepth() + 1;

    csp::Problem& problem = *clone(solver.problem());

    // Compute the tree size and the min/max domain size.  Let this be
    // printed as "Mistake 0", even though it is not technically a
    // mistake.  Note that printOverallRefutationAnalysisResults()
    // assumes this is what we do.
    printStatistics(
        L"Mistake",
        g_mistake,
        problem.beginVariables(),
        problem.endVariables());

    ILOG(Notice,
         L"Initial refutation's nodes/height: " <<
         actualRefutationNodes << L"/" <<
         actualRefutationHeight);

    vector<csp::id_t> refutationVariableIds;
    if (options.m_refutationVariables)
    {
        getMistakeRefutationVariableIds(
            false, solver.mistakePointRefutationVariables(0), 0,
            refutationVariableIds);
        ILOG(Notice,
             L"Initial refutation's variables (" <<
             refutationVariableIds.size() << L"): " <<
             printIdList(refutationVariableIds));
    }

    csp::vlist_type variables;
    copy(problem.beginVariables(),
         problem.endVariables(),
         back_inserter(variables));

    csp::Retraction& retraction = *createRetraction(problem, options);
    csp::Filter& filter = *createFilter(problem, retraction, options);

    filter.saveState(variables);

    problem.init();
    retraction.init();
    csp::Resources propagationResources;
    csp::Objective* objective = 0;
    if (solver.objective())
    {
        objective = solver.objective()->clone();
        objective->connect(problem);
        restoreObjectiveState(objective);
    }
    filter.init(variables);
    propagationResources.stop();
    filter.done();
    if (objective)
        objective->disconnect();
    retraction.done();
    problem.done();

    if (!options.m_raIstHeuristics.empty())
    {
        // See comment in currentSolutionAnalyzer().
        raSetIstHeuristics(options);

        options.m_refutationAnalysis = false;
        if (objective)
        {
            objective->connect(problem);
            restoreObjectiveState(objective);
        }
        SolverResult result;
        ::solver(options, false, problem, 0, 0, 0, objective, result);
        if (objective)
            objective->disconnect();
        actualRefutationNodes = result.m_nodes;
        actualRefutationHeight = result.m_height;
        refutationVariableIds = result.m_refutationVariableIds;
        options.m_refutationAnalysis = true;
    }

    ILOG(Notice,
         L"Actual refutation's nodes/height: " <<
         actualRefutationNodes << L"/" <<
         actualRefutationHeight);

    if (options.m_refutationVariables)
        ILOG(Notice,
             L"Actual refutation's variables (" <<
             refutationVariableIds.size() << L"): " <<
             printIdList(refutationVariableIds));

    g_oraResult.m_totalActualRefutationNodes += actualRefutationNodes;

    g_refutationInfo = L"-mistake" + longlong2wstring(g_mistake);

    // Try to find a tighter upper bound.
    ulonglong smallestRefutationNodes = actualRefutationNodes;
    int smallestRefutationHeight = actualRefutationHeight;
    vector<csp::id_t> smallestRefutationVariableIds = refutationVariableIds;
    if (options.m_raRapidRandomizedRestarts)
    {
        if (objective)
        {
            objective->connect(problem);
            restoreObjectiveState(objective);
        }
        raSetRrrHeuristics(options);
        rapidRandomizedRestarts(
            options, problem, objective,
            smallestRefutationNodes,
            smallestRefutationHeight,
            smallestRefutationVariableIds);
        if (objective)
            objective->disconnect();
    }

    options.m_raNodeLimit = smallestRefutationNodes;

    options.m_timeLimit = options.m_raTimeLimit;

    bool useActualRefutationHeight =
        (options.m_raDepthLimit == -1);

    int previousDepthLimit = options.m_raDepthLimit;
    timeval previousTimeLimit = options.m_raTimeLimit;

    if (useActualRefutationHeight)
        options.m_raDepthLimit = smallestRefutationHeight;

    raSetHeuristics(options);

    RefutationAnalysisResult result;
    if (objective)
    {
        objective->connect(problem);
        restoreObjectiveState(objective);
    }
    refutationAnalyzer(
        options, problem, refutationVariableIds, objective, result);
    if (objective)
    {
        objective->disconnect();
        delete objective;
    }

    options.m_raTimeLimit = previousTimeLimit;
    options.m_raDepthLimit = previousDepthLimit;

    bool isOptimal = result.m_shortestRefutation.m_isOptimal;

    // Finalize the results.
    if (result.m_shortestRefutation.m_nodes)
    {
        smallestRefutationNodes =
            result.m_shortestRefutation.m_nodes;
        smallestRefutationHeight =
            result.m_shortestRefutation.m_height;
        if (options.m_refutationVariables)
            getShorterRefutationVariableIds(
                result.m_shortestRefutation.m_variables,
                smallestRefutationVariableIds);
    }

    double nodesRatio =
        actualRefutationNodes ?
        (double(smallestRefutationNodes) /
         double(actualRefutationNodes)) : 1;
    double heightRatio =
        (actualRefutationHeight == 0) ? 1 :
        double(smallestRefutationHeight) /
        double(actualRefutationHeight);

    g_oraResult.m_totalShortestRefutationNodes +=
        smallestRefutationNodes;
    g_oraResult.m_totalHeightRatio += heightRatio;
    g_oraResult.m_totalRefutationLowerBound +=
        ((result.m_shortestRefutation.m_lowerBound == 0) ?
         result.m_initialRefutationLowerBound :
         result.m_shortestRefutation.m_lowerBound);

    // We print it as both the per-mistake-point and "overall" for
    // easier post-processing and scripting...
    ILOG(Notice,
         L"Shortest refutation's nodes/height: " <<
         smallestRefutationNodes << L"/" <<
         smallestRefutationHeight);
    if (options.m_refutationVariables)
        ILOG(Notice,
             L"Shortest refutation's variables (" <<
             smallestRefutationVariableIds.size() << L"): " <<
             printIdList(smallestRefutationVariableIds));
    ILOG(Notice,
         L"Refutation improvement ratios (nodes/height): " <<
         nodesRatio << L"/" << heightRatio);
    ILOG(Notice,
         L"Refutation size lower bound: " <<
         (result.m_shortestRefutation.m_lowerBound == 0 ?
          result.m_initialRefutationLowerBound :
          result.m_shortestRefutation.m_lowerBound));
    ILOG(Notice,
         L"Shortest refutation " <<
         (isOptimal ? L"is " : L"may be sub") <<
         L"optimal");

    g_oraResult.m_isOptimalOverall =
        g_oraResult.m_isOptimalOverall && isOptimal;

    printOverallRefutationAnalysisResults(L"insoluble-mistakes", 1);

    // Print leftovers only if all solutions were requested, so that
    // the output is consistent with soluble instances.
    if (g_options.m_solutionsRequested == CommonOptions::AllSolutions)
    {
        // There are no leftovers.  Really.
        OverallRefutationAnalysisResult mistakeResult = g_oraResult;
        g_oraResult.init();
        printOverallRefutationAnalysisResults(L"insoluble-leftovers", 0);

        // Restore the results for the only mistake encountered and print
        // them as the overall result.
        g_oraResult = mistakeResult;
    }
    
    printOverallRefutationAnalysisResults(L"insoluble-overall", 1);

    filter.restoreState(variables);

    delete &filter;
    delete &retraction;
    delete &problem;

    ILOG(Info, L"Refutation analysis of insoluble problem completed");
}


void
printSolubleProblemRefutationAnalysisStatistics(csp::Solver& solver)
{
    ulonglong nLeftovers = 0;

    printOverallRefutationAnalysisResults(
        L"soluble-mistakes", g_mistake);

    if (g_options.m_solutionsRequested == CommonOptions::AllSolutions)
    {
        /// Analyze the leftovers.  Turned on if all solutions are
        /// requested or if an objective function is installed (in
        /// which case the search should look for all the
        /// solutions anyway).  Obviously, leftovers cannot exist
        /// for insoluble problems.
        ILOG(Info, L"Refutation analysis of leftovers started...");

        // Save the mistake statistics.
        extern OverallRefutationAnalysisResult g_oraResult;
        OverallRefutationAnalysisResult mistakeResults = g_oraResult;
        g_oraResult.init();
        nLeftovers = leftoversAnalyzer(solver, -1, 1);
        printOverallRefutationAnalysisResults(
            L"soluble-leftovers", nLeftovers);

        ILOG(Info, L"Refutation analysis of leftovers completed");

        // Add the mistake statistics to the leftover statistics.
        g_oraResult.add(mistakeResults);
    }

    printOverallRefutationAnalysisResults(
        L"soluble-overall", g_mistake + nLeftovers);
}


void
getUninstantiatedVariables(
    csp::Problem& problem,
    vector<csp::Variable*>& uninstantiatedVariables)
{
    csp::Problem::variable_iterator i = problem.beginVariables();
    csp::Problem::variable_iterator ie = problem.endVariables();
    for (; i != ie; ++i)
        if (!(*i)->isPreInstantiated())
            uninstantiatedVariables.push_back(*i);
}


void
idsToVariables(
    csp::Problem& problem,
    vector<csp::id_t>& ids,
    csp::vlist_type& variables)
{
    size_t n = ids.size();
    for (size_t i = 0; i < n; i++)
        variables.push_back(&problem.variable(ids[i]));
    
}


void
selectVariablesRandomly(
    vector<csp::Variable*>& source,
    csp::vlist_type& destination,
    size_t n)
{
    extern csp::Randomizer* g_randomizer;
    vector<csp::Variable*> copy = source;

    assert(n <= source.size());
    for (size_t i = 0; i < n; i++)
    {
        size_t size = copy.size();

        if (size == 0)
        {
            ILOG(Error, L"Invalid number of uninstantiated variables!");
            abort();
        }

        size_t index = g_randomizer->next(size);
        csp::Variable& variable = *copy[index];
        destination.push_back(&variable);
        size--;
        copy[index] = copy[size];
        copy.resize(size);
    }

    // Sort, for eyeballing convenience.
    destination.sort(csp::id_less<const csp::Variable*>());
}


/*
 * Search for a shorter refutation inside a particular mistake
 * subtree.  The problem must be an insoluble subproblem corresponding
 * to a given mistake point.
 */
void
refutationAnalyzer(
    CommonOptions& options,
    csp::Problem& problem,
    vector<csp::id_t>& refutationVariableIds,
    csp::Objective* objective,
    RefutationAnalysisResult& result)
{
    csp::Retraction& retraction =
        *createRetraction(problem, options);
    csp::Filter& filter =
        *createFilter(problem, retraction, options);
    csp::branchings::RefutationAnalysis& branching =
        *new csp::branchings::RefutationAnalysis(problem);

    extern csp::Randomizer* g_randomizer;
    csp::Solver solver(problem, branching, filter, retraction, *g_randomizer);

    solver.setObjective(objective);

#if 0
    if (filter.restoresGAC())
    {
        // I believe this should not be commented out.  I added it
        // after I started the thesis experiments, and since I wanted
        // those experiments to all be executed with the same exact
        // code, I didn't feel like uncommenting it.  Plus, on a small
        // test I ran with QuasiGroups, it didn't seem to provide such
        // a huge improvement - on the contrary, it made things
        // slightly slower (probably due to the additional processing
        // involved in the instantiation of singletons).  Your mileage
        // may vary.
        ILOG(Error, L"Yes, it does!");
        csp::BitFlags::Flags features = csp::Solver::NoFeatures;
        if (options.m_greedySingletonInstantiation)
            features |= csp::Solver::GreedySingletonInstantiation;
        if (!solver.setFeatures(features))
        {
            ILOG(Error, L"Can't activate features");
            assert(0);
            abort();
        }
    }
#endif

    solver.setStatistics(
        csp::Solver::Nodes |
        csp::Solver::LastPathSelections);

    // When the refutation analysis is on, we don't want the
    // filtration to enforce consistency at the beginning because if
    // non-AC filters are executed several times they may find more
    // stuff to throw out, causing the problem that will be fed to the
    // verification callback to be slightly different than the one for
    // which the analysis is perfomed.  FIXME: Not sure the !filter
    // test here is really necessary.
    if (!filter.restoresGAC())
        solver.setConsistencyBeforeSearch(false);

    solver.setTimeLimit(options.m_timeLimit);
    // Node counting is disabled during refutation analysis.  We could
    // technically activate it, but I don't see the point, really.

    branching.setRefutationCallback(genericRefutationCallback);
    branching.setRefutationsLimit(options.m_raRefutationsLimit);
    branching.setRefutationSizeGoal(options.m_raRefutationSizeGoal);
    branching.setRefutationHeightUpperBound(
        options.m_raDepthLimit,
        options.m_raFlexibility);
    branching.setIterativeDeepening(options.m_raIterativeDeepening);
    branching.setLookAheadLevel(options.m_raLookAheadLevel);
    branching.setProgressReportingDepthLimit(
        options.m_raProgressReportingDepthLimit);
    branching.setLowerBoundLookAheadLevel(
        options.m_raLowerBoundLookAheadLevel);
    branching.setDynamicUpperBoundThreshold(
        options.m_raDynamicUpperBoundThreshold);
    branching.setOptimalRefutationCaching(
        options.m_raOptimalRefutationCaching);
    branching.setOptimismPercentage(
        options.m_raOptimismPercentage);
    branching.setRefutationNodesUpperBound(
        static_cast<ulonglong>(
            (options.m_raNodeLimit *
             (100 - options.m_raInitialReduction)) / 100));

    registerHeuristics(options, solver);

    options.m_solution = 0;
    options.m_outOfMemory = false;

    result.m_timeLimitExceeded = false;

    if (options.m_raRestrictedOptimalRefutations)
    {
        vector<csp::Variable*> uninstantiatedVariables;
        getUninstantiatedVariables(problem, uninstantiatedVariables);

        csp::vlist_type refutationVariables;
        idsToVariables(problem, refutationVariableIds, refutationVariables);

        ILOG(Notice,
             L"Restricting the set of variables involved"
             L" in the refutation for mistake " << g_mistake <<
             L" to " << refutationVariableIds.size() <<
             L" variable(s): " <<
             csp::printIdList(refutationVariableIds) << L" (out of " <<
             uninstantiatedVariables.size() << L" still uninstantiated)");
        branching.setRestrictedRefutationVariables(refutationVariables);
    }
    else if (options.m_raRandomlyRestrictedOptimalRefutations)
    {
        vector<csp::Variable*> uninstantiatedVariables;
        getUninstantiatedVariables(problem, uninstantiatedVariables);

        csp::vlist_type refutationVariables;
        size_t n = refutationVariableIds.size();
        selectVariablesRandomly(
            uninstantiatedVariables, refutationVariables, n);

        ILOG(Notice,
             L"Randomly restricting the set of variables involved"
             L" in the refutation for mistake " << g_mistake <<
             L" to " << refutationVariables.size() <<
             L" variable(s): " <<
             csp::printIds(refutationVariables) << L" (out of " <<
             uninstantiatedVariables.size() << L" still uninstantiated)");
        branching.setRestrictedRefutationVariables(refutationVariables);
    }

#ifndef NDEBUG
    ulonglong solutions = solver.search();
    assert(solutions == 0);
#else
    solver.search();
#endif

    result.m_timeLimitExceeded = solver.timeLimitExceeded();

    // Note here that the result.m_shortestRefutation object is not
    // filled in if the function returns false.  This may lead to us
    // reporting the initial lower bound rather than the slightly
    // higher one that may have been computed during the failed
    // attempt to find an improved refutation.  It should be noted
    // however that the difference is rather small, i.e. the depth
    // limit of the iterative deepening loop.
    if (!branching.shortestRefutation(result.m_shortestRefutation))
        result.m_shortestRefutation.m_nodes = 0;
    result.m_initialRefutationLowerBound =
        branching.initialRefutationSizeLowerBound();

    unregisterHeuristics(solver);

    delete &branching;
    delete &filter;
    delete &retraction;
}
