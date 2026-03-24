// WeightedDegree.h -- The `maximum/minimum weighted degree' variable
// ordering heuristic interface.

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

// $Id: WeightedDegree.h,v 1.10 2006/10/10 19:00:58 tudor Exp $

#ifndef _CSP_HEURISTICS_VARIABLE_WeightedDegree_H
#define _CSP_HEURISTICS_VARIABLE_WeightedDegree_H


#include "../../caches/WeightedDegrees.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(variables);


/**
 * Function object checking whether or not the weighted degree of a
 * variable is smaller than the weighted degree of another variable.
 * A cache is used, for efficiency.
 */
/// Functor for WeightedDegree(Variable0) < WeightedDegree(Variable1).
class WeightedDegreeLT :
    public StrictWeakVariableOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param weightedDegrees a cache of weighted degrees.
     */
    WeightedDegreeLT(caches::WeightedDegrees& weightedDegrees) :
        m_weightedDegrees(weightedDegrees) {}

    /**
     * The actual comparison operator.
     *
     * @param variable0 pointer to the first variable.
     * @param variable1 pointer to the second variable.
     * @return `true' if variable0 has a smaller weighted degree than
     * variable1.
     */
    virtual bool operator()(Variable* variable0, Variable* variable1)
    {
        return
            m_weightedDegrees.weightedDegree(*variable0) <
            m_weightedDegrees.weightedDegree(*variable1);
    }

  private:
    caches::WeightedDegrees& m_weightedDegrees;
};


/**
 * Function object checking whether or not the weighted degree of a
 * variable is greater than the weighted degree of another variable.
 * A cache is used, for efficiency.
 */
/// Functor for WeightedDegree(Variable0) > WeightedDegree(Variable1).
class WeightedDegreeGT :
    public StrictWeakVariableOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param weightedDegrees a cache of weighted degrees.
     */
    WeightedDegreeGT(caches::WeightedDegrees& weightedDegrees) :
        m_weightedDegrees(weightedDegrees) {}

    /**
     * The actual comparison operator.
     *
     * @param variable0 pointer to the first variable.
     * @param variable1 pointer to the second variable.
     * @return `true' if variable0 has a greater weighted degree than
     * variable1.
     */
    virtual bool operator()(Variable* variable0, Variable* variable1)
    {
        return
            m_weightedDegrees.weightedDegree(*variable0) >
            m_weightedDegrees.weightedDegree(*variable1);
    }

  private:
    caches::WeightedDegrees& m_weightedDegrees;
};


/**
 * Function object checking whether or not the weighted degree of a
 * variable is equal to the weighted degree of another variable.  A
 * cache is used, for efficiency.
 */
/// Functor for WeightedDegree(Variable0) == WeightedDegree(Variable1).
class WeightedDegreeEQ :
    public StrictWeakVariableOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param weightedDegrees a cache of weighted degrees.
     */
    WeightedDegreeEQ(caches::WeightedDegrees& weightedDegrees) :
        m_weightedDegrees(weightedDegrees),
        m_previousVariable0(0),
        m_previousVariable1(0),
        m_previousWeightedDegree0(0),
        m_previousWeightedDegree1(0) {}

    /**
     * The actual comparison operator.
     *
     * @param variable0 pointer to the first variable.
     * @param variable1 pointer to the second variable.
     * @return `true' if variable0 has the same weighted degree as
     * variable1.
     */
    virtual bool operator()(Variable* variable0, Variable* variable1);

    /// Forget the values previously looked up in the cache.
    void reset()
    {
        m_previousVariable0 = 0;
        m_previousVariable1 = 0;
        m_previousWeightedDegree0 = 0;
        m_previousWeightedDegree1 = 0;
    }

  private:
    caches::WeightedDegrees& m_weightedDegrees;

    const Variable* m_previousVariable0;
    const Variable* m_previousVariable1;

    ulonglong m_previousWeightedDegree0;
    ulonglong m_previousWeightedDegree1;
};


/**
 * This variable ordering heuristic should select the variables with
 * the highest/lowest weighted degree.  See "Boosting systematic
 * search by weighting constraints" by Boussemart et al.  The weight
 * of a constraint is 1 plus the number of times that constraint has
 * failed.  The weighted degree of a variable is the sum of all the
 * weights of all the constraints involving that variable and at least
 * one other unassigned variable.
 */
/// Minimum/maximum weighted degree variable ordering.
class CSP_API WeightedDegree :
    public VariableOrderingHeuristic
{
  public:
    /// Possible preferences.
    enum Preference
    {
        /// Prefer the variables with the minimum weighted degree.
        Minimum,

        /// Prefer the variables with the maximum weighted degree.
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
     * @param preference the weighted degree preference.
     */
    WeightedDegree(
        Solver& solver,
        const vector<pair<double, double> >& intervals,
        double quality = 1,
        double equivalence = 0,
        Preference preference = Maximum);

    /**
     * Select the variables with the best weighted degree, according
     * to the current preference.
     *
     * @param selectable the list of variables to select from.
     * @param selected selected variables should be moved here.
     */
    virtual void select(vlist_type& selectable, vlist_type& selected);

    /// Clear the cache.
    virtual void clearCache() { m_weightedDegrees.clear(); }

  private:
    /// Copy constructor.  Not supported.
    WeightedDegree(const WeightedDegree&);

    /// Assignment operator.  Not supported.
    WeightedDegree& operator=(const WeightedDegree&);

    /// The weighted degree preference.
    Preference m_preference;

    /// A variable weighted degree cache.
    caches::WeightedDegrees m_weightedDegrees;

    /// Binary predicate determining which one of two variables has a
    /// smaller weighted degree.
    WeightedDegreeLT m_compareLT;

    /// Binary predicate determining which one of two variables has a
    /// greater weighted degree.
    WeightedDegreeGT m_compareGT;

    /// Binary predicate comparing two variables for equal weighted degrees.
    WeightedDegreeEQ m_compareEQ;
};


CSP_NAMESPACE_END(variables);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);


#endif // _CSP_HEURISTICS_VARIABLE_WeightedDegree_H

// Local Variables:
// mode: C++
// End:
