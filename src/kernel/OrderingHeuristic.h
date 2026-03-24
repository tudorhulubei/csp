// OrderingHeuristic.h -- The interface to the base class of all CSP
// ordering heuristics.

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

/*
 * NOTE: This is an interal header file.
 * You should not attempt to use it directly.
 */

// $Id: OrderingHeuristic.h,v 1.26 2006/05/06 20:57:24 tudor Exp $

#ifndef _CSP_KERNEL_OrderingHeuristic_H
#define _CSP_KERNEL_OrderingHeuristic_H


CSP_NAMESPACE_BEGIN(csp);


class Solver;


/**
 * The base class of all the variable, value and constraint ordering
 * heuristics.
 */
/// Base class of all ordering heuristics.
class CSP_API OrderingHeuristic
{
  public:
    /**
     * Constructor for variable and value ordering heuristics.
     *
     * @param name the name of the heuristic.
     * @param solver the solver using this heuristic.
     * @param intervals the depth intervals where the heuristic is active;
     * if no intervals are given, the heuristic is always active.
     * @param quality the heuristic's quality, in the [0-1] range.
     * This determines which group of equaly-preferred items is
     * selected - a quality of 1 means the heuristic will always
     * select from the best items, while a quality of 0 means the
     * heuristic will always select from the worst possible choices.
     * @param equivalence the heuristic's equivalence, in the [0-1]
     * range.  Setting this to a value greater H than 0 means all
     * choices that receive a score within (100*H)-percent of the
     * highest score are considered equally good.  This is useful for
     * expanding the choice of tie-breaking.  Quality and equivalence
     * are mutually exclusive, i.e. if quality is less than 1, then
     * equivalence must be 0, and if equivalence is greater than 0,
     * then quality must be 1.
     */
    OrderingHeuristic(
        const wstring& name,
        Solver& solver,
        const vector<pair<double, double> >& intervals,
        double quality = 1,
        double equivalence = 0);

    virtual ~OrderingHeuristic() {}

    /// Return the name of the heuristic.
    const wstring& name() const { return m_name; }

    /**
     * Return `true' if the percentage of instantiated variable is in
     * one of the intervals specified in the heuristic's constructor,
     * `false' otherwise.
     */
    bool inRange() const;

    /**
     * Return the search depth intervals for which the heuristic is
     * active.
     */
    const vector<pair<double, double> > intervals() const
    {
        return m_intervals;
    }

    /// Return the quality of the heuristic.
    double quality() const { return m_quality; }

    /// Return the equivalence of the heuristic.
    double equivalence() const { return m_equivalence; }

    /// Record the fact that the heuristic has been called.
    void recordCall() { m_invocations++; }

    /// Return the number of times this heuristic has been called.
    ulonglong invocations() const { return m_invocations; }

    /// Clear the heuristic's cache, if any.  This is useful if the
    /// cache becomes invalid due to external changes performed on the
    /// objects involved.
    virtual void clearCache() {}

    /**
     * Print information about the heuristic at the given stream.
     *
     * @param wos the output stream to print to.
     */
    virtual wostream& print(wostream& wos) const;

    /**
     * Output operator.
     *
     * @param wos the stream to output to.
     * @param orderingHeuristic the object to print.
     * @return wos.
     */
    friend CSP_API wostream& operator<<(
        wostream& wos, const OrderingHeuristic& orderingHeuristic)
    {
        return orderingHeuristic.print(wos);
    }

  private:
    /// The ordering heuristic's name.
    const wstring m_name;

  protected:
    /// The solver using this heuristic.
    Solver& m_solver;

    /**
     * The search depths at which the heuristic should be activated,
     * as a list of percentage intervals.  For example, if the
     * interval 10-20 is specified in intervals, that means that if
     * between 10 and 20% of the total variables have been
     * instantiated and this heuristic is called, it will actually do
     * something.
     */
    vector<pair<double, double> > m_intervals;

    /**
     * The heuristic's quality in the [0-1] range.  This determines
     * which group of equaly-preferred items is selected - a quality
     * of 1 means the heuristic will always select from the best
     * items, while a quality of 0 means the heuristic will always
     * select from the worst possible choices.
     */
    double m_quality;

    /**
     * The heuristic equivalence, in the [0-1] range.  Setting this to
     * a value greater H than 0 means all choices that receive a score
     * within (100*H)-percent of the highest score are considered
     * equally good.  This is useful for expanding the choice of
     * tie-breaking.
     */
    double m_equivalence;

    /// The number of times this heuristic has been called.
    ulonglong m_invocations;

    /**
     * Every time the heuristic selects `n' variables, values, or
     * constraints out of the given list, it increments
     * m_selectionSizes[n].
     */
    vector<ulonglong> m_selectionSizes;

  private:
    /// Copy constructor.  Not supported.
    OrderingHeuristic(const OrderingHeuristic&);

    /// Assignment operator.  Not supported.
    OrderingHeuristic& operator=(const OrderingHeuristic&);
};


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_OrderingHeuristic_H

// Local Variables:
// mode: C++
// End:
