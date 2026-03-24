// Solver.h -- The solver's interface.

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

/*
 * NOTE: This is an interal header file.
 * You should not attempt to use it directly.
 */

// $Id: Solver.h,v 1.31 2009/04/28 00:08:22 tudor Exp $

#ifndef _CSP_KERNEL_Solver_H
#define _CSP_KERNEL_Solver_H


CSP_NAMESPACE_BEGIN(csp);


class Branching;


/**
 * The solver class implements the main search algorithm and
 * interconnects the filters, branching methods, retractions,
 * heuristics, etc.  This is the core of the CSP Library.
 */
/// The core engine of the library.
class CSP_API Solver
{
  public:
    /// Value used to disable the search time limit.
    static const timeval NoTimeLimit;

    /// Value used to disable the node limit during search.
    static const ulonglong NoNodeLimit;

    /// Value used to disable the height limit during search.
    static const int NoHeightLimit;

    /**
     * The constant passed to `propagate()' to make it keep the
     * filtration changes.
     */
    static const bool KeepChanges = true;

    /**
     * The constant passed to `propagate()' to make it discard the
     * filtration changes.
     */
    static const bool DiscardChanges = false;

    /**
     * The constant passed to selectVariable() to specify that
     * selecting variables that have already been selected is allowed.
     */
    static const bool ReselectAllowed = true;

    /**
     * The constant passed to selectVariable() to specify that
     * selecting variables that have already been selected is not
     * allowed.
     */
    static const bool ReselectProhibited = false;

    /// The type of the solution callback functions.
    typedef bool (*SolutionCallback)(Solver&, bool&);

    /// The type of the evaluation callback functions.
    typedef bool (*EvaluationCallback)(Solver&, bool&);

    /// The type of the completion callback functions.
    typedef bool (*CompletionCallback)(Solver&, bool&);

    /// The type of the weight decay callback functions.
    typedef bool (*WeightDecayCallback)(Solver&, bool&);

    /// The type used to pass sets of active variables around.
    typedef hash_set<Variable*> ActiveVariablesSet;

    /// The type used to pass sets of active constraints around.
    typedef hash_set<Constraint*> ActiveConstraintsSet;

    struct LastPathSelection
    {
        LastPathSelection(Variable* variable = 0, Domain* domain = 0) :
            m_variable(variable), m_domain(domain) {}
        Variable* m_variable;
        Domain* m_domain;
    };

    struct Leftover
    {
        /// The assignments (made at the depth where the leftover
        /// occured) making up this leftover.
        vector<pair<Variable*, Domain*> > m_assignments;

        /// The number of nodes involved in the actual refutation
        /// corresponding to this leftover point.
        ulonglong m_nodes;

        /// The height of the tree corresponding to this leftover's
        /// refutation (will be used during the refutation analysis
        /// for computing quasi-optimal refutations).
        int m_height;

        /// The variables involved in this leftover's refutation.
        vhash_type m_variables;

        /// Generic pointer to a location where the objective function
        /// stored its state (to be restored when analyzing the tree
        /// (refutation) corresponding to this leftover point).
        void* m_objectiveState;
    };

    /// The type of statistics that can be gathered.
    enum Statistics
    {
        /// No statistics.
        NoStatistics = 0,

        /// This controls the computation of the average number of
        /// uninstantiate variables at each depth.
        AverageUninstantiatedVariables = 1,

        /// This controls the computation of the average number of
        /// modified variables at each depth.
        AverageModifiedVariables = 2,

        /// This controls the computation of the average domain size
        /// at each depth.
        AverageDomainSize = 4,

        /// This controls the computation of the average number of
        /// active constraints at each depth.
        AverageActiveConstraints = 8,

        /// This controls the computation of the average degree at
        /// each depth.
        AverageVariableDegree = 16,

        /// This controls the computation of the average
        /// constrainedness at each depth.
        AverageConstrainedness = 32,

        /// This controls the computation of the average constraint
        /// density at each depth.
        AverageConstraintDensity = 64,

        /// This controls the computation of the average constraint
        /// tightness at each depth.
        AverageConstraintTightness = 128,

        /// This controls the computation of the average number of
        /// loose constraints at each depth.
        AverageLooseConstraints = 256,

        /// This controls the computation of the average leaf depth,
        /// measured from the mistake point.
        AverageLeafDepth = 512,

        /// This controls the computation of the number of nodes.
        /// Based on this we can compute the number of backtracks.
        Nodes = 1024,

        /// This controls the computation of the number of leaves.
        Leaves = 2048,

        /// This controls whether or not we store the variables
        // involved in refutations.
        RefutationVariables = 4096,

        /// This controls the computation of the extra propagation
        /// statistics.
        ExtraPropagationStatistics = 8192,

        /// This controls the computation of the variable selection
        /// counters.
        VariableSelectionCounters = 16384,

        /// This controls the computation of the last path variable
        /// selection counters and selected values.
        LastPathSelections = 32768,

        /// This controls the computation of the backdoor.
        Backdoor = 65536,

        /// This controls the computation of the branching assignments.
        BranchingAssignments = 131072,

        /// This include all the above flags.
        AllStatistics = UINT_MAX
    };

    /// The features that the Solver supports.
    enum Features
    {
        /// No features.
        NoFeatures = 0,

        /// This controls bucketing when static optimism is active.
        /// When it is, values that are equally good according to the
        /// value ordering heuristic are grouped together.
        StaticOptimismBucketing = 1,

        /// This controls bucketing when dynamic optimism is active.
        /// When it is, values that are equally good according to the
        /// value ordering heuristic are grouped together.
        DynamicOptimismBucketing = 2,

        /// Control the automatic processing of singletons.  If this
        /// is active, singletons will be automatically instantiated
        /// and removed from the set of active variables, thus
        /// reducing the depth of the search tree.
        GreedySingletonInstantiation = 4,

        /// This controls the deactivation of loose constraints
        /// (i.e. constraints whose tightness=0).  Deactivating loose
        /// constraints can increase the accuracy of certain variable
        /// ordering heuristics, like min-domain/degree.
        LooseConstraintsDeactivation = 8,

        /// Select the value with the highest score.  A value's score
        /// is computed by multiplying the scores assigned to that
        /// value by each heuristic in the chain of value ordering
        /// heuristics.  By default, this is off and value selection
        /// proceeds in the normal, tie-breaking mode, i.e. each value
        /// ordering heuristic selects a set of values and ties are
        /// broken by the next heuristic in the chain.
        AggregateScoreValueSelection = 32,

        /// This include all the above flags.
        AllFeatures = UINT_MAX
    };

    /**
     * Constructor.
     *
     * @param problem the problem to be solved.
     * @param branching the branching method to be used.
     * @param filter the filter to be used.
     * @param retraction the retraction to be used when backtracking.
     * @param randomizer the random number generator to be used.
     * @param consistencyBeforeSearch restore consistency before search.
     */
    Solver(
        Problem& problem,
        Branching& branching,
        Filter& filter,
        Retraction& retraction,
        Randomizer& randomizer,
        bool consistencyBeforeSearch = true);

    /// Destructor.  It deallocates the list of uninstantiated variables.
    ~Solver();

    /// Return the problem to solve.
    const Problem& problem() const { return m_problem; }

    /// Return the problem to solve.
    Problem& problem() { return m_problem; }

    /// Return the branching method used.
    const Branching& branching() const { return m_branching; }

    /// Return the branching method used.
    Branching& branching() { return m_branching; }

    /// Return the filter used.
    const Filter& filter() const { return m_filter; }

    /// Return the filter used.
    Filter& filter() { return m_filter; }

    /// Return the retraction method used when backtracking.
    const Retraction& retraction() const { return m_retraction; }

    /// Return the retraction method used when backtracking.
    Retraction& retraction() { return m_retraction; }

    /// Return the objective function used, if any.
    const Objective* objective() const { return m_objective; }

    /// Return the objective function used, if any.
    Objective* objective() { return m_objective; }

    /// Return the current depth of the search.
    inline int depth() const { return m_depth; }

    /**
     * Keep the best values in the domain of each variable.  Best values
     * are determined based on the order in which they are sorted by the
     * first value ordering heuristic installed.  If no value ordering
     * heuristics are installed, this function will not do anything.
     *
     * @param percentage the percentage of values to be kept; the rest of
     * the values will simply be discarded, i.e. permanently removed from
     * the domain of the variable.
     */
    void keepBestValues(double percentage);

    /**
     * Return the percentage of instantiated variables.
     * Note that since the uninstantiated variables are kept in a
     * list, this function is not constant time.
     */
    double percentageOfInstantiatedVariables() const;

    /**
     * Return the set of variables modified at the given depth.  The
     * depth should be less than or equal to the current depth.
     *
     * @param depth the depth to report on.
     * @param modifiedVariables the vector in which the variables
     * should be placed.
     */
    void getModifiedVariables(
        int depth,
        vector<Variable*>& modifiedVariables) const;

    /**
     * Return the number of solutions found so far.  Note that the
     * number of solutions is counted separately for each restriction
     * of the problem.  See `restrict()' and `unrestrict()' for
     * details.
     *
     * @return the number of solutions found.
     */
    ulonglong solutions() const { return m_solutions.back(); }

    /**
     * Register a variable ordering heuristic.
     *
     * @param heuristic the variable ordering heuristic.
     * @param back `true' if the new heuristic is to be added at the
     * end of the list of heuristics, `false' if it is to be inserted
     * at the beginning of the list.
     * @return `true' on success, `false' if the heuristic is already
     * registered or some other error occured.
     */
    bool registerHeuristic(
        VariableOrderingHeuristic& heuristic,
        bool back = true);

    /**
     * Unregister a previously registered variable ordering heuristic.
     *
     * @param heuristic the variable ordering heuristic.
     * @return `true' on success, `false' if the heuristic is not
     * registered.
     */
    bool unregisterHeuristic(VariableOrderingHeuristic& heuristic);

    /// Return the number of variable ordering heuristics registered.
    size_t variableOrderingHeuristics() const
    {
        return m_variableOrderingHeuristics.size();
    }

    /**
     * Return the nth variable ordering heuristic registered.
     *
     * @param n the index of the requested heuristic.
     * @return the nth variable ordering heuristic registered.
     */
    VariableOrderingHeuristic& variableOrderingHeuristic(size_t n) const
    {
        return *m_variableOrderingHeuristics[n];
    }

    /**
     * Register a value ordering heuristic.
     *
     * @param heuristic the value ordering heuristic.
     * @param back `true' if the new heuristic is to be added at the
     * end of the list of heuristics, `false' if it is to be inserted
     * at the beginning of the list.
     * @return `true' on success, `false' if the heuristic is already
     * registered or some other error occured.
     */
    bool registerHeuristic(
        ValueOrderingHeuristic& heuristic,
        bool back = true);

    /**
     * Unregister a previously registered value ordering heuristic.
     *
     * @param heuristic the value ordering heuristic.
     * @return `true' on success, `false' if the heuristic is not
     * registered.
     */
    bool unregisterHeuristic(ValueOrderingHeuristic& heuristic);

    /// Return the number of value ordering heuristics registered.
    size_t valueOrderingHeuristics() const
    {
        return m_valueOrderingHeuristics.size();
    }

    /**
     * Return the nth value ordering heuristic registered.
     *
     * @param n the index of the requested heuristic.
     * @return the nth value ordering heuristic registered.
     */
    ValueOrderingHeuristic& valueOrderingHeuristic(size_t n) const
    {
        return *m_valueOrderingHeuristics[n];
    }

    /**
     * Return the list of uninstantiated variables.
     */
    const vlist_type& uninstantiatedVariables() const
    {
        return m_uninstantiatedVariables;
    }

    /**
     * Create a list containing all the instantiated variables,
     * including those that have been permanently selected at each
     * depth.
     *
     * @param c the container where instantiated variables are to be placed.
     */
    void getInstantiatedVariables(hash_set<const Variable*>& c) const;

    /// Return the list of known solutions that have not been found yet.
    const shash_type& solutionsLeft() const { return m_solutionsLeft; }

    /**
     * Compute the list of possible solutions based on the set of
     * variables that have just been instantiated and the list of
     * previously known good solutions.
     *
     * @param instantiatedVariables the list of variables that have
     * been instantiated since solutionsLeft has been computed.
     * @param solutionsLeft the list of solutions that used to be
     * considered valid before the latest instantiations.
     * @param goodSolutions a container where known good solutions
     * are to be stored.
     * @param badSolutions a container where known bad solutions
     * are to be stored.
     */
    void getKnownSolutions(
        const hash_set<const Variable*>& instantiatedVariables,
        const shash_type& solutionsLeft,
        shash_type& goodSolutions,
        shash_type& badSolutions) const;

    /**
     * Compute the set of values that can be assigned to the given
     * variable and would extend the current set of instantiated
     * variables towards a solution.
     *
     * @param variable the variable for which perfect values are to be
     * computed.
     * @param values a container to store perfect values into.
     * @param solutions the currently known valid solutions, as returned
     * by getKnownSolutions().
     */
    void getPerfectValues(
        const Variable& variable,
        hash_set<const Value*>& values,
        const shash_type& solutions) const;

    /**
     * Set the objective function to be used during search.  If set
     * (i.e. not NULL), the search will backtrack as soon as
     * objective.isSatisfied() returns `false', effectively bounding
     * the search.  objective.isSatisfied() will be called right
     * before the proceeding recursively to the next depth.
     *
     * This is the basis for any implementation of an optimization
     * algorithm, such as branch-and-bound.  Such algorithms can be
     * analyzed for refutation optimality - the addition of an
     * objective function only causes larger parts of the search space
     * to be discarded.
     *
     * Note that an objective function could be implemented as a
     * global constraint that involves all the variables, but that
     * would be slightly less efficient, because that constraint would
     * be looked at many times, when the filter restores consistency,
     * etc.  When the same functionality is implemented as an
     * objective function, the Solver object knows to only call it
     * once, before proceeding recursively to the next depth.
     *
     * @param objective the objective function.
     * @return `true' if the objective function could be set,
     * `false' otherwise.
     */
    bool setObjective(Objective* objective);

    /**
     * Set the function to be called when a solution is found.  That
     * function should return `true' or `false' depending on whether
     * the search should be continued or not.  If no solution callback
     * is provided, the search will stop after the first solution is
     * found.  The callback takes as arguments a Solver object and a
     * boolean reference.  The boolean is `true' by default, but can
     * be set to `false' to prevent the solver from taking into
     * account the time spent in the callback in its statistics and
     * timeout (i.e. the Solver's timeout will be extended with the
     * appropriate amount of time).  System resources used by the
     * refutation callback are by default included when computing the
     * resources used by search().  If a callback changes the order of
     * the values in the domain of a variable and the library is in
     * "predictable" mode, the callback must restore the order by
     * calling Variable::sortDomain().
     *
     * @param solutionCallback the function to be called.
     */
    void setSolutionCallback(SolutionCallback solutionCallback)
    {
        m_solutionCallbacks[m_solutionCallbacks.size() - 1] =
            solutionCallback;
    }

    /**
     * Return the current solution callback.
     *
     * @return the current solution callback.
     */
    SolutionCallback solutionCallback() const
    {
        return m_solutionCallbacks[m_solutionCallbacks.size() - 1];
    }

    /**
     * Set the function to be called to evaluate the possibility that
     * a solution will be found in the current subtree.  If the
     * function returns `false' the subtree is skipped.  System
     * resources used by the refutation callback are by default
     * included when computing the resources used by search().  If a
     * callback changes the order of the values in the domain of a
     * variable and the library is in "predictable" mode, the callback
     * must restore the order by calling Variable::sortDomain().
     *
     * @param evaluationCallback the function to be called.
     */
    void setEvaluationCallback(EvaluationCallback evaluationCallback)
    {
        m_evaluationCallbacks[m_evaluationCallbacks.size() - 1] =
            evaluationCallback;
    }

    /**
     * Return the current evaluation callback.
     *
     * @return the current evaluation callback.
     */
    EvaluationCallback evaluationCallback() const
    {
        return m_evaluationCallbacks[m_evaluationCallbacks.size() - 1];
    }

    /**
     * Set the function to be called when search completes.
     *
     * @param completionCallback the function to be called.
     */
    void setCompletionCallback(CompletionCallback completionCallback)
    {
        m_completionCallback = completionCallback;
    }

    /**
     * Return the current completion callback.
     *
     * @return the current completion callback.
     */
    CompletionCallback completionCallback() const
    {
        return m_completionCallback;
    }

    /**
     * Set the function to be called to determine if the weights of
     * the constraints need to be adjusted or not.
     *
     * @param weightDecayCallback the function to be called.
     */
    void setWeightDecayCallback(WeightDecayCallback weightDecayCallback)
    {
        m_weightDecayCallbacks[m_weightDecayCallbacks.size() - 1] =
            weightDecayCallback;
    }

    /**
     * Return the current weight decay callback.
     *
     * @return the current weight decay callback.
     */
    WeightDecayCallback weightDecayCallback() const
    {
        return m_weightDecayCallbacks[m_weightDecayCallbacks.size() - 1];
    }

    /**
     * This method will invoke the search engine to look for
     * solutions.  `search()' will use `Branching::branch()' internally
     * to keep looking for solutions as long as the current solution
     * callback - which is called every time a solution is found -
     * returns `true'.  The actual number of solutions found until the
     * search was stopped (by the current solution callback returning
     * `false' or by the lack of more solutions) is returned.  The
     * value returned by the solution callback is stored in
     * `m_moreSolutionsNeeded'.
     *
     * @param instantiables a list of variables that can be
     * instantiated at this level before a recursive search; if not
     * given, all uninstantiated variables whose domains have been
     * reduced to one value (singletons) will be instantiated.
     * @return the number of solutions found.
     */
    ulonglong search(const vlist_type& instantiables = s_all);

    /**
     * Build the set of the active constraints and variables starting
     * from a set of uninstantiated variables.
     *
     * @param variables the set of uninstantiated variables.
     * @param avs container where the set of active variables are to
     * be placed.
     * @param acs container where the set of active constraints are to
     * be placed.
     */
    void buildActiveSets(
        const vlist_type& variables,
        ActiveVariablesSet& avs,
        ActiveConstraintsSet& acs) const;

    /**
     * Given a set of variables, search for the one that has been
     * modified most recently (i.e. can be found closer to the top of
     * the stack in the solver's history of selected and unselectable
     * variables), and return its depth.
     *
     * @param wanted the list of variables of interest.
     * @return the depth of a variable matching the criteria, or -1 if
     * no such variable is found.
     */
    int depthOfDeepestModifiedVariable(const hash_set<id_t>& wanted) const;

    /**
     * Compute branching for a given variable.
     *
     * @param variable the variable to compute branching for.
     * @param costs the branching contributions, per value.
     * @param level the number of levels to look ahead.
     * @param minimum `true' for minimum, `false' for maximum.
     * @return the branching contribution of `variable'.
     */
    size_t branching(
        Variable& variable,
        hash_map<const Value*, size_t>& costs,
        int level,
        bool minimum = true);

    /**
     * Compute the minimum/maximum post-propagation domain sizes among
     * future variables for a given variable's values.
     *
     * @param variable the variable to compute post-propagation data for.
     * @param domainSizes the post-propagation domain sizes, per value.
     * @param minimum `true' if minimum domain sizes are to be preferred,
     * `false' for maximum.
     */
    void postPropagationDomainSizes(
        Variable& variable,
        hash_map<const Value*, size_t>& domainSizes,
        bool minimum = true);

    /// Return the total number of nodes so far.
    ulonglong totalNodes() const;

    /**
     * Return the percentage of static optimism.
     * See setStaticOptimismPercentage() for details.
     */
    double staticOptimismPercentage() const
    {
        return m_staticOptimismPercentage;
    }

    /**
     * Set the static optimism percentage.  If the solver's optimism
     * percentage is greater than 0, then each variable's domain of
     * values is sorted according to the first value ordering
     * heuristic, then the given percentage of values is removed from
     * the end of the sorted domain.  The search will proceed on the
     * resulting problem, with the expectation that at least one
     * solution will still be found in the smaller problem,
     * potentially much faster.
     *
     * @param percentage the percentage of values to be removed.
     */
    void setStaticOptimismPercentage(double percentage)
    {
        m_staticOptimismPercentage = percentage;
    }

    /**
     * Return the percentage of dynamic optimism.
     * See setDynamicOptimismPercentage() for details.
     */
    double dynamicOptimismPercentage() const
    {
        return m_dynamicOptimismPercentage;
    }

    /**
     * Set the dynamic optimism percentage.  If the solver's optimism
     * percentage is greater than 0, then each variable's domain of
     * values is sorted according to the first value ordering
     * heuristic, then the given percentage of values is removed from
     * the end of the sorted domain.  A solver that implements this
     * should return `true' in `supportsOptimism()'.
     *
     * @param percentage the percentage of values to be removed.
     */
    void setDynamicOptimismPercentage(double percentage)
    {
        m_dynamicOptimismPercentage = percentage;
    }

    /// Return the object containing the solver's statistics-related
    /// flags.  See the Statistics enum for details.
    const BitFlags& statistics() const { return m_statistics; }

    /**
     * Set the solver's statistics-related flags.  See the Statistics
     * enum for details.  Note that flags cannot be set during search
     * (i.e. on callbacks).
     *
     * @return `true' upon success, `false' upon failure.
     */
    bool setStatistics(const BitFlags::Flags flags);

    /// Return the object containing the solver's features-related
    /// flags.  See the Features enum for details.
    const BitFlags& features() const { return m_features; }

    /**
     * Set the solver's features-related flags.  See the Features enum
     * for details.  Note that flags cannot be set during search
     * (i.e. on callbacks).
     *
     * @return `true' upon success, `false' upon failure.
     */
    bool setFeatures(const BitFlags::Flags flags);

    /// Return the object storing propagation-related statistics.
    const PropagationStatistics& propagationStatistics() const
    {
        return m_propagationStatistics;
    }

    /// Return the resources used up by this solver.
    const Resources& resources() const { return m_resources; }

    /// Return the resources used up by this solver.
    Resources& resources() { return m_resources; }

    /// Return an object containing the average number of
    /// uninstantiated variables per depth.
    const vector<long double>& averageUninstantiatedVariables() const
    {
        return m_averageUninstantiatedVariables;
    }

    /// Return an object containing the average number of modified
    /// variables per depth.
    const vector<long double>& averageModifiedVariables() const
    {
        return m_averageModifiedVariables;
    }

    /// Return an object containing the average domain size per depth.
    const vector<long double>& averageDomainSize() const
    {
        return m_averageDomainSize;
    }

    /// Return an object containing the average minimum domain size per depth.
    const vector<long double>& averageMinimumDomainSize() const
    {
        return m_averageMinimumDomainSize;
    }

    /// Return an object containing the average maximum domain size per depth.
    const vector<long double>& averageMaximumDomainSize() const
    {
        return m_averageMaximumDomainSize;
    }

    /// Return an object containing the average number of active
    /// constraints per depth.
    const vector<long double>& averageActiveConstraints() const
    {
        return m_averageActiveConstraints;
    }

    /// Return an object containing the average variable degree per
    /// depth.
    const vector<long double>& averageVariableDegree() const
    {
        return m_averageVariableDegree;
    }

    /// Return an object containing the average constrainedness per
    /// depth.
    const vector<long double>& averageConstrainedness() const
    {
        return m_averageConstrainedness;
    }

    /// Return an object containing the average constraint density per
    /// depth.
    const vector<long double>& averageConstraintDensity() const
    {
        return m_averageConstraintDensity;
    }

    /// Return an object containing the average constraint tightness
    /// per depth.
    const vector<long double>& averageConstraintTightness() const
    {
        return m_averageConstraintTightness;
    }

    /// Return an object containing the average number of loose
    /// constraints per depth.
    const vector<long double>& averageLooseConstraints() const
    {
        return m_averageLooseConstraints;
    }

    /**
     * Return an object containing the number of times a variable has
     * been selected for instantiation at each depth.
     */
    const vector<hash_map<Variable*, ulonglong> >&
    variableSelectionCounters() const
    {
        return m_variableSelectionCounters;
    }

    /// Return the selections made on the last path.
    const vector<vector<LastPathSelection> >&
    lastPathSelections() const
    {
        return m_lastPathSelections;
    }

    /// Return a data structure containing information about all the
    /// leftovers encountered.
    const vector<vector<Leftover> >&
    leftovers() const
    {
        return m_leftovers;
    }

    /**
     * Return the backdoor computed for the most recent solution.
     * Note that the returned object is valid only for the duration of
     * the call to the solution callback.
     */
    const vector<pair <Variable*, Domain*> >& backdoor() const
    {
        return m_backdoor;
    }

    /**
     * Return the branching assignments computed for the most recent
     * solution.  Note that the returned object is valid only for the
     * duration of the call to the solution callback.
     */
    const vector<vector<pair <Variable*, Domain*> > >&
    branchingAssignments() const
    {
        return m_branchingAssignments;
    }

    /**
     * Return the amount of time the algorithm is allowed to run from
     * the moment it has been started.
     *
     * @return the time limit.
     */
    inline const timeval& timeLimit() const { return m_timeLimit; }

    /// Return `true' if a time limit has been set, `false' otherwise.
    bool timeLimitEnabled() const;

    /**
     * Control the amount of time that the search is allowed to run.
     * A value of `NoTimeLimit' disables the time limit.
     *
     * @param timeLimit the amount of time the search is allowed to run.
     * @return the previous value of the time limit.
     */
    timeval setTimeLimit(const timeval& timeLimit);

    /**
     * Check whether or not the time limit has been exceeded.  If it
     * has been, set `m_moreSolutionsNeeded' to false and return true.
     * Setting `m_moreSolutionsNeeded' here is ugly, but it decreases
     * the amount of code people have to write in Branching::branch()
     * in order to deal with timeouts.
     *
     * Note that we do not try to be extremely accurate here - it is
     * quite difficult to do so without increased support from
     * Branching::branch(), something that we want to avoid.  The only
     * guarantees are that the algorithm will be allowed to run for at
     * least m_timeLimit time and that it will eventually stop some
     * time after that (depending on the time required to return from
     * all the nested calls).  Also, for short timeouts, you might
     * have to wait until the initialization procedures complete
     * (i.e. when using AC-X).
     */
    bool timeLimitExceeded();

    /**
     * Return the number of nodes the algorithm is allowed to create
     * from the moment it has been started.
     *
     * @return the node limit.
     */
    inline ulonglong nodeLimit() const { return m_nodeLimit; }

    /// Return `true' if a node limit has been set, `false' otherwise.
    bool nodeLimitEnabled() const { return m_nodeLimit != NoNodeLimit; }

    /**
     * Control the number of nodes that the search is allowed to create.
     * A value of `NoNodeLimit' disables the node limit.
     *
     * @param nodeLimit the number of nodes the search is allowed to create.
     * @return the previous value of the node limit.
     */
    ulonglong setNodeLimit(const ulonglong nodeLimit);

    /**
     * Check whether or not the node limit has been exceeded.
     *
     * @return `true' if the node limit has been exceeded, `false'
     * otherwise.
     */
    bool nodeLimitExceeded();

    /**
     * Return the maximum height allowed during search (the maximum
     * difference between 2 levels with more than one node).
     *
     * @return the height limit.
     */
    inline ulonglong heightLimit() const { return m_heightLimit; }

    /// Return `true' if a height limit has been set, `false' otherwise.
    bool heightLimitEnabled() const { return m_heightLimit != NoHeightLimit; }

    /**
     * Control the maximum height allowed during search (the maximum
     * difference between 2 levels with more than one node).  A value
     * of `NoHeightLimit' disables the height limit.
     *
     * @param heightLimit the maximum height allowed during search.  See
     * m_heightLimit for details.
     * @return the previous value of the height limit.
     */
    int setHeightLimit(const int heightLimit);

    /**
     * Check whether or not the height limit has been exceeded.
     *
     * @return `true' if the height limit has been exceeded, `false'
     * otherwise.
     */
    bool heightLimitExceeded();

    /// Activate/deactivate the enforcement of consistency at the
    /// beginning of the search.  This has no effect when filters
    /// that restore arc-consistency are in use.
    void setConsistencyBeforeSearch(bool consistencyBeforeSearch);

    /**
     * Return the maximum depth reached so far by this solver during
     * search.
     */
    int maximumSearchDepth() const;

    /**
     * Compute the problem's constrainedness.  Note that
     * consistentTuples() must return the correct value (which
     * sometimes is extremely difficult to compute) for this function
     * to return the correct constrainedness.
     *
     * @param avs container where the set of active variables are to
     * be placed.
     * @param acs container where the set of active constraints are to
     * be placed.
     * @return the problem's constrainedness.
     */
    long double constrainedness(
        const ActiveVariablesSet& avs,
        const ActiveConstraintsSet& acs) const;

    /**
     * Return the number of nodes touched at a given depth.
     *
     * @param depth the depth.
     * @return the number of nodes touched at the given depth.
     */
    ulonglong nodes(int depth) const;

    /**
     * Return the number of leaves touched at a given depth.
     *
     * @param depth the depth.
     * @return the number of leaves touched at the given depth.
     */
    ulonglong leaves(int depth) const;

    /**
     * Return a vector of vectors containing the number of nodes per
     * depth in each subtree rooted at a mistake point located at the
     * given depth.
     *
     * @param depth the depth of the mistake point.
     * @return the vector of vectors containing the number of nodes
     * per depth for each mistake point.
     */
    const vector<vector<ulonglong> >& mistakePointNodes(int depth) const
    {
        assert(depth < (int)m_nodes.size());
        return m_nodes[depth];
    }

    /**
     * Return a vector of vectors containing the number of leaves per
     * depth in each subtree rooted at a mistake point located at the
     * given depth.
     *
     * @param depth the depth of the mistake point.
     * @return the vector of vectors containing the number of leaves
     * per depth for each mistake point.
     */
    const vector<vector<ulonglong> >& mistakePointLeaves(int depth) const
    {
        assert(depth < (int)m_leaves.size());
        return m_leaves[depth];
    }

    /**
     * Return a vector of vectors containing the refutation variables
     * at each depth in each subtree rooted at a mistake point located
     * at the given depth.
     *
     * @param depth the depth of the mistake point.
     * @return the vector of vectors containing the refutation variables
     * at each depth for each mistake point.
     */
    const vector<vector<vhash_type> >& mistakePointRefutationVariables(
        int depth) const
    {
        assert(depth < (int)m_refutationVariables.size());
        return m_refutationVariables[depth];
    }

    /**
     * The number of depths for which mistake point refutation
     * variables have been accumulated so far.  Note that upon return
     * from a solution branch all the variables involved in refuting
     * mistakes made up to that point are moved/accumulated into a
     * single set of mistakes that will eventually be associated with
     * all the previous solutions.  This set will be at depth 0.
     */
    size_t mistakePointRefutationVariablesDepths() const
    {
        return m_refutationVariables.size();
    }

    /**
     * Return the number of backtracks at a given depth.
     *
     * @param depth the depth.
     * @return the number of backtracks at the given depth.
     */
    ulonglong backtracks(int depth) const;

    /**
     * Return the maximum search depth that was reached in the
     * search for the most recent solution.
     */
    int solutionDepth() const
    {
        assert(m_solutionDepth == (int)m_solutionHeuristicMistakes.size() - 1);
        return m_solutionDepth;
    }

    /**
     * Return the number of value ordering heuristic mistakes at each
     * depth for the most recent solution.  Note that if the most
     * recent solution is not the first one, this will include return
     * points that actually led to one of the past solutions.
     *
     * @return a vector containing the described data.
     */
    const vector<ulonglong>& solutionHeuristicMistakes() const
    {
        return m_solutionHeuristicMistakes;
    }

    /**
     * Return the sum, over all the solutions found so far, of the
     * number of value ordering heuristic mistakes at each depth.
     *
     * @return a vector containing the described data.
     */
    const vector<ulonglong>& globalHeuristicMistakes() const
    {
        return m_globalHeuristicMistakes;
    }

    /**
     * Generate a graph of the current (sub)problem in AT&T's Graphviz
     * DOT format.
     *
     * @param wos an output stream to output the graph to.
     */
    void generateProblemGraph(wostream& wos) const;

    /**
     * Generate a graph of the current (sub)problem in AT&T's Graphviz
     * DOT format.
     *
     * @param stem the stem of the file to be used to store the graph
     * representation (i.e. the file name without the ".dot" extension).
     */
    void generateProblemGraph(const wstring& stem) const;

    /**
     * Generate two graphs of the current (sub)problem by calling
     * generateProblemGraph() the next time the search reaches the
     * given depth (once going down and another time when
     * backtracking).
     *
     * @param stem the stem of the file to be used to store the graph
     * representation (i.e. the file name without the ".dot" extension).
     * @param depth the depth that will trigger the graph generation,
     * or -1 if graph generation is to be disabled.
     * @return `true' on success, `false' otherwise.
     */
    bool scheduleProblemGraphGeneration(const wstring& stem, int depth);

    /**
     * Generate a graph of the current (sub)tree using AT&T's Graphviz
     * DOT format.
     *
     * @param stem the stem of the file to be used to store the graph
     * representation (i.e. the file name without the ".dot" extension).
     * @param depth the depth that will trigger the search tree generation,
     * or -1 if search tree generation is to be disabled.
     * @return `true' on success, `false' otherwise.
     */
    bool scheduleSearchTreeGeneration(const wstring& stem, int depth);

  protected:
    /**
     * Prepare the solver for a new search.  Derived classes
     * overwriting this should always call it!
     *
     * @return `true' on success, `false' otherwise.
     */
    bool init();

    /**
     * Finalize a search.  Derived classes overwriting this should
     * always call it!
     */
    void done();

    /**
     * This method gets called when all the variables are instantiated
     * (and thus we have a solution).
     */
    void eureka();

    /**
     * Hide bad values for the current variable if dynamic optimism is on.
     *
     * @param variable the variable whose bad values are to be hidden.
     * @return `true' if some values were hidden, `false' otherwise.
     */
    bool hideBadValues(Variable& variable) const;

    /**
     * Compute the sum of the number of values found in the domains of
     * all the variables in the given list.
     *
     * @param variables a list of variables.
     * @return the requested sum.
     */
    ulonglong totalValues(vlist_type& variables) const;

    /**
     * Call the filter to make sure the problem is consistent (or arc
     * consistent), depending on the type of the filter used.
     * Depending on how this function has been called, the changes
     * caused to the domains of the variables filtered will be
     * restored or postponed.  If this has been a permanent filtration
     * at the current depth, then the only way to restore those
     * changes is to return to the previous depth in the solver.
     *
     * Upon successful return from a non-preview call, all variables
     * selected at the current depth will be unselected.
     *
     * @param keepChanges if `false', work in preview mode, that is restore
     * upon return the domains of the variables filtered out; this can
     * be used to see if the problem is still consistent, w/o leaving
     * the results of the filtration in place.
     * @param instantiables a list of variables that can be
     * instantiated at this level before a recursive search; if not
     * given, all uninstantiated variables whose domains have been
     * reduced to one value will be instantiated.  LC is a good example
     * of a branching that uses this - it selects variables but it
     * doesn't necessarily instantiate them, not even if their domain
     * has been reduced to one single value - it adds them to its list
     * of "uncertain variables" instead.
     * @return `true' if the filtration succeeded, `false' otherwise.
     */
    bool propagate(
        const bool keepChanges = KeepChanges,
        const vlist_type& instantiables = s_all);

    /**
     * This function implements the usual sequence, used in most
     * branching algorithms, that saves the state of all the
     * uninstantiated variables, filters the problem (and does a
     * recursive `search()' if succesful), then restores the state of
     * the uninstantiated variables.  Note that variables considered
     * selected will continue to be so upon return from this function.
     *
     * @param instantiable a list of variables that can be
     * instantiated at this level before a recursive search; if not
     * given, all uninstantiated variables whose domains have been
     * reduced to one value will be instantiated.
     * @return `true' if the propagation has been successful (and thus
     * a recursive search has been attempted).
     */
    bool propagateAndSearch(const vlist_type& instantiable = s_all);

    /**
     * Apply the variable order heuristics.  Select a variable from
     * `m_uninstantiatedVariables' using the heuristic objects registered.
     * A branching algorithm should not change the domain of a
     * variable unless that variable has been selected (and not
     * unselected) prior to the change.
     *
     * The purpose of the selection mechanism is two-fold.  One reason
     * is that we want to be able to select variables based on
     * variable ordering heuristics, and selectVariable() calls each
     * such heuristic in the order in which they were registered,
     * successively reducing the list of preferred variables until
     * only one variable is left or there are no more heuristics to
     * try (in which case the first preferred variable is selected).
     * The second purpose of the variable selection mechanism is that
     * the library needs to keep track of the changes made to the
     * domains of uninstantiated variables by filters and
     * branchings.  By forcing branching methods to select variables
     * using selectVariable(), the library can pass to each filter a
     * list of variables whose domains have been (potentially)
     * modified, saving the filter some unnecessary work.
     *
     * Inside Branching::branch() (which is where variables are
     * normally selected), depending on the branching algorithm,
     * either propagateAndSearch() or propagate() will be called.  In
     * the first case, upon return from propagateAndSearch(), selected
     * variables will continue to be selected, as all changes and
     * filtrations that had happened during that recursive call have
     * been undone.  In the second case however, if propagate(true)
     * succeeds in further filtering the problem, it will perform
     * changes that are considered permanent at the current depth, and
     * so all selected variables will be unselected.  Some variables
     * will even become instantiated (as a result of filtration
     * reducing their domain to one value) and will be marked as
     * unselectable.  Upon a successful return from propagate(true),
     * all selected variables that the branching method still wants to
     * work on will have to be re-selected.  The binary branching code
     * is a good example of what needs to be done when calling both
     * propagateAndSearch() and propagate().
     *
     * Note that once a variable has been selected, the branching
     * method can change its domain in any way it sees fit, as long as
     * it never adds to it values that weren't in its domain at the
     * current depth.
     *
     * @param reselectOk `ReselectAllowed' if variables that have already been
     * selected are to be considered, `ReselectProhibited' otherwise.
     * @param undesirables a list of variables that should not be
     * selected by this function even if they are uninstantiated and
     * `reselectOk' is set to `ReselectAllowed'.
     * @return a pointer to the most eligible variable, or NULL if
     * no selectable variable can be found (the list of uninstantiated
     * variables is either empty or a subset of the list of undesirables.
     */
    Variable* selectVariable(
        const bool reselectOk = ReselectAllowed,
        const vlist_type& undesirables = s_empty);

    /**
     * Similar to selectVariable(), but using a given non-instantiated
     * variable from `m_uninstantiatedVariables' rather than computing
     * one using the variable ordering heuristics.  Reselection is
     * allowed implicitly.
     *
     * @param variable the variable to be selected.
     * @return the variable that has just been selected.
     */
    Variable& selectVariable(Variable& variable);

    /**
     * Unselect a variable whose domain has been restored so that it
     * contains all the values it contained when was first selected
     * at the current depth.
     *
     * @param variable the variable to be unselected.
     */
    void unselectVariable(Variable& variable);

    /**
     * Apply the value ordering heuristics.  Select a value from the
     * given domain using the heuristic objects registered.  `domain'
     * must be subset of the variable's domain containing only those
     * values that are to be considered eligible by this selection.
     * The variable's actual domain object is not changed by this
     * function.
     *
     * @param variable the variable to select a value for.
     * @param domain a subset of eligible values in the domain of the
     * given variable.
     * @return a pointer to the most eligible value.
     */
    Value* selectValue(Variable& variable, Domain& domain);

    /**
     * Place `value' back into `domain'.
     *
     * @param domain the domain of values.
     * @param value a pointer to the value to reinsert into the domain.
     */
    void unselectValue(Domain& domain, Value* value)
    {
        insert(domain, value);
    }

    /**
     * For filters that require diffs (see diffsRequired()), this
     * returns the domain of the given variable as it was before the
     * variable was last selected at the current depth.
     *
     * @param variable the variable whose domain is required.
     * @return the domain of `variable' before it was last selected
     * at the current depth.
     */
    const Domain& getInitialDomain(Variable& variable) const;

    /// Save the state of all current and future variables.
    void saveState()
    {
        csp::Filter::saveState(m_uninstantiatedVariables);
        csp::Filter::saveState(m_instantiatedVariables[m_depth]);
    }

    /// Restore the state of all current and future variables.
    void restoreState()
    {
        csp::Filter::restoreState(m_instantiatedVariables[m_depth]);
        csp::Filter::restoreState(m_uninstantiatedVariables);
    }

    /**
     * Check whether or not the solver should continue at the
     * current depth.  Currently, moreWork() returns `false' only if
     * one of the following 4 conditions is true:
     *
     *   1. According to the solution callback no more solutions are
     *      needed.
     *   2. According to the evaluation callback, no solution can be
     *      found in the remaining search subtree.
     *   3. All the variables have been instantiated.
     *   4. We're not at a depth that is considered a backjumping
     *      target by the retraction.
     *
     * This is not a one-size-fits-all solution to terminating a
     * branching method.  It is suitable for most branchings, but not
     * all.  Some branching methods are more complex, requiring a much
     * closer monitoring of their termination condition.  See Local
     * Changes (LC) for an example.
     *
     * @return `true' if the branching method should continue at the
     * current depth, `false' otherwise.
     */
    bool moreWork();

    /**
     * Return `true' if more solutions are needed at the current depth
     * in the search.  This is based on the solution callback's return
     * value.
     *
     * @return `true' if the search should look for more solutions,
     * `false' otherwise.
     */
    bool moreSolutionsNeeded() const { return m_moreSolutionsNeeded.back(); }

    /**
     * If an evaluation callback is installed at this depth, this
     * function will tell whether the remaingin search subtree can be
     * discarded or not.  The tree can be discarded if the evaluation
     * callback decides that no solution can be found in it.
     *
     * @return `true' if there's no point in searching the remaining
     * subtree, `false' otherwise.
     */
    bool discardableSubtree();

    /**
     * If the installed retraction considers this depth as a return
     * target, then this function returns true.
     *
     * @return `true' if the current depth is a retraction target
     * depth, `false' otherwise.
     */
    bool atJumpDepth() const { return m_depth == m_jumpDepth; }

    /**
     * Restrict subsequent recursive searches in the solver to a
     * subset of the uninstantiated variables.  All uninstantiated
     * variables that are not part of the given subset are marked as
     * hidden, and so are all their active constraints.  A new
     * solution counter is gonna be used, and it is initialized to 0.
     * The solution callback is reset, but it can be set upon return
     * from restrict(), if that is useful.  Unless that's done, the
     * search for a solution in the subproblem will stop once the
     * first solution is found.  Finally, the evaluation callback is
     * set to 0 as well, which means that unless it is set to
     * something else before the next recursive call, restricted
     * subproblems will always evaluate as if there is still potential
     * for a (sub)solution.
     *
     * @param variables the set of uninstantiated variables to
     * restrict the search to.
     */
    void restrict(const vlist_type& variables);

    /**
     * Reverse the action of the latest `restrict()' call.  Hidden
     * variables are reinserted into the list of uninstantiated
     * variables, and their constraints become active again.  The
     * solution counter and callback are restored to the values they
     * had before `restrict()' was called.  So is the evaluation
     * callback.
     */
    void unrestrict();

    /**
     * Print the stack of all the calls to search() and their
     * arguments.  To be used for debugging purposes only!
     */
    void printStack() const;

    /**
     * Sort by ID the domains of the variables in the given list.
     *
     * @param variables the list of variables whose domains have to
     * be sorted.
     */
    void sortDomains(const vlist_type& variables);

    /**
     * Abort if the domains of the uninstantiated and modified
     * variables are not sorted.  Used during debugging.
     */
    void assertDomainsAreSorted() const;

    /// Clear the data structure holding nodes.
    void clearNodes() { m_nodes.clear(); }

    /// The problem to be solved.
    Problem& m_problem;

    /** The user-supplied function called during the search when
        solutions are found.  */
    vector<SolutionCallback> m_solutionCallbacks;

    /** The user-supplied function called during the search to evaluate
        whether or not (acceptable) solutions do exist in the current
        subtree.  */
    vector<EvaluationCallback> m_evaluationCallbacks;

    /** The user-supplied function called at the end of the search.  */
    CompletionCallback m_completionCallback;

    /** The user-supplied function called during the search to
        determine whether or not the counters of all the constraint
        weights in the problem need to be adjusted.  */
    vector<WeightDecayCallback> m_weightDecayCallbacks;

    /// `true' if consistency should be restored before search.
    bool m_consistencyBeforeSearch;

    /// Flag set to true during searching.  Used to disallow certain
    /// operations, like changing statistics-related flags.
    bool m_searching;

  private:
    /// Copy constructor.  Not supported.
    Solver(const Solver&);

    /// Assignment operator.  Not supported.
    Solver& operator=(const Solver&);

    /// Type storing temporal flags for a variable.
    struct TemporalFlags
    {
        bool m_past; // `true' for past variables.
        bool m_current; // `true' for current variables.
        bool m_future; // `true' for future variables.
    };

    /// Type storing the status of a variable, its temporal flags and
    /// initial domain (if required, see Filter::requireDiffs()).
    struct VariableStatus
    {
        // Temporal flags.
        TemporalFlags m_temporalFlags;

        /// Used only if m_filter.diffsRequired() returns true, which
        /// means that the constraint propagation requires a copy of
        /// the original domain to compute the diffs.
        Domain* m_initialDomain;

        /// Otherwise, all we need is the domain size.
        size_t m_domainSize;
    };

    /// Type of a set of variable statuses.
    typedef hash_map<Variable*, VariableStatus> VariableStatuses;

    /// Constant used to denote unselectable variables.
    static const bool UnselectableVariables = true;

    /// Constant used to denote selectable variables.
    static const bool SelectedVariables = false;

    /** Create an initial list of uninstantiated variables containing all
        the variables in the problem.  */
    bool selectVariables();

    /// Empty the list of uninstantiated variables.
    void unselectVariables();

    /**
     * Mark the given variable as instantiated.
     *
     * @param variable the variable to be marked as instantiated.
     */
    void instantiateVariable(Variable& variable);

    /**
     * Update the state of a variable whose domain has changed from
     * `Modified' or `Unmodified' to `Singleton'.
     */
    void goModifiedOrUnmodified2Singleton(
        Variable& variable,
        const bool instantiable,
        vlist_type& modifiedVariables);

    /**
     * Update the state of a variable whose domain has changed from
     * `Modified' or `Unmodified' to `Modified'.
     */
    void goModifiedOrUnmodified2Modified(
        Variable& variable,
        vlist_type& modifiedVariables);

    /**
     * Update the state of a variable whose domain has changed from
     * `Modified' or `Unmodified' to `Unmodified'.
     */
    void goModifiedOrUnmodified2Unmodified(Variable& variable);

    /**
     * Mark as instantiated in the Solver's object data structures all
     * the variables that were marked instantiated in the problem.
     *
     * @param a list where the pre-instantiated variables are to be
     * accumulated.
     */
    void preInstantiateVariables(
        vlist_type& preInstantiatedVariables);

    /**
     * Uninstantiate the pre-instantiated variables.
     *
     * @param the list of variables to be uninstantiated.
     */
    void uninstantiatePreInstantiatedVariables(
        vlist_type& preInstantiatedVariables);

    /**
     * This function revises the current state of all the variables
     * that are flagged as selected at the current depth (i.e. those
     * that are in m_selectedVariables[m_depth]).  The variables that
     * are modified are inserted into m_modifiedVariables[m_depth].
     * Those that are modified and whose domain size is now 1 are also
     * instantiated (if they weren't already) and inserted into
     * m_instantiatedVariables[m_depth] so that later on we can
     * deinstantiate them.  Variables that become instantiated are
     * removed from m_uninstantiatedVariables, so that recursive
     * calls to `search()' will not attempt to work on them.  The
     * variables that have been modified such that their domain no
     * longer contains just one value are now deinstantiated.
     *
     * This function will also update the temporal flags of all the
     * selected variables to reflect their new state.
     *
     * The domain size of a variable (for a given depth) is recorded
     * the first time that variable is selected at that depth.  Every
     * time this function gets called it changes the variable's state
     * based in part of the size of the initial domain.  It never
     * attempts to verify that the domain hasn't been expanded beyond
     * what it was originally at that depth (although I suppose it
     * could, at least in debugging mode).
     *
     * @param instantiables a list of variables that can be
     * instantiated at this level before a recursive search; if not
     * given, all uninstantiated variables whose domains have been
     * reduced to one value will be instantiated.
     */
    void prePropagation(const vlist_type& instantiables = s_all);

    /**
     * This function is executed to restore the state of the variables
     * that were considered instantiated during a filtration or a
     * filtration+recursive search.  It deinstantiates all the
     * variables in the given list, activates their constraints and
     * puts them back in `m_uninstantiatedVariables'.
     *
     * Note that this function is also called before exiting `search()'
     * to restore the state of variables that have been permanently
     * instantiated at this depth and thus became unselectable, as well
     * as to reactivate the constraints that have been permanently
     * deactivated at this depth.
     *
     * @param endSearch `true' if this is called to end search at the
     * current depth, `false' otherwise.
     */
    void postPropagation(bool endSearch);

    /**
     * Activate at the current depth the constraints in the given list.
     *
     * @param cl a list of constraints to activate.
     */
    void activateConstraints(clist_type& cl);

    /**
     * Deactivate all the active constraints for the instantiated
     * variables (i.e. those in m_instantiatedVariables[m_depth]).
     */
    void deactivateConstraints();

    /**
     * Adjust the weights of all the constraints by divinding them
     * with a constant factor.
     */
    void adjustConstraintWeights();

    /**
     * Move the instantiated variables from
     * m_selectedVariables[m_depth] to
     * m_unselectableVariables[m_depth].  Instantiated variables are
     * moved into m_unselectableVariables[m_depth] because we need to
     * deinstantiate them at the end.  The variables that have been
     * modified, but not instantiated, are simply removed from the
     * list of selected variables - they will have to be selected
     * again.  Branching methods shouldn't attempt to add back to the
     * domains of such variables values that have been removed
     * permanently at this depth.
     */
    void makeChangesPermanent();

    /**
     * This function will save the temporal flags of all the variables
     * that are currently selected at this depth.  This is usually
     * done before a filtration, so that if the filtration fails we
     * can restore the flags by calling `restoreTemporalFlags()'.
     */
    void saveTemporalFlags();

    /**
     * This function will `shift' the temporal flags of all the
     * variables that are currently selected at ths depth, preparing
     * them for the next depth.
     */
    void shiftTemporalFlags();

    /**
     * Restore the temporal flags of a set of variables.
     *
     * @param type `UnselectableVariables' if the temporal flags of
     * all the unselectable variables (those that have been
     * permanently instantiated at the current depth) are to be
     * restored; `SelectableVariables' if the temporal flags of all
     * the variables currently selected at the this depth are to be
     * restored.
     */
    void restoreTemporalFlags(const bool type = SelectedVariables);

    /**
     * This function is called in `search()' to process variables
     * whose domains have been reduced to a single value (this can
     * happen as a result of a filtration).  By processing such
     * variables automatically, we can reduce the search depth.
     * The variables are marked as `selected' and then `propagate()'
     * is called to see if the problem is still consistent.
     *
     * Note that filtrations (i.e. calls to propagate()) may reduce
     * the domain of some variables to a single value and then return
     * success w/o checking that the value has support.  This is
     * normal (think of how forward checking works).  As a result,
     * filters should be prepared to check even constraints between
     * variables that have been already instantiated if they are also
     * current (meaning they have been modified at the current depth).
     *
     * @return `true' if auto-selection is turned off, there are no
     * variables to process or, in case such variables are found, if
     * the filtration succeeds.
     */
    bool autoSelectSingletons();

    /// Very simple propagate() method, used internally.
    bool temporaryPropagate();

    /**
     * Uninstantiate a list of variables.
     *
     * @param variables the data structure containing the variables
     * to uninstantiate.
     */
    void uninstantiateVariables(const vlist_type& variables);

    /**
     * Uninstantiate a group of variables obtained from a set of
     * variable statuses.
     *
     * @param variables the data structure containing the variables
     * to uninstantiate.
     */
    void uninstantiateVariables(const VariableStatuses& variables);

    /**
     * Accumulate the constraints involving variables in a given list.
     *
     * @param vl the list of variables.
     * @param acs a placeholder for the constraints being accumulated.
     */
    template <class Iterator>
    void accumulateConstraints(
        const Iterator vb,
        const Iterator ve,
        ActiveConstraintsSet& acs) const
    {
        for (Iterator vi = vb; vi != ve; ++vi)
        {
            const Variable& variable = **vi;
            Variable::constraint_iterator ci = variable.beginConstraints();
            Variable::constraint_iterator cie = variable.endConstraints();
            for (; ci != cie; ++ci)
            {
                Constraint& constraint = **ci;
                if (acs.find(&constraint) == acs.end())
                    acs.insert(&constraint);
            }
        }
    }

    /**
     * Get the list of variables that have not been hidden at any depth
     * above the current depth.
     *
     * @param nonHiddenVariables the container where such variables are
     * to be inserted.
     */
    void getNonHiddenVariables(
        vhash_type& nonHiddenVariables) const;

    /**
     * Get the list of constraints that have not been hidden at any depth
     * above the current depth.
     *
     * @param nonHiddenVariables the set of non-hidden variables at this
     * depth, as returned by getNonHiddenVariables().
     * @param nonHiddenConstraints the container where such constraints are
     * to be inserted.
     */
    void getNonHiddenConstraints(
        const vhash_type& nonHiddenVariables,
        chash_type& nonHiddenConstraints) const;

    /**
     * Return `true' if the current assignment of variables is a solution
     * to the current (possibly restricted) problem.
     *
     * @param debugging set to `true' if used for debugging, so that the
     * constraint checks are not counted.
     * @return `true' if the current assignment of variables is a solution.
     */
    bool isSolution(bool debugging = false) const;

    /// Make copies of the domains of all the uninstantiated variables.
    void saveVariables(
        vector<Variable*>& variables,
        vector<Domain*>& domains,
        vector<vector<Constraint*>*>& constraints);

    /**
     * Compare the copies of the domains of all the uninstantiated
     * variables with the actual domains to insure that everything has
     * been correctly restored.  For debugging only!
     */
    void compareVariables(
        const vector<Variable*>& variables,
        const vector<Domain*>& domains,
        vector<vector<Constraint*>*>& constraints);

    /**
     * Return true if a certain reassignment for a backdoor variable
     * is valid (i.e. still satisfies all the variable's
     * constraints).
     *
     * @param variable the variable to be temporarily reassigned.
     * @param value the vale to be assigned to `variable'.
     * @param constraints variable's constraints.
     * @return `true' if the reassignment is valid, `false' otherwise.
     */
    bool validBackdoorReassignment(
        Variable& variable,
        Value& value,
        const vector<Constraint*>& constraints) const;

    /**
     * Update the pre-search statistics.  For example, this will
     * increment the number of backtracks attempted at the current
     * depth.  The solver keeps a vector with the number of backtracks
     * at each depth of the search, for statistical purposes.  The
     * counters are reset only when a new search is started.
     */
    void updateStatistics();

    /**
     * Search has reached a node on the fringe.
     *
     * @param isSolution `true' if a solution has been found here,
     * `false' otherwise.
     */
    void onFringe(bool isSolution);

    /// Update the number of nodes.
    void updateNodeCount();

    /// Update the number of leaves.
    void updateLeafCount();

    /// Update the dataset keeping track of the variables involved in
    /// refutations.
    void updateRefutationVariables();

    /// Update the average uninstantiated variables statistics.
    void updateAverageUninstantiatedVariables();

    /// Update the average modified variables statistics.
    void updateAverageModifiedVariables();

    /// Update the average domain size statistics.
    void updateAverageDomainSize();

    /// Update the average active constraints statistics.
    void updateAverageActiveConstraints(
        const ActiveConstraintsSet& acs);

    /// Update the average variable degree statistics.
    void updateAverageVariableDegree(
        const ActiveVariablesSet& avs);

    /// Update the average constrainedness statistics.
    void updateAverageConstrainedness(
        const ActiveVariablesSet& avs,
        const ActiveConstraintsSet& acs);

    /// Update the average constraint density statistics.
    void updateAverageConstraintDensity(
        const ActiveVariablesSet& avs,
        const ActiveConstraintsSet& acs);

    /// Update the average constraint tightness statistics.
    void updateAverageConstraintTightness(
        const ActiveConstraintsSet& acs);

    /// Update the average number of loose constraints statistics.
    void updateAverageLooseConstraints(
        const ActiveConstraintsSet& acs);

    /**
     * Increment the selection counter associated with the given
     * variable at this depth.
     *
     * @param variable the variable whose counter is to be incremented.
     */
    void incrementSelectionCounter(Variable& variable);

    /// Add a new variable to the dataset keeping track of refutation
    /// variables.
    void insertRefutationVariable(Variable& variable);

    /// Update the heuristic mistake statistics.
    void updateHeuristicMistakeStatistics();

    /// Update the list of known solutions.
    void updateSolutions();

    /**
     * Compute the variables making up the backdoor and the backdoor
     * key.
     */
    void computeBackdoor();

    /// Compute the variables making up the backdoor key.
    void computeBackdoorKey();

    /// Compute the branching assignments for the latest solution.
    void computeBranchingAssignments();

    /// Call the backdoor hooks of all non-hidden variables.
    void callBackdoorHooks() const;

    /// Call the backdoor key hooks of all non-hidden variables.
    void callBackdoorKeyHooks() const;

    /// Call the branching hooks of all non-hidden variables involved
    /// in branching assignments.
    void callBranchingHooks() const;

    /**
     * Update the list of selected values for the given variable at
     * this depth for the current path.  If the variable is NULL,
     * this is a separation point (i.e. in between mistakes).
     *
     * @param variable the variable involved.
     */
    void updateLastPathSelections(Variable* variable);

    /**
     * Remove all last path selections stored for depths greater or
     * equal to a given depth.
     *
     * @param depth the depth thrreshold.
     */
    void trimLastPathSelections(int depth);

    /// Internal search.
    void internalSearch(const vlist_type& instantiables);

    /**
     * Call the branching object.
     */
    void branch();

    /**
     * Output the search (sub)tree graph accumulated (its nodes and
     * arcs).  See m_searchTreeNodes and m_searchTreeArcs.
     */
    void generateSearchTree(const wstring& stem) const;

    /// Generate a node label based on the last path selection.
    wstring searchTreeNodeLabel();

    /**
     * Add another node to the search (sub)tree graph being built.
     *
     * @param isLeaf `true' if this is a leaf node, `false' otherwise.
     * @param isSolution `true' if this is a solution leaf, `false' otherwise.
     */
    void addSearchTreeNode(bool isLeaf, bool isSolution);

    /// Add another arc to the search (sub)tree graph being built.
    void addSearchTreeArc();

    /**
     * Compute the differences between the initial domains of a set of
     * variables (stored at the time they were last selected at this
     * depth) and their current domains.  Nothing is inserted in the
     * `changes' data structure for those variables for which no
     * differences are detected.
     *
     * @param variables a list of variables.
     * @param changes placeholder for the diffs.
     */
    void computeDiffs(
        const vlist_type& variables,
        Constraint::Changes& changes);

    /**
     * When computing the branching level for a certain variable (see
     * branch()), this method marks a variable as "branching" and
     * "modified" and saves its domain if the filter so requires.
     *
     * @param variable the variable to branch on.
     */
    void branchOnVariable(Variable& variable);

    /**
     * This method undoes the effects of `branchOnVariable()'.
     *
     * @param variable the variable to be reverted to "non-branching",
     * "non-modified" state.
     */
    void unbranchOnVariable(Variable& variable);

    /// Deallocate leftovers.
    void deallocateLeftovers();

    /**
     * Store the set of assignments making out a leftover.  Leftovers
     * are used to compute the insoluble subtrees that exist between
     * the final solution and the end of the search tree.
     */
    void storeLeftoverAssignments();

    /**
     * Store the height and size of the tree behind the current
     * leftover.
     */
    void storeLeftoverMetaData();

    /**
     * Store the variables involved in refuting a leftover point.
     */
    void storeLeftoverVariables();
    
    /**
     * Print the variables that have status associated with them,
     * such as those that are selected or unselectable.  To be used
     * for debugging purposes only!
     */
    wstring printStatuses(const VariableStatuses& variables) const;

    /// The branching method used.
    Branching& m_branching;

    /// The filter.
    Filter& m_filter;

    /// The retraction method used when backtracking.
    Retraction& m_retraction;

    /// The random number generator to be used.
    Randomizer& m_randomizer;

    /// The objective function used.
    Objective* m_objective;

    /// The list of uninstantiated variables.
    vlist_type m_uninstantiatedVariables;

    /// The current depth of the search.
    int m_depth;

    /// The back jumping depth.
    int m_jumpDepth;

    /// The stem of the filename used to store the graph's
    /// representation, i.e. the filename w/o the ".dot" extension.
    wstring m_problemGraphFileStem;

    /// The depth that will trigger the generation of the current
    /// [sub]problem's graph.  If -1, no problem graph will be
    /// generated.
    int m_problemGraphGenerationDepth;

    /// The stem of the filename used to store the search tree's
    /// representation, i.e. the filename w/o the ".dot" extension.
    wstring m_searchTreeFileStem;

    /// The depth that will trigger the generation of the search tree
    /// for the tree rooted at the current depth.  If -1, no search
    /// tree output will be generated.
    int m_searchTreeGenerationDepth;

    /// This stores the description (in AT&T Graphviz's format) of all
    /// the nodes in the search (sub)tree graph.
    wostringstream m_searchTreeNodes;

    /// This stores the description (in AT&T Graphviz's format) of all
    /// the arcs in the search (sub)tree graph.
    wostringstream m_searchTreeArcs;

    /// Stack of nodes used to generate a graph of the search
    /// (sub)tree, used for parent finding purposes.
    vector<size_t> m_searchTreeStack;

    /// The index of the next search (sub)tree node.
    size_t m_searchTreeNodeIndex;

    /// The percentage of static optimism built into the search.
    double m_staticOptimismPercentage;

    /// The percentage of dynamic optimism built into the search.
    double m_dynamicOptimismPercentage;

    /**
     * The array storring the list of modified variables at each
     * depth.  This includes the list of variables that have been
     * instantiated at that depth, and will be passed as a hint to the
     * filter.
     */
    vector<vlist_type> m_modifiedVariables;

    /**
     * The array storing the list of variables instantiated at each
     * depth.  Variables that are instantiated are removed from
     * m_uninstantiatedVariables so that recursive invocations of
     * `search()' will not attempt to work on them.  Note that
     * variables that have been permanently instantiated at a certain
     * depth are moved in m_unselectableVariables so that further
     * attempts to select a variable at the current depth do not see
     * them.
     */
    vector<vlist_type> m_instantiatedVariables;

    /// The total number of instantiated variables.
    size_t m_totalInstantiatedVariables;

    /**
     * The set of variables that have been selected so far at each
     * depth and their associated temporal flags, initial domains,
     * etc.
     */
    vector<VariableStatuses> m_selectedVariables;

    /**
     * The array of variables that have been permanently instantiated
     * so far at each depth and thus became unselectable at that
     * depth, together with their temporal flags.
     */
    vector<VariableStatuses> m_unselectableVariables;

    /// The set of variables involved in computing branching for some
    /// variable, and their associated temporal flags, initial
    /// domains, etc.
    vector<VariableStatuses> m_branchingVariables;

    /// The set of constraints deactivated at the current depth.
    vector<clist_type> m_inactiveConstraints;

    /// The set of constraints permanently deactivated at the current depth.
    vector<clist_type> m_permanentlyInactiveConstraints;

    /// The time the search started.
    Resources m_resources;

    /// `true' if the search timed out.
    bool m_timeLimitExceeded;

    /// The amount of time the algorithm si allowed to run.
    timeval m_timeLimit;

    /// `true' if the search exceeded the limit on the number of nodes.
    bool m_nodeLimitExceeded;

    /// The number of nodes the algorithm is allowed to create.
    ulonglong m_nodeLimit;

    /// `true' if the search exceeded the maximum height permitted.
    /// See below.
    bool m_heightLimitExceeded;

    /**
     * The maximum height permitted for mistake-point refutations.
     * Since we can't tell at search time if we're inside an insoluble
     * (sub)tree, we assume we can only make one mistake and measure
     * the difference (so far) between the depth of the shallowest
     * level in the search containing more than one node and the depth
     * of the deepest such level.  The difference cannot exceed the
     * number specified here.  This is for experimental purposes, we
     * want to see if we find out (as it is the case with QWH-10-90%)
     * that a refutation for a mistake point can't exceed a certain
     * height, whether we can use that to implement better
     * rapid-randomized-restart strategies.
     */
    int m_heightLimit;

    /**
     * This boolean variable keeps track of the value returned by the
     * current solution callback.  If `true', the search will
     * continue, trying to find more solutions.  Every time the
     * solver's search is restricted (see `restrict()' and
     * `unrestrict()') this vector is increased by one so that we can
     * keep track of the coresponding value for each subproblem.
     */
    vector<bool> m_moreSolutionsNeeded;

    /**
     * The number of solutions found so far.  Every time the solver's
     * search is restricted (see `restrict()' and `unrestrict()') this
     * vector is increased by one so that we can count subproblem
     * solutions separately.
     */
    vector<ulonglong> m_solutions;

    /**
     * Set to `true' when filter is called internally from
     * `propagateAndSearch()' and thus the filtration is not
     * permanent.  The changes caused by a permanent filtration
     * can only be undone by returning to the previous depth
     * in the solver.
     */
    bool m_propagationIsRestorable;

    /**
     * Store the number of nodes searched at each depth, from each
     * branching point downwards.  One vector per mistake point, until
     * the search backtracks to the previous level, at which point all
     * these vectors are summed up and added to the vector
     * corresponding to the latest mistake point at the previous level.
     */
    vector<vector<vector<ulonglong> > > m_nodes;

    /**
     * Store the number of leaves touched at each depth, from each
     * branching point downwards.  One vector per mistake point, until
     * the search backtracks to the previous level, at which point all
     * these vectors are summed up and added to the vector
     * corresponding to the latest mistake point at the previous level.
     */
    vector<vector<vector<ulonglong> > > m_leaves;

    /**
     * Store the variables selected at each depth, from each branching
     * point downwards.  One vector per mistake point, until the
     * search backtracks to the previous level, at which point all
     * these vectors are merged into the vector corresponding to the
     * latest mistake point at the previous level.
     */
    vector<vector<vector<vhash_type> > > m_refutationVariables;

    /**
     * Keep track of the number of value ordering heuristic mistakes
     * per depth.  A mistake happens when the value ordering heuristic
     * selects a value that can't extend the current partial assignment
     * to a solution.  This is where the per-solution values are stored.
     */
    vector<ulonglong> m_currentHeuristicMistakes;

    /**
     * Store the number of value ordering heuristic mistakes per depth
     * as they were at the time the previous solution was found.
     */
    vector<ulonglong> m_solutionHeuristicMistakes;

    /**
     * Accumulate here the values in m_currentHeuristicMistakes after each
     * solution is found.
     */
    vector<ulonglong> m_globalHeuristicMistakes;

    /// The average number of uninstantiated variables at this depth.
    vector<long double> m_averageUninstantiatedVariables;

    /**
     * The average number of variables whose domain has been modified at
     * any depth smaller than the current depth.
     */
    vector<long double> m_averageModifiedVariables;

    /// The domain sizes of all the variables before search.
    hash_map<const Variable*, size_t> m_originalDomainSizes;

    /// The average domain size at each depth.
    vector<long double> m_averageDomainSize;

    /// The average minimum domain size at each depth.
    vector<long double> m_averageMinimumDomainSize;

    /// The average maximum domain size at each depth.
    vector<long double> m_averageMaximumDomainSize;

    /// The average number of active constraints at each depth.
    vector<long double> m_averageActiveConstraints;

    /// The average variable degree at each depth.
    vector<long double> m_averageVariableDegree;

    /**
     * The average constrainedness at each depth.
     * The constrainedness k is calculated as defined in "The
     * Constrainedness of Search" by Ian P. Gent, Patrick Prosser and
     * Toby Walsh, 1999 for constraint satisfaction problems:
     *
     *       Sum    log2(1 - tc)
     *       c in C
     * k = - -------------------
     *          Sum    log2(dv)
     *          v in V
     *
     * Where V is the set of all the variables, C is the set of all
     * the constraints, tc is the tightness of constraint c, and dv is
     * the domain size of variable v.
     */
    vector<long double> m_averageConstrainedness;

    /// The average constraint density at each depth.
    vector<long double> m_averageConstraintDensity;

    /// The average constraint tightness at each depth.
    vector<long double> m_averageConstraintTightness;

    /// The average number of loose constraints (tightness = 0).
    vector<long double> m_averageLooseConstraints;

    /**
     * This keeps track of the number of times a variable has been
     * selected for instantiation at each depth.
     */
    vector<hash_map<Variable*, ulonglong> >
        m_variableSelectionCounters;

    /**
     * This keeps track of the values selected for each variable on
     * the path from the root to the solution (or to the point the
     * search timed out).
     */
    vector<vector<LastPathSelection> > m_lastPathSelections;

    /// The backdoor corresponding to the latest solution.
    vector<pair<Variable*, Domain*> > m_backdoor;

    /// The branching assignments for the latest solution.
    vector<vector<pair<Variable*, Domain*> > > m_branchingAssignments;

    /**
     * The following two vectors contain the objects implementing the
     * variable and value ordering heuristics requested by the user.
     * Each vector can contain either default heuristics implemented
     * by the CSP Library (Minimum Domain, Maximum Degree, etc.) or
     * user defined ones.  Variable ordering heuristics should be
     * derived from VariableOrderingHeuristic, while value ordering
     * heuristics should be derived from ValueOrderingHeuristic.
     *
     * Each heuristic class implements the `select()' method that is
     * used to filter a list of variables (or domain of values for
     * value ordering heuristics) and return the "preferred"
     * variables/values among them.  Branching methods start calling
     * heuristics, passing the result of one as the parameter to the
     * next until either there is only one variable/value left in the
     * list/domain, or there are no more heuristics to apply.  In the
     * later case, the first variable/value in the list/domain is
     * selected.
     */
    vector<VariableOrderingHeuristic*> m_variableOrderingHeuristics;

    /// See m_variableOrderingHeuristic.
    vector<ValueOrderingHeuristic*> m_valueOrderingHeuristics;

    /// A list of hidden variables, one per depth.
    vector<vlist_type> m_hiddenVariables;

    /// Values that are considered undesirable by optimistic searches.
    hash_map<Variable*, Domain*> m_unwantedValues;

    /// The depth below which leftovers should not be accumulated.
    int m_leftoverDepth;

    /// The leftovers, at each depth.
    vector<vector<Leftover> > m_leftovers;

    /**
     * Precomputed solutions that haven't been found yet.  See Problem.h.
     */
    shash_type m_solutionsLeft;

    /// The object controlling features.
    BitFlags m_features;

    /// The object controlling statistics.
    BitFlags m_statistics;

    /// This object stores the features before search.  If init() has
    /// to temporarily change them, done() will restore them from here.
    BitFlags m_previousFeatures;

    /// This object stores the statistics before search.  If init() has
    /// to temporarily change them, done() will restore them from here.
    BitFlags m_previousStatistics;

    /// The object storing propagation-related statistics.
    PropagationStatistics m_propagationStatistics;

    /// The maximum search depth;
    int m_maximumSearchDepth;

    /// The depth of the most recent solution.
    int m_solutionDepth;

    /// The log's previous indentation level placeholder.
    int* m_previousIndentationLevelPlaceholder;

    /// Default list of undesirable variables for `selectVariable()'.
    static const vlist_type s_empty;

    /// Default list of instantiable variables for `search()'.
    static const vlist_type s_all;

    friend class Branching;
};


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_Solver_H

// Local Variables:
// mode: C++
// End:
