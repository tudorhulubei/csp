// Random.h -- The `random' value ordering heuristic interface.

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

// $Id: Random.h,v 1.26 2006/05/17 22:03:49 tudor Exp $

#ifndef _CSP_HEURISTICS_VALUE_Random_H
#define _CSP_HEURISTICS_VALUE_Random_H


#include "../../caches/RandomIndexes.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(values);


/**
 * Function object checking whether or not a value has been assigned a
 * random index that is smaller than another value's random index.
 */
/// Functor for RandomIndex(Value0) < RandomIndex(Value1).
class RandomIndexLT :
    public StrictWeakValueOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param randomIndexes a cache of random indexes.
     */
    RandomIndexLT(caches::RandomIndexes& randomIndexes) :
        m_randomIndexes(randomIndexes) {}

    /**
     * The actual comparison operator.
     *
     * @param value0 pointer to the first value.
     * @param value1 pointer to the second value.
     * @return `true' if value0 has been assigned a smaller random index
     * than value1.
     */
    bool operator()(const Value* value0, const Value* value1)
    {
        return
            m_randomIndexes.randomIndex(*value0) <
            m_randomIndexes.randomIndex(*value1);
    }

  private:
    caches::RandomIndexes& m_randomIndexes;
};


/**
 * Function object checking whether or not a value has been assigned a
 * random index that is greater than another value's random index.
 */
/// Functor for RandomIndex(Value0) > RandomIndex(Value1).
class RandomIndexGT :
    public StrictWeakValueOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param randomIndexes a cache of random indexes.
     */
    RandomIndexGT(caches::RandomIndexes& randomIndexes) :
        m_randomIndexes(randomIndexes) {}

    /**
     * The actual comparison operator.
     *
     * @param value0 pointer to the first value.
     * @param value1 pointer to the second value.
     * @return `true' if value0 has been assigned a greater random index
     * than value1.
     */
    bool operator()(const Value* value0, const Value* value1)
    {
        return
            m_randomIndexes.randomIndex(*value0) >
            m_randomIndexes.randomIndex(*value1);
    }

  private:
    caches::RandomIndexes& m_randomIndexes;
};


/**
 * Function object checking whether or not a value has been assigned a
 * random index that is equal to another value's random index.
 */
/// Functor for RandomIndex(Value0) == RandomIndex(Value1).
class RandomIndexEQ :
    public StrictWeakValueOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param randomIndexes a cache of random indexes.
     */
    RandomIndexEQ(caches::RandomIndexes& randomIndexes) :
        m_randomIndexes(randomIndexes),
        m_previousValue0(0),
        m_previousValue1(0),
        m_previousRandomIndex0(0),
        m_previousRandomIndex1(0) {}

    /**
     * The actual comparison operator.
     *
     * @param value0 pointer to the first value.
     * @param value1 pointer to the second value.
     * @return `true' if the two values have the same random index.
     */
    bool operator()(const Value* value0, const Value* value1);

    /// Forget the values previously looked up in the cache.
    void reset()
    {
        m_previousValue0 = 0;
        m_previousValue1 = 0;
        m_previousRandomIndex0 = 0;
        m_previousRandomIndex1 = 0;
    }

  private:
    caches::RandomIndexes& m_randomIndexes;

    const Value* m_previousValue0;
    const Value* m_previousValue1;

    size_t m_previousRandomIndex0;
    size_t m_previousRandomIndex1;
};


/**
 * This variable ordering heuristic selects a random value from a
 * variable's domain.
 */
/// Random value ordering.
class CSP_API Random :
    public ValueOrderingHeuristic
{
  public:
    /**
     * Constructor.
     *
     * @param solver the solver using this heuristic.
     * @param randomizer the randomizer to be used to generate
     * pseudo-random integers.
     * @param intervals the depth intervals where the heuristic is active;
     * if no intervals are given, the heuristic is always active.
     * @param quality the heuristic's quality, in the [0-1] range.
     * @param equivalence the heuristic's equivalence, in the [0-1] range.
     * @param analysis `true' if the heuristic is to be analyzed.
     */
    Random(
        Solver& solver,
        Randomizer& randomizer,
        const vector<pair<double, double> >& intervals,
        double quality = 1,
        double equivalence = 0,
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
     * Select a random value from a domain.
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
     * Sort the domain of the variable and place the result in a new Domain
     * object.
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
     * random index.
     *
     * @param variable the variable to which the value belongs.
     * @param value the value whose score is to be calculated.
     * @return the value's score, as a floating point number.
     */
    virtual long double score(Variable& variable, const Value& value);

  private:
    /// Copy constructor.  Not supported.
    Random(const Random&);

    /// Assignment operator.  Not supported.
    Random& operator=(const Random&);

    /// Binary predicate determining which one of two values has a
    /// smaller random index.
    RandomIndexLT m_compareLT;

    /// Binary predicate determining which one of two values has a
    /// greater random index.
    RandomIndexGT m_compareGT;

    /// Binary predicate comparing two values for equal random indexes.
    RandomIndexEQ m_compareEQ;

    /// The randomizer to be used to generate pseudo-random integers.
    Randomizer& m_randomizer;

    /// Cache of random indexes for values.
    caches::RandomIndexes m_randomIndexes;
};


CSP_NAMESPACE_END(values);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);


#endif // _CSP_HEURISTICS_VALUE_Random_H

// Local Variables:
// mode: C++
// End:
