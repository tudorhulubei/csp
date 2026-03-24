// PermutationAllDifferent.cc -- The permutation `all-different' n-ary
// constraint implementation.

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

/*
 * NOTE: This is an interal header file.
 * You should not attempt to use it directly.
 */

// $Id: PermutationAllDifferent.cc,v 1.15 2006/09/22 22:37:44 tudor Exp $

#include <csp.h>
#include "PermutationAllDifferent.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(constraints);


#define ILOG(level, message)\
 CSP_LOG(L"csp::constraints::PermutationAllDifferent", level, message)


static const char NO_EDGE = '.';
static const char EDGE = '+';
static const char MATCH = '*';
static const int UNLABELED = INT_MIN;
static const int UNMATCHED = -1;
static bool consistentTuplesWarningIssued = false;


ulonglong
PermutationAllDifferent::consistentTuples() const
{
    if (!consistentTuplesWarningIssued)
    {
        ILOG(Warning,
             L"PermutationAllDifferent::consistentTuples() is a gross " <<
             L"approximation, so kappa (constrainedness) computations " <<
             L"involving PermutationAllDifferent constraints will " <<
             L"*not* be accurate!");
        consistentTuplesWarningIssued = true;
    }

    size_t n = variables();
    ulonglong vt = 1;
    for (size_t i = 1; i <= n; i++)
        vt *= i;
    return vt;
}


wstring
PermutationAllDifferent::maximalMatchingStatus2String(size_t n)
{
    wostringstream wos;

    wos << L"    | ";
    for (size_t i = 0; i < n; i++)
        wos << setw(3) << i << L" ";
    wos << endl;
    wos << L"----+";
    for (size_t i = 0; i < n; i++)
        wos << L"----";
    wos << L"-+" << endl;

    for (size_t i = 0; i < n; i++)
    {
        wos << setw(3) << i << L" | ";
        for (size_t j = 0; j < n; j++)
            wos << L"  " << wchar_t(m_adjacencyMatrix[i][j]) << L" ";

        wos << L"| ";
        switch (m_rowLabels[i])
        {
            case UNLABELED: wos << L"?"; break;
            case UNMATCHED: wos << L"#"; break;
            default: wos << m_rowLabels[i]; break;
        }
        wos << L" " << (m_rowScanned[i] ? L"*" : L" ") << endl;
    }

    wos << L"    +";
    for (size_t i = 0; i < n; i++)
        wos << L"----";
    wos << L"-+" << endl;

    wos << L"      ";
    for (size_t j = 0; j < n; j++)
    {
        switch (m_columnLabels[j])
        {
            case UNLABELED: wos << L"  ?"; break;
            case UNMATCHED: wos << L"  #"; break;
            default: wos << setw(3) << m_columnLabels[j]; break;
        }
        wos << L" ";
    }
    wos << endl;

    wos << L"      ";
    for (size_t j = 0; j < n; j++)
        wos << (m_columnScanned[j] ? L"  *" : L"   ") << L" ";
    wos << endl;

    return wos.str();
}


wstring
PermutationAllDifferent::maximalMatching2String(size_t n)
{
    wostringstream wos;

    for (size_t i = 0; i < n; i++)
        for (size_t j = 0; j < n; j++)
            if (m_adjacencyMatrix[i][j] == MATCH)
                wos << m_variables[i]->id() << L"-"
                    << getIndex(*m_values[j]) << L" ";

    return wos.str();
}


wstring
PermutationAllDifferent::bipartiteGraph2String(size_t n)
{
    wostringstream wos;

    for (size_t i = 0; i < n; i++)
    {
        wos << i << L" -> ";
        for (size_t j = 0; j < n; j++)
            if (m_adjacencyMatrix[i][j] != NO_EDGE)
                wos << j << L" ";
        if (i != n - 1)
            wos << endl;
    }

    return wos.str();
}


size_t
PermutationAllDifferent::getIndex(const Value& value)
{
    size_t n = m_values.size();
    for (size_t i = 0; i < n; i++)
        if (value.equal(*m_values[i]))
            return i;

    m_values.push_back(&value);
    return n;
}


void
PermutationAllDifferent::buildBipartiteGraph(size_t n)
{
    // Create an empty adjacency matrix.
    // FIXME: Even if we do the getIndex() part only once, we will
    // still need to initialize m_adjacencyMatrix.
    m_adjacencyMatrix.clear();
    m_adjacencyMatrix.resize(n);
    for (size_t i = 0; i < n; i++)
        m_adjacencyMatrix[i].resize(n, NO_EDGE);

    // FIXME: Shouldn't the "getIndex()" part be done only once?
    // Nothing really changes after that, we may have fewer or more
    // values, but always the same number of *distinct* values,
    // otherwise the constraint is insoluble!
    variable_iterator vi = beginVariables();
    variable_iterator vie = endVariables();
    for (size_t i = 0; vi != vie; ++vi, ++i)
    {
        Variable& variable = **vi;
        m_variables.push_back(&variable);

        // The domains of each variable contains pointers to Value
        // objects, and even though the Value objects must ultimately
        // point to the same value (it wouldn't make sense to apply an
        // All-Different constraint otherwise), the pointers are
        // different.  For each variable, we need a one-to-one mapping
        // from each one of its domain's Value pointers to an array of
        // integer that will be what this all-different constraint
        // will use as the values.
        Domain& domain = variable.domain();
        Domain::const_iterator di = domain.begin();
        Domain::const_iterator die = domain.end();
        for (; di != die; ++di)
        {
            const Value& value = **di;

            // Can we find a value equal to `value' in `m_values'?  If
            // yes, then its index in `m_values' will be used.  If no,
            // this value will be added to `m_values'.
            size_t j = getIndex(value);
            m_adjacencyMatrix[i][j] = EDGE;
        }
    }

    // Here, if m_values.size() != n, we know that the constraint will
    // fail.  However, for CBJ to work, we need to know one of the
    // variables whose domain will be wiped out, and so we have to go
    // through with the whole thing so that we can call
    // filter.recordFailure() with that variable as an argument.
    // Maybe there is a way in which I can easily compute that
    // variable, I just haven't thought much about it.

    // Note that if m_values.size() > n then this is not a permutation
    // constraint and we should abort because free path analysis
    // hasn't been implemented yet.
    if (m_values.size() > n)
    {
        ILOG(Error, L"Non-permutation all-different constraint detected!");
        ILOG(Error, L"Free path analysis not implemented yet... :-(");
        abort();
    }
}


void
PermutationAllDifferent::clearBipartiteGraph()
{
    m_adjacencyMatrix.clear();
    m_values.clear();
    m_variables.clear();
}


void
PermutationAllDifferent::initMaximalMatching(size_t n)
{
    if (m_rowScanned.empty())
    {
        m_rowScanned.resize(n);
        m_columnScanned.resize(n);
        m_rowLabels.resize(n, UNLABELED);
        m_columnLabels.resize(n, UNLABELED);
        return;
    }

    for (size_t k = 0; k < n; k++)
    {
        m_rowScanned[k] = false;
        m_columnScanned[k] = false;
        m_rowLabels[k] = UNLABELED;
        m_columnLabels[k] = UNLABELED;
    }
}


void
PermutationAllDifferent::doneMaximalMatching()
{
    m_rowScanned.clear();
    m_columnScanned.clear();
    m_rowLabels.clear();
    m_columnLabels.clear();
}


void
PermutationAllDifferent::flip(size_t n, size_t i)
{
    while (true)
    {
        // This may as well be assert(m_rowLabels[i] >= 0).
        assert((m_rowLabels[i] != UNMATCHED) &&
               (m_rowLabels[i] != UNLABELED));

        size_t c = m_rowLabels[i];
        assert(m_adjacencyMatrix[i][c] == EDGE);
        m_adjacencyMatrix[i][c] = MATCH;

        int r = m_columnLabels[c];
        if (r == UNMATCHED)
        {
            initMaximalMatching(n);
            return;
        }

        assert(m_adjacencyMatrix[r][c] == MATCH);
        m_adjacencyMatrix[r][c] = EDGE;
        i = r;
    }
}


bool
PermutationAllDifferent::verifyMaximalMatching(size_t n)
{
    vector<int> rowMatchCounts(n, 0);
    vector<int> columnMatchCounts(n, 0);

    for (size_t i = 0; i < n; i++)
        for (size_t j = 0; j < n; j++)
        {
            bool isMatch = (m_adjacencyMatrix[i][j] == MATCH);
            int x = isMatch ? 1 : 0;
            rowMatchCounts[i] += x;
            columnMatchCounts[j] += x;
        }

    for (size_t i = 0; i < n; i++)
        if (rowMatchCounts[i] > 1)
            return false;

    for (size_t j = 0; j < n; j++)
        if (columnMatchCounts[j] > 1)
            return false;

    return true;
}


void
PermutationAllDifferent::computeGreedyMatching(size_t n, size_t limit)
{
    // This is an optimization which helps avoiding some of the more
    // elaborate labeling/filtering work in computeMaximalMatching().
    hash_set<int> taken;

    size_t k = 0;
    for (size_t i = 0; i < n; i++)
        for (size_t j = 0; j < n; j++)
            if ((m_adjacencyMatrix[i][j] == EDGE) &&
                (taken.find(j) == taken.end()))
            {
                if (++k > limit)
                    goto end;
                taken.insert(j);
                m_adjacencyMatrix[i][j] = MATCH;
                break;
            }
  end: ;
    ILOG(Debug,
         L"Initial matching: " << maximalMatching2String(n) <<
         L"(size " << taken.size() << L"/" << limit << L")");
}


/*
  Maximal Bipartite Matching Algorithm

  This has been copied with small changes from:
  http://planetmath.org/encyclopedia/MaximalBipartiteMatchingAlgorithm.html

  I've made a number of changes to the text, with the aim of bringing
  the text closer to the way the code is written:

  The maximal bipartite matching algorithm is similar some ways to the
  Ford-Fulkerson algorithm for network flow.  This is not a
  coincidence; network flows and matchings are closely related.  This
  algorithm, however, avoids some of the overhead associated with
  finding network flow.

  The basic idea behind this algorithm is as follows:

    1. Start with some (not necessarily maximal) matching M.

    2. Find a path that alternates with an edge e1 not in M, followed
       by an edge e2 in M, and so on, ending with some edge eN not in
       M.

    3. For each edge e in the path, add e to M if e not in M or remove
       e from M if e in M.  Note that this must increase |M| by 1.

    4. Repeat until we can no longer augment the matching in this
       manner.

  The algorithm employs a clever labeling trick to find these paths and
  to ensure that the set of edges chosen remains a valid matching.

  The algorithm as described here uses the matrix form of a bipartite
  graph.  Translating the matching from a matrix to a graph is
  straightforward.

  There are two phases to this algorithm: labeling and flipping.


  Labeling

  We begin with a matrix with R rows and C columns containing
  NO_EDGEes, EDGEes, and MATCHes, where a MATCH indicates an edge in
  the matching and a 1 indicates an edge not in the matching.  Number
  the columns 0..C-1 and number the rows 0..R-1.

  Start by labeling each column that contains no MATCHes with the
  symbol UNMATCHED.

  Now we scan the columns.  Scan each column j that has been labeled
  but not scanned.  Find each EDGE in column j that is in an unlabeled
  row; label this row j.  Mark column j as scanned.

  Next, we scan the rows. Scan each row i that has been labeled but
  not scanned.  Find the first MATCH in row i.  Label the column in
  which it appears i, and mark row i as scanned.  If there is no MATCH
  in row i, proceed to the flipping phase.  [My note: flipping will
  cause the row scanning to be interrupted.]

  Otherwise, go back to column scanning.  Continue scanning and
  labeling until there are no labeled, unscanned rows or columns; at
  that point, the set of MATCHes is a maximal matching.


  Flipping

  We enter the flip phase when we scan some row i that contains no
  MATCH.  This row must have some label c, and in column c, row i of
  the matrix, there must be an EDGE; change this to a MATCH.

  Now consider column c; it has some label r.  If r is UNMATCHED,
  clear all the labels and mark all rows and columns unscanned, and
  begin the labeling phase again.  Otherwise, change the MATCH at
  column c, row r to an EDGE.

  Move on to row r and scan this row. [My note: flipping is a loop, so
  I took the last sentence to mean "i=r and restart the flipping".


  Notes

  The algorithm must begin with some matching; we may begin with the
  empty set (or a single edge), since that is always a matching.
  However, each iteration through the process increases the size of
  the matching by exactly one.  Therefore, we can make a simple
  optimization by starting with a larger matching.  A naive greedy
  algorithm can quickly choose a valid matching that is usually close
  to the size of the maximal matching; we may initalize our matrix
  with that matching to give the procedure a head start.

 */
void
PermutationAllDifferent::computeMaximalMatching(size_t n, size_t greedLimit)
{
    initMaximalMatching(n);

    computeGreedyMatching(n, greedLimit);

  restart:
    // Label each column that contains no MATCHes with UNMATCHED.
    for (size_t j = 0; j < n; j++)
    {
        size_t i;
        for (i = 0; i < n; i++)
            if (m_adjacencyMatrix[i][j] == MATCH)
                break;
        if (i == n)
            m_columnLabels[j] = UNMATCHED;
    }

    bool keepGoing;

    do
    {
        // Remains `false' if there are no more labeled but unscanned
        // rows or columns.
        keepGoing = false;

        // Scan each column that has been labeled but not scanned.
        // Find each EDGE in column j that is in an unlabeled row and
        // label the row j.  Mark column j as scanned.
        for (size_t j = 0; j < n; j++)
            if (!m_columnScanned[j] && (m_columnLabels[j] != UNLABELED))
            {
                for (size_t i = 0; i < n; i++)
                    if ((m_adjacencyMatrix[i][j] == EDGE) &&
                        (m_rowLabels[i] == UNLABELED))
                        m_rowLabels[i] = j;
                m_columnScanned[j] = true;
                keepGoing = true;
            }

        // Scan each row i that has been labeled but not scanned.
        // Find the first MATCH in row i.  Label the column in which
        // it appears as i and mark row i as scanned.  If there is no
        // MATCH in row i, flip.
        for (size_t i = 0; i < n; i++)
            if (!m_rowScanned[i] && (m_rowLabels[i] != UNLABELED))
            {
                size_t j;
                for (j = 0; j < n; j++)
                    if (m_adjacencyMatrix[i][j] == MATCH)
                    {
                        m_columnLabels[j] = i;
                        m_rowScanned[i] = true;
                        break;
                    }

                if (j == n)
                {
                    flip(n, i);
                    goto restart;
                }

                keepGoing = true;
            }
    }
    while (keepGoing);

    ILOG(Debug, L"Maximum matching: " << maximalMatching2String(n));

    if (!verifyMaximalMatching(n))
    {
        ILOG(Error, L"Invalid maximum matching!");
        abort();
    }

    doneMaximalMatching();
}


void
PermutationAllDifferent::visitNode(int v, size_t n)
{
    m_timeStamps[v] = m_counter++;
    m_visited[v] = true;
    m_roots[v] = v;
    m_inComponent[v] = false;
    m_stack.push_back(v);

    bool type = size_t(v) < n;
    int i = type ? v : v - n;

    int w;
    for (size_t j = 0; j < n; j++)
    {
        // FIXME: This shouldn't matter when the number of variables
        // is the same as the cardinality of the reunion of the values
        // in their domains, but the direction of the edges might be
        // important when that's not the case.
        bool neighbor = type ?
            (m_adjacencyMatrix[i][j] == MATCH) :
            (m_adjacencyMatrix[j][i] == EDGE);
        if (neighbor)
        {
            w = type ? j + n : j;
            if (!m_visited[w])
                visitNode(w, n);
            if (!m_inComponent[w])
                if (m_timeStamps[m_roots[w]] < m_timeStamps[m_roots[v]])
                    m_roots[v] = m_roots[w];
        }
    }

    if (m_roots[v] == v)
    {
        m_sccs.resize(m_sccs.size() + 1);
        hash_set<int>& scc = m_sccs.back();
#ifndef NDEBUG
        wostringstream wos;
#endif
        do
        {
            w = m_stack.back();
            m_stack.pop_back();
            m_inComponent[w] = true;
            scc.insert(w);
#ifndef NDEBUG
            wos << ((size_t(w) < n) ? L"x" : L"v") << w % n << L" ";
#endif
        }
        while (w != v);

#ifndef NDEBUG
        wstring s(wos.str());
        ILOG(Debug, L"Strongly connected components: " << s);
#endif
    }
}


wstring
PermutationAllDifferent::stronglyConnectedComponents2String(size_t n)
{
    wostringstream wos;

    for (size_t i = 0; i < n; i++)
        wos << m_roots[i] << L" ";
    wos << endl;
    for (size_t j = 0; j < n; j++)
        wos << m_roots[n + j] << L" ";
    wos << endl;

    return wos.str();
}


void
PermutationAllDifferent::computeStronglyConnectedComponents(size_t n)
{
    size_t n2 = n * 2;

    m_visited.resize(n2, false);
    m_timeStamps.resize(n2, 0);
    m_roots.resize(n2, -1);
    m_inComponent.resize(n2, false);
    m_stack.clear();
    m_sccs.clear();
    m_counter = 0;

    for (size_t i = 0; i < n2; i++)
        if (!m_visited[i])
            visitNode(i, n);

    assert(m_stack.empty());
    m_stack.clear();
    m_inComponent.clear();
    m_roots.clear();
    m_timeStamps.clear();
    m_visited.clear();
}


bool
PermutationAllDifferent::removeCrossComponentEdges(
    Filter& filter,
    size_t n,
    Changes& effects)
{
    Domain diffs;

    // Remove the edges that do not belong to any connected component.
    for (size_t i = 0; i < n; i++)
    {
        Variable& variable = *m_variables[i];
        Domain& domain = variable.domain();
        assert(diffs.empty());

        for (size_t j = 0; j < n; j++)
            if (m_adjacencyMatrix[i][j] == EDGE)
            {
                size_t c, sccs = m_sccs.size();
                for (c = 0; c < sccs; c++)
                {
                    hash_set<int> scc = m_sccs[c];
                    // If both i & j are in the same strongly
                    // connected component, keep the edge.
                    if (scc.find(i) != scc.end() &&
                        scc.find(j + n) != scc.end())
                        break;
                }

                if (c == sccs)
                {
                    // Remove this edge.
                    ILOG(Debug, L"Removing " << i << L"-" << j);

                    if (size_eq(domain, 1))
                    {
                        domain.splice(domain.end(), diffs);
                        if (&filter)
                            filter.recordFailure(variable, *this);
                        return false;
                    }

                    // Find in `domain' the value that is equal to
                    // m_values[j] and remove it.
                    Domain::iterator i = domain.begin();
                    Domain::iterator e = domain.end();
                    const Value& reference = *m_values[j];
                    for (Domain::iterator next; i != e; i = next)
                    {
                        next = i; ++next;
                        if ((*i)->equal(reference))
                        {
                            diffs.splice(diffs.end(), domain, i);
                            break;
                        }
                    }
                }
            }

        if (!diffs.empty())
        {
            if (&filter)
                filter.recordDomainChange(variable, *this);
            recordRemovalInPropagate(variable, diffs, effects);
            variable.addDiffs(diffs);
            assert(diffs.empty());
        }
    }

    m_sccs.clear();
    return true;
}


bool
PermutationAllDifferent::check() const
{
    assert(!isOpen());

    variable_iterator i = beginVariables();
    variable_iterator e = endVariables();
    for (; i != e; ++i)
    {
        Variable& variable0 = **i;
        Domain& domain0 = variable0.domain();
        Value& value0 = *domain0.front();
        assert(size_eq(domain0, 1));

        variable_iterator j = i;
        for (++j; j != e; ++j)
        {
            Variable& variable1 = **j;
            Domain& domain1 = variable1.domain();
            Value& value1 = *domain1.front();
            assert(size_eq(domain1, 1));

            if (value0.equal(value1))
                return false;
        }
    }

    return true;
}


bool
PermutationAllDifferent::isGAC()
{
    if (isEmpty())
        return true;

    saveState();

    // FIXME: We should really check GAC here with a different
    // algorithm, one that doesn't rely on the same code.  We need an
    // alternative way to validate its correctness.  Moreover, calling
    // propagate() here prevents us from being able to assert(isGAC())
    // in propagate(), as it would cause an infinite recursion.
    Changes effects;
    bool success =
        propagate(*static_cast<Filter*>(0), Changes(), effects) &&
        effects.empty();

    // We don't want these calls to propagate() counted!
    m_propagations--;
    if (!success)
        m_propagationFailures--;

    restoreState();
    return success;
}


bool
PermutationAllDifferent::establishConsistency(
    Filter& filter,
    Changes& effects)
{
    ILOG(Debug, "Establishing consistency on:" << endl << *this);
    return propagate(filter, Changes(), effects);
}



bool
PermutationAllDifferent::propagate(
    Filter& filter,
    const Changes& /*changes*/,
    Changes& effects)
{
    ILOG(Debug, L"PermutationAllDifferent::propagate()");

    assert(!isOpen());
    m_propagations++;

    // `changes' can be empty when called from `establishConsistency()'.
    // assert(!changes.empty());

    size_t n = variables();

    buildBipartiteGraph(n);
    ILOG(Debug, bipartiteGraph2String(n));
    computeMaximalMatching(n, n);
    computeStronglyConnectedComponents(n);
    bool success = removeCrossComponentEdges(filter, n, effects);
    clearBipartiteGraph();

#ifndef NDEBUG
    Changes::const_iterator mvi = effects.begin();
    Changes::const_iterator mvie = effects.end();
    for (; mvi != mvie; ++mvi)
        ILOG(Debug, *((*mvi).first) << L" Removed: " << *((*mvi).second));
#endif

    ILOG(Debug, L"PermutationAllDifferent::propagate(): " <<
         (success ? L"succeeded" : L"failed"));

    if (!success)
        m_propagationFailures++;
#if 0
    // Infinite recursion as isGAC() uses propagate().
    else
        assert(isGAC());
#endif

    return success;
}


CSP_NAMESPACE_END(constraints);
CSP_NAMESPACE_END(csp);
