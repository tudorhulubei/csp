// MinDomain.h -- The `maximum/minimum post-propagation minimum
// domain size' value ordering heuristic interface.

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

// $Id: MinDomain.h,v 1.10 2006/05/17 22:03:49 tudor Exp $

#ifndef _CSP_HEURISTICS_VALUE_MinDomain_H
#define _CSP_HEURISTICS_VALUE_MinDomain_H


#include "../../caches/MinDomainSizes.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(values);


/**
 * Function object checking whether or not a value has a
 * post-propagation minimum domain size that is smaller than another
 * value's post-propagation minimum domain size.
 */
/// Functor for MinDomain(Value0) < MinDomain(Value1).
class MinDomainSizeLT :
    public StrictWeakValueOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param minDomainSizes a cache of post-propagation minimum domain sizes.
     */
    MinDomainSizeLT(caches::MinDomainSizes& minDomainSizes) :
        m_minDomainSizes(minDomainSizes) {}

    /**
     * The actual comparison operator.
     *
     * @param value0 pointer to the first value.
     * @param value1 pointer to the second value.
     * @return `true' if value0 has a smaller post-propagation minimum
     * domain size than value1.
     */
    bool operator()(const Value* value0, const Value* value1)
    {
        return
            m_minDomainSizes.minDomainSize(*value0) <
            m_minDomainSizes.minDomainSize(*value1);
    }

  private:
    caches::MinDomainSizes& m_minDomainSizes;
};


/**
 * Function object checking whether or not a value has a
 * post-propagation minimum domain size that is greater than another
 * value's post-propagation minimum domain size.
 */
/// Functor for MaxDomain(Value0) > MaxDomain(Value1).
class MinDomainSizeGT :
    public StrictWeakValueOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param minDomainSizes a cache of post-propagation minimum domain sizes.
     */
    MinDomainSizeGT(caches::MinDomainSizes& minDomainSizes) :
        m_minDomainSizes(minDomainSizes) {}

    /**
     * The actual comparison operator.
     *
     * @param value0 pointer to the first value.
     * @param value1 pointer to the second value.
     * @return `true' if value0 has a greater post-propagation minimum
     * domain size than value1.
     */
    bool operator()(const Value* value0, const Value* value1)
    {
        return
            m_minDomainSizes.minDomainSize(*value0) >
            m_minDomainSizes.minDomainSize(*value1);
    }

  private:
    caches::MinDomainSizes& m_minDomainSizes;
};


/**
 * Function object checking whether or not a value has a
 * post-propagation minimum domain size that is equal to another
 * value's post-propagation minimum domain size.
 */
/// Functor for MinDomain(Value0) == MinDomain(Value1).
class MinDomainSizeEQ :
    public StrictWeakValueOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param minDomainSizes a cache of post-propagation minimum domain sizes.
     */
    MinDomainSizeEQ(caches::MinDomainSizes& minDomainSizes) :
        m_minDomainSizes(minDomainSizes),
        m_previousValue0(0),
        m_previousValue1(0),
        m_previousMinDomainSize0(0),
        m_previousMinDomainSize1(0) {}

    /**
     * The actual comparison operator.
     *
     * @param value0 pointer to the first value.
     * @param value1 pointer to the second value.
     * @return `true' if value0 has a the same post-propagation minimum
     * domain size as value1.
     */
    bool operator()(const Value* value0, const Value* value1);

    /// Forget the values previously looked up in the cache.
    void reset()
    {
        m_previousValue0 = 0;
        m_previousValue1 = 0;
        m_previousMinDomainSize0 = 0;
        m_previousMinDomainSize1 = 0;
    }

  private:
    caches::MinDomainSizes& m_minDomainSizes;

    const Value* m_previousValue0;
    const Value* m_previousValue1;

    size_t m_previousMinDomainSize0;
    size_t m_previousMinDomainSize1;
};


/**
 * This value ordering heuristic selects the value with the
 * minimum/maximum post-propagation minimum domain size.  This is
 * similar to heuristics::variables::Branching, see the comment
 * there.
 */
/// Minimum/Maximum post-propagation minimum-domain value ordering.
class CSP_API MinDomain :
    public ValueOrderingHeuristic
{
  public:
    /// Possible preferences.
    enum Preference
    {
        /// Prefer the smallest post-propagation minimum domain size.
        Minimum,

        /// Prefer the biggest post-propagation minimum domain size.
        Maximum
    };

    /**
     * Constructor.
     *
     * @param solver the solver using this heuristic.
     * @param intervals the depth intervals where the heuristic is active;
     * if no intervals are given, the heuristic is always active.
     * @param preference `Minimum' if the value with the smallest
     * post-propagation minimum domain size is to be preferred,
     * `Maximum if the value with the largest post-propagation minimum
     * domain size is to be preferred.
     * @param quality the heuristic's quality, in the [0-1] range.
     * @param equivalence the heuristic's equivalence, in the [0-1] range.
     * @param analysis `true' if the heuristic is to be analyzed.
     */
    MinDomain(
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
     * Select from the given domain the value that has the
     * minimum/maximum post-propagation minimum domain size.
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
     * post-propagation minimum domain size.
     *
     * @param variable the variable to which the value belongs.
     * @param value the value whose score is to be calculated.
     * @return the value's score, as a floating point number.
     */
    virtual long double score(Variable& variable, const Value& value);

  private:
    /// Copy constructor.  Not supported.
    MinDomain(const MinDomain&);

    /// Assignment operator.  Not supported.
    MinDomain& operator=(const MinDomain&);

    /// The post-propagation minimum domain size preference.
    Preference m_preference;

    /// Cache of post-propagation minimum domain sizes for values.
    caches::MinDomainSizes m_minDomainSizes;

    /// Binary predicate determining which one of two values has a
    /// smaller post-propagation minimum domain size.
    MinDomainSizeLT m_compareLT;

    /// Binary predicate determining which one of two values has a
    /// greater post-propagation minimum domain size.
    MinDomainSizeGT m_compareGT;

    /// Binary predicate comparing two values for equal
    /// post-propagation minimum domain size.
    MinDomainSizeEQ m_compareEQ;
};


CSP_NAMESPACE_END(values);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);


#endif // _CSP_HEURISTICS_VALUE_MinDomain_H

// Local Variables:
// mode: C++
// End:
