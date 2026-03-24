// DomainWeightedDegreeRatio.h -- The `minimum/maximum
// domain/(weighted degree)' variable ordering heuristic interface.

/*
 * Copyright (C) 2005 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: DomainWeightedDegreeRatio.h,v 1.11 2006/10/10 19:00:58 tudor Exp $

#ifndef _CSP_HEURISTICS_VARIABLE_DomainWeightedDegreeRatio_H
#define _CSP_HEURISTICS_VARIABLE_DomainWeightedDegreeRatio_H


#include "../../caches/DomainWeightedDegreeRatios.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(variables);


/**
 * Function object checking whether or not the domain/weighted_degree
 * ratio of a variable is smaller than the domain/weighted_degree
 * ratio of another variable.  A cache is used, for efficiency.
 */
/// Functor for Domain/WeightedDegree(Var0) < Domain/WeightedDegree(Var1).
class DomainWeightedDegreeRatioLT :
    public StrictWeakVariableOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param ratios a cache of domain/weighted_degree ratios.
     */
    DomainWeightedDegreeRatioLT(caches::DomainWeightedDegreeRatios& ratios) :
        m_ratios(ratios) {}

    /**
     * The actual comparison operator.
     *
     * @param variable0 pointer to the first variable.
     * @param variable1 pointer to the second variable.
     * @return `true' if variable0 has a smaller domain/weighted_degree
     * ratio than variable1.
     */
    virtual bool operator()(Variable* variable0, Variable* variable1)
    {
        return
            m_ratios.domainWeightedDegreeRatio(*variable0) <
            m_ratios.domainWeightedDegreeRatio(*variable1);
    }

  private:
    caches::DomainWeightedDegreeRatios& m_ratios;
};


/**
 * Function object checking whether or not the domain/weighted_degree
 * ratio of a variable is greater than the domain/weighted_degree
 * ratio of another variable.  A cache is used, for efficiency.
 */
/// Functor for Domain/WeightedDegree(Var0) > Domain/WeightedDegree(Var1).
class DomainWeightedDegreeRatioGT :
    public StrictWeakVariableOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param ratios a cache of domain/weighted_degree ratios.
     */
    DomainWeightedDegreeRatioGT(caches::DomainWeightedDegreeRatios& ratios) :
        m_ratios(ratios) {}

    /**
     * The actual comparison operator.
     *
     * @param variable0 pointer to the first variable.
     * @param variable1 pointer to the second variable.
     * @return `true' if variable0 has a greater domain/weighted_degree
     * ratio than variable1.
     */
    virtual bool operator()(Variable* variable0, Variable* variable1)
    {
        return
            m_ratios.domainWeightedDegreeRatio(*variable0) >
            m_ratios.domainWeightedDegreeRatio(*variable1);
    }

  private:
    caches::DomainWeightedDegreeRatios& m_ratios;
};


/**
 * Function object checking whether or not the domain/weighted_degree
 * ratio of a variable is the same as the domain/weighted_degree ratio
 * of another variable.  A cache is used, for efficiency.
 */
/// Functor for Domain/WeightedDegree(Var0) == Domain/WeightedDegree(Var1).
class DomainWeightedDegreeRatioEQ :
    public StrictWeakVariableOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param ratios a cache of domain/weighted_degree ratios.
     */
    DomainWeightedDegreeRatioEQ(caches::DomainWeightedDegreeRatios& ratios) :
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
     * @return `true' if variable0 has the same domain/weighted_degree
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
    caches::DomainWeightedDegreeRatios& m_ratios;

    const Variable* m_previousVariable0;
    const Variable* m_previousVariable1;

    double m_previousRatio0;
    double m_previousRatio1;
};


/**
 * This variable ordering heuristic should return the list of variables
 * with the smallest/largest domain/(weighted degree) ratio.
 */
/// Minimum/maximum domain/weighted_degree ratio variable ordering.
class CSP_API DomainWeightedDegreeRatio :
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
    DomainWeightedDegreeRatio(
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
    virtual void clearCache() { m_values.clear(); }

  private:
    /// Copy constructor.  Not supported.
    DomainWeightedDegreeRatio(const DomainWeightedDegreeRatio&);

    /// Assignment operator.  Not supported.
    DomainWeightedDegreeRatio& operator=(const DomainWeightedDegreeRatio&);

    /// The domain size preference.
    Preference m_preference;

    /// A domain/degree ratio cache.
    caches::DomainWeightedDegreeRatios m_values;

    /**
     * Binary predicate determining which one of two variables has a
     * smaller domain/degree ratio.
     */
    DomainWeightedDegreeRatioLT m_compareLT;

    /**
     * Binary predicate determining which one of two variables has a
     * greater domain/degree ratio.
     */
    DomainWeightedDegreeRatioGT m_compareGT;

    /**
     * Binary predicate comparing two variables for equal
     * domain/degree ratios.
     */
    DomainWeightedDegreeRatioEQ m_compareEQ;
};


CSP_NAMESPACE_END(variables);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);


#endif // _CSP_HEURISTICS_VARIABLE_DomainWeightedDegreeRatio_H

// Local Variables:
// mode: C++
// End:
