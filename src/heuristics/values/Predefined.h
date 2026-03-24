// Predefined.h -- The `predefined' value ordering heuristic interface.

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

// $Id: Predefined.h,v 1.11 2006/05/06 00:04:50 tudor Exp $

#ifndef _CSP_HEURISTICS_VALUE_Predefined_H
#define _CSP_HEURISTICS_VALUE_Predefined_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(values);


/**
 * This value ordering heuristic selects a predefined value for the
 * given selected variable at this depth.
 */
/// Predefined value ordering.
class CSP_API Predefined :
    public ValueOrderingHeuristic
{
  public:
    /**
     * Constructor.
     *
     * @param solver the solver using this heuristic.
     * @param ids the predefined selection order for each depth.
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
     * Select from the given domain the predefined value for the given
     * variable.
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
     * Return the score of a value.  The score is a number based on
     * which the value's position is determined in
     * Solver::selectValue().  Useless for this heuristic, so this
     * always returns 0.
     *
     * @param variable the variable to which the value belongs.
     * @param value the value whose score is to be calculated.
     * @return the value's score, as a floating point number.
     */
    virtual long double score(Variable& variable, const Value& value);

    /**
     * Return the number of times the heuristic has been called after
     * all the predefined values have been used.
     *
     * @return the number of extra calls.
     */
    size_t extraCalls() const { return m_extraCalls; }

  private:
    /// Copy constructor.  Not supported.
    Predefined(const Predefined&);

    /// Assignment operator.  Not supported.
    Predefined& operator=(const Predefined&);

    /// The predefined assignments for each depth.
    vector<vector<id_t> > m_ids;

    /// Indexes in m_ids for the next assignment at each depth.
    vector<size_t> m_next;

    /// The number of times the heuristic has been called after all
    /// the predefined values have been used.
    size_t m_extraCalls;
};


CSP_NAMESPACE_END(values);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);


#endif // _CSP_HEURISTICS_VALUE_Predefined_H

// Local Variables:
// mode: C++
// End:
