// Lexical.h -- The `lexical' value ordering heuristic interface.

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

// $Id: Lexical.h,v 1.22 2006/05/06 20:57:23 tudor Exp $

#ifndef _CSP_HEURISTICS_VALUE_Lexical_H
#define _CSP_HEURISTICS_VALUE_Lexical_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(values);


/**
 * Function object checking whether or not a value has an id that is
 * smaller than another value's id.
 */
/// Functor for Id(Value0) < Id(Value1).
class LexicalIndexLT :
    public StrictWeakValueOrdering
{
  public:
    /// Constructor.
    LexicalIndexLT() {}

    /**
     * The actual comparison operator.
     *
     * @param value0 pointer to the first value.
     * @param value1 pointer to the second value.
     * @return `true' if value0 has an id that is smaller than value1's id.
     */
    bool operator()(const Value* value0, const Value* value1)
    {
        return value0->id() < value1->id();
    }
};


/**
 * Function object checking whether or not a value has an id that is
 * greater than another value's id.
 */
/// Functor for Id(Value0) > Id(Value1).
class LexicalIndexGT :
    public StrictWeakValueOrdering
{
  public:
    /// Constructor.
    LexicalIndexGT() {}

    /**
     * The actual comparison operator.
     *
     * @param value0 pointer to the first value.
     * @param value1 pointer to the second value.
     * @return `true' if value0 has an id that is greater than value1's id.
     */
    bool operator()(const Value* value0, const Value* value1)
    {
        return value0->id() > value1->id();
    }
};


/**
 * Function object checking whether or not a value has an id that is
 * equal to another value's id.
 */
/// Functor for Id(Value0) == Id(Value1).
class LexicalIndexEQ :
    public StrictWeakValueOrdering
{
  public:
    /// Constructor.
    LexicalIndexEQ() {}

    /**
     * The actual comparison operator.
     *
     * @param value0 pointer to the first value.
     * @param value1 pointer to the second value.
     * @return `true' if the two values have the same id.
     */
    bool operator()(const Value* value0, const Value* value1)
    {
        return value0->id() == value1->id();
    }
};


/**
 * This value ordering heuristic selects the value with
 * the smallest id.
 */
/// Lexicographical value ordering.
class CSP_API Lexical :
    public ValueOrderingHeuristic
{
  public:
    /**
     * Constructor.
     *
     * @param solver the solver using this heuristic.
     * @param intervals the depth intervals where the heuristic is active;
     * if no intervals are given, the heuristic is always active.
     * @param quality the heuristic's quality, in the [0-1] range.
     * @param equivalence the heuristic's equivalence, in the [0-1] range.
     * @param analysis `true' if the heuristic is to be analyzed.
     */
    Lexical(
        Solver& solver,
        const vector<pair<double, double> >& intervals,
        double quality = 1,
        double equivalence = 0,
        bool analysis = false);

    /**
     * Select from the given domain the value that has
     * the smallest id.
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
     * lexical index.
     *
     * @param variable the variable to which the value belongs.
     * @param value the value whose score is to be calculated.
     * @return the value's score, as a floating point number.
     */
    virtual long double score(Variable& variable, const Value& value);

  private:
    /// Copy constructor.  Not supported.
    Lexical(const Lexical&);

    /// Assignment operator.  Not supported.
    Lexical& operator=(const Lexical&);

    /// Binary predicate determining which one of two values has a
    /// smaller lexical index.
    LexicalIndexLT m_compareLT;

    /// Binary predicate determining which one of two values has a
    /// greater lexical index.
    LexicalIndexGT m_compareGT;

    /// Binary predicate comparing two values for equal lexical indexes.
    LexicalIndexEQ m_compareEQ;
};


CSP_NAMESPACE_END(values);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);


#endif // _CSP_HEURISTICS_VALUE_Lexical_H

// Local Variables:
// mode: C++
// End:
