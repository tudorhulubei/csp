// DomainDegreeRatio.h -- The `minimum/maximum domain/degree' variable
// ordering heuristic interface.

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

// $Id: DomainDegreeRatio.h,v 1.18 2006/10/10 19:00:58 tudor Exp $

#ifndef _CSP_HEURISTICS_VARIABLE_DomainDegreeRatio_H
#define _CSP_HEURISTICS_VARIABLE_DomainDegreeRatio_H


#include "../../caches/DomainDegreeRatios.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(variables);


/**
 * Function object checking whether or not the domain/degree ratio of
 * a variable is smaller than the domain/degree ratio of another
 * variable.  A cache is used, for efficiency.
 */
/// Functor for Domain/Degree(Variable0) < Domain/Degree(Variable1).
class DomainDegreeRatioLT :
    public StrictWeakVariableOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param ratios a cache of domain/degrees ratios.
     */
    DomainDegreeRatioLT(caches::DomainDegreeRatios& ratios) :
        m_ratios(ratios) {}

    /**
     * The actual comparison operator.
     *
     * @param variable0 pointer to the first variable.
     * @param variable1 pointer to the second variable.
     * @return `true' if variable0 has a greater domain/degree ratio than
     * variable1.
     */
    virtual bool operator()(Variable* variable0, Variable* variable1)
    {
        return
            m_ratios.domainDegreeRatio(*variable0) <
            m_ratios.domainDegreeRatio(*variable1);
    }

  private:
    caches::DomainDegreeRatios& m_ratios;
};


/**
 * Function object checking whether or not the domain/degree ratio of
 * a variable is greater than the domain/degree ratio of another
 * variable.  A cache is used, for efficiency.
 */
/// Functor for Domain/Degree(Variable0) > Domain/Degree(Variable1).
class DomainDegreeRatioGT :
    public StrictWeakVariableOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param ratios a cache of domain/degrees ratios.
     */
    DomainDegreeRatioGT(caches::DomainDegreeRatios& ratios) :
        m_ratios(ratios) {}

    /**
     * The actual comparison operator.
     *
     * @param variable0 pointer to the first variable.
     * @param variable1 pointer to the second variable.
     * @return `true' if variable0 has a smaller domain/degree ratio than
     * variable1.
     */
    virtual bool operator()(Variable* variable0, Variable* variable1)
    {
        return
            m_ratios.domainDegreeRatio(*variable0) >
            m_ratios.domainDegreeRatio(*variable1);
    }

  private:
    caches::DomainDegreeRatios& m_ratios;
};


/**
 * Function object checking whether or not the domain/degree ratio of
 * a variable is the same as the domain/degree ratio of another
 * variable.  A cache is used, for efficiency.
 */
/// Functor for Domain/Degree(Variable0) == Domain/Degree(Variable1).
class DomainDegreeRatioEQ :
    public StrictWeakVariableOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param ratios a cache of domain/degrees ratios.
     */
    DomainDegreeRatioEQ(caches::DomainDegreeRatios& ratios) :
        m_ratios(ratios),
        m_previousVariable0(0),
        m_previousVariable1(0),
        m_previousRatio0(0),
        m_previousRatio1(0) {}

    /**
     * The actual comparison operator.
     *
     * @param variable0 pointer to the first variable.
     * @param variable1 pointer to the second variable.
     * @return `true' if variable0 has the same domain/degree
     * ratio as variable1.
     */
    virtual bool operator()(Variable* variable0, Variable* variable1);

    /// Forget the values previously looked up in the cache.
    void reset()
    {
        m_previousVariable0 = 0;
        m_previousVariable1 = 0;
        m_previousRatio0 = 0;
        m_previousRatio1 = 0;
    }

  private:
    caches::DomainDegreeRatios& m_ratios;

    const Variable* m_previousVariable0;
    const Variable* m_previousVariable1;

    double m_previousRatio0;
    double m_previousRatio1;
};


/**
 * This variable ordering heuristic should return the list of variables
 * with the smallest/largest domain/degree ratio.
 */
/// Minimum/maximum domain/degree ratio variable ordering.
class CSP_API DomainDegreeRatio :
    public VariableOrderingHeuristic
{
  public:
    /// Possible preferences.
    enum Preference
    {
        /// Prefer the minimum domain/degree ratio.
        Minimum,

        /// Prefer the maximum domain/degree ratio.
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
     * @param preference the domain/degree ratio preference.
     */
    DomainDegreeRatio(
        Solver& solver,
        const vector<pair<double, double> >& intervals,
        double quality = 1,
        double equivalence = 0,
        Preference preference = Minimum);

    /**
     * Select the variables with the best domain/degree ratio,
     * according to the current preference.
     *
     * @param selectable the list of variables to select from.
     * @param selected selected variables should be moved here.
     */
    virtual void select(vlist_type& selectable, vlist_type& selected);

    /// Clear the cache.
    virtual void clearCache() { m_ratios.clear(); }

  private:
    /// Copy constructor.  Not supported.
    DomainDegreeRatio(const DomainDegreeRatio&);

    /// Assignment operator.  Not supported.
    DomainDegreeRatio& operator=(const DomainDegreeRatio&);

    /// The domain size preference.
    Preference m_preference;

    /// A domain/degree ratio cache.
    caches::DomainDegreeRatios m_ratios;

    /**
     * Binary predicate determining which one of two variables has a
     * smaller domain/degree ratio.
     */
    DomainDegreeRatioLT m_compareLT;

    /**
     * Binary predicate determining which one of two variables has a
     * greater domain/degree ratio.
     */
    DomainDegreeRatioGT m_compareGT;

    /**
     * Binary predicate comparing two variables for equal
     * domain/degree ratios.
     */
    DomainDegreeRatioEQ m_compareEQ;
};


CSP_NAMESPACE_END(variables);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);


#endif // _CSP_HEURISTICS_VARIABLE_DomainDegreeRatio_H

// Local Variables:
// mode: C++
// End:
