// BC.h -- The backward checking filter interface.

/*
 * Copyright (C) 1997, 1998 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: BC.h,v 1.38 2006/05/06 20:57:23 tudor Exp $

#ifndef _CSP_FILTERS_BC_H
#define _CSP_FILTERS_BC_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(filters);


/**
 * The backward checking filter for binary constraints.  Backward
 * checking verifies that the variable we just instantiated in the
 * decomposition algorithm is consistent with all the previously
 * instantiated variables.  Note that we need to overwrite some
 * defaults in Filter.  The backward checking algorithm will stop
 * working if we deactivate constraints.
 */
/// Backward checking filter for binary constraints.
class CSP_API BC :
    public Filter
{
  public:
    /**
     * Constructor.
     *
     * @param problem the problem to be solved.
     * @param retraction the retraction method to be used.
     */
    BC(Problem& problem, Retraction& retraction) :
        Filter(L"Backward Checking", L"BC", problem, retraction) {}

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
    BC(const BC&);

    /// Assignment operator.  Not supported.
    BC& operator=(const BC&);

    /**
     * Check whether or not this filter restores generalized
     * arc-consistency.
     *
     * @return `false' because this filter does not do that.
     */
    virtual bool computeGACBehavior() const { return false; }

    /**
     * Prune the values in the domain of a given variable that do not
     * have supports on a given constraint, but only if the constraint
     * involves another current or past variable.
     *
     * @param constraint the constraint involved.
     * @param variable the variable whose domain is to be pruned.
     * @return `false' if a domain wipeout is encountered, `true' otherwise.
     */
    bool prune(Constraint& constraint, Variable& variable);

    /// We keep this here to avoid constructor calls.
    Domain m_diffs;
};


CSP_NAMESPACE_END(filters);
CSP_NAMESPACE_END(csp);


#endif // _CSP_FILTERS_BC_H

// Local Variables:
// mode: C++
// End:
