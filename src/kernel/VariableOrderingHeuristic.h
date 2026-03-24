// VariableOrderingHeuristic.h -- The interface to the base class of
// all the variable ordering heuristics.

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

// $Id: VariableOrderingHeuristic.h,v 1.8 2006/10/10 19:00:58 tudor Exp $

#ifndef _CSP_KERNEL_VariableOrderingHeuristic_H
#define _CSP_KERNEL_VariableOrderingHeuristic_H


CSP_NAMESPACE_BEGIN(csp);


/**
 * Base class of all the function objects used in sorting variables.
 */
/// Base class for function objects required in sorting variables.
class StrictWeakVariableOrdering
{
  public:
    /// Destructor.
    virtual ~StrictWeakVariableOrdering() {}

    /**
     * The actual comparison operator.  Must be implemented in the
     * derived class.  The arguments are not const to allow more
     * elaborate manipulations, such as filtering, etc.
     */
    virtual bool operator()(
        Variable* /* variable0 */,
        Variable* /* variable1 */) = 0;
};


/**
 * Wrapper around StrictWeakVariableOrdering, used to compare two
 * variables in sortByQuality().
 */
/// Wrapper around StrictWeakVariableOrdering.
class StrictWeakVariableOrderingWrapper
{
  public:
    /**
     * Constructor.
     *
     * @param implementation the implementation object.
     */
    StrictWeakVariableOrderingWrapper(
        StrictWeakVariableOrdering& implementation) :
        m_implementation(implementation) {}

    /**
     * The operator performing the comparison.  The arguments are not
     * const to allow more elaborate manipulations, such as filtering,
     * etc.
     *
     * @param variable0 the first variable.
     * @param variable1 the second variable.
     * @return the result of the comparison performed by the
     * underlying implementation.
     */
    bool operator()(
        Variable* variable0,
        Variable* variable1)
    {
        return m_implementation(variable0, variable1);
    }

  private:
    StrictWeakVariableOrdering& m_implementation;
};


/**
 * The base class of all the variable ordering heuristics.
 */
/// Base class of all variable orderings.
class CSP_API VariableOrderingHeuristic :
    public OrderingHeuristic
{
  public:
    /**
     * Constructor for various variable ordering heuristics.
     *
     * @param name the name of the heuristic.
     * @param solver the solver using this heuristic.
     * @param intervals the depth intervals where the heuristic is active;
     * if no intervals are given, the heuristic is always active.
     * @param quality the heuristic's quality, in the [0-1] range.
     * @param equivalence the heuristic's equivalence, in the [0-1] range.
     */
    VariableOrderingHeuristic(
        const wstring& name,
        Solver& solver,
        const vector<pair<double, double> >& intervals,
        double quality = 1,
        double equivalence = 0);

    virtual ~VariableOrderingHeuristic() {}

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
     * Each variable ordering heuristic object should implement this
     * method which is supposed to get a list of variables and return
     * another list of "preferred" variables among those in the
     * original list.  This method should NEVER return an empty list.
     * The selected variables are removed from the original list.  If
     * the library's `g_predictable' flag is turned on, this function
     * should expect the original list to be sorted by ID and should
     * preserve that upon return.  The list of selected variables
     * should also be returned sorted if `g_predictable' is on.
     *
     * @param selectable the list of variables to select from.
     * @param selected the list of selected variables.
     */
    virtual void select(vlist_type& selectable, vlist_type& selected) = 0;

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
     * @param variableOrderingHeuristic the variable ordering to print.
     * @return wos.
     */
    friend CSP_API wostream& operator<<(
        wostream& wos,
        const VariableOrderingHeuristic& variableOrderingHeuristic)
    {
        return variableOrderingHeuristic.print(wos);
    }

  protected:
    /**
     * Select the best variables according to the current preference
     * and quality/equivalence setting.
     *
     * @param selectable the list of variables to select from.
     * @param selected selected variables should be moved here.
     * @param better the functor used to determine if an element
     * should precede another one.
     * @param equal the functor used to determine if two elements
     * are equal.
     */
    void advancedSelect(
        vlist_type& selectable,
        vlist_type& selected,
        StrictWeakVariableOrdering& better,
        StrictWeakVariableOrdering& equal);

  private:
    /// Copy constructor.  Not supported.
    VariableOrderingHeuristic(const VariableOrderingHeuristic&);

    /// Assignment operator.  Not supported.
    VariableOrderingHeuristic& operator=(const VariableOrderingHeuristic&);
};


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_VariableOrderingHeuristic_H

// Local Variables:
// mode: C++
// End:
