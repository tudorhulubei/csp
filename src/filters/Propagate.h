// Propagate.h -- The interface of the propagate()-based filter.

/*
 * Copyright (C) 1997, 1998, 2006 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Propagate.h,v 1.12 2006/09/17 21:02:18 tudor Exp $

#ifndef _CSP_FILTERS_PROPAGATE_H
#define _CSP_FILTERS_PROPAGATE_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(filters);


/**
 * The propagate()-based filter.  This calls `Constraint::propagate()'
 * for all the constraints related to modified variables.  It stays in
 * a loop, similar to AC, until there are no more changes (as a result
 * of propagate()).  If the constraints enforce GAC, then this filter
 * restores GAC as well.
 */
/// Propagate filter for global constraints.
class CSP_API Propagate :
    public Filter
{
  public:
    /**
     * Constructor.
     *
     * @param problem the problem to be solved.
     * @param retraction the retraction method to be used.
     */
    Propagate(Problem& problem, Retraction& retraction) :
        Filter(L"Propagate", L"P", problem, retraction) {}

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
     * Check if the filter requires diffs.
     *
     * @return `true' because this filter does.
     */
    virtual bool diffsRequired() const { return true; }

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
    Propagate(const Propagate&);

    /// Assignment operator.  Not supported.
    Propagate& operator=(const Propagate&);

    /**
     * Determine if the filter will restore generalized arc
     * consistency by querying all the constraints involved.
     *
     * @return `true' if the filter will restore generalized arc
     * consistency, `false' otherwise.
     */
    virtual bool computeGACBehavior() const;

    /**
     * A <Constraint,Variable,Domain> tuple specifying changes to the
     * domain of a variable that need to be propagated to the rest of
     * the constraint network.
     */
    /// A <Constraint,Variable,Domain> tuple to propagate.
    struct PropagationItem
    {
        Constraint* m_constraint;
        Variable* m_variable;
        Domain* m_diffs;
    };
};


CSP_NAMESPACE_END(filters);
CSP_NAMESPACE_END(csp);


#endif // _CSP_FILTERS_Propagate_H

// Local Variables:
// mode: C++
// End:
