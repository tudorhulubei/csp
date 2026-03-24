// Degree.h -- The `maximum/minimum degree' variable ordering
// heuristic interface.

/*
 * Copyright (C) 1998,2003,2004 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Degree.h,v 1.16 2006/10/10 19:00:58 tudor Exp $

#ifndef _CSP_HEURISTICS_VARIABLE_Degree_H
#define _CSP_HEURISTICS_VARIABLE_Degree_H


#include "../../caches/Degrees.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(variables);


/**
 * Function object checking whether or not the degree of a variable is
 * smaller than the degree of another variable.  A cache is used, for
 * efficiency.
 */
/// Functor for Degree(Variable0) < Degree(Variable1).
class DegreeLT :
    public StrictWeakVariableOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param degrees a cache of degrees.
     */
    DegreeLT(caches::Degrees& degrees) : m_degrees(degrees) {}

    /**
     * The actual comparison operator.
     *
     * @param variable0 pointer to the first variable.
     * @param variable1 pointer to the second variable.
     * @return `true' if variable0 has a smaller degree than variable1.
     */
    virtual bool operator()(Variable* variable0, Variable* variable1)
    {
        return
            m_degrees.degree(*variable0) <
            m_degrees.degree(*variable1);
    }

  private:
    caches::Degrees& m_degrees;
};


/**
 * Function object checking whether or not the degree of a variable is
 * greater than the degree of another variable.  A cache is used, for
 * efficiency.
 */
/// Functor for Degree(Variable0) > Degree(Variable1).
class DegreeGT :
    public StrictWeakVariableOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param degrees a cache of degrees.
     */
    DegreeGT(caches::Degrees& degrees) : m_degrees(degrees) {}

    /**
     * The actual comparison operator.
     *
     * @param variable0 pointer to the first variable.
     * @param variable1 pointer to the second variable.
     * @return `true' if variable0 has a greater degree than variable1.
     */
    virtual bool operator()(Variable* variable0, Variable* variable1)
    {
        return
            m_degrees.degree(*variable0) >
            m_degrees.degree(*variable1);
    }

  private:
    caches::Degrees& m_degrees;
};


/**
 * Function object checking whether or not the degree of a variable is
 * the same as the degree of another variable.  A cache is used, for
 * efficiency.
 */
/// Functor for Degree(Variable0) == Degree(Variable1).
class DegreeEQ :
    public StrictWeakVariableOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param degrees a cache of degrees.
     */
    DegreeEQ(caches::Degrees& degrees) :
        m_degrees(degrees),
        m_previousVariable0(0),
        m_previousVariable1(0),
        m_previousDegree0(0),
        m_previousDegree1(0) {}

    /**
     * The actual comparison operator.
     *
     * @param variable0 pointer to the first variable.
     * @param variable1 pointer to the second variable.
     * @return `true' if variable0 has the same degree as variable1.
     */
    virtual bool operator()(Variable* variable0, Variable* variable1);

    /// Forget the values previously looked up in the cache.
    void reset()
    {
        m_previousVariable0 = 0;
        m_previousVariable1 = 0;
        m_previousDegree0 = 0;
        m_previousDegree1 = 0;
    }

  private:
    caches::Degrees& m_degrees;

    const Variable* m_previousVariable0;
    const Variable* m_previousVariable1;

    size_t m_previousDegree0;
    size_t m_previousDegree1;
};


/**
 * This variable ordering heuristic should select the variables with
 * the highest/lowest degree (the most/least constrained variables).
 */
/// Minimum/maximum degree variable ordering.
class CSP_API Degree :
    public VariableOrderingHeuristic
{
  public:
    /// Possible preferences.
    enum Preference
    {
        /// Prefer the variables with the minimum degree.
        Minimum,

        /// Prefer the variables with the maximum degree.
        Maximum
    };

    /**
     * Constructor.
     *
     * @param solver the solver using this heuristic.
     * @param intervals the depth intervals where the heuristic is active;
     * if no intervals are given, the heuristic is always active.
     * @param quality the heuristic's quality, in the [0-1] range.
     * @param equivalence the heuristic's equivalence, in the [0-1] range.
     * @param preference the degree preference.
     */
    Degree(
        Solver& solver,
        const vector<pair<double, double> >& intervals,
        double quality = 1,
        double equivalence = 0,
        Preference preference = Maximum);

    /**
     * Select the variables involved in the best number of
     * constraints, according to the current preference.
     *
     * @param selectable the list of variables to select from.
     * @param selected selected variables should be moved here.
     */
    virtual void select(vlist_type& selectable, vlist_type& selected);

    /// Clear the cache.
    virtual void clearCache() { m_degrees.clear(); }

  private:
    /// Copy constructor.  Not supported.
    Degree(const Degree&);

    /// Assignment operator.  Not supported.
    Degree& operator=(const Degree&);

    /// The degree preference.
    Preference m_preference;

    /// A variable degree cache.
    caches::Degrees m_degrees;

    /// Binary predicate determining which one of two variables has a
    /// smaller degree.
    DegreeLT m_compareLT;

    /// Binary predicate determining which one of two variables has a
    /// greater degree.
    DegreeGT m_compareGT;

    /// Binary predicate comparing two variables for equal degrees.
    DegreeEQ m_compareEQ;
};


CSP_NAMESPACE_END(variables);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);


#endif // _CSP_HEURISTICS_VARIABLE_Degree_H

// Local Variables:
// mode: C++
// End:
