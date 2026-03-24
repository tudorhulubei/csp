// Failure.h -- The `minimum/maximum failures' value ordering
// heuristic interface.

/*
 * Copyright (C) 2005 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Failures.h,v 1.8 2006/05/17 22:03:49 tudor Exp $

#ifndef _CSP_HEURISTICS_VALUE_Failures_H
#define _CSP_HEURISTICS_VALUE_Failures_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(values);


/**
 * Function object checking whether or not a value has a failure count
 * that is smaller than another value's failure count.
 */
/// Functor for FailureCount(Value0) < FailureCount(Value1).
class FailureCountLT :
    public StrictWeakValueOrdering
{
  public:
    /// Constructor.
    FailureCountLT() {}

    /**
     * The actual comparison operator.
     *
     * @param value0 pointer to the first value.
     * @param value1 pointer to the second value.
     * @return `true' if value0 has a smaller failure count than value1.
     */
    bool operator()(const Value* value0, const Value* value1)
    {
        return value0->failures() < value1->failures();
    }
};


/**
 * Function object checking whether or not a value has a failure count
 * that is greater than another value's failure count.
 */
/// Functor for FailureCount(Value0) > FailureCount(Value1).
class FailureCountGT :
    public StrictWeakValueOrdering
{
  public:
    /// Constructor.
    FailureCountGT() {}

    /**
     * The actual comparison operator.
     *
     * @param value0 pointer to the first value.
     * @param value1 pointer to the second value.
     * @return `true' if value0 has a greater failure count than value1.
     */
    bool operator()(const Value* value0, const Value* value1)
    {
        return value0->failures() > value1->failures();
    }
};


/**
 * Function object checking whether or not a value has a failure count
 * that is equal to another value's failure count.
 */
/// Functor for FailureCount(Value0) == FailureCount(Value1).
class FailureCountEQ :
    public StrictWeakValueOrdering
{
  public:
    /// Constructor.
    FailureCountEQ() {}

    /**
     * The actual comparison operator.
     *
     * @param value0 pointer to the first value.
     * @param value1 pointer to the second value.
     * @return `true' if value0 has the same failure count than value1.
     */
    bool operator()(const Value* value0, const Value* value1)
    {
        return value0->failures() == value1->failures();
    }
};


/**
 * This value ordering heuristic returns the list of values with the
 * smallest/largest number of failures (i.e. consistency enforcement
 * failures they have been involved in).
 *
 * FIXME: This only works for binary constraints.
 */
/// Minimum/maximum failure count value ordering.
class CSP_API Failures :
    public ValueOrderingHeuristic
{
  public:
    /// Possible preferences.
    enum Preference
    {
        /// Prefer the smallest number of failures.
        Minimum,

        /// Prefer the biggest number of failures.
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
     * number of failures is to be preferred, `Maximum if the value
     * with the maximum number of failures is to be preferred.
     * @param analysis flag turning the heuristic analysis code on/off.
     */
    Failures(
        Solver& solver,
        const vector<pair<double, double> >& intervals,
        double quality = 1,
        double equivalence = 0,
        Preference preference = Minimum,
        bool analysis = false);

    /**
     * Select the values with the smallest/largest number of failures.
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
     * number of failures.
     *
     * @param variable the variable to which the value belongs.
     * @param value the value whose score is to be calculated.
     * @return the value's score, as a floating point number.
     */
    virtual long double score(Variable& variable, const Value& value);

  private:
    /// Copy constructor.  Not supported.
    Failures(const Failures&);

    /// Assignment operator.  Not supported.
    Failures& operator=(const Failures&);

    /// The failure selection preference.
    Preference m_preference;

    /// Binary predicate determining which one of two values has a
    /// smaller failure count.
    FailureCountLT m_compareLT;

    /// Binary predicate determining which one of two values has a
    /// greater failure count.
    FailureCountGT m_compareGT;

    /// Binary predicate comparing two values for equal failure
    /// counts.
    FailureCountEQ m_compareEQ;
};


CSP_NAMESPACE_END(values);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);


#endif // _CSP_HEURISTICS_VALUE_Failures_H

// Local Variables:
// mode: C++
// End:
