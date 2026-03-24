// PermutationAllDifferent.h -- The permutation `all-different' n-ary
// constraint interface.

/*
 * Copyright (C) 2006 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: PermutationAllDifferent.h,v 1.15 2006/09/04 18:08:26 tudor Exp $

#ifndef _CSP_CONSTRAINTS_PermutationAllDifferent_H
#define _CSP_CONSTRAINTS_PermutationAllDifferent_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(constraints);


/**
 * Global constraint enforcing different values for all variables
 * involved.  It works only if the constraint is a permutation
 * constraint, i.e. the number of variables equals the cardinality of
 * the union of all the domains so that there can be a one-to-one
 * matching of variables to values.
 *
 * The implementation is not necessarily very efficient, for instance
 * is not incremental, and doesn't do the free path analysis (which is
 * why it doesn't work in the general all-diff case).  However, it is
 * good enough for things like queens and quasigroups.
 */
/// Global all-different constraint for permutation constraints.
class CSP_API PermutationAllDifferent :
    public Constraint
{
  public:
    /// Constructor.
    PermutationAllDifferent() : Constraint() {}

    /**
     * Return `true' if the constraint is generalized arc-consistent,
     * i.e. if any value in the domain of a variable involved in this
     * constraint is supported by at least one tuple that is currently
     * allowed by the constraint.  This method can be costly, and is
     * mainly used for debugging.
     *
     * @return `true' if the constraint is generalized arc-consistent,
     * `false' otherwise.
     */
    virtual bool isGAC();

    /// This constraint restores global arc-consistency.
    virtual bool restoresGAC() const { return true; }

    /**
     * This method should be called early in Filter::propagate() to
     * establish initial consistency for this constraint.
     *
     * @param filter the filter to report changes to.
     * @param effects placeholder for the effects of establishing
     * consistency for the constraint.
     */
    virtual bool establishConsistency(Filter& filter, Changes& effects);

    /**
     * Propagate a given set of changes on the constraint.
     *
     * @param filter the filter used.
     * @param changes the set of variables involved in
     * this constraint that have been modified before the call.
     * @param effects placeholder for the effects of the propagation.
     * @return `true' if the propagation was successful, `false'
     * otherwise.
     */
    virtual bool propagate(
        Filter& filter,
        const Changes& changes,
        Changes& effects);

  private:
    /**
     * Check that the current assignments to the variables involved in
     * this constraint are to distinct values.
     *
     * @return `true' if the constraint is satisfied, `false'
     * otherwise.
     */
    virtual bool check() const;

    /**
     * This is supposed to compute the number of consistent tuples
     * allowed by the constraint.  However, for n-ary constraints this
     * could be quite expensive, and so we only return a gross
     * approximation and issue a one-time warning that computations
     * based on it will be unreliable.
     *
     * @return a gross approximation of the number of tuples currently
     * allowed by the constraint.
     */
    virtual ulonglong consistentTuples() const;

    /**
     * This is here just to get rid of the warning in
     * Constraint::isLoose(), as properly implementing it would be
     * computationally expensive and not worth it, considering the
     * benefit would only be to be able to remove it from the
     * constraint graph when all n-1 variables are instantiated (for
     * this type of constraint anyway).
     *
     * @return `false'.
     */
    virtual bool isLoose() const { return false; }

    /**
     * Obtain the index in `m_realValues' of a given value.  If the
     * value can't be found in `m_realValues', append it and return
     * its position.
     *
     * @param value the value whose index is needed.
     * @return the value's index.
     */
    size_t getIndex(const Value& value);

    /// Return a textual representation of the current status of the
    /// maximal matching algorithm.
    wstring maximalMatchingStatus2String(size_t n);

    /// Return a textual representation of the maximal matching.
    wstring maximalMatching2String(size_t n);

    /// Return a textual representation of the bipartite graph.
    wstring bipartiteGraph2String(size_t n);

    /// Build a bipartite graph of size `n'.
    void buildBipartiteGraph(size_t n);

    /// Destroy the current bipartite graph.
    void clearBipartiteGraph();

    /// Perform some initializations required before the computation
    /// of the maximal matching can proceed.
    void initMaximalMatching(size_t n);

    /// Perform some operations required after the computation of the
    /// maximal matching.
    void doneMaximalMatching();

    /// Flip the values of the cells in the maximal matching algorithm.
    void flip(size_t n, size_t i);

    /// Verify the current maximal matching.
    bool verifyMaximalMatching(size_t n);

    /**
     * Try to assign as many edges as possible, in order to reduce
     * the effort required by the actual matching (which will attempt
     * to extend the greedy matching obtained here).
     *
     * @param n the size of the matching.
     * @param limit the maximum number of edges to attempt to add
     * to the maximal matching (usually n).
     */

    void computeGreedyMatching(size_t n, size_t limit);

    /**
     * Compute the maximal matching.
     *
     * @param n the size of the maximal matching.
     * @param greedLimit the maximum number of edges to try to
     * pre-compute.
     */
    void computeMaximalMatching(size_t n, size_t greedLimit);

    /// Return a textual representation of the list of strongly
    /// connected components.
    wstring stronglyConnectedComponents2String(size_t n);

    /**
     * Recursive visit all nodes starting at node v.
     *
     * @param v the node where the recursive calls should start.
     */
    void visitNode(int v, size_t n);

    /// Compute the strongly connected components.
    void computeStronglyConnectedComponents(size_t n);

    /**
     * Remove all the edges that cross strongly connected components
     * boundaries.  These edges connect variables with values that
     * are not supported.
     *
     * @param filter the filter to report removals to.
     * @param n the size of the graph.
     * @param effects placeholder for the effects of the removals.
     */
    bool removeCrossComponentEdges(
        Filter& filter,
        size_t n,
        Changes& effects);

    /// A sorted copy of the variables involved in the constraint.
    vector<Variable*> m_variables;

    /// This stores a pointers to Value objects whose values are
    /// distinct (it doesn't matter to which Variable they belong).
    /// We store them for the purpose of having an object to compare
    /// against, to check for same actual value.
    vector<const Value*> m_values;

    /// Adjacency matrix used in computing the maximal bipartite
    /// matching, which uses a labeling and flipping algorithm.
    vector<vector<char> > m_adjacencyMatrix;

    /// (Maximal Matching) Row labels, UNLABELED, UNMATCHED, or a
    /// number.
    vector<int> m_rowLabels;

    /// (Maximal Matching) Column labels, UNLABELED, UNMATCHED, or a
    /// number.
    vector<int> m_columnLabels;

    /// (Maximal Matching) `true' if a row has been scanned, `false'
    /// otherwise.
    vector<bool> m_rowScanned;

    /// (Maximal Matching) `true' if a column has been scanned,
    /// `false' otherwise.
    vector<bool> m_columnScanned;

    /// (Strongly Connected Components) `true' if a node has been
    /// visited, `false' otherwise.
    vector<bool> m_visited;

    /// (Strongly Connected Components) The timestamp of a node
    /// (giving the order in which they have been visited.
    vector<int> m_timeStamps;

    /// (Strongly Connected Components) The root of the strongly
    /// connected component to which a node belongs.
    vector<int> m_roots;

    vector<bool> m_inComponent;

    /// (Strongly Connected Components) The stack of nodes left to
    /// process.
    vector<int> m_stack;

    /// (Strongly Connected Components) The set of strongly connected
    /// components detected by the algorithm.
    vector<hash_set<int> > m_sccs;

    /// (Strongly Connected Components) A counter used as a timestamp
    /// surrogate.
    int m_counter;
};


CSP_NAMESPACE_END(constraints);
CSP_NAMESPACE_END(csp);


#endif // _CSP_CONSTRAINTS_PermutationAllDifferent_H

// Local Variables:
// mode: C++
// End:
