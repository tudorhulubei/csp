// Branching.h -- The `maximum/minimum branching' value ordering
// heuristic interface.

/*
 * Copyright (C) 2004 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Branching.h,v 1.11 2006/05/06 20:57:23 tudor Exp $

#ifndef _CSP_HEURISTICS_VALUE_Branching_H
#define _CSP_HEURISTICS_VALUE_Branching_H


#include "../../caches/BranchingFactors.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(values);


/**
 * Function object checking whether or not the branching factor of a
 * value is smaller than the branching factor of another value.
 * A cache is used, for efficiency.
 */
/// Functor for BranchingFactor(Value0) < BranchingFactor(Value1).
class BranchingFactorLT :
    public StrictWeakValueOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param branchingFactors a cache of branching factors.
     */
    BranchingFactorLT(caches::BranchingFactors& branchingFactors) :
        m_branchingFactors(branchingFactors) {}

    /**
     * The actual comparison operator.
     *
     * @param value0 pointer to the first value.
     * @param value1 pointer to the second value.
     * @return `true' if value0 has a smaller branching factor than value1.
     */
    bool operator()(const Value* value0, const Value* value1)
    {
        return
            m_branchingFactors.branchingFactor(*value0) <
            m_branchingFactors.branchingFactor(*value1);
    }

  private:
    caches::BranchingFactors& m_branchingFactors;
};


/**
 * Function object checking whether or not the branching factor of a
 * value is greater than the branching factor of another value.
 * A cache is used, for efficiency.
 */
/// Functor for BranchingFactor(Value0) > BranchingFactor(Value1).
class BranchingFactorGT :
    public StrictWeakValueOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param branchingFactors a cache of branching factors.
     */
    BranchingFactorGT(caches::BranchingFactors& branchingFactors) :
        m_branchingFactors(branchingFactors) {}

    /**
     * The actual comparison operator.
     *
     * @param value0 pointer to the first value.
     * @param value1 pointer to the second value.
     * @return `true' if value0 has a greater branching factor than value1.
     */
    bool operator()(const Value* value0, const Value* value1)
    {
        return
            m_branchingFactors.branchingFactor(*value0) >
            m_branchingFactors.branchingFactor(*value1);
    }

  private:
    caches::BranchingFactors& m_branchingFactors;
};


/**
 * Function object checking whether or not the branching factor of a
 * value is equal to the branching factor of another value.
 * A cache is used, for efficiency.
 */
/// Functor for BranchingFactor(Value0) == BranchingFactor(Value1).
class BranchingFactorEQ :
    public StrictWeakValueOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param branchingFactors a cache of branching factors.
     */
    BranchingFactorEQ(caches::BranchingFactors& branchingFactors) :
        m_branchingFactors(branchingFactors),
        m_previousValue0(0),
        m_previousValue1(0),
        m_previousBranchingFactor0(0),
        m_previousBranchingFactor1(0) {}

    /**
     * The actual comparison operator.
     *
     * @param value0 pointer to the first value.
     * @param value1 pointer to the second value.
     * @return `true' if the two values have the same branching factor.
     */
    bool operator()(const Value* value0, const Value* value1);

    /// Forget the values previously looked up in the cache.
    void reset()
    {
        m_previousValue0 = 0;
        m_previousValue1 = 0;
        m_previousBranchingFactor0 = 0;
        m_previousBranchingFactor1 = 0;
    }

  private:
    caches::BranchingFactors& m_branchingFactors;

    const Value* m_previousValue0;
    const Value* m_previousValue1;

    size_t m_previousBranchingFactor0;
    size_t m_previousBranchingFactor1;
};


/**
 * This value ordering heuristic selects the value with the
 * maximum/minimum post-propagation branching factor.  This is similar
 * to heuristics::variables::Branching, see the comment there.
 */
/// Minimum/maximum post-propagation branching factor value ordering.
class CSP_API Branching :
    public ValueOrderingHeuristic
{
  public:
    /// Possible preferences.
    enum Preference
    {
        /// Prefer the smallest post-propagation branching factor.
        Minimum,

        /// Prefer the biggest post-propagation branching factor.
        Maximum
    };

    /**
     * Constructor.
     *
     * @param solver the solver using this heuristic.
     * @param intervals the depth intervals where the heuristic is active;
     * if no intervals are given, the heuristic is always active.
     * @param preference `Maximum' if the value with the maximum
     * post-propagation branching factor is to be preferred, `Minimum
     * if the value with the minimum number of post-propagation
     * branching factor is to be preferred.
     * @param quality the heuristic's quality, in the [0-1] range.
     * @param equivalence the heuristic's equivalence, in the [0-1] range.
     * @param analysis `true' if the heuristic is to be analyzed.
     */
    Branching(
        Solver& solver,
        const vector<pair<double, double> >& intervals,
        double quality = 1,
        double equivalence = 0,
        Preference preference = Maximum,
        bool analysis = false);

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
     * Select from the given domain the value that has
     * the maximum/minimum branching factor.
     *
     * @param selectable the domain to select values from.
     * @param selected the selected value will be moved here.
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
     * branching factor.
     *
     * @param variable the variable to which the value belongs.
     * @param value the value whose score is to be calculated.
     * @return the value's score, as a floating point number.
     */
    virtual long double score(Variable& variable, const Value& value);

  private:
    /// Copy constructor.  Not supported.
    Branching(const Branching&);

    /// Assignment operator.  Not supported.
    Branching& operator=(const Branching&);

    /// The branching preference.
    Preference m_preference;

    /// Cache of branching factors for values.
    caches::BranchingFactors m_branchingFactors;

    /// Binary predicate determining which one of two values has a
    /// smaller branching factor.
    BranchingFactorLT m_compareLT;

    /// Binary predicate determining which one of two values has a
    /// greater branching factor.
    BranchingFactorGT m_compareGT;

    /// Binary predicate comparing two values for equal branching
    /// factors.
    BranchingFactorEQ m_compareEQ;
};


CSP_NAMESPACE_END(values);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);


#endif // _CSP_HEURISTICS_VALUE_Branching_H

// Local Variables:
// mode: C++
// End:
