// FP.h -- The forward pruning filter interface.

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

// $Id: FP.h,v 1.43 2006/09/17 21:02:18 tudor Exp $

#ifndef _CSP_FILTERS_FP_H
#define _CSP_FILTERS_FP_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(filters);


/**
 * The forward pruning filter for binary constraints.  Propagate the
 * constraints starting with the variables modified in the latest
 * decomposition step.  Prune out from the domains of the
 * uninitialized variables that share active constraints with the
 * recently modified variables all the values that are inconsistent
 * given the changes.  If as a result a domain becomes empty, the
 * propagation fails.
 */
/// The forward prunning filter for binary constraints.
class CSP_API FP :
    public Filter
{
  public:
    /**
     * Constructor.
     *
     * @param problem the problem to be solved.
     * @param retraction the retraction method to be used.
     */
    FP(Problem& problem, Retraction& retraction) :
        Filter(L"Forward Pruning", L"FP", problem, retraction) {}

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
    FP(const FP&);

    /// Assignment operator.  Not supported.
    FP& operator=(const FP&);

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
     * involves another current or future variable.
     *
     * @param constraint the constraint involved.
     * @param variable the variable whose domain is to be pruned.
     * @return `false' if a domain wipeout is encountered, `true' otherwise.
     */
    bool prune(Constraint& constraint, Variable& variable);

    /// We make this global to avoid constructor calls.
    Domain m_diffs;
};


CSP_NAMESPACE_END(filters);
CSP_NAMESPACE_END(csp);


#endif // _CSP_FILTERS_FP_H

// Local Variables:
// mode: C++
// End:
