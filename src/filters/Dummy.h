// Dummy.h -- The dummy filter interface.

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

// $Id: Dummy.h,v 1.11 2006/05/06 20:57:23 tudor Exp $

#ifndef _CSP_FILTERS_DUMMY_H
#define _CSP_FILTERS_DUMMY_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(filters);


/**
 * A filter that performs no filtration.  It is used so that we can
 * have a filter to combine with the k-way decomposition and get a
 * "Generate & Test" algorithm.
 */
/// A filter that performs no filtration.
class CSP_API Dummy :
    public Filter
{
  public:
    /**
     * Constructor.
     *
     * @param problem the problem to be solved.
     * @param retraction the retraction method to be used.
     */
    Dummy(Problem& problem, Retraction& retraction) :
        Filter(L"Dummy", L"Dummy", problem, retraction) {}

    /**
     * Check whether the filter is very dumb.
     *
     * @return `true' because it really is.
     */
    virtual bool isDummy() const { return true; }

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
    Dummy(const Dummy&);

    /// Assignment operator.  Not supported.
    Dummy& operator=(const Dummy&);

    /**
     * Check whether or not this filter restores generalized
     * arc-consistency.
     *
     * @return `false' because this filter does not do that.
     */
    virtual bool computeGACBehavior() const { return false; }
};


CSP_NAMESPACE_END(filters);
CSP_NAMESPACE_END(csp);


#endif // _CSP_FILTERS_DUMMY_H

// Local Variables:
// mode: C++
// End:
