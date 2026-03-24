// AC8.h -- The AC-8 filter interface.

/*
 * Copyright (C) 2003-2004 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: AC8.h,v 1.20 2006/09/17 21:02:18 tudor Exp $

#ifndef _CSP_FILTERS_AC8_H
#define _CSP_FILTERS_AC8_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(filters);


/**
 * The AC-8 filter for binary constraints.  Same as AC-3, but keeping
 * a queue of variables rather than constraints.  See A. Chmeiss and
 * P. Jegou: "Efficient path-consistency propagation", International
 * Journal on Artificial Intelligence Tools, 7(2):121-142, 1998.
 */
/// AC-8 filter for binary constraints.
class CSP_API AC8 :
    public Filter
{
  public:
    /**
     * Constructor.
     *
     * @param problem the problem to be solved.
     * @param retraction the retraction method to be used.
     */
    AC8(Problem& problem, Retraction& retraction) :
        Filter(L"Arc Consistency 8", L"AC-8", problem, retraction) {}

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
    AC8(const AC8&);

    /// Assignment operator.  Not supported.
    AC8& operator=(const AC8&);

    /**
     * Check whether or not this filter restores generalized
     * arc-consistency.
     *
     * @return `true' because this filter restores arc-consistency
     * (GAC=AC because this filter works for binary constraints only).
     */
    virtual bool computeGACBehavior() const { return true; }

    /**
     * Insert a variable in the queue.
     *
     * @param variable the variable to be inserted.
     */
    void insertInQueue(Variable& variable);

    /**
     * Remove a variable from the queue.
     *
     * @param variable the variable to be removed.
     */
    void removeFromQueue(Variable& variable);

    /**
     * Check whether or not a variable is in the queue.
     *
     * @param variable the variable to be looked up.
     * @return `true' if the edge is in the queue.
     */
    bool isInQueue(const Variable& variable);

    /// We keep this here to avoid constructor calls.
    Domain m_diffs;

    /// The queue of variables to be processed.
    deque<Variable*> m_queue;

    /// Fast lookups for the variables in the queue.
    hash_set<const Variable*> m_inQueue;
};


CSP_NAMESPACE_END(filters);
CSP_NAMESPACE_END(csp);


#endif // _CSP_FILTERS_AC8_H

// Local Variables:
// mode: C++
// End:
