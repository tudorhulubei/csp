// Random.h -- The `random' constraint ordering heuristic interface.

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

// $Id: Random.h,v 1.17 2006/05/06 00:04:50 tudor Exp $

#ifndef _CSP_HEURISTICS_CONSTRAINT_Random_H
#define _CSP_HEURISTICS_CONSTRAINT_Random_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(constraints);


/**
 * This constraint ordering heuristic selects a random
 * constraint.
 */
/// Random constraint ordering.
class CSP_API Random :
    public ConstraintOrderingHeuristic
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
     * @param quality the heuristic's quality, in the [0-1] range;
     * kinda nonsensical and useless here.
     * @param equivalence the heuristic's equivalence, in the [0-1] range;
     * kinda nonsensical and useless here.
     */
    Random(
        Solver& solver,
        Randomizer& randomizer,
        const vector<pair<double, double> >& intervals,
        double quality = 1,
        double equivalence = 0);

    /**
     * Select a random constraint from a list.
     *
     * @param selectable the constraints to select from.
     * @param selected the selected constraint will be moved here.
     */
    virtual void select(clist_type& selectable, clist_type& selected);

  private:
    /// Copy constructor.  Not supported.
    Random(const Random&);

    /// Assignment operator.  Not supported.
    Random& operator=(const Random&);

    /// The randomizer to be used to generate pseudo-random integers.
    Randomizer& m_randomizer;
};


CSP_NAMESPACE_END(constraints);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);


#endif // _CSP_HEURISTICS_CONSTRAINT_Random_H

// Local Variables:
// mode: C++
// End:
