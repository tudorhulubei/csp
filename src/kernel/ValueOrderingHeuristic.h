// ValueOrderingHeuristic.h -- The interface to the base class of all
// the value ordering heuristics.

/*
 * Copyright (C) 1998,2004 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: ValueOrderingHeuristic.h,v 1.7 2006/05/06 20:57:24 tudor Exp $

#ifndef _CSP_KERNEL_ValueOrderingHeuristic_H
#define _CSP_KERNEL_ValueOrderingHeuristic_H


CSP_NAMESPACE_BEGIN(csp);


/**
 * Base class of all the function objects used in sorting values.
 */
/// Base class for function objects required in sorting values.
class StrictWeakValueOrdering
{
  public:
    /// Destructor.
    virtual ~StrictWeakValueOrdering() {}

    /**
     * The actual comparison operator.  Must be implemented in the
     * derived class.
     */
    virtual bool operator()(
        const Value* /* value0 */,
        const Value* /* value1 */) = 0;
};


/**
 * Wrapper around StrictWeakValueOrdering, used to compare two
 * variables in sortByQuality().
 */
/// Wrapper around StrictWeakValueOrdering.
class StrictWeakValueOrderingWrapper
{
  public:
    /**
     * Constructor.
     *
     * @param implementation the implementation object.
     */
    StrictWeakValueOrderingWrapper(
        StrictWeakValueOrdering& implementation) :
        m_implementation(implementation) {}

    /**
     * The operator performing the comparison.
     *
     * @param value0 the first value.
     * @param value1 the second value.
     * @return the result of the comparison performed by the
     * underlying implementation.
     */
    bool operator()(
        const Value* value0,
        const Value* value1)
    {
        return m_implementation(value0, value1);
    }

  private:
    StrictWeakValueOrdering& m_implementation;
};


/**
 * The base class of all the value ordering heuristics.
 */
/// Base class of all value orderings.
class CSP_API ValueOrderingHeuristic :
    public OrderingHeuristic
{
  public:
    /**
     * Constructor for various value ordering heuristics.
     *
     * @param name the name of the heuristic.
     * @param solver the solver using this heuristic.
     * @param intervals the depth intervals where the heuristic is active;
     * if no intervals are given, the heuristic is always active.
     * @param quality the heuristic's quality, in the [0-1] range.
     * @param equivalence the heuristic's equivalence, in the [0-1] range.
     * @param analysis flag turning the heuristic analysis code on/off.
     */
    ValueOrderingHeuristic(
        const wstring& name,
        Solver& solver,
        const vector<pair<double, double> >& intervals,
        double quality = 1,
        double equivalence = 0,
        bool analysis = false);

    virtual ~ValueOrderingHeuristic() {}

    /**
     * If any static computations or initializations are needed, they
     * should be done here.  Doing the static computations in the
     * constructor would limit the heuristic to working only on the
     * complete `Problem'.  Doing it here allows the heuristic to be
     * reused.
     *
     * @param uninstantiatedVariables the list of variables that
     * have not yet been instantiated in the solver.
     */
    virtual void init(const vlist_type& uninstantiatedVariables);

    /// Clean up the work done by `init()'.
    virtual void done() {}

    /**
     * Let this value ordering heuristic know that a solution has been
     * found.
     *
     * @param solution the solution found.
     */
    void solutionFound(const Solution& solution);

    /**
     * Any dynamic initializations required by the value selection
     * should be performed here.
     *
     * @param variable the variable for which the selection is done.
     * @param selectable the domain to select values from.
     */
    virtual void dynamicInit(Variable& variable, Domain& selectable);

    /**
     * Any dynamic clean up of the data structures required by the
     * value selection should be performed here.
     *
     * @param variable the variable for which the selection is done.
     */
    virtual void dynamicDone(Variable& variable);

    /**
     * Each value ordering heuristic object should implement this
     * method which is supposed to get a domain of values and return
     * another domain containing only the "preferred" values among
     * those in the original domain.  This method should NEVER return
     * an empty list.  The selected values are removed from the
     * original domain.  If the library's `g_predictable' flag is
     * turned on, this function should expect the original domain to
     * be sorted by ID and should preserve that upon return.  The list
     * of selected values should also be returned sorted if
     * `g_predictable' is on.  Note that when this function is called,
     * the domain of `variable' is empty.
     *
     * @param selectable the domain to select values from.
     * @param selected the selected values should be moved here.
     * @param variable the variable for which the selection is done.
     */
    virtual void select(
        Domain& selectable,
        Domain& selected,
        Variable& variable) = 0;

    /**
     * Compare two values.  FIXME: The default implementation of this function
     * simply aborts.  Normally, this function should be pure virtual, but not
     * all value ordering heuristics implement the quality based selection
     * mechanism yet.
     *
     * @param value0 the first value.
     * @param value1 the second value.
     * @return `true' if value0 is strictly better than value1,
     * `false' otherwise.
     */
    virtual bool better(const Value& value0, const Value& value1) /*= 0*/;

    /**
     * Compare two values for equality.  FIXME: The default implementation
     * of this function simply aborts.  Normally, this function should be
     * pure virtual, but not all value ordering heuristics implement the
     * quality based selection mechanism yet.
     *
     * @param value0 the first value.
     * @param value1 the second value.
     * @return `true' if value0 is as good as value1, `false' otherwise.
     */
    virtual bool equal(const Value& value0, const Value& value1) /*= 0*/;

    /**
     * Compute a sorted copy of a domain of a variable.  Values are sorted
     * based on how good the heuristic considers them to be.  FIXME: This
     * function's default implementation simply aborts.
     * Normally, this function should be pure virtual, but not all value
     * ordering heuristics implement the quality based selection mechanism yet.
     *
     * @param original the values in the domain of a variable.
     * @param sorted the sorted values should be put here.
     * @param variable the variable whose domain we want to sort.
     */
    virtual void sort(
        Domain& original,
        Domain& sorted,
        Variable& variable) /*= 0*/;

    /**
     * Return the score of a value.  The score is a number based on
     * which the value's position is determined.  The better the
     * value, the greater the score should be.
     *
     * @param variable the variable to which the value belongs.
     * @param value the value whose score is to be calculated.
     * @return the value's score, as a floating point number.
     */
    virtual long double score(Variable& variable, const Value& value) = 0;

    /**
     * Set the distance to be used by the next call to selectByDistance().
     * If set to 0, heuristics will not use distance-based selection.
     */
    void setDistance(size_t distance) { m_distance = distance; }

    /// Return `true' if the analysis flag is turned on.
    bool analysisFlag() const { return m_analysis; }

    /**
     * Print information about the heuristic at the given stream.
     *
     * @param wos the output stream to print to.
     */
    virtual wostream& print(wostream& wos) const;

    /**
     * Output operator.
     *
     * @param wos the stream to output to.
     * @param valueOrderingHeuristic the value ordering to print.
     * @return wos.
     */
    friend CSP_API wostream& operator<<(
        wostream& wos, const ValueOrderingHeuristic& valueOrderingHeuristic)
    {
        return valueOrderingHeuristic.print(wos);
    }

  protected:
    /**
     * Select the best values according to the current preference and
     * quality/equivalence setting.
     *
     * @param variable the variable to select values for.
     * @param selectable the list of variables to select from.
     * @param selected selected variables should be moved here.
     * @param better the functor used to determine if an element
     * should precede another one.
     * @param equal the functor used to determine if two elements
     * are equal.
     */
    void advancedSelect(
        const Variable& variable,
        Domain& selectable,
        Domain& selected,
        StrictWeakValueOrdering& better,
        StrictWeakValueOrdering& equal);

    /**
     * Select the best values according to the current preference and
     * distance setting.  Values are sorted according to the heuristic's
     * preferrence, then the one at index `m_distance' is chosen.
     *
     * @param variable the variable to select values for.
     * @param selectable the list of variables to select from.
     * @param selected selected variables should be moved here.
     * @param better the functor used to determine if an element
     * should precede another one.
     */
    void selectByDistance(
        const Variable& variable,
        Domain& selectable,
        Domain& selected,
        StrictWeakValueOrdering& better);

    /**
     * Compute a sorted copy of a domain of a variable.  Values are sorted
     * based on how good the heuristic considers them to be.
     *
     * @param original the values in the domain of a variable.
     * @param sorted the sorted values should be put here.
     * @param variable the variable whose domain we want to sort.
     * @param better the functor used to determine if an element
     * should precede another one.
     * @param equal the functor used to determine if two elements
     * are equal.
     */
    void sort(
        Domain& original,
        Domain& sorted,
        Variable& variable,
        StrictWeakValueOrdering& better,
        StrictWeakValueOrdering& equal);

    /**
     * Return the distance between the first preferred value and the
     * first preferred one that is perfect.
     *
     * @param preferred the set of preferred values.
     * @param perfect the set of perfect values.
     * @return the distance between the first preferred value and the
     * first preferred one that is perfect.
     */
    int distance(
        vector<Value*>& preferred,
        hash_set<const Value*>& perfect) const;

    /**
     * Print the index of each perfect value in the domain.
     *
     * @param preferred the values from which the selection is to be
     * made, sorted according to the heuristic's preference.
     * @param perfect the set of values whose selection would lead
     * to a solution.
     */
    void printPerfectPositions(
        vector<Value*>& preferred,
        hash_set<const Value*>& perfect) const;

    /**
     * `true' if the heuristic's quality is to be analyzed.
     * Requires preloading of all known problem solutions.
     * See Solver::getPerfectValues() & Problem::add(Solution&).
     */
    bool m_analysis;

    /// The distance to be used in selectByDistance().
    size_t m_distance;

  protected:
    /// Generate a string with the scores of all the values.
    wostringstream& printScores(
        wostringstream& wos,
        Variable& variable,
        vector<Value*>& preferred);

  private:
    /// Copy constructor.  Not supported.
    ValueOrderingHeuristic(const ValueOrderingHeuristic&);

    /// Assignment operator.  Not supported.
    ValueOrderingHeuristic& operator=(const ValueOrderingHeuristic&);

    /**
     * Update the statistics.
     *
     * @param preferred a sorted vector containing the values selected
     * by the heuristic.
     * @param perfect a set of perfect values for the current
     * variable (i.e. values that would lead to a solution).
     */
    void updateStatistics(
        vector<Value*>& preferred,
        hash_set<const Value*>& perfect);

    /**
     * Perform the heuristic analysis.
     *
     * @param variable the current variable.
     * @param preferred a sorted vector containing the values selected
     * by the heuristic.
     * @return 0 if the value to be selected is a mistake, 1 if it is
     * perfect (leads to a solution), or -1 if we're inside a bad
     * subtree and what we select doesn't really matter.
     */
    int analyze(const Variable& variable, vector<Value*>& preferred);

    /**
     * Perform some sanity checks (debugging only).
     *
     * @param preferred a sorted vector containing the values selected
     * by the heuristic.
     * @param perfect a set of perfect values for the current
     * variable (i.e. values that would lead to a solution).
     */
    void sanityChecks(
        vector<Value*>& preferred,
        hash_set<const Value*>& perfect);

    /**
     * Get the set of variables that have been instantiated after the
     * ones in m_goodVariables.
     *
     * @param newlyInstantiatedVariables the container where the newly
     * instantiated variables are to be stored.
     */
    void getNewlyInstantiatedVariables(
        hash_set<const Variable*>& newlyInstantiatedVariables) const;

    /**
     * Return `true' if we're in a known subtree
     *
     * @param variables the list of variables making up the
     * nodes in that subtree.
     * @param values the values assigned to the given variables.
     * @return `true' if we're in that subtree, `false' otherwise.
     */
    bool inKnownSubtree(
        const hash_set<const Variable*>& variables,
        const hash_map<const Variable*, const Value*>& values) const;

    /**
     * Record the instantiated variables that led to the current
     * subtree (of which we know it does have solutions).
     *
     * @param goodSolutions the set of known good solutions to
     * this subtree known to have solutions.
     */
    void rememberGoodSubtree(shash_type& goodSolutions);

    /// Discard the current known good subtree.
    void forgetKnownGoodSubtree();

    /// Return `true' if we're in a subtree that is known to have
    /// solutions.
    bool inKnownGoodSubtree() const;

    /// Record the instantiated variables that led to the current
    /// subtree (of which we know it doesn't have any solutions).
    void rememberBadSubtree();

    /// Discard the current known bad subtree.
    void forgetKnownBadSubtree();

    /// Return `true' if we're in a known subtree w/o solutions.
    bool inKnownBadSubtree() const;

    /// Per-depth calls to the heuristic in subtrees with solutions.
    vector<ulonglong> m_usefulCalls;

    /// Per-depth calls to the heuristic in subtrees without solutions.
    vector<ulonglong> m_uselessCalls;

    /**
     * Per-depth heuristic average quality as a number between 0 and 1
     * reflecting the proximity of an ideal value (one that could lead
     * to a solution) from the first value suggested by the heuristic.
     */
    vector<double> m_averageQuality;

    /// Per-depth heuristic quality range.
    vector<pair<double, double> > m_qualityRange;

    /**
     * The current set of correctly assigned variables.  We keep
     * track of it so that we can avoid the expensive heuristic
     * analysis on our way down the tree.
     */
    hash_set<const Variable*> m_goodVariables;

    /// The values assigned to the good variables.
    hash_map<const Variable*, const Value*> m_goodValues;

    /// The list of solutions possible given the assignments specified
    /// by m_goodVariables and m_goodValues.
    shash_type m_goodSolutions;

    /**
     * The current set of incorrectly assigned variables.  We keep
     * track of it so that we can avoid the expensive heuristic
     * analysis when we know we're in a search tree that doesn't have
     * solutions.
     */
    hash_set<const Variable*> m_badVariables;

    /// The values assigned to the bad variables.
    hash_map<const Variable*, const Value*> m_badValues;

    /// The list of variables that are currently instantiated.
    /// We keep it as a member to avoid passing it around everywhere.
    hash_set<const Variable*> m_instantiatedVariables;

    /// The number of the mistakes detected in the analysis.
    int m_mistakeCount;

    /// The variable for which the previous selection has been analyzed.
    const Variable* m_previousVariable;
};


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_ValueOrderingHeuristic_H

// Local Variables:
// mode: C++
// End:
