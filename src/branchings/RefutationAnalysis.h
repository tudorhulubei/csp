// RefutationAnalysis.h -- The interface to the class implementing a
// type of branching designed to analyze refutations of an insoluble
// (sub)tree.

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

/*
 * NOTE: This is an interal header file.
 * You should not attempt to use it directly.
 */

// $Id: RefutationAnalysis.h,v 1.15 2006/11/12 21:21:23 tudor Exp $

#ifndef _CSP_BRANCHINGS_RefutationAnalysis_H
#define _CSP_BRANCHINGS_RefutationAnalysis_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(branchings);


/**
 * This is a branching method used to look for optimal, quasi-optimal
 * and restricted-optimal refutations.
 */
/// Branching method implementing the refutation analysis.
class CSP_API RefutationAnalysis :
    public Branching
{
  public:
    /**
     * Constructor.
     *
     * @param problem the problem to be analyzed.
     */
    RefutationAnalysis(Problem& problem);

    /// Destructor.
    virtual ~RefutationAnalysis() {}

    /// The type of the refutation analysis callback functions.
    typedef bool (*RefutationCallback)(Solver&, bool&);

    /// The type of the solver solution callback functions.
    typedef bool (*SolverSolutionCallback)(Solver&, bool&);

    /**
     * Object used to store a refutation and its statistics.
     */
    /// Object used to store a refutation and its statistics.
    struct Refutation
    {
        /// Constructor.
        Refutation() { init(); }

        /// Initialize the refutation.
        void init()
        {
            m_ccks = ULONGLONG_MAX;
            m_nodes = ULONGLONG_MAX;
            m_assignments = ULONGLONG_MAX;
            m_lowerBound = 0;
            m_resources = true;
            m_height = INT_MAX;
            m_isOptimal = false;
        }

        /**
         * The order in which variables are to be selected to
         * reproduce the shortest refutation found so far.  See the
         * comment for m_refutationVariables.
         */
        vector<vector<id_t> > m_variables;

        /**
         * The order in which values are to be selected to reproduce the
         * shortest refutation found so far. See the comment for
         * m_refutationValues.
         */
        vector<vector<id_t> > m_values;

        /// The number of constraint checks in the shortest refutation
        /// found so far.
        ulonglong m_ccks;

        /// The number of nodes in the shortest refutation found so
        /// far.
        ulonglong m_nodes;

        /// The number of assignments in the shortest refutation found
        /// so far.
        ulonglong m_assignments;

        /// Lower bound on the number of nodes in the shortest
        /// refutation found so far.
        ulonglong m_lowerBound;

        /// The resource usage of the shortest refutation found so
        /// far.
        Resources m_resources;

        /// The height of the shortest refutation found so far.
        int m_height;

        /// `true' if the best refutation found so far is known to be
        /// optimal.
        bool m_isOptimal;
    };

    /**
     * Control the number of "better" refutations to search for.
     * The default is unlimited (or ULONGLONG_MAX).
     *
     * @param refutationsLimit the number of "better" refutations to
     * search for.
     * @return the previous value of the limit.
     */
    ulonglong setRefutationsLimit(ulonglong refutationsLimit);

    /**
     * Control the refutation size goal.  If a refutation of this size
     * or smaller is discovered, the search is stopped.  The default
     * is 1.
     *
     * @param refutationSizeGoal the refutation size goal.
     * @return the previous value of the goal.
     */
    ulonglong setRefutationSizeGoal(ulonglong refutationSizeGoal);

    /// Set the upper bound on the number of nodes for a refutation.
    void setRefutationNodesUpperBound(ulonglong nodes)
    {
        m_refutationNodesUpperBound = nodes;
    }

    /**
     * Record the parameters of a new refutation when performing
     * refutation analysis.  The refutation callback is called to
     * verify whether or not a newly found refutation is shorter than
     * the previous shortest.  If it is, then those refutation
     * parameters that are only accessible in the callback are gonna
     * be made available through this function.
     *
     * @param ccks the number of constraint checks.
     * @param nodes the number of nodes.
     * @param resources the resources (usually time).
     * @param height the height.
     */
    void recordRefutationParameters(
        const ulonglong ccks,
        const ulonglong nodes,
        const Resources& resources,
        const int height);

    /**
     * Return the assignments making up the current, not verified
     * refutation.  This will be used from the refutation callback to
     * evaluate the refutation.
     *
     * @param variables the predefined ordering for variables, per
     * depth.
     * @param values the predefined ordering for values, per depth.
     */
    void currentRefutation(
        vector<vector<id_t> >& variables,
        vector<vector<id_t> >& values);

    /**
     * This will return the shortest refutation found so far.  That
     * consists of a predefined ordering for variables and values, but
     * also includes (to avoid re-computation) the number of nodes in
     * that refutation and its maximum depth, among other things.
     *
     * @param refutation a placeholder for the shortest refutation's
     * parameters.
     * @return `true' if at least one refutation has been found, `false'
     * otherwise.
     */
    bool shortestRefutation(Refutation& refutation) const;

    /// Return the number of nodes in the shortest refutation found so
    /// far.
    ulonglong shortestRefutationNodes() const
    {
        return m_shortestRefutation.m_nodes;
    }

    /**
     * Set the height limit for refutations found during the analysis.
     * No refutation tree depth may exceed the height configured here.
     * Moreover, if the second parameter is given as a positive value,
     * the iterative deepening loop will limit the search to
     * refutations whose height does not exceed the height of the best
     * refutation found so far plus the value of the parameter.
     *
     * @param heightUpperBound the height limit.
     * @param flexibility the flexibility allowed in the iterative
     * deepening loop.
     */
    void setRefutationHeightUpperBound(
        int heightUpperBound,
        int flexibility = -1);

    /// Activate/deactivate iterative deepening in the refutation
    /// analysis.  Default is on.
    void setIterativeDeepening(bool iterativeDeepening)
    {
        m_iterativeDeepening = iterativeDeepening;
    }

    /// The level of look-ahead in the refutation analysis.
    void setLookAheadLevel(int lookAheadLevel)
    {
        m_lookAheadLevel = lookAheadLevel;
    }

    /// Activate/deactivate the caching of optimal refutations in the
    /// refutation analysis.  Default is off.
    void setOptimalRefutationCaching(bool caching)
    {
        m_optimalRefutationCaching = caching;
    }

    /// Return the number of variables a (sub)problem must contain for
    /// the refutation analysis to attempt to obtain tighter upper
    /// bounds dynamically by running a search in that subtree.
    size_t dynamicUpperBoundThreshold() const
    {
        return m_dynamicUpperBoundThreshold;
    }

    /// Set the number of variables a (sub)problem must contain for
    /// the refutation analysis to attempt to obtain tighter upper
    /// bounds dynamically by running a search in that subtree.
    void setDynamicUpperBoundThreshold(size_t nVariables)
    {
        m_dynamicUpperBoundThreshold = nVariables;
    }

    /// Return the depth past which progress is not reported.
    int progressReportingDepthLimit() const
    {
        return m_progressReportingDepthLimit;
    }

    /// Set the depth past which progress is not reported.
    void setProgressReportingDepthLimit(int limit)
    {
        m_progressReportingDepthLimit = limit;
    }

    /// Return the look-ahead level for the algorithm estimating the
    /// refutation size lower bound.
    size_t lowerBoundLookAheadLevel() const
    {
        return m_lowerBoundLookAheadLevel;
    }

    /// Set the look-ahead level for the algorithm estimating the
    /// refutation size lower bound.
    void setLowerBoundLookAheadLevel(size_t level)
    {
        m_lowerBoundLookAheadLevel = level;
    }

    /// Return the percentage of optimism ((1-optimism)*100 = the
    /// percentage of work to complete at each depth in the analysis.
    double setOptimismPercentage() const
    {
        return m_optimismPercentage;
    }

    /// Set the percentage of optimism ((1-optimism)*100 = the percentage
    /// of work to complete at each depth in the analysis.
    void setOptimismPercentage(double percentage)
    {
        m_optimismPercentage = percentage;
    }

    /**
     * Return a lower bound on the number of nodes in any refutation.
     * Look ahead the given number of levels.  If the look-ahead
     * level is 0, then this only takes into consideration the
     * current depth limit (if iterative deepening is on) and the
     * extra cost (if computed previously).
     *
     * @param lookAheadLevel the level of look-ahead.
     * @return the lower bound on the number of nodes.
     */
    ulonglong refutationSizeLowerBound(int lookAheadLevel);

    /// Return the initial refutation size lower bound.
    ulonglong initialRefutationSizeLowerBound() const
    {
        return m_initialRefutationSizeLowerBound;
    }

    /**
     * Restrict the analysis to the given list of variables.
     *
     * @param restrictedRefutationVariables the list of variables
     * to restrict the search to.
     */
    void setRestrictedRefutationVariables(
        const vlist_type& restrictedRefutationVariables);

    /**
     * Set the function to be called to validate a refutation found
     * during the refutation analysis.  If the function returns `true'
     * the refutation is considered better than the current one.
     * System resources used by the refutation callback are _not_
     * included by default when computing the resources used by
     * search().  If a callback changes the order of the values in the
     * domain of a variable and the library is in "predictable" mode,
     * the callback must restore the order by calling
     * Variable::sortDomain().
     *
     * @param refutationCallback the function to be called.
     */
    void setRefutationCallback(RefutationCallback refutationCallback)
    {
        m_refutationCallback = refutationCallback;
    }

    /**
     * Return the current refutation callback.
     *
     * @return the current refutation callback.
     */
    RefutationCallback refutationCallback() const
    {
        return m_refutationCallback;
    }

  protected:
    /**
     * Prepare the branching object for a new search.  Derived classes
     * overwriting this should always call it!
     *
     * @return `true' on success, `false' otherwise.
     */
    virtual bool init();

    /**
     * Finalize a search.  Derived classes overwriting this should
     * always call it!
     */
    virtual void done();

    /// Clear the optimal refutations cache.
    void clearOptimalRefutationsCache();

  private:
    /// Data structure used for undo in the refutation analysis.
    typedef vector<size_t> markers_type;

    /// Count the number of assignments that would be discarded upon
    /// undo() in the refutation analysis.
    ulonglong uncertainAssignments(const markers_type& markers) const;

    /// Compute the number of assignments in the refutation.  This is
    /// basically the total number of values in `m_refutationValues'.
    ulonglong refutationAssignments() const;

    /// Return `true' if the refutation size goal has been achieved.
    /// See setRefutationSizeGoal().
    bool refutationSizeGoalAchieved() const;

    /**
     * Return `true' if the current refutation contains too many
     * assignments (i.e. we already found a better refutation before).
     * This returns `false' if the number of assignments is smaller or
     * equal to the best so far (equal for the case where with the
     * same number of assignments we get fewer constraint checks).
     */
    bool tooManyAssignments(
        const markers_type& markers,
        size_t extraAssignments) const;

    /// Check that the partial refutation is consistent.
    bool partialRefutationIsConsistent() const;

    /// Mark an undo point.
    void mark(markers_type& markers, vector<vector<id_t> >& data);

    /// Undo to the last mark.
    void undo(const markers_type& markers, vector<vector<id_t> >& data);

    /// Save the best refutation found so far (variables or values).
    void saveBest(
        const markers_type& markers,
        vector<vector<id_t> >& data,
        vector<vector<id_t> >& best);

    /// Restore the best order so far (variables + values).
    void restoreBest(
        vector<vector<id_t> >& data,
        vector<vector<id_t> >& best);

    /// Put together the key used for optimal refutations cache
    /// lookups and return its MD5 raw digest.
    unsigned char* optimalRefutationCacheKey(int maxDepth) const;

    /// Print optimal refutations cache statistics.
    void printOptimalRefutationsCacheStatistics();

    /// Print a refutation analysis progress report for the current
    /// depth.
    void updatePercentage(
        double completed,
        double total,
        csp::Resources& resources,
        bool print = true);

    /// Compute a lower bound for the minimum number of nodes required
    /// by a refutation for the current (sub)problem, starting at a
    /// given variable.
    void computeMinimumValueCosts(
        Variable& variable,
        Domain& copy,
        hash_map<const Value*, size_t>& costs,
        int level,
        bool minimum = true);

    /// Return the sum of the costs of all values in domain, all of
    /// which are assumed to have an entry in the hash table.
    size_t minimumVariableCost(
        Domain& domain,
        hash_map<const Value*, size_t>& costs,
        int lookAheadLevel) const;

    /// Compute a dynamic, thus more accurate upper bound for the
    /// current subproblem during the search for optimal refutations.
    /// Unclear whether this ever pays off.
    ulonglong dynamicNodesUpperBound();

    /// Implement the exhaustive branching used by the refutation
    /// analysis to search for the [optimal] refutations.
    void branchForRefutationAnalysis();

    /// Compute the set of variables that were chosen as restricted
    /// variables.  Do not exceed maxVariables.
    void computeChosenVariables(size_t maxVariables, vlist_type& chosen);

    /// Branch and search for optimal refutations.
    void branch();

    /// Validate/invalidate attempts to modify solver statistics.
    bool setStatistics(const BitFlags::Flags flags);

    /// Validate/invalidate attempts to modify solver features.
    bool setFeatures(const BitFlags::Flags flags);

    /// The upper bound on the depth of the search for the optimal
    /// refutation (i.e. in the iterative deepening loop).  No
    /// refutation tree height may exceed this number.
    int m_depthUpperBound;

    /// The level of flexibility used in enforcing the upper bound on
    /// the depth in the iterative deepening loop.  Normally set to
    /// the the number of uninstantiated variables in the problem.
    /// However, if iterative deepening is turned on, this will cause
    /// the iterative deepening loop to end as soon as the current
    /// depth will exceed the height of the shortest refutation found
    /// so far plus this number.
    int m_flexibility;

    /// The depth limit for this run.
    int m_depthLimit;

    /// If set, the refutation analysis will start from shallow
    /// depths, hoping to find smaller refutations first.  If `false',
    /// the the analysis will only be done at the depth specified by
    /// m_depthLimit.
    bool m_iterativeDeepening;

    /// The level of look-ahead in the refutation analysis.
    int m_lookAheadLevel;

    /// Set when the current depth limit is reached.
    bool m_depthLimitReached;

    /// The number of levels of look-ahead used when estimating the
    /// lower bound on the number of nodes a refutation must have.
    size_t m_lowerBoundLookAheadLevel;

    /// The number of variables a (sub)problem must contain for the
    /// analysis to attempt to obtain tighter upper bounds dynamically
    /// by running a search in that subtree.
    size_t m_dynamicUpperBoundThreshold;

    /// The initial lower bound computed for the refutation size.
    ulonglong m_initialRefutationSizeLowerBound;

    /// The minimum extra number of nodes a refutation must have.
    /// When (and if!) we find a refutation whose size equals this
    /// number + the depth limit, we can stop.
    ulonglong m_refutationExtraCostLowerBound;

    /// Set when the number of assignments in the current refutation
    /// exceeds the one in the shortest refutation found so far at
    /// this depth.
    bool m_tooManyAssignments;

    /// The refutation's depth.
    int m_refutationDepth;

    /// The number of "better" refutations found so far.
    ulonglong m_refutationsFound;

    /// The limit on the number of "better" refutations to search for.
    ulonglong m_refutationsLimit;

    /// The refutation size goal.  If a refutation of size equal or
    /// smaller is discovered, the search will stop.
    ulonglong m_refutationSizeGoal;

    /**
     * The order in which variables are to be selected to reproduce
     * the refutation.  Keep ids rather than pointers, to facilitate
     * passing them around to various instances of the same problem.
     */
    vector<vector<id_t> > m_refutationVariables;

    /**
     * The order in which values are to be selected to reproduce the
     * refutation.  We could get rid of this if we implement a
     * strictly identical ordering in both the refutation callback and
     * branchForRefutationAnalysis() (like lexical).  Keep ids
     * rather than pointers, to facilitate passing them around to
     * various instances of the same problem.
     */
    vector<vector<id_t> > m_refutationValues;

    /// The minimum number of assignments in a refutation at each depth.
    vector<ulonglong> m_refutationMinimumAssignments;

    /// The best refutation found so far.
    Refutation m_shortestRefutation;

    /// The upper bound on the number of nodes allowed in a
    /// refutation.  This can be changed dynamically on the callbacks
    /// to force the analysis to look for refutations that are
    /// significantly smaller than those previously found.
    ulonglong m_refutationNodesUpperBound;

    /// `true' if optimal refutations should be cached.
    bool m_optimalRefutationCaching;

    /// Structure storing information about an optimal refutation for
    /// a certain (sub)problem in the optimal refutations cache.
    struct OptimalRefutationData
    {
        OptimalRefutationData(
            vector<vector<id_t> >* variables,
            vector<vector<id_t> >* values,
            ulonglong assignments,
            int depthLimit,
            size_t nVariables) :
            m_variables(variables),
            m_values(values),
            m_assignments(assignments),
            m_depthLimit(depthLimit),
            m_nVariables(nVariables),
            m_hits(0),
            m_quasiHits(0) {}

        vector<vector<id_t> >* m_variables;
        vector<vector<id_t> >* m_values;
        ulonglong m_assignments;
        int m_depthLimit;
        size_t m_nVariables;
        ulonglong m_hits;
        ulonglong m_quasiHits;
    };

    struct OptimalRefutationSizeLessThan
    {
        bool operator()(
            const OptimalRefutationData* or1,
            const OptimalRefutationData* or2) const
        {
            return or1->m_assignments > or2->m_assignments;
        }
    };

#if defined(__GNUG__)
    /// Comparison function for character pointers.
    struct Array16Equal
    {
        bool operator()(
            const unsigned char* data1,
            const unsigned char* data2) const
        {
            return memcmp(data1, data2, 16) == 0;
        }
    };

    struct Array16Hash
    {
        size_t operator()(const unsigned char* data) const
        {
            size_t hashval = 0;
            const unsigned char* p =
                reinterpret_cast<const unsigned char*>(data);
            for (size_t i = 0; i < 16; i++)
                hashval += *p++;
            return hashval;
        }
    };
    /// Type of the data structure storing the optimal refutations cache.
    /// We store the raw MD5 digest to save space.
    typedef hash_map<
            const unsigned char*,
            OptimalRefutationData*,
            Array16Hash,
            Array16Equal> OptimalRefutationsCache;
#elif defined(_MSC_VER)
    // Comparison object for character pointers.
    struct Array16Hash
    {
        enum
        {
            bucket_size = 32, // 0 < bucket_size
            min_buckets = 32
        };

        bool operator()(
            const unsigned char* data1,
            const unsigned char* data2) const
        {
            return memcmp(data1, data2, 16) < 0;
        }

        size_t operator()(const unsigned char* data) const
        {
            size_t hashval = 0;
            const unsigned char* p =
                reinterpret_cast<const unsigned char*>(data);
            for (size_t i = 0; i < 16; i++)
                hashval += *p++;
            return hashval;
        }
    };

    /// Type of the data structure storing the optimal refutations cache.
    typedef hash_map<
            const unsigned char*,
            OptimalRefutationData*,
            Array16Hash> OptimalRefutationsCache;
#endif

    /// Cache of optimal refutations.
    OptimalRefutationsCache m_optimalRefutationsCache;

    /// The total number of cache lookups.
    ulonglong m_optimalRefutationsCacheLookups;

    /// The total number of cache hits.
    ulonglong m_optimalRefutationsCacheHits;

    /// The total number of cache quasi-hits (i.e. hits at a lower
    /// depth limit that can only be used to tighten the upper bound).
    ulonglong m_optimalRefutationsCacheQuasiHits;

    /// The number of alternatives (i.e. variables to try) left at
    /// each depth.  Used to estimate the completion time.  The two
    /// floats represent the number of variables tried out and the
    /// total possible at that depth.  The Resources object is how
    /// much that took.
    vector<pair<pair<double, double>, Resources*> > m_alternativesLeft;

    /// The depth past which progress is not reported.
    int m_progressReportingDepthLimit;

    /// The percentage of optimism in the refutation analysis.
    double m_optimismPercentage;

    /// The list of variables the analysis should be restricted to,
    /// i.e. refutations should only be made up of variables in this
    /// list.  If this list is empty, then refutations will not be
    /// restricted.
    vlist_type m_restrictedRefutationVariables;

    /** The user-supplied function called during the search to
        determine whether or not the current refutation found during
        the refutation analysis is better than the previous one.  If
        it is, this callback must call setRefutationUpperBounds() to
        update the upper bounds.  */
    RefutationCallback m_refutationCallback;
};


CSP_NAMESPACE_END(branchings);
CSP_NAMESPACE_END(csp);


#endif // _CSP_BRANCHINGS_RefutationAnalysis_H

// Local Variables:
// mode: C++
// End:
