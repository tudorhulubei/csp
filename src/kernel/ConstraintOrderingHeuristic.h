// ConstraintOrderingHeuristic.h -- The base class of all the
// constraint ordering heuristics.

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

// $Id: ConstraintOrderingHeuristic.h,v 1.5 2006/05/06 20:57:23 tudor Exp $

#ifndef _CSP_KERNEL_ConstraintOrderingHeuristic_H
#define _CSP_KERNEL_ConstraintOrderingHeuristic_H


CSP_NAMESPACE_BEGIN(csp);


/**
 * Base class of all the function objects used in sorting constraints.
 */
/// Base class for function objects required in sorting constraints.
class StrictWeakConstraintOrdering
{
  public:
    /// Destructor.
    virtual ~StrictWeakConstraintOrdering() {}

    /**
     * The actual comparison operator.  Must be implemented in the
     * derived class.
     */
    virtual bool operator()(
        const Constraint* /* constraint0 */,
        const Constraint* /* constraint1 */) = 0;
};


/**
 * Wrapper around StrictWeakConstraintOrdering, used to compare two
 * constraints in sortByQuality().
 */
/// Wrapper around StrictWeakConstraintOrdering.
class StrictWeakConstraintOrderingWrapper
{
  public:
    /**
     * Constructor.
     *
     * @param implementation the implementation object.
     */
    StrictWeakConstraintOrderingWrapper(
        StrictWeakConstraintOrdering& implementation) :
        m_implementation(implementation) {}

    /**
     * The operator performing the comparison.
     *
     * @param constraint0 the first constraint.
     * @param constraint1 the second constraint.
     * @return the result of the comparison performed by the
     * underlying implementation.
     */
    bool operator()(
        const Constraint* constraint0,
        const Constraint* constraint1)
    {
        return m_implementation(constraint0, constraint1);
    }

  private:
    StrictWeakConstraintOrdering& m_implementation;
};


/**
 * The base class of all the constraint ordering heuristics.
 */
/// Base class of all constraint orderings.
class CSP_API ConstraintOrderingHeuristic :
    public OrderingHeuristic
{
  public:
    /**
     * Constructor for various constraint ordering heuristics.
     *
     * @param name the name of the heuristic.
     * @param solver the solver using this heuristic.
     * @param intervals the depth intervals where the heuristic is active;
     * if no intervals are given, the heuristic is always active.
     * @param quality the heuristic's quality, in the [0-1] range.
     */
    ConstraintOrderingHeuristic(
        const wstring& name,
        Solver& solver,
        const vector<pair<double, double> >& intervals,
        double quality = 1) :
        OrderingHeuristic(name, solver, intervals, quality) {}

    /// Destructor.
    virtual ~ConstraintOrderingHeuristic() {}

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
     * Each constraint ordering heuristic object should implement this
     * method which is supposed to get a list of constraints and
     * return another list of "preferred" constraints among those in
     * the original list.  This method should NEVER return an empty
     * list.  The selected constraints are removed from the original
     * list.  If the library's `g_predictable' flag is turned on, this
     * function should expect the original list to be sorted by ID and
     * should preserve that upon return.  The list of selected
     * constraints should also be returned sorted if `g_predictable'
     * is on.
     *
     * @param selectable the list of constraints to select from.
     * @param selected the list of selected constraints.
     */
    virtual void select(clist_type& selectable, clist_type& selected) = 0;

    /**
     * Print information about the heuristic at the given stream.
     *
     * @param wos the output stream to print to.
     */
    virtual wostream& print(wostream& wos) const
    {
        return OrderingHeuristic::print(wos);
    }

    /**
     * Output operator for the constraint ordering.
     *
     * @param wos the stream to output to.
     * @param constraintOrderingHeuristic the ordering heuristic.
     * @return wos.
     */
    friend CSP_API wostream& operator<<(
        wostream& wos,
        const ConstraintOrderingHeuristic& constraintOrderingHeuristic)
    {
        return constraintOrderingHeuristic.print(wos);
    }

  private:
    /// Copy constructor.  Not supported.
    ConstraintOrderingHeuristic(const ConstraintOrderingHeuristic&);

    /// Assignment operator.  Not supported.
    ConstraintOrderingHeuristic& operator=(const ConstraintOrderingHeuristic&);
};


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_ConstraintOrderingHeuristic_H

// Local Variables:
// mode: C++
// End:
