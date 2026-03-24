// AC1.h -- The AC-1 filter interface.

/*
 * Copyright (C) 1998 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: AC1.h,v 1.41 2006/09/17 21:02:18 tudor Exp $

#ifndef _CSP_FILTERS_AC1_H
#define _CSP_FILTERS_AC1_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(filters);


/**
 * The AC-1 filter for binary constraints.  This filter has only been
 * implemented as an exercise, as performance is very poor.
 */
/// AC-1 filter for binary constraints.
class CSP_API AC1 :
    public Filter
{
  public:
    /**
     * Constructor.
     *
     * @param problem the problem to be solved.
     * @param retraction the retraction method to be used.
     */
    AC1(Problem& problem, Retraction& retraction) :
        Filter(L"Arc Consistency 1", L"AC-1", problem, retraction) {}

    /**
     * Initialize the filter.
     *
     * @param uninstantiatedVariables the list of uninstantiated variables.
     * @param propagate `true' if propagate() should be called.
     * @return `true' if the initialization succeeded, `false' otherwise.
     */
    virtual bool init(
        const vlist_type& uninstantiatedVariables,
        bool propagate = true);

    /// Clean up the filter.
    virtual void done() { Filter::done(); }

    /**
     * See #csp::Filter::propagate() for details.
     *
     * @param uninstantiatedVariables the list of variables that are not
     * yet instantiated.
     * @param changes the set of modified variables and their changes.
     * @param keepChanges if `false', keep the results of the propagation
     * unconditionally.
     */
    virtual bool propagate(
        const vlist_type& uninstantiatedVariables,
        Constraint::Changes& changes,
        const bool keepChanges = true);

  private:
    /// Copy constructor.  Not supported.
    AC1(const AC1&);

    /// Assignment operator.  Not supported.
    AC1& operator=(const AC1&);

    /**
     * Check whether or not this filter restores generalized
     * arc-consistency.
     *
     * @return `true' because this filter restores arc-consistency
     * (GAC=AC because this filter works for binary constraints only).
     */
    virtual bool computeGACBehavior() const { return true; }

    /**
     * Prune the domain of a given variable involved in a given constraint.
     *
     * @param constraint the constraint involved in the variable.
     * @param variable the variable whose domain is to be pruned.
     * @return `true' on success, `false' if the domain is wiped out.
     */
    bool prune(Constraint& constraint, Variable& variable);

    /**
     * Prune the variables in a list.
     *
     * @param vl the list of variables to be pruned.
     * @return `true' upon success, `false' otherwise.
     */
    bool pruneVariablesInList(const vlist_type& vl);
    bool pruneVariablesInList(const Constraint::Changes& vl);

    /// We make this global to avoid constructor calls.
    Domain m_diffs;

    /// Keep track of changes.
    bool m_changed;
};


CSP_NAMESPACE_END(filters);
CSP_NAMESPACE_END(csp);


#endif // _CSP_FILTERS_AC1_H

// Local Variables:
// mode: C++
// End:
