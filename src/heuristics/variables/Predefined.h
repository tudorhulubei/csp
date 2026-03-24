// Predefined.h -- The `predefined' variable ordering heuristic interface.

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

// $Id: Predefined.h,v 1.10 2006/05/06 00:04:51 tudor Exp $

#ifndef _CSP_HEURISTICS_VARIABLE_Predefined_H
#define _CSP_HEURISTICS_VARIABLE_Predefined_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(variables);


/**
 * This variable ordering heuristic selects the variable that is next
 * in order in the heuristic's predefined list.  This is used in
 * conjunction with the refutation analysis.
 */
/// Predefined order variable ordering.
class CSP_API Predefined :
    public VariableOrderingHeuristic
{
  public:
    /**
     * Constructor.
     *
     * @param solver the solver using this heuristic.
     * @param ids the predefined selection order for each per depth.
     * @param intervals the depth intervals where the heuristic is active;
     * if no intervals are given, the heuristic is always active.
     * @param quality the heuristic's quality, in the [0-1] range;
     * kinda nonsensical and useless here.
     * @param equivalence the heuristic's equivalence, in the [0-1] range;
     * kinda nonsensical and useless here.
     */
    Predefined(
        Solver& solver,
        const vector<vector<id_t> >& ids,
        const vector<pair<double, double> >& intervals,
        double quality = 1,
        double equivalence = 0);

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
    virtual void done();

    /**
     * Select from the given variable list the variable that is next
     * in line in the heuristic's predefined list.  This method looks
     * at the variables in `selectable' and expects to find _all_ of
     * them in its predefined assignment.  It will return only _one_
     * variable in `selected', the one that is at the front of its
     * list for the current depth.
     *
     * @param selectable the list of variables to select from.
     * @param selected the selected variable will be moved here.
     */
    virtual void select(vlist_type& selectable, vlist_type& selected);

  private:
    /// Copy constructor.  Not supported.
    Predefined(const Predefined&);

    /// Assignment operator.  Not supported.
    Predefined& operator=(const Predefined&);

    /// Check that all the variables in the list are singletons.
    bool allSingletons(const vlist_type& selectable) const;

    /// The predefined variable selection order for each depth.
    vector<vector<id_t> > m_ids;

    /// Indexes in m_ids for the next assignment at each depth.
    vector<size_t> m_next;
};


CSP_NAMESPACE_END(variables);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);


#endif // _CSP_HEURISTICS_VARIABLE_Predefined_H

// Local Variables:
// mode: C++
// End:
