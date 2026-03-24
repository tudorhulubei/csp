// PropagationStatistics.h -- Interface to an object storing
// propagation statistics (mostly counters) for the solver.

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

/*
 * NOTE: This is an interal header file.
 * You should not attempt to use it directly.
 */

// $Id: PropagationStatistics.h,v 1.3 2006/05/06 01:13:10 tudor Exp $

#ifndef _CSP_KERNEL_PropagationStatistics_H
#define _CSP_KERNEL_PropagationStatistics_H


CSP_NAMESPACE_BEGIN(csp);


/**
 * Class storing propagation-related statistics.
 */
/// Propagation-related statistics.
class CSP_API PropagationStatistics
{
  public:
    /// Constructor.
    PropagationStatistics() :
        m_propagations(0),
        m_propagationFailures(0),
        m_extraRemovals(0),
        m_extraPropagations(0),
        m_extraPropagationFailures(0),
        m_extraUselessPropagations(0)
        {}

    /// Reset the object.
    void reset()
    {
        m_propagations = 0;
        m_propagationFailures = 0;
        m_extraRemovals = 0;
        m_extraPropagations = 0;
        m_extraPropagationFailures = 0;
        m_extraUselessPropagations = 0;
    }

    /// Return the total number of propagations.
    inline ulonglong propagations() const {
        return m_propagations; }

    /// Return the total number of propagation failures.
    inline ulonglong propagationFailures() const {
        return m_propagationFailures; }

    /// Return the number of extra (MC-like) value removals.
    inline ulonglong extraRemovals() const {
        return m_extraRemovals; }

    /// Return the number of extra (MC-like) propagations.
    inline ulonglong extraPropagations() const {
        return m_extraPropagations; }

    /// Return the number of failed extra (MC-like) propagations.
    inline ulonglong extraPropagationFailures() const {
        return m_extraPropagationFailures; }

    /// Return the number of useless extra propagations.
    inline ulonglong extraUselessPropagations() const {
        return m_extraUselessPropagations; }

  protected:
    /// The total number of propagations.
    ulonglong m_propagations;

    /// The total number of propagation failures.
    ulonglong m_propagationFailures;

    /// The number of extra (MC-like) value removals.
    ulonglong m_extraRemovals;

    /// The number of extra (MC-like) propagations.
    ulonglong m_extraPropagations;

    /// The number of failed extra (MC-like) propagations.
    ulonglong m_extraPropagationFailures;

    /// The number of useless extra propagations.
    ulonglong m_extraUselessPropagations;

    /// We give the Solver class access to this, to simplify the
    /// interface.  This used to be part of Solver anyway, and it is
    /// only used there.
    friend class Solver;
};


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_PropagationStatistics_H

// Local Variables:
// mode: C++
// End:
