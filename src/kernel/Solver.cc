// Solver.cc -- The implementation of the solver class.

/*
 * Copyright (C) 1997-1998, 2003-2005 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Solver.cc,v 1.57 2010/04/17 21:44:01 tudor Exp $

#include <csp.h>
#include "../filters/Dummy.h"


CSP_NAMESPACE_BEGIN(csp);


#define ILOG(level, message) CSP_LOG(L"csp::Solver", level, message)


// Note the "any" meaning!
#define MustCompute(flags) (m_statistics.any(flags))
#define FeatureActive(flag) (m_features.any(flag))


// These are all the statistics whose computation depends on the
// computation of the last path selections.
#define LastPathSelectionsDependents\
            (LastPathSelections |\
             Backdoor |\
             BranchingAssignments)
// These are all the statistics whose computation depends on the
// computation of the number of nodes in the search tree.  I've added
// LastPathSelections as of Feb. 11th, 2007 because when we search for
// all the solutions and activate LastPathSelections, leftovers are
// computed, and for that we need the number of nodes.
#define NodesDependents\
            (Nodes |\
             LastPathSelections |\
             AverageUninstantiatedVariables |\
             AverageModifiedVariables |\
             AverageDomainSize |\
             AverageActiveConstraints |\
             AverageVariableDegree |\
             AverageConstrainedness |\
             AverageConstraintDensity |\
             AverageConstraintTightness |\
             AverageLooseConstraints)
// These are all the statistics whose computation depends on the
// computation of the number of leaves in the search tree.
#define LeavesDependents\
            (Leaves |\
             AverageDomainSize)


const timeval Solver::NoTimeLimit = { LONG_MAX, INT_MAX };
const ulonglong Solver::NoNodeLimit = ULONGLONG_MAX;
const int Solver::NoHeightLimit = INT_MAX;
const vlist_type Solver::s_empty;
const vlist_type Solver::s_all;
const vector<pair<double, double> > s_intervals;


// FIXME: Remove this!
static string
wstring2string(const wstring& ws)
{
    if (ws.empty())
        return "";

    mbstate_t state;
    memset(&state, '\0', sizeof(mbstate_t));

    // On Unix, wchar_t is 32 bits, and the UTF-8 representation can
    // take up to 6 characters.  On Windows, wchar_t is 16 bits and
    // the UTF-8 representation can take at most 3 characters.
    size_t length = ((sizeof(wchar_t) / 2) * 3) * ws.size();
    char* tmp = new char[length + 1];
    const wchar_t* src = ws.c_str();
    length = wcsrtombs(tmp, &src, length + 1, &state);

    if (length == static_cast<size_t>(-1))
    {
        delete[] tmp;
        throw invalid_argument("std::wstring");
    }

    string s(tmp);
    delete[] tmp;
    return s;
}


Solver::Solver(
    Problem& problem,
    Branching& branching,
    Filter& filter,
    Retraction& retraction,
    Randomizer& randomizer,
    bool consistencyBeforeSearch) :
    m_problem(problem),
    m_searching(false),
    m_branching(branching),
    m_filter(filter),
    m_retraction(retraction),
    m_randomizer(randomizer),
    m_objective(0),
    m_uninstantiatedVariables(),
    m_depth(-1),
    m_jumpDepth(-1),
    m_problemGraphFileStem(L""),
    m_problemGraphGenerationDepth(-1),
    m_searchTreeFileStem(L""),
    m_searchTreeGenerationDepth(INT_MAX),
    m_searchTreeNodeIndex(0),
    m_staticOptimismPercentage(0),
    m_dynamicOptimismPercentage(0),
    m_totalInstantiatedVariables(0),
    m_timeLimitExceeded(false),
    m_timeLimit(NoTimeLimit),
    m_nodeLimitExceeded(false),
    m_nodeLimit(NoNodeLimit),
    m_heightLimitExceeded(false),
    m_heightLimit(NoHeightLimit),
    m_propagationIsRestorable(false),
    m_maximumSearchDepth(-1),
    m_solutionDepth(-1),
    m_previousIndentationLevelPlaceholder(
        const_cast<int*>(&csp::g_cspLog->indentationLevelPlaceholder()))
{
    m_solutions.push_back(0);
    m_solutionCallbacks.push_back(0);
    m_evaluationCallbacks.push_back(0);
    m_weightDecayCallbacks.push_back(0);
    m_moreSolutionsNeeded.push_back(true);
    m_completionCallback = 0;

    setConsistencyBeforeSearch(consistencyBeforeSearch);

    /* This is just an estimate.  Filters like NC can make these two
       grow more than the number of variables.  */
    if (MustCompute(NodesDependents))
        m_nodes.reserve(m_problem.variables());
    if (MustCompute(LeavesDependents))
        m_leaves.reserve(m_problem.variables());

    assert(&m_problem == &filter.problem());
    assert(&m_problem == &retraction.problem());

    m_branching.setSolver(*this);
    m_branching.setFilter(m_filter);

    m_retraction.setSolver(*this);
    m_retraction.setFilter(m_filter);

    // Save the log's previous indentation level placeholder and
    // install a new indentation level placeholder.
    if (m_previousIndentationLevelPlaceholder)
        csp::g_cspLog->unregisterIndentationLevelPlaceholder();
    csp::g_cspLog->registerIndentationLevelPlaceholder(m_depth);

    m_resources.stop();
}


Solver::~Solver()
{
    // Reinstate the previous indentation level placeholder.
    csp::g_cspLog->unregisterIndentationLevelPlaceholder();
    csp::g_cspLog->registerIndentationLevelPlaceholder(
        *m_previousIndentationLevelPlaceholder);

    assert(m_depth == -1);
    trimLastPathSelections(0);
    deallocateLeftovers();
}


bool
Solver::init()
{
    ILOG(Debug0, L"init()");

    m_resources.resume();

    assert(m_depth == -1);
    m_depth = -1;

    m_maximumSearchDepth = -1;
    m_leftoverDepth = -1;
    deallocateLeftovers();

    m_solutionDepth = -1;

    // Save the features and statistics so that we can restore them
    // after search, in case init() needs to change them.
    m_previousFeatures = m_features;
    m_previousStatistics = m_statistics;

    assert(m_searchTreeStack.empty());
    m_searchTreeStack.clear();
    m_searchTreeNodeIndex = 0;

    m_moreSolutionsNeeded.push_back(true);
    m_solutions.back() = 0;

    m_propagationStatistics.reset();

    m_problem.init();
    if (!m_branching.init())
        return false;
    m_retraction.init();

    m_totalInstantiatedVariables = 0;

    m_timeLimitExceeded = false;
    m_nodeLimitExceeded = false;
    m_heightLimitExceeded = false;

    m_currentHeuristicMistakes.clear();
    m_solutionHeuristicMistakes.clear();
    m_globalHeuristicMistakes.clear();

    // We clean these unconditionally, to avoid being tricked by
    // changes in the value of their controlling flag.
    m_averageUninstantiatedVariables.clear();
    m_averageModifiedVariables.clear();
    m_averageDomainSize.clear();
    m_averageMinimumDomainSize.clear();
    m_averageMaximumDomainSize.clear();
    m_averageActiveConstraints.clear();
    m_averageVariableDegree.clear();
    m_averageConstrainedness.clear();
    m_averageConstraintDensity.clear();
    m_averageConstraintTightness.clear();
    m_averageLooseConstraints.clear();
    m_nodes.clear();
    m_leaves.clear();
    m_refutationVariables.clear();
    m_variableSelectionCounters.clear();
    trimLastPathSelections(0);
    m_backdoor.clear();

    if (m_problem.variables() == 0)
        return false;

    if (!selectVariables())
        return false;

    // Initialize all the variable ordering heuristics.
    for (size_t i = 0, ie = m_variableOrderingHeuristics.size(); i < ie; i++)
        m_variableOrderingHeuristics[i]->init(m_uninstantiatedVariables);

    // Initialize all the value ordering heuristics.
    for (size_t i = 0, ie = m_valueOrderingHeuristics.size(); i < ie; i++)
    {
        m_valueOrderingHeuristics[i]->init(m_uninstantiatedVariables);

        if (i > 0 && m_valueOrderingHeuristics[i]->analysisFlag())
        {
            ILOG(Warning,
                 L"Analysis turned on for heuristic " <<
                 m_valueOrderingHeuristics[i]->name() <<
                 L" which is not first in chain!");
            return false;
        }
    }

    // Trim down the problem consistent with the static optimism percentage.
    if (m_staticOptimismPercentage > 0)
    {
        if (m_valueOrderingHeuristics.empty())
        {
            ILOG(Warning,
                 L"No value ordering heuristics registered, "
                 L"static optimism disabled");
            setStaticOptimismPercentage(0);
        }
        else
            keepBestValues(100 - m_staticOptimismPercentage);
    }

    if (m_dynamicOptimismPercentage > 0)
    {
        if (m_valueOrderingHeuristics.empty())
        {
            ILOG(Warning,
                 L"No value ordering heuristics registered, "
                 L"dynamic optimism disabled");
            setDynamicOptimismPercentage(0);
        }
    }

    // Initialize the list of known solutions.
    copy(m_problem.beginSolutions(),
         m_problem.endSolutions(),
         inserter(m_solutionsLeft, m_solutionsLeft.end()));

    if (MustCompute(AverageModifiedVariables))
    {
        vlist_type::const_iterator vi = m_uninstantiatedVariables.begin();
        vlist_type::const_iterator vie = m_uninstantiatedVariables.end();
        for (; vi != vie; ++vi)
        {
            Variable& variable = **vi;
            m_originalDomainSizes.insert(
                pair<const Variable*, size_t>(&variable, variable.values()));
        }
    }

    if (MustCompute(Backdoor))
    {
        callBackdoorHooks();
        //callBackdoorKeyHooks();
    }

    if (MustCompute(BranchingAssignments))
        callBranchingHooks();

#ifndef NDEBUG
    // Make sure all constraints are closed.
    Problem::constraint_iterator ci = m_problem.beginConstraints();
    Problem::constraint_iterator cie = m_problem.endConstraints();
    for (; ci != cie; ++ci)
        assert(!(*ci)->isOpen());
#endif

    if (m_objective)
        m_objective->connect(m_problem);

    m_searching = true;
    return true;
}


void
Solver::done()
{
    m_searching = false;

    // Restore the domains of all values.
    hash_map<Variable*, Domain*>::iterator vi = m_unwantedValues.begin();
    hash_map<Variable*, Domain*>::iterator vie = m_unwantedValues.end();
    for (; vi != vie; ++vi)
    {
        pair<Variable*, Domain*> p = *vi;
        Variable& variable = *(p.first);
        Domain& unwanted = *(p.second);
        Domain& domain = variable.domain();
        domain.splice(domain.end(), unwanted);
        delete &unwanted;
    }
    m_unwantedValues.clear();

    // Make sure that the domains are sorted by id, for predictable behavior.
    if (g_predictable)
        sortDomains(m_uninstantiatedVariables);

    // Clear all the value ordering heuristics.
    for (size_t i = 0, ie = m_valueOrderingHeuristics.size(); i < ie; i++)
        m_valueOrderingHeuristics[i]->done();

    // Clear all the variable ordering heuristics.
    for (size_t i = 0, ie = m_variableOrderingHeuristics.size(); i < ie; i++)
        m_variableOrderingHeuristics[i]->done();

    m_solutionsLeft.clear();

    m_retraction.done();
    m_filter.done();
    m_branching.done();
    m_problem.done();
    unselectVariables();

    m_problemGraphFileStem = L"";
    m_problemGraphGenerationDepth = -1;
    m_searchTreeFileStem = L"";
    m_searchTreeGenerationDepth = INT_MAX;
    m_searchTreeNodes.clear();
    m_searchTreeArcs.clear();

    // Restore the features and statistics to the state they were in
    // before search.
    m_features = m_previousFeatures;
    m_statistics = m_previousStatistics;

    assert(m_searchTreeStack.empty());
    assert(m_depth == -1);

    if (m_completionCallback)
    {
        //m_resources.stop();
        bool countResources = false;
        m_completionCallback(*this, countResources);
        //m_resources.resume(false);
    }

    m_resources.stop();

    if (m_objective)
        m_objective->disconnect();
}


void
Solver::deallocateLeftovers()
{
    for (size_t d = 0; d < m_leftovers.size(); d++)
        for (size_t l = 0; l < m_leftovers[d].size(); l++)
        {
            Leftover& leftover = m_leftovers[d][l];
            for (size_t i = 0; i < leftover.m_assignments.size(); i++)
                delete leftover.m_assignments[i].second;
            leftover.m_assignments.clear();
            leftover.m_variables.clear();
        }
    m_leftovers.clear();
}


bool
Solver::setObjective(Objective* objective)
{
    if (m_searching)
        return false;

    m_objective = objective;

    if (objective)
    {
        // LooseConstraintsDeactivation is incompatible with objective
        // functions because even if all tuples are allowed, if the
        // constraints has weights associated with each tuple,
        // deactivating the constraint will prevent the objective
        // function from determining the weight associated with the
        // particular tuple selected.
        setFeatures(features().get() & ~LooseConstraintsDeactivation);
    }

    return true;
}


void
Solver::setConsistencyBeforeSearch(bool consistencyBeforeSearch)
{
    if (consistencyBeforeSearch)
    {
        m_consistencyBeforeSearch = true;
    }
    else
    {
        if (m_filter.restoresGAC())
        {
            ILOG(Warning,
                 L"Must restore consistency before search - "
                 L"AC filter in use!");
            m_consistencyBeforeSearch = true;
        }
        else
            m_consistencyBeforeSearch = false;
    }
}


void
Solver::keepBestValues(double percentage)
{
    ILOG(Debug1, L"keepBestValues(" << percentage << L")");

    vlist_type tmp;
    copy(m_uninstantiatedVariables.begin(),
         m_uninstantiatedVariables.end(),
         back_inserter(tmp));

    // FIXME: If we're not enforcing consistency, the order of the variables
    // is not important and we may as well get rid of this code, it's just a
    // waste of time.
    while (!tmp.empty())
    {
        // FIXME: Does this make a difference?
        // Pick from x the variable with the smallest domain size.
        size_t minDS = INT_MAX;
        vlist_type::iterator vi;
        vlist_type::iterator ti = tmp.begin();
        vlist_type::iterator tie = tmp.end();
        for (; ti != tie; ++ti)
        {
            size_t values = (*ti)->values();
            // FIXME: Can this be optimized with size_eq()?
            if (values < minDS)
            {
                minDS = values;
                vi = ti;
            }
        }

        tmp.erase(vi);
        Variable& variable = **vi;
        Domain& domain = variable.domain();
        Domain& sorted = *new Domain();
        ValueOrderingHeuristic& voh = *m_valueOrderingHeuristics[0];
        voh.sort(domain, sorted, variable);
        Domain::iterator i = sorted.begin();

        if (FeatureActive(StaticOptimismBucketing))
        {
            // Save iterators to places in `sorted' where distinct
            // values begin.
            vector<Domain::iterator> distinct;
            Domain::iterator head = i;
            distinct.push_back(head);
            for (++i; i != sorted.end(); ++i)
                if (!voh.equal(**i, **head))
                {
                    head = i;
                    distinct.push_back(head);
                }

            // Iterator to the end.
            distinct.push_back(i);

            // Figure out the cut-off point.
            assert(!distinct.empty());
            size_t nDistinct = distinct.size() - 1;
            size_t nBuckets = static_cast<size_t>(
                ceil((nDistinct * percentage) / 100));
            i = distinct[nBuckets];
        }
        else
        {
            // The non-bucketing strategy.
            size_t n = sorted.size();
            size_t selected = 0;
            size_t total = static_cast<size_t>(ceil((n * percentage) / 100));

            while (selected < total)
            {
                ++selected;
                ++i;
            }
        }

        // Store unwanted values so that they can be restored after search.
        domain.clear();
        domain.splice(domain.begin(), sorted, sorted.begin(), i);

        m_unwantedValues.insert(pair<Variable*, Domain*>(&variable, &sorted));

        // Update the domain of the variable to only contain the best
        // `percentage' values, as suggested by the first heuristic.
        ILOG(Debug, L"    keepBestValues(" << percentage <<
             L", " << variable << L")=" << domain);
#if 0
        // Enforcing consistency here may prune out some values that were not
        // in the domain when we computed the heuristic quality, but we're
        // still not gonna get the exact set of values - values can be
        // removed during search because they have been tried out and failed.

        // Enforce consistency.
        bool success = m_filter.propagate(
            m_uninstantiatedVariables,
            m_uninstantiatedVariables);

        if (!success)
        {
            ILOG(Error, L"Remaining problem is not consistent");
            abort();
        }
#endif
    }

    // Make sure that the domains are sorted by id, for predictable behavior.
    if (g_predictable)
        sortDomains(m_uninstantiatedVariables);

#ifndef NDEBUG
    vlist_iterator vi = m_uninstantiatedVariables.begin();
    vlist_iterator vie = m_uninstantiatedVariables.end();
    for (; vi != vie; ++vi)
        ILOG(Debug, **vi);
#endif
}


bool
Solver::discardableSubtree()
{
    if (evaluationCallback())
    {
        m_resources.stop();
        bool countResources = true;
        bool discardable = !evaluationCallback()(*this, countResources);
        m_resources.resume(countResources);
        return discardable;
    }

    return false;
}


bool
Solver::registerHeuristic(
    VariableOrderingHeuristic& heuristic,
    bool back)
{
    vector<VariableOrderingHeuristic*>::iterator ipos;
    ipos = find(m_variableOrderingHeuristics.begin(),
                m_variableOrderingHeuristics.end(),
                &heuristic);

    if (ipos != m_variableOrderingHeuristics.end())
    {
        ILOG(Warning,
             L"Heuristic " << heuristic.name() << L" already registered!");
        return false;
    }

    if (back)
        m_variableOrderingHeuristics.push_back(&heuristic);
    else
        m_variableOrderingHeuristics.insert(
            m_variableOrderingHeuristics.begin(), &heuristic);

    return true;
}


bool
Solver::unregisterHeuristic(VariableOrderingHeuristic& heuristic)
{
    vector<VariableOrderingHeuristic*>::iterator ipos;
    ipos = find(m_variableOrderingHeuristics.begin(),
                m_variableOrderingHeuristics.end(),
                &heuristic);

    if (ipos == m_variableOrderingHeuristics.end())
    {
        ILOG(Warning,
             L"Heuristic " << heuristic.name() << L" is not registered!");
        return false;
    }

    m_variableOrderingHeuristics.erase(ipos);
    return true;
}


bool
Solver::registerHeuristic(ValueOrderingHeuristic& heuristic, bool back)
{
    vector<ValueOrderingHeuristic*>::iterator ipos;
    ipos = find(m_valueOrderingHeuristics.begin(),
                m_valueOrderingHeuristics.end(),
                &heuristic);

    if (ipos != m_valueOrderingHeuristics.end())
    {
        ILOG(Warning,
             L"Heuristic " << heuristic.name() << L" already registered!");
        return false;
    }

    if (heuristic.analysisFlag() && !m_valueOrderingHeuristics.empty())
    {
        ILOG(Warning,
             L"Analysis turned on for " << heuristic.name() <<
             L" but heuristic is not first in chain!");
        return false;
    }

    if (back)
        m_valueOrderingHeuristics.push_back(&heuristic);
    else
        m_valueOrderingHeuristics.insert(
            m_valueOrderingHeuristics.begin(),
            &heuristic);

    return true;
}


bool
Solver::unregisterHeuristic(ValueOrderingHeuristic& heuristic)
{
    vector<ValueOrderingHeuristic*>::iterator ipos;
    ipos = find(m_valueOrderingHeuristics.begin(),
                m_valueOrderingHeuristics.end(),
                &heuristic);

    if (ipos == m_valueOrderingHeuristics.end())
    {
        ILOG(Warning,
             L"Heuristic " << heuristic.name() << L" is not registered!");
        return false;
    }

    m_valueOrderingHeuristics.erase(ipos);
    return true;
}


bool
Solver::moreWork()
{
    // If all the variables have been instantiated, then we're done.
    if (m_uninstantiatedVariables.empty())
        return false;

    // The solution callback has been called and set this to false, or
    // a timeout has occured.
    if (!m_moreSolutionsNeeded.back())
        return false;

    // The evaluation callback exists and claims there are no solutions
    // in the remaining subtree.
    if (discardableSubtree())
        return false;

    // Unless this depth is the target of a jump, there is no point in
    // doing more work at this depth, since we know the rest of the
    // values will all fail.
    return atJumpDepth();
}


bool
Solver::selectVariables()
{
    assert(m_uninstantiatedVariables.empty());

    Problem::variable_iterator i = m_problem.beginVariables();
    Problem::variable_iterator e = m_problem.endVariables();
    for (; i != e; ++i)
    {
        if ((**i).domain().empty())
            return false;

        assert(*i);
        m_uninstantiatedVariables.push_back(*i);
    }

    m_uninstantiatedVariables.sort(id_less<const Variable*>());
    return true;
}


void
Solver::unselectVariables()
{
#ifndef NDEBUG
    Problem::variable_iterator i = m_problem.beginVariables();
    Problem::variable_iterator e = m_problem.endVariables();
    for (; i != e; ++i)
        assert(!(**i).domain().empty());
#endif

    m_uninstantiatedVariables.clear();
    assert(m_uninstantiatedVariables.empty());
}


void
Solver::updateHeuristicMistakeStatistics()
{
    // Update the value ordering heuristic mistake statistics.
    size_t requiredSize = m_depth + 1;

    if (requiredSize > m_globalHeuristicMistakes.size())
        m_globalHeuristicMistakes.resize(requiredSize);

    m_solutionHeuristicMistakes.resize(requiredSize);

    for (int d = 0; d <= m_depth; d++)
    {
        // Avoid taking into account the return path from a solution
        // on the way to the next.
        ulonglong c = m_currentHeuristicMistakes[d];

        if (c == static_cast<ulonglong>(-1))
            c = 0;
        else
            m_solutionHeuristicMistakes[d] = c;

        m_globalHeuristicMistakes[d] += c;
        m_currentHeuristicMistakes[d] = static_cast<ulonglong>(-1);
    }
}


void
Solver::updateSolutions()
{
    if (!m_solutionsLeft.empty())
    {
        // Create a Solution object.
        hash_set<const Variable*> aiv;
        getInstantiatedVariables(aiv);
        vector<pair<const Variable*, const Value*> > assignments;

        hash_set<const Variable*>::const_iterator vi = aiv.begin();
        hash_set<const Variable*>::const_iterator vie = aiv.end();
        for (; vi != vie; ++vi)
        {
            const Variable& variable = **vi;
            const Value& value = variable.value();
            assignments.push_back(
                pair<const Variable*, const Value*>(&variable, &value));
        }

        Solution solution(assignments);

        // Let all value ordering heuristics know which solution
        // has been found.
        for (size_t i = 0, ie = m_valueOrderingHeuristics.size(); i < ie; i++)
            m_valueOrderingHeuristics[i]->solutionFound(solution);

        // Update the list of solutions known to the solver.
        shash_type::iterator si = m_solutionsLeft.begin();
        shash_type::iterator sie = m_solutionsLeft.end();
        for (; si != sie; ++si)
            if (**si == solution)
            {
                m_solutionsLeft.erase(si);
                break;
            }

        assert(si != sie);
    }
}


void
Solver::callBackdoorHooks() const
{
    ILOG(Debug1, L"callBackdoorHooks()");
    typedef vector<pair<Variable*, Domain*> > vvd_type;
    vhash_type nonHiddenVariables;
    getNonHiddenVariables(nonHiddenVariables);
    vhash_type::iterator i = nonHiddenVariables.begin();
    vhash_type::iterator ie = nonHiddenVariables.end();
    for (; i != ie; ++i)
    {
        Variable& variable = **i;
        bool isBackdoor = false;
        vvd_type::const_iterator vi = m_backdoor.begin();
        vvd_type::const_iterator vie = m_backdoor.end();
        for (; vi != vie; ++vi)
            if ((*vi).first == &variable)
            {
                isBackdoor = true;
                break;
            }

        variable.setBackdoorStatus(isBackdoor);
    }
}


void
Solver::callBackdoorKeyHooks() const
{
    ILOG(Debug1, L"callBackdoorKeyHooks()");
}


void
Solver::callBranchingHooks() const
{
    ILOG(Debug1, L"callBranchingHooks()");
    typedef vector<pair<Variable*, Domain*> > vvd_type;
    vhash_type nonHiddenVariables;
    getNonHiddenVariables(nonHiddenVariables);
    vhash_type::iterator i = nonHiddenVariables.begin();
    vhash_type::iterator ie = nonHiddenVariables.end();
    int maxDepth = m_branchingAssignments.size() - 1;
    for (; i != ie; ++i)
    {
        Variable& variable = **i;
        bool isBranching = false;
        for (int d = 0; d <= maxDepth; d++)
        {
            vvd_type::const_iterator vi = m_branchingAssignments[d].begin();
            vvd_type::const_iterator vie = m_branchingAssignments[d].end();
            for (; vi != vie; ++vi)
                if ((*vi).first == &variable)
                {
                    isBranching = true;
                    goto done;
                }
        }

      done:
        variable.setBranchingStatus(isBranching);
    }
}


/*
 * Note that the backdoor contains pointers to Domain objects.  These
 * domain objects have been allocated when the last path selections
 * where computed, and their content is not duplicated for the
 * backdoor.  As soon as the solution callback returns and search
 * continues, the Domain objects will no longer be valid as they may
 * be deleted by the logic handling the last path selections.
 *
 * It would be possible to address this by making a copy of the Domain
 * objects involved in the latest backdoor and delete them separately,
 * but I'm not sure this is worth doing for now.
 */
void
Solver::computeBackdoor()
{
    ILOG(Debug1, L"computeBackdoor()");
    typedef vector<pair<Variable*, Domain*> > vvd_type;

    // The backdoor is made up of all the instantiated variables from
    // depth 0 down to and including the depth of the deepest
    // branching variable/assignment on the path to this solution.
    m_backdoor.clear();
    int cutoff = 0;
    int lastBranchingDepth = -1;
    for (int d = 0; d <= m_depth; d++)
    {
        const vector<LastPathSelection>& lpsd = m_lastPathSelections[d];
        assert(!lpsd.empty());
        // Add to the backdoor the last selection at each depth.
        // The last element in `lps' can't be a <0,0> marker.
        vvd_type depthBackdoor;
        for (size_t i = 0, e = lpsd.size(); i < e; i++)
        {
            Variable* variable = lpsd[i].m_variable;
            Domain* domain = lpsd[i].m_domain;
            if (variable)
            {
                depthBackdoor.push_back(
                    pair<Variable*, Domain*>(variable, domain));
            }
            else
            {
                depthBackdoor.clear();
                lastBranchingDepth = d;
            }
        }

        // Check for duplicates.
        vvd_type newBackdoor;
        vvd_type::iterator bi = m_backdoor.begin();
        vvd_type::iterator bie = m_backdoor.end();
        for (; bi != bie; ++bi)
        {
            // Keep a backdoor variable if it has not been overridden
            // by a new instantiation at a deeper level.  NC and
            // similar algorithms can cause that to happen.
            vvd_type::iterator dbi = depthBackdoor.begin();
            vvd_type::iterator dbie = depthBackdoor.end();
            for (; dbi != dbie; ++dbi)
                if ((*bi).first == (*dbi).first)
                    break;

            // If we couldn't find a newer instance of this backdoor
            // variable, we keep the one we have now.  Otherwise we
            // use the instance in depthBackdoor instead.
            if (dbi == dbie)
                newBackdoor.push_back(*bi);
        }

        m_backdoor = newBackdoor;
        newBackdoor.clear();

        // Check for duplicates at this level (i.e. in depthBackdoor).
        // Do it in reverse order, so that we keep the last pair.
        vvd_type::reverse_iterator rbi = depthBackdoor.rbegin();
        vvd_type::reverse_iterator rbie = depthBackdoor.rend();
        for (; rbi != rbie; ++rbi)
        {
            vvd_type::iterator nbi = newBackdoor.begin();
            vvd_type::iterator nbie = newBackdoor.end();
            for (; nbi != nbie; ++nbi)
                if ((*rbi).first == (*nbi).first)
                    break;

            if (nbi == nbie)
                newBackdoor.push_back(*rbi);
        }

        // Reverse the order again.
        copy(newBackdoor.rbegin(),
             newBackdoor.rend(),
             back_inserter(m_backdoor));

        if (lastBranchingDepth == d)
            cutoff = m_backdoor.size();
    }

    m_backdoor.resize(cutoff);
    callBackdoorHooks();
}


bool
Solver::validBackdoorReassignment(
    Variable& /*variable*/,
    Value& /*value*/,
    const vector<Constraint*>& /*constraints*/) const
{
#if 0
    vector<Constraint*>::const_iterator ci = constraints.begin();
    vector<Constraint*>::const_iterator cie = constraints.end();
    for (; ci != cie; ++ci)
    {
        const Constraint& constraint = **ci;

        switch (constraint.order())
        {
            case 0: abort();
            case 1: continue;
            case 2: break;
            default:
                ILOG(Error, L"N-ary constraints not supported");
                abort();
        }

        Variable& pair = constraint.pair(variable);
        if (!constraint.tryOut(variable, value, pair, pair.value()))
            return false;
    }
#endif
    return true;
}


// FIXME: This code is incorrect, which is why it is commented out.  A
// backdoor variable is a key if its current assignment is the unique
// assignment that, combined with the rest of the backdoor, makes the
// rest of the problem soluble in a backtrack free manner by the
// current algorithm.  That is, the rest of the variables (other than
// the ones in the backdoor) have to be restored to their original
// domain before such a search is attempted!!!
void
Solver::computeBackdoorKey()
{
#if 0
    ILOG(Debug1, L"computeBackdoorKey()");
    // This should be called immediately after a solution has been
    // found, while the assignment is still in place.  We should also
    // have the backdoor computed at this point.

    typedef vector<pair<Variable*, Value*> > backdoor_type;
    backdoor_type::const_iterator bi = m_backdoor.begin();
    backdoor_type::const_iterator bie = m_backdoor.end();
    for (; bi != bie; ++bi)
    {
        Variable& variable = *((*bi).first);
        ILOG(Debug, L"Checking: " << variable.id());

        const vector<Domain*>& diffsPerDepth = variable.diffs();

        // Concatenate all diffs.
        Domain diffs;
        for (size_t i = 0, e = diffsPerDepth.size(); i < e; i++)
            copy(diffsPerDepth[i]->begin(),
                 diffsPerDepth[i]->end(),
                 back_inserter(diffs));

        // Try each other value for variable (from the original
        // domain).  If all fail to be consistent with the current
        // assignment of the other variables in the backdoor, then
        // `variable' is a backdoor key.
        bool found = true;
        Domain::const_iterator di = diffs.begin();
        Domain::const_iterator die = diffs.end();
        for (; di != die; ++di)
        {
            Value& otherValue = **di;

            vector<Constraint*> constraints;
            // Active constraints are only here for the benefit of
            // backward-checking filters.
            copy(variable.beginConstraints(),
                 variable.endConstraints(),
                 back_inserter(constraints));
            copy(variable.beginInactiveConstraints(),
                 variable.endInactiveConstraints(),
                 back_inserter(constraints));
            // For each constraint in `variable' that connects it with
            // a backdoor variable, try out the assignment.  If all
            // such constraints are satisfied, this variable is not a
            // backdoor key.
            if (validBackdoorReassignment(variable, otherValue, constraints))
            {
                // `variable' is not a backdoor key, as an alternative
                // assignment exists.  Continue with the next variable.
                found = false;
                break;
            }
        }

        // FIXME: This should not be printed here!
        if (found)
            ILOG(Error, L"Backdoor Key: " << variable.id());
    }
#endif
}


// See comment for computeBackdoor().  Same thing applies here.
void
Solver::computeBranchingAssignments()
{
    ILOG(Debug1, L"computeBranchingAssignments()");

    typedef vector<pair<Variable*, Domain*> > vvd_type;

    // Compute the branching assignments on the path to this solution.
    m_branchingAssignments.clear();
    for (int d = 0; d < m_depth; d++)
    {
        // We only look at those levels where we had value
        // ordering heuristic mistakes for the current solution.
        ulonglong m = m_currentHeuristicMistakes[d];

        if (m == static_cast<ulonglong>(-1))
            m = m_solutionHeuristicMistakes[d];

        if (m == 0)
            continue;

        m_branchingAssignments.resize(d + 1);
        const vector<LastPathSelection>& x = m_lastPathSelections[d];
        assert(!x.empty());
        // Add to the set of branching assignments all the assignments
        // except the last set in the last path selection at each
        // depth.  The last element in `x' can't be a 0,0 marker.
        vvd_type depthBranchingAssignments;
        for (size_t i = 0, e = x.size(); i < e; i++)
        {
            Variable* variable = x[i].m_variable;
            Domain* domain = x[i].m_domain;
            if (variable)
                depthBranchingAssignments.push_back(
                    pair<Variable*, Domain*>(variable, domain));
            else
            {
                copy(depthBranchingAssignments.begin(),
                     depthBranchingAssignments.end(),
                     back_inserter(m_branchingAssignments[d]));
                depthBranchingAssignments.clear();
            }
        }
    }

    callBranchingHooks();
}


void
Solver::eureka()
{
    ILOG(Debug1, L"eureka()");
    assert(m_filter.isDummy() || isSolution(true));
    bool solutionFound = !m_filter.isDummy() || isSolution();

    onFringe(solutionFound);

    // Increment the number of solutions if a solution has been found.
    // The Dummy filter is the only one that can cause eureka() to be
    // called without a solution being found.

    if (!solutionFound)
    {
        m_currentHeuristicMistakes[m_depth]++;
        m_propagationStatistics.m_propagationFailures++;
        m_moreSolutionsNeeded.back() = true;

        if (MustCompute(LastPathSelectionsDependents))
            updateLastPathSelections(0);

        return;
    }

    m_solutionDepth = m_depth;
    m_leftoverDepth = m_depth;
    m_solutions.back()++;

    // Compute the variables in the backdoor.
    if (MustCompute(Backdoor))
    {
        computeBackdoor();
        //computeBackdoorKey();
    }

    if (MustCompute(BranchingAssignments))
        computeBranchingAssignments();

    updateHeuristicMistakeStatistics();

    SolutionCallback f = solutionCallback();
    if (f)
    {
        m_resources.stop();
        bool countResources = true;
        m_moreSolutionsNeeded.back() = f(*this, countResources);
        m_resources.resume(countResources);
    }
    else
        m_moreSolutionsNeeded.back() = false;

    // Deallocate the leftovers *after* the call to the solution
    // callback so that the date is available from there.
    deallocateLeftovers();

    // This must come after the computation of the backdoor and after
    // the call to the solution callback because it puts a <0,0>
    // branching marker after the solution leaf, making it the only
    // entry in the last path selections table to have such a marker
    // after it.
    if (MustCompute(LastPathSelectionsDependents))
        updateLastPathSelections(0);

    // Remove this solution from the list of known solutions.
    // This is just for the value ordering heuristic evaluation.
    updateSolutions();
}


bool
Solver::hideBadValues(Variable& variable) const
{
    Domain& domain = variable.domain();

    Domain sorted;
    double percentage = 100 - dynamicOptimismPercentage();
    ValueOrderingHeuristic& voh = valueOrderingHeuristic(0);
    voh.sort(domain, sorted, variable);
    Domain::iterator i = sorted.begin();

    if (FeatureActive(DynamicOptimismBucketing))
    {
        // Save iterators to places in `sorted' where distinct values begin.
        vector<Domain::iterator> distinct;
        Domain::iterator head = i;
        distinct.push_back(head);
        for (++i; i != sorted.end(); ++i)
            if (!voh.equal(**i, **head))
            {
                head = i;
                distinct.push_back(head);
            }

        // Iterator to the end.
        distinct.push_back(i);

        // Figure out the cut-off point.
        assert(!distinct.empty());
        size_t nDistinct = distinct.size() - 1;
        size_t nBuckets = static_cast<size_t>(
            ceil((nDistinct * percentage) / 100));
        i = distinct[nBuckets];
    }
    else
    {
        // The non-bucketing strategy.

        // Note that we don't want to be overly optimistic in this loop.
        // That is, if optimism is 25%, resulting in a 75% percentage of
        // values to keep, we want to ceil() that.
        size_t n = sorted.size();
        size_t selected = 0;
        size_t total = static_cast<size_t>(ceil((n * percentage) / 100));

        while (selected < total)
        {
            ++selected;
            ++i;
        }
    }

    domain.clear();
    domain.splice(domain.begin(), sorted, sorted.begin(), i);
    variable.addDiffs(sorted);
    assert(!domain.empty());
    return true;
}


ulonglong
Solver::totalValues(vlist_type& variables) const
{
    ulonglong count = 0;

    vlist_const_iterator i = variables.begin();
    vlist_const_iterator e = variables.end();
    for (; i != e; ++i)
        count += (*i)->values();

    return count;
}


void
Solver::updateAverageUninstantiatedVariables()
{
    size_t requiredSize = m_depth + 1;
    ulonglong n = nodes(m_depth);

    // Update the average domain size for this depth.
    if (requiredSize > m_averageUninstantiatedVariables.size())
        m_averageUninstantiatedVariables.resize(requiredSize);

    long double nUV = m_uninstantiatedVariables.size();
    m_averageUninstantiatedVariables[m_depth] =
        (nUV + (m_averageUninstantiatedVariables[m_depth] * n)) / (n + 1);
}


void
Solver::updateAverageModifiedVariables()
{
    size_t requiredSize = m_depth + 1;
    ulonglong n = nodes(m_depth);

    // Update the average degree for this depth.
    if (requiredSize > m_averageModifiedVariables.size())
        m_averageModifiedVariables.resize(requiredSize);

    size_t count = 0;

    Problem::variable_iterator vi = m_problem.beginVariables();
    Problem::variable_iterator vie = m_problem.endVariables();
    for (; vi != vie; ++vi)
    {
        Variable& variable = **vi;
        if (variable.values() != m_originalDomainSizes[&variable])
            count++;
    }

    m_averageModifiedVariables[m_depth] =
        (count + (m_averageModifiedVariables[m_depth] * n)) / (n + 1);
}


void
Solver::updateAverageDomainSize()
{
    size_t requiredSize = m_depth + 1;
    ulonglong n = nodes(m_depth) - leaves(m_depth);

    // Update the average domain size for this depth.
    if (requiredSize > m_averageDomainSize.size())
    {
        m_averageDomainSize.resize(requiredSize);
        m_averageMinimumDomainSize.resize(requiredSize);
        m_averageMaximumDomainSize.resize(requiredSize);
    }

    size_t total = 0;
    size_t count = 0;
    size_t min = SIZE_T_MAX;
    size_t max = 0;
    vlist_const_iterator uvi = m_uninstantiatedVariables.begin();
    vlist_const_iterator uvie = m_uninstantiatedVariables.end();

    for (; uvi != uvie; ++uvi)
    {
        size_t values = (*uvi)->values();
        assert(values);
        total += values;
        if (values < min)
            min = values;
        if (values > max)
            max = values;
        count++;
    }

    long double average = static_cast<long double>(total) / count;
    assert(average >= 1);
    m_averageDomainSize[m_depth] =
        (average + (m_averageDomainSize[m_depth] * n)) / (n + 1);
    assert(m_averageDomainSize[m_depth] >= 1);
    m_averageMinimumDomainSize[m_depth] =
        (min + (m_averageMinimumDomainSize[m_depth] * n)) / (n + 1);
    m_averageMaximumDomainSize[m_depth] =
        (max + (m_averageMaximumDomainSize[m_depth] * n)) / (n + 1);
}


void
Solver::updateAverageActiveConstraints(
    const ActiveConstraintsSet& acs)
{
    size_t requiredSize = m_depth + 1;
    ulonglong n = nodes(m_depth);

    // Update the average number of active constraints for this depth.
    if (requiredSize > m_averageActiveConstraints.size())
        m_averageActiveConstraints.resize(requiredSize);

    m_averageActiveConstraints[m_depth] =
        (acs.size() + (m_averageActiveConstraints[m_depth] * n)) / (n + 1);
}


void
Solver::updateAverageVariableDegree(
    const ActiveVariablesSet& avs)
{
    size_t requiredSize = m_depth + 1;
    ulonglong n = nodes(m_depth);

    // Update the average degree for this depth.
    if (requiredSize > m_averageVariableDegree.size())
        m_averageVariableDegree.resize(requiredSize);

    size_t total = 0;
    size_t count = 0;

    ActiveVariablesSet::const_iterator vi = avs.begin();
    ActiveVariablesSet::const_iterator vie = avs.end();
    for (; vi != vie; ++vi, count++)
        total += (*vi)->degree();

    long double average = static_cast<long double>(total) / count;
    m_averageVariableDegree[m_depth] =
        (average + (m_averageVariableDegree[m_depth] * n)) / (n + 1);
}


void
Solver::updateAverageConstrainedness(
    const ActiveVariablesSet& avs,
    const ActiveConstraintsSet& acs)
{
    size_t requiredSize = m_depth + 1;
    ulonglong n = nodes(m_depth);

    // Update the average constrainedness for this depth.
    if (requiredSize > m_averageConstrainedness.size())
        m_averageConstrainedness.resize(requiredSize);

    long double k = constrainedness(avs, acs);

#ifdef _WIN32
#define sys_isnan _isnan
#else
#define sys_isnan isnan
#endif

    // This usually happens on the fringe, when we only have one
    // variable left and that has just one value in its domain.
    if (sys_isnan(k))
        k = m_averageConstrainedness[m_depth];

    m_averageConstrainedness[m_depth] =
        (k + (m_averageConstrainedness[m_depth] * n)) / (n + 1);

    // Note that we transformed here the original formula from a sum
    // of logarithms into a logarithm of products, for efficiency.
}


void
Solver::updateAverageConstraintDensity(
    const ActiveVariablesSet& avs,
    const ActiveConstraintsSet& acs)
{
    size_t requiredSize = m_depth + 1;
    ulonglong n = nodes(m_depth);

    // Update the average density for this depth.
    if (requiredSize > m_averageConstraintDensity.size())
        m_averageConstraintDensity.resize(requiredSize);

    size_t nConstraints = acs.size();
    size_t nVariables = avs.size();
    long double density = (nVariables < 2) ?
        0 :
        (static_cast<long double>(2) * nConstraints) /
        (nVariables * (nVariables - 1));
    m_averageConstraintDensity[m_depth] =
        (density + (m_averageConstraintDensity[m_depth] * n)) / (n + 1);
}


void
Solver::updateAverageConstraintTightness(
    const ActiveConstraintsSet& acs)
{
    size_t requiredSize = m_depth + 1;
    ulonglong n = nodes(m_depth);

    // Update the average tightness for this depth.
    if (requiredSize > m_averageConstraintTightness.size())
        m_averageConstraintTightness.resize(requiredSize);

    size_t nConstraints = acs.size();
    long double tightness = 0;

    ActiveConstraintsSet::const_iterator ci = acs.begin();
    ActiveConstraintsSet::const_iterator ce = acs.end();
    for (; ci != ce; ++ci)
        tightness += (**ci).tightness();

    tightness = nConstraints ? (tightness / nConstraints) : 0;
    m_averageConstraintTightness[m_depth] =
        (tightness + (m_averageConstraintTightness[m_depth] * n)) / (n + 1);
}


void
Solver::updateAverageLooseConstraints(
    const ActiveConstraintsSet& acs)
{
    size_t requiredSize = m_depth + 1;
    ulonglong n = nodes(m_depth);

    // Update the average tightness for this depth.
    if (requiredSize > m_averageLooseConstraints.size())
        m_averageLooseConstraints.resize(requiredSize);

    long double looseConstraints = 0;

    ActiveConstraintsSet::const_iterator ci = acs.begin();
    ActiveConstraintsSet::const_iterator ce = acs.end();
    for (; ci != ce; ++ci)
        if ((**ci).isLoose())
            looseConstraints++;

    m_averageLooseConstraints[m_depth] =
        (looseConstraints +
         (m_averageLooseConstraints[m_depth] * n)) / (n + 1);
}


long double
Solver::constrainedness(
    const ActiveVariablesSet& avs,
    const ActiveConstraintsSet& acs) const
{
    // Avoid affecting the constraint counters.
    bool previousDebuggingMode = g_debugging;
    g_debugging = true;

    long double x = 1;
    ActiveConstraintsSet::const_iterator ci = acs.begin();
    ActiveConstraintsSet::const_iterator cie = acs.end();
    for (; ci != cie; ++ci)
        x *= static_cast<long double>(
            (*ci)->consistentTuples()) / (*ci)->maxTuples();

    long double y = 1;
    ActiveVariablesSet::const_iterator vi = avs.begin();
    ActiveVariablesSet::const_iterator vie = avs.end();
    for (; vi != vie; ++vi)
        y *= (*vi)->values();

    g_debugging = previousDebuggingMode;

    long double k = -log(x) / log(y);
    return k;
}


int
Solver::maximumSearchDepth() const
{
#ifndef NDEBUG
    if (MustCompute(NodesDependents))
    {
        int msd = -1;

        for (int i = 0, ie = m_nodes.size(); i < ie; i++)
        {
            for (size_t j = 0, je = m_nodes[i].size(); j < je; j++)
            {
                int depth = i + m_nodes[i][j].size() - 1;
                if (msd < depth)
                    msd = depth;
            }
        }

        // This fails when we use dynamicNodesUpperBound()
        // because the depths no longer match.  It should work fine
        // during regular (i.e. non-RefutationAnalysis) searches.
#if 0
        if (m_raDynamicUpperBoundThreshold == SIZE_T_MAX)
            assert(msd == m_maximumSearchDepth);
#endif
    }
#endif

    return m_maximumSearchDepth;
}


ulonglong
Solver::nodes(int depth) const
{
    if (!MustCompute(NodesDependents))
        return 0;

    ulonglong totalNodes = 0;
    for (int i = 0, ie = m_nodes.size(); i <= depth && i < ie; i++)
        for (size_t j = 0, je = m_nodes[i].size(); j < je; j++)
            if (depth - i < int(m_nodes[i][j].size()))
                totalNodes += m_nodes[i][j][depth - i];

    return totalNodes;
}


ulonglong
Solver::leaves(int depth) const
{
    if (!MustCompute(LeavesDependents))
        return 0;

    ulonglong totalLeaves = 0;
    for (int i = 0, ie = m_leaves.size(); i <= depth && i < ie; i++)
        for (size_t j = 0, je = m_leaves[i].size(); j < je; j++)
            if (depth - i < int(m_leaves[i][j].size()))
                totalLeaves += m_leaves[i][j][depth - i];

    return totalLeaves;
}


ulonglong
Solver::backtracks(int depth) const
{
    if (!MustCompute(NodesDependents))
        return 0;

    assert(depth <= maximumSearchDepth());

    // Can't count the nodes we didn't backtrack from yet.
    if (m_searching && (depth <= m_depth))
        return nodes(depth + 1) - 1;

    return nodes(depth + 1);
}


void
Solver::updateStatistics()
{
    size_t requiredSize = m_depth + 1;

    if (MustCompute(NodesDependents))
        if (requiredSize > m_nodes.size())
            m_nodes.resize(requiredSize);

    if (MustCompute(LeavesDependents))
        if (requiredSize > m_leaves.size())
            m_leaves.resize(requiredSize);

    if (MustCompute(RefutationVariables))
        if (requiredSize > m_refutationVariables.size())
            m_refutationVariables.resize(requiredSize);

    if (requiredSize > m_currentHeuristicMistakes.size())
        m_currentHeuristicMistakes.resize(requiredSize);

    if (MustCompute(AverageUninstantiatedVariables))
        updateAverageUninstantiatedVariables();

    if (MustCompute(AverageModifiedVariables))
        updateAverageModifiedVariables();

    if (MustCompute(AverageDomainSize))
        updateAverageDomainSize();

    if (MustCompute(AverageActiveConstraints |
                    AverageVariableDegree |
                    AverageConstrainedness |
                    AverageConstraintDensity |
                    AverageConstraintTightness |
                    AverageLooseConstraints))
    {
        ActiveVariablesSet avs;
        ActiveConstraintsSet acs;
        buildActiveSets(m_uninstantiatedVariables, avs, acs);

        if (MustCompute(AverageActiveConstraints))
            updateAverageActiveConstraints(acs);

        if (MustCompute(AverageVariableDegree))
            updateAverageVariableDegree(avs);

        // This is extremely expensive to compute!
        if (MustCompute(AverageConstrainedness))
            updateAverageConstrainedness(avs, acs);

        if (MustCompute(AverageConstraintDensity))
            updateAverageConstraintDensity(avs, acs);

        // This is extremely expensive to compute!
        if (MustCompute(AverageConstraintTightness))
            updateAverageConstraintTightness(acs);

        // This is extremely expensive to compute!
        if (MustCompute(AverageLooseConstraints))
            updateAverageLooseConstraints(acs);
    }

    if (MustCompute(VariableSelectionCounters))
        if (requiredSize > m_variableSelectionCounters.size())
            m_variableSelectionCounters.resize(requiredSize);

    if (MustCompute(LastPathSelectionsDependents))
    {
        trimLastPathSelections(m_depth);
        m_lastPathSelections.resize(requiredSize);
    }

    m_currentHeuristicMistakes[m_depth] = 0;

    if (m_depth > 0)
    {
        if (MustCompute(NodesDependents))
        {
            size_t entries = m_nodes[m_depth - 1].size();
            m_nodes[m_depth - 1].resize(entries + 1);
            m_nodes[m_depth - 1][entries].push_back(1);
        }

        if (MustCompute(LeavesDependents))
        {
            size_t entries = m_leaves[m_depth - 1].size();
            m_leaves[m_depth - 1].resize(entries + 1);
        }
    }

    if (m_depth >= m_searchTreeGenerationDepth)
        m_searchTreeStack.push_back(m_searchTreeNodeIndex++);
}


void
Solver::onFringe(bool isSolution)
{
    if (m_maximumSearchDepth < m_depth)
        m_maximumSearchDepth = m_depth;

    m_depth++;

    ILOG(Debug1,
         L"onFringe(" << (isSolution ? L"solution" : L"failure") << L")");

    if (MustCompute(NodesDependents))
    {
        size_t requiredSize = m_depth;

        if (requiredSize > m_nodes.size())
            m_nodes.resize(requiredSize);

        size_t entries = m_nodes[m_depth - 1].size();
        m_nodes[m_depth - 1].resize(entries + 1);
        m_nodes[m_depth - 1][entries].push_back(1);
    }

    if (MustCompute(LeavesDependents))
    {
        size_t requiredSize = m_depth;

        if (requiredSize > m_leaves.size())
            m_leaves.resize(requiredSize);

        size_t entries = m_leaves[m_depth - 1].size();
        m_leaves[m_depth - 1].resize(entries + 1);
        m_leaves[m_depth - 1][entries].push_back(1);
    }

    if (m_depth >= m_searchTreeGenerationDepth)
        if (m_depth > 0)
        {
            m_searchTreeStack.push_back(m_searchTreeNodeIndex);
            addSearchTreeNode(true, isSolution);
            addSearchTreeArc();
            m_searchTreeNodeIndex++;
            m_searchTreeStack.pop_back();
        }

    m_depth--;
}


void
Solver::storeLeftoverAssignments()
{
    assert(m_depth <= int(m_lastPathSelections.size()));
    const vector<LastPathSelection>& lps = m_lastPathSelections[m_depth];
    assert(lps.size() > 0);

    int last = int(lps.size()) - 1;

    if (lps[last].m_variable == 0)
    {
        assert(last > 0);
        last--;
    }

    while ((last >= 0) && lps[last].m_variable)
        last--;

    last++;

    Leftover& leftover = m_leftovers[m_depth].back();
    for (; (last < int(lps.size())) && lps[last].m_variable; last++)
    {
        leftover.m_assignments.push_back(
            pair<Variable*, Domain*>(
                lps[last].m_variable, new Domain(*lps[last].m_domain)));
        ILOG(Debug,
             L"Leftover: variable " << lps[last].m_variable->id() <<
             L" = " << *lps[last].m_domain);
    }
}


void
Solver::storeLeftoverMetaData()
{
    vector<vector<ulonglong> >& nodes = m_nodes[m_depth];
    assert(nodes.size() > 0);
    ulonglong totalNodes = 0;
    int last = int(nodes.size()) - 1;
    vector<ulonglong>& nodesAtDepth = nodes[last];
    Leftover& leftover = m_leftovers[m_depth].back();

    int height = nodesAtDepth.size();
    for (int h = 0; h < height; h++)
    {
        totalNodes += nodesAtDepth[h];
        ILOG(Debug,
             L"  Nodes[" << last << L"][" << h << L"]: " <<
             nodesAtDepth[h]);
    }

    ILOG(Debug, L"Leftover nodes=" << totalNodes << L", height=" << height);
    leftover.m_nodes = totalNodes;
    leftover.m_height = height;
}


void
Solver::storeLeftoverVariables()
{
    if (!MustCompute(RefutationVariables))
        return;

    vector<vector<vhash_type> >& refutationVariables =
        m_refutationVariables[m_depth];
    assert(refutationVariables.size() > 0);

    Leftover& leftover = m_leftovers[m_depth].back();
    int last = int(refutationVariables.size()) - 1;
    vector<vhash_type>& deepestRefutationVariables =
        refutationVariables[last];
    int height = deepestRefutationVariables.size();
    for (int h = 0; h < height; h++)
    {
        copy(deepestRefutationVariables[h].begin(),
             deepestRefutationVariables[h].end(),
             inserter(leftover.m_variables, leftover.m_variables.end()));
//        ILOG(Debug,
//             L"  LeftoverVariables[" << last << L"][" << h << L"]: " <<
//             print(deepestRefutationVariables[h]));
    }
//    ILOG(Debug, L"Leftover variables: " << print(leftover.m_variables));
}


void
Solver::updateRefutationVariables()
{
    if (m_depth == 0)
        return;

    assert(m_depth < int(m_refutationVariables.size()));

    size_t x = m_refutationVariables[m_depth].size();

    size_t maxSize = 0;
    for (size_t i = 0; i < x; i++)
    {
        size_t size = m_refutationVariables[m_depth][i].size();
        if (maxSize < size)
            maxSize = size;
    }


    size_t l = m_refutationVariables[m_depth - 1].size();
    if (l == 0)
        m_refutationVariables[m_depth - 1].resize(1);
    else
        l--;

    m_refutationVariables[m_depth - 1][l].resize(
        max(m_refutationVariables[m_depth - 1][l].size(), maxSize + 1));

    for (size_t i = 0; i < x; i++)
        for (size_t j = 0, je = m_refutationVariables[m_depth][i].size();
             j < je; j++)
            m_refutationVariables[m_depth - 1][l][1 + j].insert(
                m_refutationVariables[m_depth][i][j].begin(),
                m_refutationVariables[m_depth][i][j].end());

    m_refutationVariables.resize(m_depth);
}


void
Solver::updateNodeCount()
{
    if (m_depth == 0)
        return;

    assert(m_depth < int(m_nodes.size()));

    size_t x = m_nodes[m_depth].size();

    size_t maxSize = 0;
    for (size_t i = 0; i < x; i++)
    {
        size_t size = m_nodes[m_depth][i].size();
        if (maxSize < size)
            maxSize = size;
    }

    assert(!m_nodes[m_depth - 1].empty());
    size_t l = m_nodes[m_depth - 1].size() - 1;
    m_nodes[m_depth - 1][l].resize(
        max(m_nodes[m_depth - 1][l].size(), maxSize + 1));

    for (size_t i = 0; i < x; i++)
        for (size_t j = 0, je = m_nodes[m_depth][i].size(); j < je; j++)
            m_nodes[m_depth - 1][l][1 + j] += m_nodes[m_depth][i][j];

    m_nodes.resize(m_depth);
}


void
Solver::updateLeafCount()
{
    if (m_depth == 0)
        return;

    assert(m_depth < int(m_leaves.size()));

    size_t x = m_leaves[m_depth].size();

    size_t maxSize = 0;
    for (size_t i = 0; i < x; i++)
    {
        size_t size = m_leaves[m_depth][i].size();
        if (maxSize < size)
            maxSize = size;
    }

    assert(!m_leaves[m_depth - 1].empty());
    size_t l = m_leaves[m_depth - 1].size() - 1;
    m_leaves[m_depth - 1][l].resize(
        max(m_leaves[m_depth - 1][l].size(), maxSize + 1));

    for (size_t i = 0; i < x; i++)
        for (size_t j = 0, je = m_leaves[m_depth][i].size(); j < je; j++)
            m_leaves[m_depth - 1][l][1 + j] += m_leaves[m_depth][i][j];

    m_leaves.resize(m_depth);
}


void
Solver::assertDomainsAreSorted() const
{
#ifndef NDEBUG
    vlist_const_iterator i = m_uninstantiatedVariables.begin();
    vlist_const_iterator e = m_uninstantiatedVariables.end();
    for (; i != e; ++i)
        assert(isSortedById((*i)->domain()));

    i = m_modifiedVariables[m_depth].begin();
    e = m_modifiedVariables[m_depth].end();
    for (; i != e; ++i)
        assert(isSortedById((*i)->domain()));
#endif
}


void
Solver::computeDiffs(
    const vlist_type& variables,
    Constraint::Changes& changes)
{
    bool diffsRequired = m_filter.diffsRequired();

    Domain diffs;
    vlist_type::const_iterator vi = variables.begin();
    vlist_type::const_iterator vie = variables.end();
    for (; vi != vie; ++vi)
    {
        Variable& variable = **vi;

        if (!diffsRequired)
        {
            changes.insert(pair<Variable*, Domain*>(&variable, 0));
            continue;
        }

        const Domain& currentDomain = variable.domain();
        const Domain& initialDomain = getInitialDomain(variable);

        Domain::const_iterator di = initialDomain.begin();
        Domain::const_iterator die = initialDomain.end();
        for (; di != die; ++di)
            if (find(currentDomain.begin(),
                     currentDomain.end(),
                     *di) == currentDomain.end())
                diffs.push_back(*di);

        if (!diffs.empty())
        {
            Domain& removed = *new Domain;
            removed.swap(diffs);
            changes.insert(pair<Variable*, Domain*>(&variable, &removed));
        }
    }
}


bool
Solver::propagate(
    const bool keepChanges,
    const vlist_type& instantiables)
{
    ILOG(Debug, L"propagate(" <<
         (keepChanges ? L"KeepChanges" : L"DiscardChanges") <<
         L", " << instantiables.size() << L")");
    ulonglong before = 0;
    m_propagationStatistics.m_propagations++;

    // If we don't keep the changes, then no variables should be
    // listed as instantiable, because only their domain and not their
    // "not-instantiated" status will get restored.
    assert(keepChanges || instantiables.empty());

    if (MustCompute(ExtraPropagationStatistics))
        before = totalValues(m_uninstantiatedVariables);

    bool initiallyEmpty = m_uninstantiatedVariables.empty();
    saveTemporalFlags();
    prePropagation(instantiables);

    if (g_predictable)
        sortDomains(m_modifiedVariables[m_depth]);

    m_retraction.start();
    Constraint::Changes changes;
    computeDiffs(m_modifiedVariables[m_depth], changes);
    bool success = m_filter.propagate(
        m_uninstantiatedVariables,
        changes,
        keepChanges);
    assert(!success || !m_filter.restoresGAC() || m_problem.isGAC());
    changes.clear();
    m_retraction.stop();

    // FIXME: If Filter::propagate() could tell us exactly what are
    // the variables that had their domains pruned, we could limit our
    // sorting effort to just those.
    if (g_predictable)
    {
        assert(isSortedById(m_uninstantiatedVariables));
        // FIXME: Moreover, there might be some overlapping here...
        sortDomains(m_uninstantiatedVariables);
        sortDomains(m_modifiedVariables[m_depth]);
    }

    if (MustCompute(ExtraPropagationStatistics) && keepChanges)
    {
        m_propagationStatistics.m_extraPropagations++;

        if (success)
        {
            // FIXME: We can't calculate the removed values in preview
            // mode because propagate(true) has already restored them.
            if (keepChanges)
            {
                ulonglong after = totalValues(m_uninstantiatedVariables);
                ulonglong removed = before - after;
                m_propagationStatistics.m_extraRemovals += removed;
                m_propagationStatistics.m_extraUselessPropagations +=
                    (removed == 0);
            }
        }
        else
            m_propagationStatistics.m_extraPropagationFailures++;
    }

    if (success && keepChanges)
    {
        deactivateConstraints();
        assert(m_problem.isInternallyConsistent());

        /* If the filter has been called directly, then the
           changes are permanent (for this depth).  */
        if (m_propagationIsRestorable)
            shiftTemporalFlags();
        else
            makeChangesPermanent();

        /* If `m_uninstantiatedVariables' was not empty before the
           filtration but is empty now, we have found a new solution.
           If `m_uninstantiatedVariables' was empty before the
           filtration, then we already reported this solution.  If
           `m_uninstantiatedVariables' is not empty even now, then we
           obviously didn't find a solution yet.  */
        if (!initiallyEmpty && m_uninstantiatedVariables.empty())
            eureka();
    }
    else
    {
        if (!success)
        {
            m_currentHeuristicMistakes[m_depth]++;
            m_propagationStatistics.m_propagationFailures++;

            onFringe(false);

            if (MustCompute(LastPathSelectionsDependents))
                updateLastPathSelections(0);
        }

        postPropagation(false);

        /* This only happens when propagate() isn't called directly
           from propagateAndSearch(), that is, it is either called
           from a branching method or from autoSelectSingletons().  */
        if (!m_propagationIsRestorable)
            restoreTemporalFlags(SelectedVariables);

        assert(m_problem.isInternallyConsistent());
        assert(!MustCompute(ExtraPropagationStatistics) ||
               m_propagationIsRestorable ||
               before == totalValues(m_uninstantiatedVariables));
    }

    return success;
}


bool
Solver::temporaryPropagate()
{
    ILOG(Debug, L"temporaryPropagate(KeepChanges)");

    ulonglong before = 0;
    m_propagationStatistics.m_propagations++;

    if (MustCompute(ExtraPropagationStatistics))
        before = totalValues(m_uninstantiatedVariables);

    if (g_predictable)
    {
        assert(isSortedById(m_uninstantiatedVariables));
        sortDomains(m_modifiedVariables[m_depth]);
    }

    m_retraction.start();
    Constraint::Changes changes;
    computeDiffs(m_modifiedVariables[m_depth], changes);
    bool success = m_filter.propagate(
        m_uninstantiatedVariables,
        changes,
        true);
    changes.clear();
    m_retraction.stop();

    // FIXME: If Filter::propagate() could tell us exactly what are
    // the variables that had their domains pruned, we could limit our
    // sorting effort to just those.
    if (g_predictable)
    {
        assert(isSortedById(m_uninstantiatedVariables));
        // FIXME: Moreover, there might be some overlapping here...
        sortDomains(m_uninstantiatedVariables);
        sortDomains(m_modifiedVariables[m_depth]);
    }

    if (MustCompute(ExtraPropagationStatistics))
    {
        m_propagationStatistics.m_extraPropagations++;

        if (success)
        {
            // FIXME: We can't calculate the removed values in preview
            // mode because propagate(true) has already restored them.
            ulonglong after = totalValues(m_uninstantiatedVariables);
            ulonglong removed = before - after;
            m_propagationStatistics.m_extraRemovals += removed;
            m_propagationStatistics.m_extraUselessPropagations +=
                (removed == 0);
        }
        else
            m_propagationStatistics.m_extraPropagationFailures++;
    }

    if (!success)
    {
        m_propagationStatistics.m_propagationFailures++;
        assert(!MustCompute(ExtraPropagationStatistics) ||
               before == totalValues(m_uninstantiatedVariables));
    }

    assert(m_problem.isInternallyConsistent());
    return success;
}


bool
Solver::propagateAndSearch(const vlist_type& instantiable)
{
    ILOG(Debug, L"propagateAndSearch()");
#ifndef NDEBUG
    size_t size =
        m_uninstantiatedVariables.size() +
        m_unselectableVariables[m_depth].size() +
        m_instantiatedVariables[m_depth].size();
#endif // !NDEBUG

    saveState();
    m_propagationIsRestorable = true;
    ulonglong nSolutionsBeforePropagation = solutions();
    bool success = propagate(KeepChanges, instantiable);
    ulonglong nSolutionsAfterPropagation = solutions();
    m_propagationIsRestorable = false;
    bool leftoverNeeded = false;

    if (nSolutionsAfterPropagation == nSolutionsBeforePropagation)
    {
        // m_leftoverDepth stays -1 until a solution is found.
        leftoverNeeded =
            MustCompute(LastPathSelections) &&
            (m_leftoverDepth >= 0) &&
            (m_depth <= m_leftoverDepth);

        if (leftoverNeeded)
        {
            if (m_leftovers.size() < size_t(m_depth + 1))
                m_leftovers.resize(m_depth + 1);
            // Create new leftover.
            m_leftovers[m_depth].resize(m_leftovers[m_depth].size() + 1);
            storeLeftoverAssignments();
        }
    }

    if (success)
    {
        search(instantiable);
        postPropagation(false);
    }

    // If a solution has been discovered since the leftover computed
    // earlier has been created, that leftover has been removed.  In
    // that case, computing this meta data is not necessary.
    if (leftoverNeeded && (nSolutionsAfterPropagation == solutions()))
    {
        storeLeftoverMetaData();
        storeLeftoverVariables();
    }

    /* At this point, search() has restored the temporal flags of the
       unselectable variables.  */
    restoreTemporalFlags(SelectedVariables);
    restoreState();

    if (g_predictable)
    {
        sortDomains(m_uninstantiatedVariables);
        sortDomains(m_modifiedVariables[m_depth]);
    }

    assert(m_instantiatedVariables[m_depth].empty());
    assert(size == (m_uninstantiatedVariables.size() +
                    m_unselectableVariables[m_depth].size()));

    return success;
}


void
Solver::instantiateVariable(Variable& variable)
{
    assert(variable.isFuture());
    variable.instantiate(m_depth);
    m_totalInstantiatedVariables++;
    assert(member(m_uninstantiatedVariables, variable));
    m_uninstantiatedVariables.erase(
        find(m_uninstantiatedVariables.begin(),
             m_uninstantiatedVariables.end(),
             &variable));
    vlist_type& instantiatedVariables = m_instantiatedVariables[m_depth];
    insert(instantiatedVariables, &variable);
    assert(!g_predictable || isSortedById(instantiatedVariables));
    variable.setFutureFlag(false);
}


void
Solver::uninstantiateVariables(const vlist_type& variables)
{
    vlist_const_iterator vi = variables.begin();
    vlist_const_iterator vie = variables.end();
    for (; vi != vie; ++vi)
    {
        Variable& variable = **vi;
        if (variable.isInstantiated())
        {
            variable.uninstantiate();
            assert(m_totalInstantiatedVariables > 0);
            m_totalInstantiatedVariables--;
        }
    }
}


void
Solver::uninstantiateVariables(const VariableStatuses& variables)
{
    VariableStatuses::const_iterator vi = variables.begin();
    VariableStatuses::const_iterator vie = variables.end();
    for (; vi != vie; ++vi)
    {
        Variable& variable = *(*vi).first;
        if (variable.isInstantiated())
        {
            variable.uninstantiate();
            assert(m_totalInstantiatedVariables > 0);
            m_totalInstantiatedVariables--;
        }
    }
}


void
Solver::goModifiedOrUnmodified2Singleton(
    Variable& variable,
    const bool instantiable,
    vlist_type& modifiedVariables)
{
    // Modified or Unmodified -> Singleton

    assert(variable.isFuture());

    if (instantiable)
        instantiateVariable(variable);

    if (MustCompute(LastPathSelectionsDependents))
        updateLastPathSelections(&variable);

    modifiedVariables.push_front(&variable);
    variable.setCurrentFlag(true);

    // Note: We can't deactivate related constraints
    // unless we can succesfully filter the problem.
}


void
Solver::goModifiedOrUnmodified2Modified(
    Variable& variable,
    vlist_type& modifiedVariables)
{
    // Modified or Unmodified -> Modified
    assert(member(m_uninstantiatedVariables, variable));
    modifiedVariables.push_front(&variable);

    variable.setCurrentFlag(true);
    assert(variable.isFuture());

    if (g_predictable)
        variable.sortDomain();

    if (MustCompute(LastPathSelectionsDependents))
        updateLastPathSelections(&variable);
}


void
Solver::goModifiedOrUnmodified2Unmodified(Variable& variable)
{
    // Modified or Unmodified -> Unmodified
    variable.setCurrentFlag(false);
    assert(variable.isFuture());

    if (g_predictable)
        variable.sortDomain();
}


void
Solver::preInstantiateVariables(
    vlist_type& preInstantiatedVariables)
{
    ILOG(Debug, L"Pre-instantiating variables...");

    size_t n = 0;
    Problem::variable_iterator i = m_problem.beginVariables();
    Problem::variable_iterator e = m_problem.endVariables();
    for (; i != e; ++i)
    {
        Variable& variable = **i;
        if (variable.isPreInstantiated())
        {
            assert(size_eq(variable.domain(), 1));
            instantiateVariable(variable);
            preInstantiatedVariables.push_back(&variable);
            n++;
        }
    }

    ILOG(Debug, L"Pre-instantiation of " << n << L" variable(s) complete");
}


void
Solver::uninstantiatePreInstantiatedVariables(
    vlist_type& preInstantiatedVariables)
{
    ILOG(Debug, L"Uninstantiating pre-instantiated variables...");

    // We want to leave the pre-instantiated variables as we found
    // them, i.e. pre-instantiated.

    size_t n = 0;
    vlist_type::iterator i = preInstantiatedVariables.begin();
    vlist_type::iterator e = preInstantiatedVariables.end();
    for (; i != e; ++i, ++n)
    {
        Variable& variable = **i;
        if (variable.isInstantiated())
        {
            assert(size_eq(variable.domain(), 1));
            variable.instantiate(Variable::DepthOfPreInstantiated);
        }
    }

    m_totalInstantiatedVariables -= n;
    merge(m_uninstantiatedVariables, preInstantiatedVariables);

    ILOG(Debug,
         L"Uninstantiation of (" << n <<
         L") pre-instantiated variables complete");
}


void
Solver::prePropagation(const vlist_type& instantiables)
{
    ILOG(Debug, L"prePropagation()");

    vlist_type& instantiatedVariables = m_instantiatedVariables[m_depth];
    vlist_type& modifiedVariables = m_modifiedVariables[m_depth];

    instantiatedVariables.clear();
    modifiedVariables.clear();

    const VariableStatuses& selectedVariables = m_selectedVariables[m_depth];
    VariableStatuses::const_iterator i = selectedVariables.begin();
    VariableStatuses::const_iterator e = selectedVariables.end();
    for (; i != e; ++i)
    {
        assert((*i).first);
        Variable& variable = *(*i).first;
        size_t previousSize = (*i).second.m_domainSize;
        Domain& domain = variable.domain();
        assert(!size_gt(domain, previousSize));
        assert(!variable.isInstantiated());

        if (variable.isInstantiated())
        {
            ILOG(Error,
                 L"Internal error: variable " << variable.id() <<
                 L" is already instantiated!");
            abort();
        }

        if (size_eq(domain, 1))
        {
            //ILOG(Debug, L"Case 1: M|U->S");
            bool instantiable =
                (&instantiables == &s_all) ||
                member(instantiables, variable);
            goModifiedOrUnmodified2Singleton(
                variable, instantiable, modifiedVariables);
        }
        else if (size_lt(domain, previousSize))
        {
            //ILOG(Debug, L"Case 2: M|U->M");
            goModifiedOrUnmodified2Modified(
                variable, modifiedVariables);
        }
        else // (size_eq(domain, previousSize))
        {
            //ILOG(Debug, L"Case 3: M|U->U");
            goModifiedOrUnmodified2Unmodified(variable);
        }
    }

    ILOG(Debug, L"prePropagation() done");
}


void
Solver::postPropagation(bool endSearch)
{
    ILOG(Debug,
         L"postPropagation(" <<
         (endSearch ? L"endSearch": L"midSearch") << L")");

    /*
      NOTE: Keeping track of inactive constraints is important.
      Imagine the following scenario, and assume we don't keep a list
      of inactive constraints for each variable.

      1. Variable X is marked as modified, and one of its constraints,
      C, becomes loose and gets deactivated at the current depth.  C
      is removed from the variable's list of active constraints, but
      because X is not yet instantiated, C's counter of instantiated
      variable is not changed.

      2. X gets selected and becomes instantiated in a later step at
      the same depth.  However, since it doesn't know anymore that C
      is one of the constraints it used to be involved in, it doesn't
      update its counter of instantiated variables.  X ends up in the
      list of permanently instantiated (and thus unselectable)
      variables at this depth.

      3. We backtrack and want to restore everything.  We add C back
      to X's list of active constraints, but since X is now
      instantiated, C's counter is increased.  Error.
    */

    // Activate the constraints that are currently (but not
    // permanently) deactivated at the current depth.
    activateConstraints(m_inactiveConstraints[m_depth]);

    uninstantiateVariables(m_instantiatedVariables[m_depth]);
    merge(m_uninstantiatedVariables, m_instantiatedVariables[m_depth]);
    assert(!g_predictable || isSortedById(m_uninstantiatedVariables));
    m_modifiedVariables[m_depth].clear();

    if (endSearch)
    {
        // Activate the constraints that have been permanently
        // deactivated at the current depth.
        activateConstraints(m_permanentlyInactiveConstraints[m_depth]);
        uninstantiateVariables(m_unselectableVariables[m_depth]);

        VariableStatuses& unselectableVariables =
            m_unselectableVariables[m_depth];
        VariableStatuses::iterator i = unselectableVariables.begin();
        VariableStatuses::iterator e = unselectableVariables.end();
        for (; i != e; ++i)
        {
            insert(m_uninstantiatedVariables, (*i).first);
            Domain*& initialDomain = (*i).second.m_initialDomain;
            if (initialDomain)
            {
                delete initialDomain;
                initialDomain = 0;
            }
        }
        unselectableVariables.clear();

        assert(!g_predictable || isSortedById(m_uninstantiatedVariables));
    }

    ILOG(Debug, L"postPropagation() done");
}


void
Solver::deactivateConstraints()
{
    // Build the set of all the active constraints that involved at
    // least one variable that is currently marked as modified at this
    // depth (note that this doesn't include unselectable variables).
    // Add to it the set of constraints that involve at least one
    // variable that has been pruned in the most recent call to
    // propagate().
    ActiveConstraintsSet acs;

    if (FeatureActive(LooseConstraintsDeactivation))
    {
        // More aggressive constraint removal: modified+instantiated.
        const vlist_type& mv = m_modifiedVariables[m_depth];
        accumulateConstraints(mv.begin(), mv.end(), acs);

        // Remove the loose constraints that connect variables whose
        // domains have been pruned in the last call to propagate().
        const hash_set<const Variable*>& pv = m_filter.prunedVariables();
        accumulateConstraints(pv.begin(), pv.end(), acs);
    }
    else
    {
        // Remove only those constraints related to the instantiated
        // variables.
        const vlist_type& iv = m_instantiatedVariables[m_depth];
        accumulateConstraints(iv.begin(), iv.end(), acs);
    }

    // Deactivate all the active constraints involving modified
    // variables that either currently involve at most one (or 0 for
    // optimization problems) uninstantiated variables or have become
    // loose (if LooseConstraintDeactivation is on).  For optimization
    // problems, LooseConstraintDeactivation is always turned off.
    bool gac = m_filter.restoresGAC();
    clist_type& ic = m_inactiveConstraints[m_depth];
    ActiveConstraintsSet::iterator ci = acs.begin();
    ActiveConstraintsSet::iterator cie = acs.end();
    for (; ci != cie; ++ci)
    {
        Constraint& constraint = **ci;

        // If the filter doesn't restore generalized arc consistency
        // we don't want backward constraints removed, i.e. we can't
        // remove a constraint unless all variables involved are
        // instantiated, or the constraint is unary and can restore
        // GAC for its variables.  See comment for restoresGAC().

        // Furthermore, if an objective is installed, we can only
        // deactivate the constraints for which all the variables
        // involved have been instantiated.  If the objective makes
        // its decisions based on probabilities or weights associated
        // with tuples, deactivating a constraint that has even one
        // uninstantiated variable will cause the objective function
        // to fail to take into consideration that constraint's tuple
        // probability when the last variable is instantiated.
        // However, if no objective function is used, then n-1
        // instantiated variables are sufficient to trigger the
        // deactivation of a constraint - at that point we know that
        // any value from the domain of the last variable would work
        // (from a satisfiability point of view).  Of course, all this
        // is in the context of a GAC filter.

        // Note: This is how the experiments were executed for the
        // thesis.  It should be kept in mind that this can impact the
        // behavior of the degree-based heuristics.
        size_t limit = m_objective ? 0 : 1;
        //size_t limit = 0;

        bool deactivate = gac ?
            ((constraint.uninstantiatedVariables() <= limit) ||
             (FeatureActive(LooseConstraintsDeactivation) &&
              constraint.isLoose())) :
            false;

        if (deactivate)
        {
            //if (constraint.order() > 2)
            {
                assert(constraint.isGAC());
                Constraint::variable_iterator vi = constraint.beginVariables();
                Constraint::variable_iterator vie = constraint.endVariables();
                for (; vi != vie; ++vi)
                    (**vi).deactivateConstraint(constraint);
                constraint.deactivate();
                ic.push_back(&constraint);
            }
        }
    }
}


void
Solver::activateConstraints(clist_type& cl)
{
    clist_type::iterator ci = cl.begin();
    clist_type::iterator cie = cl.end();
    for (; ci != cie; ++ci)
    {
        Constraint& constraint = **ci;
        Constraint::variable_iterator vi = constraint.beginVariables();
        Constraint::variable_iterator vie = constraint.endVariables();
        for (; vi != vie; ++vi)
            (**vi).activateConstraint(constraint);
        constraint.activate();
    }

    cl.clear();
}


void
Solver::adjustConstraintWeights()
{
    Problem& p = problem();
    Problem::constraint_iterator ci = p.beginConstraints();
    Problem::constraint_iterator cie = p.endConstraints();
    for (; ci != cie; ++ci)
    {
        Constraint& constraint = **ci;
        constraint.adjustWeight(10);
    }
}


void
Solver::restrict(const vlist_type& variables)
{
#ifndef NDEBUG
    size_t iv = 0;
    for (int d = 0; d <= m_depth; d++)
        iv += m_instantiatedVariables[d].size();
    ILOG(Debug, L"Restricting problem to " << iv <<
         L"+" << variables.size() << L" variable(s)...");
#endif

    // Solutions to the sub-problem are calculated separately.
    m_solutions.push_back(0);

    // Reset the callbacks - they're no longer good.  If it is useful,
    // they can be set upon return from this function, before the next
    // recursive call.
    m_solutionCallbacks.push_back(0);
    m_evaluationCallbacks.push_back(0);
    m_weightDecayCallbacks.push_back(0);

    // Keep track of the solution callback result in a separate cell.
    m_moreSolutionsNeeded.push_back(true);

    // Keep in m_uninstantiatedVariables all the variables in
    // `variables' and move everything else in
    // m_hiddenVariables[m_depth].
    m_hiddenVariables.resize(m_depth + 1);
    assert(m_hiddenVariables[m_depth].empty());

    // Don't bother if the restricted problem is the same as the
    // current problem.  This test here is less expensive.
    // Measurements performed with a 25-30 queens problem, AC-3, the
    // min-domain and min-conflicts heuristics show a speedup of
    // approximately 3-13%.
    if (size_eq(variables, m_uninstantiatedVariables))
    {
        ILOG(Debug, L"    NULL operation");
        return;
    }

    /* Accumulate in a hash table pointers to all the variables that
       have been marked as hidden at the current depth as well as
       those that they can reach direclty through constraints.  */
    vhash_type reachableVariables;

    vlist_type& hiddenVariables = m_hiddenVariables[m_depth];
    vlist_iterator i = m_uninstantiatedVariables.begin();
    vlist_iterator e = m_uninstantiatedVariables.end();
    for (vlist_iterator next; i != e; i = next)
    {
        next = i; ++next;
        Variable& variable = **i;
        if (!member(variables, variable))
        {
            // Move this variable into the set of hidden variables.
            hiddenVariables.splice(
                hiddenVariables.end(), m_uninstantiatedVariables, i);
            reachableVariables.insert(&variable);
            variable.getReachableVariables(reachableVariables);
        }
    }

    // Create a new level in the stack of hiddenVariables for each
    // hidden variable as well as each variable that can be reached
    // directly from a hidden variable.
    for_each(reachableVariables.begin(), reachableVariables.end(),
             mem_fun(&Variable::createHidingDepth));

    // Now that we know what are the unassigned variables we're left
    // with, we can proceed to hide in them the constraints that
    // connect them to hidden variables.
    for_each(hiddenVariables.begin(), hiddenVariables.end(),
             mem_fun(&Variable::hideConstraints));
}


void
Solver::unrestrict()
{
    vlist_type& hiddenVariables = m_hiddenVariables[m_depth];
    ILOG(Debug, L"Unrestricting problem by unhiding " <<
         hiddenVariables.size() << L" variables");

    vector<int> depths;
    vlist_iterator i, next;
    vlist_iterator b = hiddenVariables.begin();
    vlist_iterator e = hiddenVariables.end();

    // Hidden variables can have their entire set of constraints
    // activated indirectly, through other hidden variables, and once
    // that happens their hiding depth will automatically be
    // decreased.  We need to record their original hiding depth so
    // that we can skip them.
    for (i = b; i != e; ++i)
        depths.push_back((*i)->hidingDepth());

    // Add all the variables in m_hiddenVariables[m_depth] back into
    // m_uninstantiatedVariables, and activate all their constraints.
    int d = 0;
    for (i = b; i != e; i = next)
    {
        next = i; ++next;
        ILOG(Debug, L"    " << **i);
        (*i)->unhideConstraints(depths[d++]);
        merge<Variable>(m_uninstantiatedVariables, hiddenVariables, i);
        assert(!g_predictable || isSortedById(m_uninstantiatedVariables));
        ILOG(Debug, L" -> " << **i);
    }

    m_hiddenVariables.resize(m_depth);

    // Restore the result of the solution callback of the previous
    // hiding level.
    m_moreSolutionsNeeded.pop_back();

    // Restore the callbacks of the previous hiding level.
    m_weightDecayCallbacks.pop_back();
    m_evaluationCallbacks.pop_back();
    m_solutionCallbacks.pop_back();

    // Go back to using the previous level solution counter.
    m_solutions.pop_back();
}


void
Solver::getInstantiatedVariables(hash_set<const Variable*>& container) const
{
    for (int depth = 0; depth <= m_depth; depth++)
    {
        const VariableStatuses& uv = m_unselectableVariables[depth];
        VariableStatuses::const_iterator uvi = uv.begin();
        VariableStatuses::const_iterator uvie = uv.end();
        for (; uvi != uvie; ++uvi)
            container.insert((*uvi).first);

        const vlist_type& iv = m_instantiatedVariables[depth];
        copy(iv.begin(), iv.end(), inserter(container, container.end()));
    }
}


void
Solver::getKnownSolutions(
    const hash_set<const Variable*>& instantiatedVariables,
    const shash_type& solutionsLeft,
    shash_type& goodSolutions,
    shash_type& /*badSolutions*/) const
{
    shash_type* current;
    shash_type* next;
    shash_type tmp0, tmp1;

    assert(goodSolutions.empty());
    //assert(badSolutions.empty());
    current = const_cast<shash_type*>(&solutionsLeft);
    next = &tmp0;

    hash_set<const Variable*>::const_iterator vi =
        instantiatedVariables.begin();
    hash_set<const Variable*>::const_iterator vie =
        instantiatedVariables.end();
    for (; vi != vie; ++vi)
    {
        const Variable& variable = **vi;
        const Value& value = variable.value();
        assert(variable.values() == 1);
        next->clear();

        shash_type::const_iterator si = current->begin();
        shash_type::const_iterator sie = current->end();
        for (; si != sie; ++si)
        {
            Solution& solution = **si;
            if (solution.lookup(variable) == &value)
                next->insert(&solution);
            //else
            //    badSolutions.insert(&solution);
        }

        shash_type* tmp = current;
        current = next;
        next = (tmp == &solutionsLeft) ? &tmp1 : tmp;
    }

    // Move everything from `current' into `goodSolutions'.
    if (current == &solutionsLeft)
        goodSolutions = *current;
    else
        goodSolutions.swap(*current);

#ifndef NDEBUG
    shash_type::const_iterator si, sie;
    for (si = goodSolutions.begin(), sie = goodSolutions.end();
         si != sie; ++si)
        ILOG(Debug, L"Good Solution: " << **si);
//    for (si = badSolutions.begin(), sie = badSolutions.end();
//         si != sie; ++si)
//        ILOG(Debug, L"Bad Solution: " << **si);
#endif
}


void
Solver::getPerfectValues(
    const Variable& variable,
    hash_set<const Value*>& values,
    const shash_type& solutions) const
{
    // Find out good values for `variable' based on the set of
    // potential solutions.
    shash_type::const_iterator si = solutions.begin();
    shash_type::const_iterator sie = solutions.end();
    for (; si != sie; ++si)
        values.insert((*si)->lookup(variable));
}


void
Solver::makeChangesPermanent()
{
    ILOG(Debug, L"makeChangesPermanent()");

    size_t count = 0;
    vlist_type& instantiatedVariables = m_instantiatedVariables[m_depth];

    VariableStatuses& selectedVariables = m_selectedVariables[m_depth];
    VariableStatuses& unselectableVariables = m_unselectableVariables[m_depth];

    VariableStatuses::iterator i = selectedVariables.begin();
    VariableStatuses::iterator e = selectedVariables.end();
    for (VariableStatuses::iterator next; i != e;)
    {
        Variable& variable = *(*i).first;

        if (variable.isInstantiated())
        {
            next = i; ++next;

            assert(member(m_modifiedVariables[m_depth], variable));
            m_modifiedVariables[m_depth].erase(
                find(m_modifiedVariables[m_depth].begin(),
                     m_modifiedVariables[m_depth].end(),
                     &variable));

            /* Instantiated variables are no longer considered
               selected and because they are not in
               m_uninstantiatedVariables they can't be selected
               again at this depth.  */
            VariableStatus status;
            status.m_temporalFlags = (*i).second.m_temporalFlags;
            status.m_initialDomain = 0;
            status.m_domainSize = 0;

            unselectableVariables.insert(
                pair<Variable*, VariableStatus>(&variable, status));

            i = next;
            count++;
        }
        else
            ++i;
    }

    /* This assertion should be true, because instantiatedVariables
       contains only those variables instantiated in the last
       filtration - the other ones have already been moved into
       unselectableVariables.  */
    assert(instantiatedVariables.size() == count);

    // FIXME: Does it make sense to clear selectedVariables here?  It
    // means that we'll have to reselect the modified (but
    // uninstantiated) variables, but if we don't do this here, the
    // list of modified variables can grow very large.
    i = selectedVariables.begin();
    e = selectedVariables.end();
    for (; i != e; ++i)
    {
        Domain* initialDomain = (*i).second.m_initialDomain;
        if (initialDomain)
            delete initialDomain;
    }
    selectedVariables.clear();

    instantiatedVariables.clear();

    m_permanentlyInactiveConstraints[m_depth].splice(
        m_permanentlyInactiveConstraints[m_depth].end(),
        m_inactiveConstraints[m_depth]);
}


void
Solver::saveTemporalFlags()
{
    VariableStatuses& selectedVariables = m_selectedVariables[m_depth];

    VariableStatuses::iterator i = selectedVariables.begin();
    VariableStatuses::iterator e = selectedVariables.end();
    for (; i != e; ++i)
    {
        Variable& variable = *(*i).first;

        TemporalFlags temporalFlags = {
            variable.isPast(),
            variable.isCurrent(),
            variable.isFuture()
        };

        (*i).second.m_temporalFlags = temporalFlags;
    }
}


void
Solver::shiftTemporalFlags()
{
    VariableStatuses& selectedVariables = m_selectedVariables[m_depth];

    VariableStatuses::iterator i = selectedVariables.begin();
    VariableStatuses::iterator e = selectedVariables.end();
    for (; i != e; ++i)
    {
        Variable& variable = *(*i).first;
        size_t previousSize = (*i).second.m_domainSize;
        Domain& domain = variable.domain();

        /* Note: We don't use size_eq(domain, 1) here, `domain' can
           shrink to one value as a result of the filtration.  */
        if (variable.isInstantiated())
        {
            variable.setPastFlag(true);
            assert(variable.isCurrent());
            assert(!variable.isFuture());
        }
        else if (size_lt(domain, previousSize))
        {
            /* We can't assert here that the variable is `current'
               because its domain might have been modified during
               the filtration (i.e. not in the branching method).  */
            variable.setPastFlag(true);
            assert(variable.isFuture());
        }
        else // size_eq(domain, previousSize)
        {
#ifndef NDEBUG
            if (size_gt(domain, 1))
            {
                assert(!variable.isCurrent());
                assert(variable.isFuture());
            }
            else
            {
                // size_eq(domain, 1) The variable's domain has been
                // reduced to one value, but the branching method
                // didn't want to have it instantiated.  Unlike
                // instantiated variables, this should have been
                // marked as `future', because we can still work on
                // it.  We also can't assert it is `current' because
                // it may have been carried around by the branching in
                // this state (one value, but not instantiated) for
                // quite some time.  For instance, it can be one of
                // the uncertain variables in the LC branching.
                assert(variable.isFuture());
            }
#endif
        }

        variable.setCurrentFlag(false);
    }
}


void
Solver::restoreTemporalFlags(const bool type)
{
    const VariableStatuses& variables =
        (type == SelectedVariables) ?
        m_selectedVariables[m_depth] :
        m_unselectableVariables[m_depth];

    VariableStatuses::const_iterator i = variables.begin();
    VariableStatuses::const_iterator e = variables.end();
    for (; i != e; ++i)
    {
        assert((*i).first);
        Variable& variable = *(*i).first;
        const TemporalFlags& temporalFlags = (*i).second.m_temporalFlags;

        variable.setPastFlag(temporalFlags.m_past);
        variable.setCurrentFlag(temporalFlags.m_current);
        variable.setFutureFlag(temporalFlags.m_future);
    }
}


void
Solver::incrementSelectionCounter(Variable& variable)
{
    hash_map<Variable*, ulonglong>& h =
        m_variableSelectionCounters[m_depth];

    hash_map<Variable*, ulonglong>::iterator vi = h.find(&variable);
    hash_map<Variable*, ulonglong>::iterator vie = h.end();

    if (vi != vie)
        (*vi).second++;
    else
        h.insert(pair<Variable*, ulonglong>(&variable, 1));
}


void
Solver::updateLastPathSelections(Variable* variable)
{
    Domain* domain = 0;

    if (variable)
        domain = new Domain(variable->domain());

    m_lastPathSelections[m_depth].push_back(
        LastPathSelection(variable, domain));

    assert(!m_lastPathSelections[m_depth].empty());
}


void
Solver::trimLastPathSelections(int depth)
{
    for (int d = depth, de = m_lastPathSelections.size(); d < de; d++)
    {
        vector<LastPathSelection>& lpsd = m_lastPathSelections[d];
        for (size_t i = 0, ie = m_lastPathSelections[d].size(); i < ie; i++)
            if (lpsd[i].m_variable)
                delete lpsd[i].m_domain;
        lpsd.clear();
    }

    m_lastPathSelections.resize(depth);
}


void
Solver::insertRefutationVariable(Variable& variable)
{
    size_t entries = m_refutationVariables[m_depth].size();
    m_refutationVariables[m_depth].resize(entries + 1);
    vhash_type h;
    h.insert(&variable);
    m_refutationVariables[m_depth][entries].push_back(h);
}


Variable*
Solver::selectVariable(
    const bool reselectOk,
    const vlist_type& undesirables)
{
    ILOG(Debug1, L"selectVariable(" <<
         (reselectOk ? L"ReselectAllowed" : L"ReselectProhibited") <<
         L", " << undesirables.size() << L")");

    if (m_uninstantiatedVariables.empty())
    {
        ILOG(Debug1, L"    No more variables to select!");
        return 0;
    }

    assert(!g_predictable || isSortedById(m_uninstantiatedVariables));
    vlist_type selectable, selected;
    size_t nHeuristics = m_variableOrderingHeuristics.size();
    vlist_type uninstantiatedVariablesCopy(m_uninstantiatedVariables);

    // Put in `selected' all the eligible variables.
    if (reselectOk && undesirables.empty())
        selected.splice(selected.begin(), uninstantiatedVariablesCopy);
    else
    {
        vlist_iterator i = uninstantiatedVariablesCopy.begin();
        vlist_iterator e = uninstantiatedVariablesCopy.end();
        for (vlist_iterator next; i != e; i = next)
        {
            next = i; ++next;

            // Exclude variables that are currently selected at this
            // depth (unless reselection is allowed) as well as those
            // in the list of undesirables.
            if ((reselectOk ||
                 (m_selectedVariables[m_depth].find(*i) ==
                  m_selectedVariables[m_depth].end())) &&
                !member(undesirables, **i))
                selected.splice(
                    selected.end(), uninstantiatedVariablesCopy, i);
        }
    }

    assert(!g_predictable || isSortedById(selected));
    assert(!g_predictable || isSortedById(uninstantiatedVariablesCopy));

    /*
     * "!selected.empty()" could be changed to "size_gt(selected, 1)"
     * to avoid redundant calls (i.e. when only one variable is left),
     * but we're not doing it so that the "Predefined" heuristic knows
     * to advance to the next variable in its pre-ordered list.
     */
    for (size_t i = 0; !selected.empty() && i < nHeuristics; ++i)
    {
        VariableOrderingHeuristic* voh = m_variableOrderingHeuristics[i];

        if (!voh->inRange())
            continue;

        merge(selectable, selected);
        voh->select(selectable, selected);
        voh->recordCall();

        assert(!g_predictable || isSortedById(selectable));
        assert(!g_predictable || isSortedById(selected));
        merge(uninstantiatedVariablesCopy, selectable);
    }

    assert(selectable.empty());

    if (selected.empty())
    {
        ILOG(Debug1, L"    No more desirable variables to select!");
        assert(!g_predictable || isSortedById(uninstantiatedVariablesCopy));
        return 0;
    }

    Variable& variable = *selected.front();

    if (!reselectOk ||
        (m_selectedVariables[m_depth].find(&variable) ==
         m_selectedVariables[m_depth].end()))
    {
        VariableStatus status = { { false, false, false }, 0, 0 };

        if (m_filter.diffsRequired())
        {
            size_t domainSize = 0;
            Domain& domain = variable.domain();
            Domain& initialDomain = *new Domain();
            Domain::iterator i = domain.begin();
            Domain::iterator ie = domain.end();

            for (; i != ie; ++i, ++domainSize)
                initialDomain.push_back(*i);

            assert(domain.size() == initialDomain.size());
            assert(domain.size() == domainSize);
            status.m_initialDomain = &initialDomain;
            status.m_domainSize = domainSize;
        }
        else
            status.m_domainSize = variable.values();

        m_selectedVariables[m_depth].insert(
            pair<Variable*, VariableStatus>(&variable, status));

        if (MustCompute(VariableSelectionCounters))
            incrementSelectionCounter(variable);
    }

    assert(!variable.isInstantiated());
    ILOG(Debug1, L"    Selected variable " << variable);
    assert(member(m_uninstantiatedVariables, variable));
    assert(!g_predictable || isSortedById(m_uninstantiatedVariables));
    return &variable;
}


Variable&
Solver::selectVariable(Variable& variable)
{
    ILOG(Debug,
         L"Selecting variable " << variable <<
         L" (no heuristics applied)");

    assert(!variable.isInstantiated());

    if (m_selectedVariables[m_depth].find(&variable) ==
        m_selectedVariables[m_depth].end())
    {
        VariableStatus status = { { false, false, false }, 0, 0 };

        if (m_filter.diffsRequired())
        {
            size_t domainSize = 0;
            Domain& domain = variable.domain();
            Domain& initialDomain = *new Domain();
            Domain::iterator i = domain.begin();
            Domain::iterator ie = domain.end();

            for (; i != ie; ++i, ++domainSize)
                initialDomain.push_back(*i);

            assert(domain.size() == initialDomain.size());
            assert(domain.size() == domainSize);
            status.m_initialDomain = &initialDomain;
            status.m_domainSize = domainSize;
        }
        else
            status.m_domainSize = variable.values();

        m_selectedVariables[m_depth].insert(
            pair<Variable*, VariableStatus>(&variable, status));

        if (MustCompute(VariableSelectionCounters))
            incrementSelectionCounter(variable);
    }

    return variable;
}


void
Solver::unselectVariable(Variable& variable)
{

    ILOG(Debug, L"Unselecting variable " << variable);

    VariableStatuses& selectedVariables = m_selectedVariables[m_depth];
    VariableStatuses::iterator i = selectedVariables.find(&variable);

    if (i == selectedVariables.end())
    {
        ILOG(Error, L"Variable " << variable << L" is not currently selected");
        assert(0);
        abort();
    }

    VariableStatus status = (*i).second;
    assert(status.m_domainSize == variable.values());

    if (status.m_initialDomain)
    {
        assert(m_filter.diffsRequired());
        delete status.m_initialDomain;
        status.m_initialDomain = 0;
    }

    selectedVariables.erase(i);
}


Value*
Solver::selectValue(Variable& variable, Domain& domain)
{
    assert(!domain.empty());
    assert(!g_predictable || isSortedById(domain));
    ILOG(Debug1, L"selectValue(" << variable << L", [" << domain << L"])");

    Domain selectable, selected;
    size_t nHeuristics = m_valueOrderingHeuristics.size();

    if (FeatureActive(AggregateScoreValueSelection))
    {
        Domain copy(domain);
        vector<long double> scores;
        size_t nValues = domain.size();
        for (size_t i = 0; i < nValues; i++)
            scores.push_back(1);

        for (size_t i = 0; i < nHeuristics; ++i)
        {
            ValueOrderingHeuristic* voh = m_valueOrderingHeuristics[i];
            voh->dynamicInit(variable, domain);

            Domain::const_iterator di = copy.begin();
            Domain::const_iterator de = copy.end();
            for (size_t j = 0; di != de; ++di, j++)
            {
                domain.swap(variable.domain());
                long double score = voh->score(variable, **di);
                scores[j] *= score;
                domain.swap(variable.domain());
            }

            voh->dynamicDone(variable);
        }

        // Find the maximum score.
        size_t mv = max_element(scores.begin(), scores.end()) - scores.begin();
        Domain::iterator di = copy.begin();
        for (size_t i = 0; i < mv; ++di, i++) {}
        selected.push_back(*di);
        copy.erase(di);
        copy.swap(domain);
    }
    else
    {
        selected.swap(domain);
        for (size_t i = 0; size_gt(selected, 0) && i < nHeuristics; ++i)
        {
            ValueOrderingHeuristic* voh = m_valueOrderingHeuristics[i];

            if (!voh->inRange())
                continue;

            //voh->sort(selected, sorted, variable);

            merge(selectable, selected);

            // FIXME: The distance-related code is no longer used/useful.
            // voh->setDistance(?);

            voh->select(selectable, selected, variable);
            voh->recordCall();

            assert(!g_predictable || isSortedById(selectable));
            assert(!g_predictable || isSortedById(selected));
            merge(domain, selectable);
        }
    }

    assert(selectable.empty());
    assert(!selected.empty());

    Value* value = selected.front();
    selected.pop_front();
    merge(domain, selected);
    ILOG(Debug1, L"    Selected value: " << *value);
    assert(!g_predictable || isSortedById(domain));

    if (MustCompute(RefutationVariables))
        insertRefutationVariable(variable);

    return value;
}


bool
Solver::autoSelectSingletons()
{
    ILOG(Debug, L"autoSelectSingletons()");
    bool found = false;

    vlist_const_iterator i = m_uninstantiatedVariables.begin();
    vlist_const_iterator e = m_uninstantiatedVariables.end();
    for (; i != e; ++i)
    {
        Variable& variable = **i;
        assert(variable.isFuture());

        if (size_eq(variable.domain(), 1))
        {
            selectVariable(variable);
            found = true;
        }
    }

    assert(!g_predictable || isSortedById(m_uninstantiatedVariables));

    if (!found)
    {
        ILOG(Debug, L"    Nothing to do!");
        return true;
    }

    /* Trick `propagate()' into thinking that it is not called from
       `propagateAndSearch()' so that it makes these changes permanent
       at the current depth.  We're doing this because these variables
       have had their domain reduced to a single value and there is no
       point in backtracking around them.  They're either part of a
       solution (in which case the following propagation shouldn't
       fail), or they're not, and we may as well figure it out
       here.  */
    bool tmp = m_propagationIsRestorable;
    m_propagationIsRestorable = false;
    bool success = propagate(KeepChanges);
    m_propagationIsRestorable = tmp;
    return success;
}


void
Solver::branchOnVariable(Variable& variable)
{
    ILOG(Debug,
         L"Branching on variable " << variable <<
         L" (no heuristics applied)");

    assert(m_branchingVariables[m_depth].find(&variable) ==
           m_branchingVariables[m_depth].end());

    VariableStatus status = { { false, false, false }, 0, 0 };

    if (m_filter.diffsRequired())
    {
        size_t domainSize = 0;
        Domain& domain = variable.domain();
        Domain& initialDomain = *new Domain();
        Domain::iterator i = domain.begin();
        Domain::iterator ie = domain.end();

        for (; i != ie; ++i, ++domainSize)
            initialDomain.push_back(*i);

        assert(domain.size() == initialDomain.size());
        assert(domain.size() == domainSize);
        status.m_initialDomain = &initialDomain;
        status.m_domainSize = domainSize;
    }
    else
        status.m_domainSize = variable.values();

    m_branchingVariables[m_depth].insert(
        pair<Variable*, VariableStatus>(&variable, status));
    m_modifiedVariables[m_depth].push_back(&variable);
}


void
Solver::unbranchOnVariable(Variable& variable)
{
    assert(m_modifiedVariables[m_depth].back() == &variable);
    m_modifiedVariables[m_depth].pop_back();

    VariableStatuses::iterator i =
        m_branchingVariables[m_depth].find(&variable);
    assert(i != m_branchingVariables[m_depth].end());

    VariableStatus status = (*i).second;
    if (status.m_initialDomain)
    {
        assert(m_filter.diffsRequired());
        delete status.m_initialDomain;
        status.m_initialDomain = 0;
    }

    m_branchingVariables[m_depth].erase(i);
}


const Domain&
Solver::getInitialDomain(Variable& variable) const
{
    assert(m_filter.diffsRequired());

    const VariableStatuses& selectedVariables = m_selectedVariables[m_depth];
    VariableStatuses::const_iterator i = selectedVariables.find(&variable);

    if (i == selectedVariables.end())
    {
        const VariableStatuses& branchingVariables =
            m_branchingVariables[m_depth];
        ILOG(Debug, L"Variable " << variable <<
             L" is not currently selected; assumed branching");
        i = branchingVariables.find(&variable);
        assert(i != branchingVariables.end());
    }

    const VariableStatus& status = (*i).second;

#ifndef NDEBUG
    // Check that the current domain of `variable' is included in the
    // initial domain at this depth.
    const Domain& domain = variable.domain();
    const Domain& initialDomain = *status.m_initialDomain;
    Domain::const_iterator di = domain.begin();
    Domain::const_iterator die = domain.end();
    for (; di != die; ++di)
        assert(member(initialDomain, **di));
#endif

    return *status.m_initialDomain;
}


void
Solver::getNonHiddenVariables(vhash_type& nonHiddenVariables) const
{
    copy(m_problem.beginVariables(), m_problem.endVariables(),
         inserter(nonHiddenVariables, nonHiddenVariables.begin()));

    // Remove all the variables that have been hidden (at any depth).
    size_t hDepth = m_hiddenVariables.size();
    for (size_t depth = 0; depth < hDepth; depth++)
    {
        vlist_const_iterator i = m_hiddenVariables[depth].begin();
        vlist_const_iterator e = m_hiddenVariables[depth].end();
        for (; i != e; ++i)
        {
            vhash_iterator l = nonHiddenVariables.find(*i);
            assert(l != nonHiddenVariables.end());
            nonHiddenVariables.erase(l);
        }
    }
}


void
Solver::getNonHiddenConstraints(
    const vhash_type& nonHiddenVariables,
    chash_type& nonHiddenConstraints) const
{
    vhash_const_iterator j = nonHiddenVariables.begin();
    vhash_const_iterator e = nonHiddenVariables.end();
    for (; j != e; ++j)
    {
        Variable& variable = **j;
        Variable::constraint_iterator k = variable.beginConstraints();
        Variable::constraint_iterator ke = variable.endConstraints();
        for (; k != ke; ++k)
            nonHiddenConstraints.insert(*k);
    }
}


// This is for debugging purposes only.
bool
Solver::isSolution(bool debugging) const
{
    vhash_type nonHiddenVariables;
    getNonHiddenVariables(nonHiddenVariables);

    if (find_if(nonHiddenVariables.begin(),
                nonHiddenVariables.end(),
                not1(mem_fun(&Variable::isInstantiated))) !=
        nonHiddenVariables.end())
        return false;

    chash_type nonHiddenConstraints;
    getNonHiddenConstraints(nonHiddenVariables, nonHiddenConstraints);

    bool previousDebuggingMode = g_debugging;

    if (debugging)
        g_debugging = true;

    chash_type::iterator i =
        find_if(nonHiddenConstraints.begin(),
                nonHiddenConstraints.end(),
                not1(mem_fun(&Constraint::isSatisfied)));

    if (debugging)
        g_debugging = previousDebuggingMode;

    if (i != nonHiddenConstraints.end())
    {
        ILOG(Error, L"isSolution()? --->  i != nonHiddenConstraints.end()");
        ILOG(Error, print(nonHiddenVariables));
        ILOG(Error, L"Failed constraint: " << **i);
        return false;
    }

    return true;
}


void
Solver::saveVariables(
    vector<Variable*>& variables,
    vector<Domain*>& domains,
    vector<vector<Constraint*>*>& constraints)
{
    vlist_const_iterator i = m_uninstantiatedVariables.begin();
    vlist_const_iterator e = m_uninstantiatedVariables.end();
    for (; i != e; ++i)
    {
        Variable& variable = **i;
        variables.push_back(&variable);
        domains.push_back(new Domain(variable.domain()));
        constraints.push_back(new vector<Constraint*>());
        copy(variable.beginConstraints(), variable.endConstraints(),
             back_inserter(*constraints.back()));
    }
}


void
Solver::compareVariables(
    const vector<Variable*>& variables,
    const vector<Domain*>& domains,
    vector<vector<Constraint*>*>& constraints)
{
    size_t size = variables.size();
    assert(domains.size() == size);

    for (size_t i = 0; i != size; ++i)
    {
        assert(variables[i]->domain() == *domains[i]);
        delete domains[i];
        assert(constraints[i]->size() == variables[i]->constraints());

        /* Note that the order of the constraints in the vector might
           have changed.  */
        vector<Constraint*>::const_iterator j = constraints[i]->begin();
        vector<Constraint*>::const_iterator e = constraints[i]->end();
        for (; j != e; ++j)
            assert(find(variables[i]->beginConstraints(),
                        variables[i]->endConstraints(), *j) !=
                   variables[i]->endConstraints());

        delete constraints[i];
    }
}


bool
Solver::timeLimitEnabled() const
{
    return
        !(m_timeLimit.tv_sec == NoTimeLimit.tv_sec &&
          m_timeLimit.tv_usec == NoTimeLimit.tv_usec);
}


timeval
Solver::setTimeLimit(const timeval& timeLimit)
{
    timeval previous = m_timeLimit;
    m_timeLimit = timeLimit;
    m_timeLimitExceeded = false;
    timeLimitExceeded();
    return previous;
}


bool
Solver::timeLimitExceeded()
{
    // We want to be able to call this after search() completes and
    // get the value at the end of the search(), rather than that
    // given by the current time.
    if (!m_searching)
        return m_timeLimitExceeded;

    if (m_timeLimitExceeded)
    {
        m_moreSolutionsNeeded.back() = false;
        return true;
    }

    if (!timeLimitEnabled())
        return false;

    m_resources.record();

    if (Resources::compare(m_resources.totalTime(), m_timeLimit) >= 0)
    {
        m_timeLimitExceeded = true;
        m_moreSolutionsNeeded.back() = false;
        return true;
    }

    return false;
}


ulonglong
Solver::setNodeLimit(const ulonglong nodeLimit)
{
    ulonglong previous = m_nodeLimit;
    m_nodeLimit = nodeLimit;
    m_nodeLimitExceeded = false;
    nodeLimitExceeded();
    return previous;
}


bool
Solver::nodeLimitExceeded()
{
    if (!m_searching)
        return m_nodeLimitExceeded;

    if (m_nodeLimitExceeded)
    {
        m_moreSolutionsNeeded.back() = false;
        return true;
    }

    if (!nodeLimitEnabled())
        return false;

    if (totalNodes() > m_nodeLimit)
    {
        m_nodeLimitExceeded = true;
        m_moreSolutionsNeeded.back() = false;
        return true;
    }

    return false;
}


int
Solver::setHeightLimit(const int heightLimit)
{
    int previous = m_heightLimit;
    m_heightLimit = heightLimit;
    m_heightLimitExceeded = false;
    heightLimitExceeded();
    return previous;
}


bool
Solver::heightLimitExceeded()
{
    if (!m_searching)
        return m_heightLimitExceeded;

    if (m_heightLimitExceeded)
    {
        m_moreSolutionsNeeded.back() = false;
        return true;
    }

    if (!heightLimitEnabled())
        return false;

    // Find both the shallowest and the deepest levels on which we
    // backtracked.
    int shallowest = INT_MAX;
    int deepest = 0;
    for (int depth = 0; depth <= m_maximumSearchDepth; depth++)
    {
        if (nodes(depth) > 1)
        {
            if (depth < shallowest)
                shallowest = depth;
            if (depth > deepest)
                deepest = depth;
        }
    }

    if (shallowest < deepest && deepest - shallowest > m_heightLimit)
    {
        m_heightLimitExceeded = true;
        m_moreSolutionsNeeded.back() = false;
        return true;
    }

    return false;
}

void
Solver::sortDomains(const vlist_type& variables)
{
    // Make sure the domains of the variables that have been
    // potentially modified are kept sorted.
    ILOG(Debug, L"sortDomains(" << printIds(variables) << L")");
    for_each(variables.begin(), variables.end(),
             mem_fun(&Variable::sortDomain));
}


void
Solver::branch()
{
    // FIXME: We may have to actually sort the domains here, rather
    // than just assert they are sorted, in case a branching method
    // calls `search()' directly from `branch()'.  Really!?  Old
    // comment?
#ifndef NDEBUG
    if (g_predictable)
        assertDomainsAreSorted();
#endif // NDEBUG

    m_branching.branch();

    if (g_predictable)
        sortDomains(m_uninstantiatedVariables);
}


void
Solver::internalSearch(const vlist_type& instantiables)
{
    ulonglong nSolutions = solutions();

#ifndef NDEBUG
    // Note that this is extremely expensive, and should be disabled
    // when debugging large problems!
    size_t nUninstantiated = m_uninstantiatedVariables.size();
    vector<Variable*> variables;
    vector<Domain*> domains;
    vector<vector<Constraint*>*> constraints;
    saveVariables(variables, domains, constraints);
#endif // !NDEBUG

    m_jumpDepth = m_depth;

    assert(m_instantiatedVariables.size() == (size_t)m_depth);
    assert(m_unselectableVariables.size() == (size_t)m_depth);
    assert(m_modifiedVariables.size() == (size_t)m_depth);
    assert(m_selectedVariables.size() == (size_t)m_depth);
    assert(m_branchingVariables.size() == (size_t)m_depth);
    assert(m_inactiveConstraints.size() == (size_t)m_depth);
    assert(m_permanentlyInactiveConstraints.size() == (size_t)m_depth);

    size_t newDepth = m_depth + 1;
    m_instantiatedVariables.resize(newDepth);
    m_unselectableVariables.resize(newDepth);
    m_modifiedVariables.resize(newDepth);
    m_selectedVariables.resize(newDepth);
    m_branchingVariables.resize(newDepth);
    m_inactiveConstraints.resize(newDepth);
    m_permanentlyInactiveConstraints.resize(newDepth);

    csp::Filter::saveState(m_uninstantiatedVariables);

    WeightDecayCallback wdc = weightDecayCallback();

    if (wdc)
    {
        //m_resources.stop();
        bool countResources = false;
        bool mustAdjustWeights = wdc(*this, countResources);
        //m_resources.resume(false);

        if (mustAdjustWeights)
            adjustConstraintWeights();

        // Reset the caches associated with all the heuristics.
        for (size_t i = 0, ie = m_variableOrderingHeuristics.size();
             i < ie; i++)
            m_variableOrderingHeuristics[i]->clearCache();
        for (size_t i = 0, ie = m_valueOrderingHeuristics.size();
             i < ie; i++)
            m_valueOrderingHeuristics[i]->clearCache();
    }

    if (m_depth == -1 + 1)
    {
        saveTemporalFlags();

        // Pre-instantiate the variables already marked as instantiated.
        vlist_type preInstantiatedVariables;
        preInstantiateVariables(preInstantiatedVariables);

        prePropagation(instantiables);

        assert(!m_uninstantiatedVariables.empty());
        m_retraction.start();
        bool success = m_filter.init(
            m_uninstantiatedVariables, m_consistencyBeforeSearch);
        m_retraction.stop();

        if (success && !m_uninstantiatedVariables.empty())
            branch();

        // Uninstantiate the pre-instantiated variables.
        uninstantiatePreInstantiatedVariables(preInstantiatedVariables);
    }
    else
    {
        if (&instantiables == &s_all)
        {
            if (FeatureActive(GreedySingletonInstantiation) &&
                !autoSelectSingletons())
                goto done;

            if (m_uninstantiatedVariables.empty())
                goto done;
        }

        branch();
    }

  done:
    assert(m_depth >= m_jumpDepth);

    /* Careful, we might already be jumping...  If not, compute the
       next jump.  */
    if (m_depth == m_jumpDepth)
    {
        /* Compute the back jumping depth.  If a solution has been
           found, the backtrack is chronological.  */
        m_jumpDepth = m_retraction.computeJump(solutions() != nSolutions);
        assert(m_jumpDepth < m_depth);
        m_retraction.unifyConflictSets(m_jumpDepth);
        m_retraction.eraseConflictSets(m_jumpDepth);
    }

    restoreTemporalFlags(UnselectableVariables);
    postPropagation(true);

    csp::Filter::restoreState(m_uninstantiatedVariables);

    m_inactiveConstraints.pop_back();
    m_permanentlyInactiveConstraints.pop_back();
    m_branchingVariables.pop_back();
    m_selectedVariables.pop_back();
    m_modifiedVariables.pop_back();
    m_unselectableVariables.pop_back();
    m_instantiatedVariables.pop_back();

#ifndef NDEBUG
    assert(nUninstantiated == m_uninstantiatedVariables.size());
    compareVariables(variables, domains, constraints);
#endif // !NDEBUG
}


ulonglong
Solver::search(const vlist_type& instantiables)
{
    ILOG(Debug1, L"search()");

    if (m_depth == -1)
    {
        if (!init())
        {
            ILOG(Debug1, L"search() failed in initialization!");
            ILOG(Debug1, L"search() returns through exit point 0");
            return 0;
        }
    }
    else
    {
        // FIXME: Shouldn't we check the limits in internalSearch()?
        // If we return here, doesn't it affect the way the nodes are
        // computed (i.e. the node that caused us to enter here will
        // not be counted, even though a variable has been
        // instantiated for it!
        if (m_uninstantiatedVariables.empty() ||
            timeLimitExceeded() ||
            nodeLimitExceeded() ||
            heightLimitExceeded() ||
            discardableSubtree())
        {
            ILOG(Debug1, L"search() returns due to limits exceeded");
            return solutions();
        }
    }

    if (m_maximumSearchDepth < m_depth)
        m_maximumSearchDepth = m_depth;

    if (m_depth < m_leftoverDepth)
        m_leftoverDepth = m_depth;

    m_depth++;

    if (m_depth == m_problemGraphGenerationDepth)
    {
        // The graph generated here can give an idea of how the
        // problem looks like even when the search is not actually
        // capable of solving the problem and terminates in timeout.
        ILOG(Error, L"Depth " << m_problemGraphGenerationDepth <<
             L" reached downwards; generating (sub)problem graph in '" <<
             m_problemGraphFileStem << L"-pg-downwards.dot'...");
        generateProblemGraph(m_problemGraphFileStem + L"-pg-downwards");
    }

    if (m_depth == m_searchTreeGenerationDepth)
    {
        ILOG(Debug0, L"Depth " << m_searchTreeGenerationDepth <<
             L" reached downwards; generating search (sub)tree in '" <<
             m_searchTreeFileStem << L"-st.dot'...");
    }

    updateStatistics();

    if (!m_objective || m_objective->isSatisfied())
        internalSearch(instantiables);
    else
        ILOG(Debug1, L"search(): objective function failed");

    if (MustCompute(NodesDependents))
    {
        updateNodeCount();
        // This is needed here to set "m_solutionNeeded" and propagate
        // the fact that we're about to terminate the search.
        nodeLimitExceeded();
        heightLimitExceeded();
    }

    if (MustCompute(LeavesDependents))
        updateLeafCount();

    if (MustCompute(RefutationVariables))
        updateRefutationVariables();

    if (m_depth >= m_searchTreeGenerationDepth)
    {
        addSearchTreeNode(false, false);
        if (m_depth > m_searchTreeGenerationDepth)
            addSearchTreeArc();
        m_searchTreeStack.pop_back();
    }

    if (m_depth == m_problemGraphGenerationDepth)
    {
        // The graph generated here has the advantage of incorporating
        // solution-related information, like backdoor variables.
        ILOG(Debug0, L"Depth " << m_problemGraphGenerationDepth <<
             L" reached upwards; generating (sub)problem graph in '" <<
             m_problemGraphFileStem << L"-pg-upwards.dot'...");
        generateProblemGraph(m_problemGraphFileStem + L"-pg-upwards");
        m_problemGraphFileStem = L"";
        m_problemGraphGenerationDepth = -1;
    }

    if (m_depth == m_searchTreeGenerationDepth)
    {
        ILOG(Debug0, L"Depth " << m_searchTreeGenerationDepth <<
             L" reached upwards; generation of search (sub)tree is complete");
        generateSearchTree(m_searchTreeFileStem + L"-st");
        m_searchTreeNodes.clear();
        m_searchTreeArcs.clear();
        m_searchTreeFileStem = L"";
        m_searchTreeGenerationDepth = INT_MAX;
    }

    m_depth--;

    if (m_depth >= 0)
    {
        m_currentHeuristicMistakes[m_depth]++;
        if (MustCompute(LastPathSelectionsDependents))
            updateLastPathSelections(0);
    }

    if (m_depth == -1)
        done();

    ILOG(Debug1, L"search() returns normally");
    return solutions();
}


void
Solver::buildActiveSets(
    const vlist_type& variables,
    ActiveVariablesSet& avs,
    ActiveConstraintsSet& acs) const
{
    ActiveVariablesSet vh;

    // Initialize the hash with all the selectable variables.
    copy(variables.begin(), variables.end(), inserter(vh, vh.end()));
    assert(variables.size() == vh.size());

    while (!vh.empty())
    {
        hash_set<Variable*>::iterator vhi = vh.begin();
        Variable& variable = **vhi;
        assert(avs.find(*vhi) == avs.end());
        avs.insert(*vhi);
        vh.erase(vhi);

        // Add all active constraints to acs, and all reachable
        // variables to vh (only if not already there, in both cases).
        FastVector<Constraint*>::const_iterator ci =
            variable.beginConstraints();
        FastVector<Constraint*>::const_iterator cie =
            variable.endConstraints();
        for (; ci != cie; ++ci)
        {
            Constraint& constraint = **ci;

            if (acs.find(&constraint) == acs.end())
                acs.insert(&constraint);

            Constraint::variable_iterator vi = constraint.beginVariables();
            Constraint::variable_iterator vie = constraint.endVariables();
            for (; vi != vie; ++vi)
            {
                Variable& pair = **vi;
                if ((&pair != &variable) && (vh.find(&pair) != vh.end()))
                    vh.insert(&pair);
            }
        }
    }
}


double
Solver::percentageOfInstantiatedVariables() const
{
    size_t n = m_problem.variables();
    assert(m_totalInstantiatedVariables <= n);
    return (double(100) * m_totalInstantiatedVariables) / n;
}


void
Solver::getModifiedVariables(
    int depth,
    vector<Variable*>& modifiedVariables) const
{
    assert(depth <= m_depth);
    const VariableStatuses& selectedVariables =
        m_selectedVariables[depth];
    const VariableStatuses& unselectableVariables =
        m_unselectableVariables[depth];

    VariableStatuses::const_iterator i = selectedVariables.begin();
    VariableStatuses::const_iterator e = selectedVariables.end();
    for (; i != e; ++i)
        modifiedVariables.push_back((*i).first);

    i = unselectableVariables.begin();
    e = unselectableVariables.end();
    for (; i != e; ++i)
        modifiedVariables.push_back((*i).first);
}


int
Solver::depthOfDeepestModifiedVariable(
    const hash_set<id_t>& wanted) const
{
    hash_set<id_t>::const_iterator we = wanted.end();

    // Search the deepest `wanted' variable.
    for (int depth = m_depth - 1; depth >= 0; depth--)
    {
        const VariableStatuses& selectedVariables =
            m_selectedVariables[depth];
        const VariableStatuses& unselectableVariables =
            m_unselectableVariables[depth];

        VariableStatuses::const_iterator i = selectedVariables.begin();
        VariableStatuses::const_iterator e = selectedVariables.end();
        for (; i != e; ++i)
            if (wanted.find((*i).first->id()) != we)
                return depth;

        i = unselectableVariables.begin();
        e = unselectableVariables.end();
        for (; i != e; ++i)
            if (wanted.find((*i).first->id()) != we)
                return depth;
    }

    return -1;
}


void
Solver::generateProblemGraph(wostream& wos) const
{
    ActiveVariablesSet avs;
    ActiveConstraintsSet acs;
    buildActiveSets(m_uninstantiatedVariables, avs, acs);

    Graph<ActiveVariablesSet::const_iterator,
          ActiveConstraintsSet::const_iterator>
        graph(
            m_problem.name(), wos,
            avs.begin(), avs.end(),
            acs.begin(), acs.end());
}


void
Solver::generateProblemGraph(const wstring& stem) const
{
    wofstream wofs(wstring2string(stem + L".dot").c_str());

    if (wofs)
        generateProblemGraph(wofs);
    else
        ILOG(Warning,
             L"Can't write (sub)problem graph to file " << stem + L".dot");
}


bool
Solver::scheduleProblemGraphGeneration(const wstring& stem, int depth)
{
    if (depth < 0)
        depth = 0;

    if (stem.empty())
        return false;

    m_problemGraphFileStem = stem;
    m_problemGraphGenerationDepth = depth;
    return true;
}


void
Solver::generateSearchTree(const wstring& stem) const
{
    wofstream wofs(wstring2string(stem + L".dot").c_str());

    if (wofs)
    {
        wstring name = m_problem.name();
        wofs << L"graph " << name
             << endl
             << L"{"
             << endl
             << m_searchTreeNodes.str()
             << endl
             << m_searchTreeArcs.str()
             << endl
             << L"    label=\"\\n\\n" << name
             << L" Search Tree, drawn by "
             << csp::Product() << L" " << csp::Version()
             << L", " << csp::ProductURL() << L"\";"
             << endl
             << L"    bgcolor=\"white\";"
             << endl
             << L"}"
             << endl;
    }
    else
        ILOG(Warning,
             L"Can't write search (sub)tree to file " << stem + L".dot");
}


bool
Solver::scheduleSearchTreeGeneration(const wstring& stem, int depth)
{
    if (depth < 0)
        depth = INT_MAX;

    if (stem.empty())
        return false;

    if (!MustCompute(LastPathSelections))
        ILOG(Warning, L"LastPathSelections is off, tree will not be labeled");

    m_searchTreeFileStem = stem;
    m_searchTreeGenerationDepth = depth;
    return true;
}


wstring
Solver::searchTreeNodeLabel()
{
    assert(m_depth > 0);

    // FIXME: Better label!  Depth?
    if (!MustCompute(LastPathSelections))
        return L"";

    assert(m_depth <= int(m_lastPathSelections.size()));
    const vector<LastPathSelection>& lps = m_lastPathSelections[m_depth - 1];
    assert(lps.size() > 0);

    int last = int(lps.size()) - 1;

    if (lps[last].m_variable == 0)
    {
        assert(last > 0);
        last--;
    }

    while ((last >= 0) && lps[last].m_variable)
        last--;

    last++;

    wostringstream label;

    // Include all decisions in the label, not just the last one.
    // See csp_queens --statistics -v 4 -b binary -f ac3 --predictable.
    bool first = true;
    for (; (last < int(lps.size())) && lps[last].m_variable; last++)
    {
        const csp::Variable* variable = lps[last].m_variable;
        const csp::Domain* domain = lps[last].m_domain;
        if (!first)
            label << L", ";
        label << L"V" << variable->id() << L"={" << printIds(*domain) << L"}";
        first = false;
    }

#if 0
    // Include the domain sizes of all the uninstantiated variables.
    label << L"<";
    vlist_iterator vi = m_uninstantiatedVariables.begin();
    vlist_iterator vie = m_uninstantiatedVariables.end();
    for (; vi != vie; ++vi)
    {
        Variable& variable = **vi;
        label << variable.id() << L":"
              << variable.values() << L" ";
    }
    label << L">";
#endif

    return label.str();
}


void
Solver::addSearchTreeNode(bool isLeaf, bool isSolution)
{
    if (isLeaf)
    {
        // This is a leaf.
        m_searchTreeNodes
            << L"    node" << m_searchTreeNodeIndex
            << L" [label=\"" << searchTreeNodeLabel()
            << L"\", shape=\"rectangle\", style=\"filled\", "
            << L"color=\"" << (isSolution ? L"red" : L"blue")
            << L"\", fontcolor=\"gray\"]; "
            << endl;
        return;
    }

    size_t node = m_searchTreeStack[m_depth - m_searchTreeGenerationDepth];

    if (m_depth == m_searchTreeGenerationDepth)
    {
        // This is the root of the tree.
        m_searchTreeNodes
            << L"    node" << node << L" [label=\""
            << ((m_depth == 0) ? L"root" : searchTreeNodeLabel())
            << L"\", shape=\"rectangle\", style=\"filled\", "
            << L"color=\"green\", fontcolor=\"black\"];"
            << endl;
        return;
    }

    // Non-leaf, non-root node.
    m_searchTreeNodes
        << L"    node" << node << L" [label=\"" << searchTreeNodeLabel()
        << L"\", shape=\"ellipse\", style=\"filled\", "
        << L"color=\"yellow\", fontcolor=\"black\"];"
        << endl;
}


void
Solver::addSearchTreeArc()
{
    int delta = m_depth - m_searchTreeGenerationDepth;
    size_t node = m_searchTreeStack[delta];
    size_t parent = m_searchTreeStack[delta - 1];

    m_searchTreeArcs
        << L"    node" << parent << L" -- node" << node
        << L" [color=\"black\", fontcolor=\"black\"];" << endl;
}


bool
Solver::setStatistics(const BitFlags::Flags flags)
{
    if (m_searching)
    {
        ILOG(Error, L"Can't change statistics during search");
        return false;
    }

    if (!m_branching.setStatistics(flags))
        return false;

    m_statistics.set(flags);
    return true;
}


bool
Solver::setFeatures(const BitFlags::Flags flags)
{
    if (m_searching)
    {
        ILOG(Error, L"Can't change features during search");
        return false;
    }

    if (!m_branching.setFeatures(flags))
        return false;

    m_features.set(flags);
    return true;
}


// This is for the "Maximum Post-Propagation Minimum Domain Size"
// value ordering heuristic and its anti-heuristic.
void
Solver::postPropagationDomainSizes(
    Variable& variable,
    hash_map<const Value*, size_t>& domainSizes,
    bool minimum)
{
    ILOG(Debug,
         L"Computing post-propagation " <<
         L"min/max domain sizes for variable " << variable);

    Domain& domain = variable.domain();
    assert(!domain.empty());
    assert(!g_predictable || isSortedById(domain));

    // Mark the current variable as "modified", so that the filter
    // takes it into consideration when propagating.
    m_modifiedVariables[m_depth].push_back(&variable);

    Domain copy;
    copy.swap(domain);
    Domain::const_iterator di = copy.begin();
    Domain::const_iterator die = copy.end();
    for (; di != die; ++di)
    {
        Value& value = **di;
        size_t bestDomainSize = minimum ? SIZE_T_MAX : 0;

        ILOG(Debug, L"Computing post-propagation " <<
             L"min/max domain sizes for value " << value);
        domain.push_back(&value);
        saveState();

        // We want to temporarily keep the changes so that we can look
        // at the domain sizes we're left with _after_ propagation.
        // We want no instantiations or any other changes other than
        // the actual propagation, which is why we used this function.
        if (temporaryPropagate())
        {
            // Unfortunately, propagate() succeeded.

            // Find out the variable with the minimum/maximum domain size.
            vlist_iterator vi = m_uninstantiatedVariables.begin();
            vlist_iterator vie = m_uninstantiatedVariables.end();
            for (; vi != vie; ++vi)
            {
                Variable& uv = **vi;
                if (&uv != &variable)
                {
                    if (minimum)
                    {
                        if (size_lt(uv.domain(), bestDomainSize))
                            bestDomainSize = uv.domain().size();
                    }
                    else
                    {
                        if (size_gt(uv.domain(), bestDomainSize))
                            bestDomainSize = uv.domain().size();
                    }
                }
            }
        }

        assert(m_modifiedVariables[m_depth].back() == &variable);
        restoreState();
        domain.erase(domain.begin());
        domainSizes.insert(pair<Value*, size_t>(&value, bestDomainSize));
    }

    m_modifiedVariables[m_depth].pop_back();

    // Make sure that the domains are sorted by id, for predictable behavior.
    if (g_predictable)
        sortDomains(m_uninstantiatedVariables);

    assert(domain.empty());
    domain.swap(copy);
}


ulonglong
Solver::totalNodes() const
{
    ulonglong tn = 0;
    for (int i = 0; i <= maximumSearchDepth(); i++)
        tn += nodes(i);
    return tn;
}


size_t
Solver::branching(
    Variable& variable,
    hash_map<const Value*, size_t>& costs,
    int level,
    bool minimum)
{
    ILOG(Debug, L"Computing branching for variable " << variable);

    Domain& domain = variable.domain();
    size_t variableBranching = 0;
    assert(!domain.empty());
    assert(!g_predictable || isSortedById(domain));

    // Mark the current variable as "modified", so that the filter
    // takes it into consideration when propagating.
    branchOnVariable(variable);

    Domain copy;
    copy.swap(domain);
    Domain::const_iterator di = copy.begin();
    Domain::const_iterator die = copy.end();
    for (; di != die; ++di)
    {
        Value& value = **di;
        size_t valueBranching = 1;

        ILOG(Debug, L"Computing branching for value " << value);
        domain.push_back(&value);
        saveState();

        // We want to temporarily keep the changes so that we can look
        // at the domain sizes we're left with _after_ propagation.
        // We want no instantiations or any other changes other than
        // the actual propagation, which is why we used this function.
        if (temporaryPropagate())
        {
            bool found = false;

            // Unfortunately, propagate() succeeded.
            if (level == 2)
            {
                size_t bestDomainSize = minimum ? SIZE_T_MAX : 0;

                // Find out the variable with the minimum/maximum domain size.
                vlist_iterator vi = m_uninstantiatedVariables.begin();
                vlist_iterator vie = m_uninstantiatedVariables.end();
                for (; vi != vie; ++vi)
                {
                    Variable& uv = **vi;
                    if (&uv != &variable)
                    {
                        if (minimum)
                        {
                            if (size_lt(uv.domain(), bestDomainSize))
                            {
                                bestDomainSize = uv.domain().size();
                                found = true;
                            }
                        }
                        else
                        {
                            if (size_gt(uv.domain(), bestDomainSize))
                            {
                                bestDomainSize = uv.domain().size();
                                found = true;
                            }
                        }

                    }
                }

                if (found)
                    valueBranching += bestDomainSize;
            }
            else
            {
                size_t cost;
                vlist_type tmp;
                hash_map<const Value*, size_t> dummyCosts; //FIXME:!
                size_t bestBranching = minimum ? SIZE_T_MAX : 0;

                vlist_iterator x = find(
                    m_uninstantiatedVariables.begin(),
                    m_uninstantiatedVariables.end(),
                    &variable);

                bool isUninstantiated = (x != m_uninstantiatedVariables.end());

                if (isUninstantiated)
                    x = m_uninstantiatedVariables.erase(x);

                // Find out the variable with the minimum/maximum branching.
                vlist_iterator vi = m_uninstantiatedVariables.begin();
                vlist_iterator vie = m_uninstantiatedVariables.end();
                for (; vi != vie;)
                {
                    Variable& uv = **vi;

                    if (&uv == &variable)
                    {
                        vi++;
                        continue;
                    }

                    dummyCosts.clear();

                    // Make sure the iterators remain valid, so that
                    // we can use `x'.
                    vlist_iterator next = vi; ++next;
                    tmp.splice(tmp.begin(), m_uninstantiatedVariables, vi);
                    cost = branching(uv, dummyCosts, level - 1, minimum);
                    m_uninstantiatedVariables.splice(next, tmp, tmp.begin());
                    assert(tmp.empty());
                    vi = next;

                    if (minimum)
                    {
                        if (cost < bestBranching)
                        {
                            bestBranching = cost;
                            found = true;
                        }
                    }
                    else
                    {
                        if (cost > bestBranching)
                        {
                            bestBranching = cost;
                            found = true;
                        }
                    }
                }

                if (found)
                    valueBranching += bestBranching;

                if (isUninstantiated)
                    m_uninstantiatedVariables.insert(x, &variable);
            }
        }

        assert(m_modifiedVariables[m_depth].back() == &variable);
        restoreState();

        if (g_predictable)
            sortDomains(m_uninstantiatedVariables);

        domain.erase(domain.begin());
        costs.insert(pair<Value*, size_t>(&value, valueBranching));
        variableBranching += valueBranching;
    }

    unbranchOnVariable(variable);
    assert(!g_predictable || isSortedById(m_uninstantiatedVariables));
    assert(domain.empty());
    domain.swap(copy);
    ILOG(Debug,
         L"Branching for variable " << variable <<
         L" is " << variableBranching);
    return variableBranching;
}


// This is for debugging only!
wstring
Solver::printStatuses(const VariableStatuses& variables) const
{
    wostringstream wos;
    VariableStatuses::const_iterator i = variables.begin();
    VariableStatuses::const_iterator e = variables.end();

    for (; i != e; ++i)
        wos << endl << L"    " << *(*i).first;

    return wos.str();
}


// This is for debugging only!
void
Solver::printStack() const
{
    ILOG(Debug, L"------- bottom of stack ------");
    ILOG(Debug, L" - m_uninstantiatedVariables: " <<
         csp::print(m_uninstantiatedVariables));

    for (int depth = 0; depth <= m_depth; depth++)
    {
        ILOG(Debug, L"-------- depth " << depth << L" --------");

        if (!m_modifiedVariables[depth].empty())
            ILOG(Debug, L" - modifiedVariables:" <<
                 csp::print(m_modifiedVariables[depth]));

        if (!m_unselectableVariables[depth].empty())
            ILOG(Debug, L" - unselectableVariables:" <<
                 printStatuses(m_unselectableVariables[depth]));

        if (!m_instantiatedVariables[depth].empty())
            ILOG(Debug, L" - instantiatedVariables:" <<
                 csp::print(m_instantiatedVariables[depth]));

        if (!m_selectedVariables[depth].empty())
            ILOG(Debug, L" - selectedVariables:" <<
                 printStatuses(m_selectedVariables[depth]));

        if (!m_inactiveConstraints[depth].empty())
            ILOG(Debug, L" - inactiveConstraints:" <<
                 csp::print(m_inactiveConstraints[depth]));

        if (!m_permanentlyInactiveConstraints[depth].empty())
            ILOG(Debug, L" - permanentlyInactiveConstraints:" <<
                 csp::print(m_permanentlyInactiveConstraints[depth]));
    }

    ILOG(Debug, L"-------- top of stack --------");
}


CSP_NAMESPACE_END(csp);
