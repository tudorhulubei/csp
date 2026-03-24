// CommonOptions.h -- Interface to the options common to all examples.

/*
 * Copyright (C) 1998, 2003-2005 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: CommonOptions.h,v 1.26 2007/03/07 15:05:48 tudor Exp $

#ifndef _CSP_EXAMPLES_CommonOptions_H
#define _CSP_EXAMPLES_CommonOptions_H


#include <vector>
#include <string>


/// Branching methods.
enum branching_t
{
    BRANCHING_Test,
    BRANCHING_Binary,
    BRANCHING_KWay,
    BRANCHING_LC,
    BRANCHING_LCMC,
    BRANCHING_NC
};


/// Filters (propagation algorithms).
enum filter_t
{
    FILTER_Dummy,
    FILTER_AC1,
    FILTER_AC3,
    FILTER_AC3d,
    FILTER_AC3x,
    FILTER_AC8,
    FILTER_AC2000,
    FILTER_AC2001,
    FILTER_BC,
    FILTER_BM,
    FILTER_FP,
    FILTER_Propagate
};


/// Retraction algorithms.
enum retraction_t
{
    RETRACTION_Chronological,
    RETRACTION_CBJ
};


struct Heuristic
{
    std::wstring m_name;
    double m_quality;
    double m_equivalence;
    std::vector<std::pair<double, double> > m_intervals;
    bool m_analysis;
};


class CommonOptions
{
  public:
    /// Constructor.
    CommonOptions();

    /// Copy constructor.
    CommonOptions(const CommonOptions& commonOptions);

    /// Add a new branching method.
    void addBranching(const char* name);

    /// Add a new filter algorithm.
    void addFilter(const char* name);

    /// Clear the list of heuristics to be used during search.
    void clearHeuristics() { m_heuristics.clear(); }

    /// Add a heuristic to the list of heuristics to be used during search.
    void addHeuristic(
        const std::wstring& name,
        const double quality,
        const double equivalence,
        const std::vector<std::pair<double, double> > intervals,
        const bool analysis = false);

    /// Clear the list of insoluble subtree heuristics used in the
    /// refutation analysis.
    void raClearIstHeuristics() { m_raIstHeuristics.clear(); }

    /// Add an insoluble subtree heuristic to be used in the
    /// refutation analysis.
    void raAddIstHeuristic(
        const std::wstring& name,
        const double quality,
        const double equivalence,
        const std::vector<std::pair<double, double> > intervals);

    /// Clear the list of heuristics used in the pre-refutation
    /// analysis rapid randomized restarts.
    void raClearRrrHeuristics() { m_raRrrHeuristics.clear(); }

    /// Add a heuristic to be used in the pre-refutation analysis
    /// rapid randomized restarts.
    void raAddRrrHeuristic(
        const std::wstring& name,
        const double quality,
        const double equivalence,
        const std::vector<std::pair<double, double> > intervals);

    /// Clear the list of heuristics to be used by the refutation
    /// analysis.
    void raClearHeuristics() { m_raHeuristics.clear(); }

    /// Add a heuristic to the list of heuristics to be used by the
    /// refutation analysis.
    void raAddHeuristic(
        const std::wstring& name,
        const double quality,
        const double equivalence,
        const std::vector<std::pair<double, double> > intervals);

    /// The maximum number of solutions that can be requested.
    static const ulonglong AllSolutions = ULONGLONG_MAX;

    /// The random number generator seed.  This is different from
    /// g_seed, the intent is to be able to re-generate a problem
    /// based on a certain seed (g_seed), but then solve it using
    /// different seeds.
    unsigned int m_seed;

    /// Beep when the search takes more than the given # of seconds.
    int m_beep;

    /// Don't print solutions, just count them.
    int m_quiet;

    /**
     * The amount of static optimism built into the search, i.e. the
     * percentage of values likely to be bad to be removed from the
     * domain of each variable.  Values in each domain are first
     * sorted by the first value ordering heuristic and removed
     * statically, before search.
     */
    double m_staticOptimismPercentage;

    /**
     * The amount of dynamic optimism built into the search, i.e. the
     * percentage of values likely to be bad to be removed from the
     * domain of each variable.  Values in each domain are first
     * sorted by the first value ordering heuristic and removed
     * dynamically in the solver.
     */
    double m_dynamicOptimismPercentage;

    /// Turn on static optimism bucketing.
    bool m_staticOptimismBucketing;

    /// Turn on dynamic optimism bucketing.
    bool m_dynamicOptimismBucketing;

    /**
     * Turn off the second search that is usually performed when the
     * optimistic search fails.
     */
    bool m_secondSearchOff;

    /// Turn on the greedy instantiation of singletons.
    bool m_greedySingletonInstantiation;

    /**
     * Deactivate constraints that become loose (tightness=0) during
     * search.
     */
    bool m_deactivateLooseConstraints;

    /// Compute and report the average number of uninstantiate
    /// variables per depth.
    bool m_averageUninstantiatedVariables;

    /// Compute and report the average number of modified variables per depth.
    bool m_averageModifiedVariables;

    /// Compute and report the average domain size per depth.
    bool m_averageDomainSize;

    /// Compute and report the average number of active constraints per depth.
    bool m_averageActiveConstraints;

    /// Compute and report the average variable degree per depth.
    bool m_averageVariableDegree;

    /// Compute and report the initial problem constrainedness.
    bool m_constrainedness;

    /// Compute and report the average constrainedness per depth.
    bool m_averageConstrainedness;

    /// Compute and report the average constraint density per depth.
    bool m_averageConstraintDensity;

    /// Compute and report the average constraint tightness per depth.
    bool m_averageConstraintTightness;

    /// Compute and report the average number of loose constraints per depth.
    bool m_averageLooseConstraints;

    /// Compute and report the average leaf depth per depth.
    bool m_averageLeafDepth;

    /// Compute and report the number of nodes.
    bool m_nodes;

    /// Compute and report the number of leaves.
    bool m_leaves;

    /// Compute and report the variables involved in refutations, per
    /// mistake point.
    bool m_refutationVariables;

    /**
     * Compute and report statistics related to the additional
     * propagations performed during search by certain branching
     * methods, like Binary.
     */
    bool m_extraPropagationStatistics;

    /// Compute and report the variable selection counters at each depth.
    bool m_variableSelectionCounters;

    /**
     * Compute and report the variable selection counters at each
     * depth and their value selections for the last path traversed.
     */
    bool m_lastPathSelections;

    /// Compute and report the backdoor for each solution.
    bool m_backdoor;

    /**
     * Report the total and per depth number of backtracks for each
     * solution.
     */
    bool m_backtracks;

    /// Compute and report the branching assignments for each solution.
    bool m_branchingAssignments;

    /// Report heuristic mistakes.
    bool m_heuristicMistakes;

    /// Run the filter's propagate(), but don't search.
    bool m_consistencyOnly;

    /// Don't enforce consistency and don't search.
    bool m_noProcessing;

    /// `true' if we want to activate logging indentation.
    bool m_useIndentation;

    /// `true' if we want to display the solution in a fancy way.
    bool m_fancy;

    /// `true' if we want the solution verified.
    bool m_verify;

    /// The stem of the file to write the Graphviz (sub)problem graph to.
    std::wstring m_problemGraphFileStem;

    /**
     * Generate the (sub)problem graph only when the search reaches
     * this depth for the first time.
     */
    int m_problemGraphGenerationDepth;

    /// The stem of the file to write the Graphviz search (sub)tree to.
    std::wstring m_searchTreeFileStem;

    /**
     * Generate the search (sub)tree only when the search reaches this
     * depth for the first time.
     */
    int m_searchTreeGenerationDepth;

    /// The number of the current solution.
    ulonglong m_solution;

    /// Request this number of solutions.
    ulonglong m_solutionsRequested;

    /// Time limit for search.
    timeval m_timeLimit;

    /// Node limit for search.
    ulonglong m_nodeLimit;

    /// Height limit for search.
    int m_heightLimit;

    /// Set if refutation analysis is to be performed.
    bool m_refutationAnalysis;

    /// Time limit for the refutation analysis.
    timeval m_raTimeLimit;

    /// Depth limit for the refutation analysis.
    int m_raDepthLimit;

    /// The level of flexibility used in enforcing the upper bound on
    /// the depth in the iterative deepening loop.  Normally set to
    /// the the number of uninstantiated variables in the problem.
    /// However, if iterative deepening is turned on, this will cause
    /// the iterative deepening loop to end as soon as the current
    /// depth will exceed the height of the shortest refutation found
    /// so far plus this number.
    int m_raFlexibility;

    /// The upper bound on the number of nodes in the refutation of an
    /// insoluble (sub)tree whose refutation is to be analyzed.
    ulonglong m_raNodeLimit;

    /// The level of look-ahead used in the refutation analysis.
    int m_raLookAheadLevel;

    /// If set, the refutation analysis will start from shallow
    /// depths, hoping to find smaller refutations first.  If `false',
    /// the the analysis will only be done at the depth specified by
    /// m_raDepthLimit.
    bool m_raIterativeDeepening;

    /// The number of rapid randomized restarts to be attempted before
    /// the search for the optimal refutation.  This is used to obtain
    /// tighter upper bounds on the refutation size.
    size_t m_raRapidRandomizedRestarts;

    /// Limit on the number of "better" refutations to search for.
    ulonglong m_raRefutationsLimit;

    /// The refutation size goal.
    ulonglong m_raRefutationSizeGoal;

    /// The percentage to be substracted from the size of the initial
    /// refutation when setting the initial upper bound.
    double m_raInitialReduction;

    /// The percentage to be substracted from the size of the latest
    /// refutation when setting the new upper bound.
    double m_raReduction;

    /// The depth past which progress is not reported in the
    /// refutation analysis.
    int m_raProgressReportingDepthLimit;

    /// The number of levels of look-ahead used when estimating the
    /// lower bound on the number of nodes a refutation must have.
    size_t m_raLowerBoundLookAheadLevel;

    // The number of variables a (sub)problem must contain for the
    // search for optimal refutations to attempt to obtain tighter
    // upper bounds dynamically by running a search in that subtree.
    size_t m_raDynamicUpperBoundThreshold;

    /// True if the search for the optimal refutation should be
    /// restricted to the variables involved in the corresponding
    /// actual refutation.
    bool m_raRestrictedOptimalRefutations;

    /// True if the search for the optimal refutation should be
    /// restricted to a set of variables selected at random, with the
    /// size of the set being equal to the number of variables
    /// involved in the corresponding actual refutation.
    bool m_raRandomlyRestrictedOptimalRefutations;

    /// `true' if caching of optimal refutations is to be turned on in
    /// the refutation analysis.
    bool m_raOptimalRefutationCaching;

    /// The percentage of optimism in the refutation analysis.
    double m_raOptimismPercentage;

    /// `true' if consistency should be restored before search.
    bool m_consistencyBeforeSearch;

    /**
     * The number of kilobytes of heap+stack the algorithm is allowed
     * to use.
     */
    unsigned long m_kilobytes;

    /// This gets set if the algorithm exceeded its memory limits.
    bool m_outOfMemory;

    /// The AC2000 ratio.
    double m_ac2000Ratio;

    /**
     * This points to some variable inside main, thus somewhere at the
     * beginning of the stack.
     */
    char* m_beginningOfStack;

    /// This points to the beginning of the heap.
    char* m_beginningOfHeap;

    /// Keep track of the amount of heap space the algorithm uses.
    unsigned long m_maxHeapUsage;

    /// Keep track of the amount of stack space the algorithm uses.
    unsigned long m_maxStackUsage;

    /// If true, use the system's pseudo-random number generator.
    bool m_systemPRNG;

    /// The stem of the file to load the problem from.
    std::wstring m_problemSourceFileStem;

    /// The stem of the file to save the problem to.
    std::wstring m_problemDestinationFileStem;

    /// The stem of the file to load the problem solutions from.
    std::wstring m_solutionsSourceFileStem;

    /// The stem of the file to save the problem solutions to.
    std::wstring m_solutionsDestinationFileStem;

    /// The stream to save the problem solutions to.
    std::wofstream* m_solutionsDestinationStream;

    /// Branching id.  No default.
    branching_t m_branching;

    /// Filter id.  Default is FILTER_Propagate.
    filter_t m_filter;

    /// Retraction id.  Default is RETRACTION_Chronological.
    retraction_t m_retraction;

    /// Heuristics used during regular searches.
    std::vector<Heuristic> m_heuristics;

    /// Heuristics used during the refutation analysis.
    std::vector<Heuristic> m_raHeuristics;

    /// If given, the following heuristics will be used inside the
    /// insoluble subtrees, replacing `m_heuristics'.  This can be
    /// used to compare two different heuristics (like a heuristic and
    /// its anti-heuristic) on the same mistake points.
    std::vector<Heuristic> m_raIstHeuristics;

    /// If given, the following heuristics will be used in the
    /// rapid-randomized-restart attempt to obtain a lower upper bound
    /// on the refutation size prior to the refutation analysis.  They
    /// will replace (for the RRR part only) `m_heuristics' or
    /// `m_raIstHeuristics', whichever one of them is installed.
    std::vector<Heuristic> m_raRrrHeuristics;

    /// If true, prevent rapid random restarts from stopping when the
    /// number of nodes exceeds the previous shortest, i.e. allow them
    /// to complete so that statistics about RRR can be gathered.
    bool m_raRrrNodeLimit;

    /**
     * A set of flags that are turned on for the value ordering
     * heuristics that are to be analyzed.
     */
    std::vector<std::vector<bool> > m_heuristicAnalysis;

    /// True if predefined heuristics are to be used.
    bool m_predefinedHeuristics;

    /// The predefined set of variables to be used by the predefined
    /// variable ordering heuristic.
    std::vector<std::vector<csp::id_t> > m_predefinedVariables;

    /// The predefined set of values to be used by the predefined
    /// value ordering heuristic.
    std::vector<std::vector<csp::id_t> > m_predefinedValues;
};


#endif // _CSP_EXAMPLES_CommonOptions_H

// Local Variables:
// mode: C++
// End:
