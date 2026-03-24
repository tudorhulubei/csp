// Conflicts.h -- The `minimum/maximum conflicts' value ordering
// heuristic interface.

/*
 * Copyright (C) 1998,2003,2004 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Conflicts.h,v 1.10 2006/05/06 20:57:23 tudor Exp $

#ifndef _CSP_HEURISTICS_VALUE_Conflicts_H
#define _CSP_HEURISTICS_VALUE_Conflicts_H


#include "../../caches/ConflictCounts.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(values);


/**
 * Function object checking whether or not the conflict count of a
 * value is smaller than the conflict count of another value.  A cache
 * is used, for efficiency.
 */
/// Functor for ConflictCount(Value0) < ConflictCount(Value1).
class ConflictCountLT :
    public StrictWeakValueOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param conflictCounts a cache of conflict counts.
     */
    ConflictCountLT(caches::ConflictCounts& conflictCounts) :
        m_conflictCounts(conflictCounts) {}

    /**
     * The actual comparison operator.
     *
     * @param value0 pointer to the first value.
     * @param value1 pointer to the second value.
     * @return `true' if value0 has fewer conflict counts than value1.
     */
    bool operator()(const Value* value0, const Value* value1)
    {
        return
            m_conflictCounts.conflictCount(*value0) <
            m_conflictCounts.conflictCount(*value1);
    }

  private:
    caches::ConflictCounts& m_conflictCounts;
};


/**
 * Function object checking whether or not the conflict count of a
 * value is greater than the conflict count of another value.  A cache
 * is used, for efficiency.
 */
/// Functor for ConflictCount(Value0) > ConflictCount(Value1).
class ConflictCountGT :
    public StrictWeakValueOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param conflictCounts a cache of conflict counts.
     */
    ConflictCountGT(caches::ConflictCounts& conflictCounts) :
        m_conflictCounts(conflictCounts) {}

    /**
     * The actual comparison operator.
     *
     * @param value0 pointer to the first value.
     * @param value1 pointer to the second value.
     * @return `true' if value0 has more conflict counts than value1.
     */
    bool operator()(const Value* value0, const Value* value1)
    {
        return
            m_conflictCounts.conflictCount(*value0) >
            m_conflictCounts.conflictCount(*value1);
    }

  private:
    caches::ConflictCounts& m_conflictCounts;
};


/**
 * Function object checking whether or not the conflict count of a
 * value is equal to the conflict count of another value.  A cache is
 * used, for efficiency.
 */
/// Functor for ConflictCount(Value0) == ConflictCount(Value1).
class ConflictCountEQ :
    public StrictWeakValueOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param conflictCounts a cache of conflict counts.
     */
    ConflictCountEQ(caches::ConflictCounts& conflictCounts) :
        m_conflictCounts(conflictCounts),
        m_previousValue0(0),
        m_previousValue1(0),
        m_previousConflictCount0(0),
        m_previousConflictCount1(0) {}

    /**
     * The actual comparison operator.
     *
     * @param value0 pointer to the first value.
     * @param value1 pointer to the second value.
     * @return `true' if the two values have the same conflict count.
     */
    bool operator()(const Value* value0, const Value* value1);

    /// Forget the values previously looked up in the cache.
    void reset()
    {
        m_previousValue0 = 0;
        m_previousValue1 = 0;
        m_previousConflictCount0 = 0;
        m_previousConflictCount1 = 0;
    }

  private:
    caches::ConflictCounts& m_conflictCounts;

    const Value* m_previousValue0;
    const Value* m_previousValue1;

    size_t m_previousConflictCount0;
    size_t m_previousConflictCount1;
};


/**
 * This value ordering heuristic returns the list of values with the
 * smallest/largest conflict count (such values are inconsistent with
 * the smallest/largest number of other values in the domains of other
 * variables).
 *
 * FIXME: This only works for binary constraints.
 */
/// Minimum/maximum conflict counts value ordering.
class CSP_API Conflicts :
    public ValueOrderingHeuristic
{
  public:
    /// Possible preferences.
    enum Preference
    {
        /// Prefer the smallest number of conflicts.
        Minimum,

        /// Prefer the biggest number of conflicts.
        Maximum
    };

    /**
     * Constructor.
     *
     * @param solver the solver using this heuristic.
     * @param intervals the depth intervals where the heuristic is
     * active; if no intervals are given, the heuristic is always
     * active.
     * @param quality the heuristic's quality, in the [0-1] range.
     * @param equivalence the heuristic's equivalence, in the [0-1] range.
     * @param preference `Minimum' if the value with the minimum
     * number of conflicts is to be preferred, `Maximum if the value
     * with the maximum number of conflicts is to be preferred.
     * @param dynamic `true' if the conflict counts in the remaining
     * subproblem are to be computed dynamically, `false' otherwise.
     * @param analysis flag turning the heuristic analysis code on/off.
     */
    Conflicts(
        Solver& solver,
        const vector<pair<double, double> >& intervals,
        double quality = 1,
        double equivalence = 0,
        Preference preference = Minimum,
        bool dynamic = false,
        bool analysis = false);

    /// Destructor.
    ~Conflicts();

    /**
     * Compute the conflict counts.  For the static heuristic, this
     * happens only once, here.
     *
     * @param uninstantiatedVariables the list of variables that have
     * not yet been instantiated in the solver.
     */
    virtual void init(const vlist_type& uninstantiatedVariables);

    /// Clean up the work done by `init()'.
    virtual void done();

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
     * Select the values with the smallest/largest conflict count.
     *
     * @param selectable the domain to select values from.
     * @param selected selected values should be moved here.
     * @param variable the variable for which the selection is done.
     */
    virtual void select(
        Domain& selectable,
        Domain& selected,
        Variable& variable);

    /**
     * Compare two values.
     *
     * @param value0 the first value.
     * @param value1 the second value.
     * @return `true' if value0 is strictly better than value1,
     * `false' otherwise.
     */
    virtual bool better(const Value& value0, const Value& value1);

    /**
     * Compare two values for equality.
     *
     * @param value0 the first value.
     * @param value1 the second value.
     * @return `true' if value0 is as good as value1, `false' otherwise.
     */
    virtual bool equal(const Value& value0, const Value& value1);

    /**
     * Sort the domain of the variable and place the result in a new
     * Domain object.
     */
    virtual void sort(
        Domain& original,
        Domain& sorted,
        Variable& variable);

    /**
     * Return the score of a value.  The score is a number based on
     * which the value's position is determined in
     * Solver::selectValue().  The better the value, the greater the
     * score should be.  Here the score is computed based on the
     * number of conflicts.
     *
     * @param variable the variable to which the value belongs.
     * @param value the value whose score is to be computed.
     * @return the value's score, as a floating point number.
     */
    virtual long double score(Variable& variable, const Value& value);

  private:
    /// Copy constructor.  Not supported.
    Conflicts(const Conflicts&);

    /// Assignment operator.  Not supported.
    Conflicts& operator=(const Conflicts&);

    /**
     * Compute the number of conflicts for the variables involved in a
     * constraint.
     *
     * @param constraint the constraint for which the number of
     * conflicts is to be computed.
     */
    void compute(const Constraint& c);

    /// The conflict selection preference.
    Preference m_preference;

    /**
     * `true' if the heuristic is to compute the conflict counts
     * dynamically, `false' otherwise.
     */
    bool m_dynamic;

    /// Cache of conflict counts for values.
    caches::ConflictCounts m_conflictCounts;

    /// Binary predicate determining which one of two values has a
    /// smaller conflict count.
    ConflictCountLT m_compareLT;

    /// Binary predicate determining which one of two values has a
    /// greater conflict count.
    ConflictCountGT m_compareGT;

    /// Binary predicate comparing two values for equal conflict
    /// counts.
    ConflictCountEQ m_compareEQ;
};


CSP_NAMESPACE_END(values);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);


#endif // _CSP_HEURISTICS_VALUE_Conflicts_H

// Local Variables:
// mode: C++
// End:
