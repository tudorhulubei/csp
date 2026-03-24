// Lexical.h -- The `lexical' variable ordering heuristic interface.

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

// $Id: Lexical.h,v 1.16 2006/05/06 00:04:51 tudor Exp $

#ifndef _CSP_HEURISTICS_VARIABLE_Lexical_H
#define _CSP_HEURISTICS_VARIABLE_Lexical_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(variables);


/**
 * This variable ordering heuristic selects the variable
 * with the smallest id.
 */
/// Lexicographical variable ordering.
class CSP_API Lexical :
    public VariableOrderingHeuristic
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
     */
    Lexical(
        Solver& solver,
        const vector<pair<double, double> >& intervals,
        double quality = 1,
        double equivalence = 0);

    /**
     * Select from the given variable list the variable with
     * the smallest id.
     *
     * @param selectable the list of variables to select from.
     * @param selected the selected variable will be moved here.
     */
    virtual void select(vlist_type& selectable, vlist_type& selected);

  private:
    /// Copy constructor.  Not supported.
    Lexical(const Lexical&);

    /// Assignment operator.  Not supported.
    Lexical& operator=(const Lexical&);
};


CSP_NAMESPACE_END(variables);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);


#endif // _CSP_HEURISTICS_VARIABLE_Lexical_H

// Local Variables:
// mode: C++
// End:
