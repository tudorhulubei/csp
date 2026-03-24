// Branching.h -- The `minimum/maximum branching' variable ordering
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

// $Id: Branching.h,v 1.5 2006/05/06 00:04:50 tudor Exp $

#ifndef _CSP_HEURISTICS_VARIABLE_Branching_H
#define _CSP_HEURISTICS_VARIABLE_Branching_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(variables);


/**
 * This variable ordering heuristic should return the list of
 * variables with the smallest/largest branching contribution.  A
 * variable's branching contribution is computed by the following
 * algorithm:
 *
 * branching = 0
 * for each value v
 *    reduce the variable's domain to v
 *    propagate
 *    find the variable X with the smallest/largest domain size
 *    branching += domain_size(X)
 *    undo propagation
 * done
 */
/// Minimum/maximum branching variable ordering.
class CSP_API Branching :
    public VariableOrderingHeuristic
{
  public:
    /// Possible preferences.
    enum Preference
    {
        /// Prefer the smallest branchings.
        Minimum,

        /// Prefer the biggest branchings.
        Maximum
    };

    /**
     * Constructor.
     *
     * @param solver the solver using this heuristic.
     * @param intervals the depth intervals where the heuristic is active;
     * if no intervals are given, the heuristic is always active.
     * @param quality the heuristic's quality, in the [0-1] range.
     * @param equivalence the heuristic's equivalence, in the [0-1] range.
     * @param preference the branching size preference.
     */
    Branching(
        Solver& solver,
        const vector<pair<double, double> >& intervals,
        double quality = 1,
        double equivalence = 0,
        Preference preference = Minimum);

    /**
     * Select the variables with the best branching contribution,
     * according to the current preference.
     *
     * @param selectable the list of variables to select from.
     * @param selected selected variables should be moved here.
     */
    virtual void select(vlist_type& selectable, vlist_type& selected);

  private:
    /// Copy constructor.  Not supported.
    Branching(const Branching&);

    /// Assignment operator.  Not supported.
    Branching& operator=(const Branching&);

    /// The branching preference.
    Preference m_preference;
};


CSP_NAMESPACE_END(variables);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);


#endif // _CSP_HEURISTICS_VARIABLE_Branching_H

// Local Variables:
// mode: C++
// End:
