// SolutionProbability.h -- The `minimum/maximum solution probability'
// variable ordering heuristic interface.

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

// $Id: SolutionProbability.h,v 1.22 2006/10/10 19:00:58 tudor Exp $

#ifndef _CSP_HEURISTICS_VARIABLE_SolutionProbability_H
#define _CSP_HEURISTICS_VARIABLE_SolutionProbability_H


#include "../../caches/DomainSizes.h"


//#define SP_VAR_LOOK_AROUND 1


#ifdef SP_VAR_LOOK_AROUND
#include <gmpxx.h>
#endif


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(variables);


/*
 * This variable ordering heuristic should select the variables that,
 * when instantiated, maximizes the probability of finding a solution
 * in the remaining subproblem.  The heuristic works by computing the
 * set of active constraints in which the problem's uninstantiated
 * variables are involved, and multiplying their probabilities of
 * being satisfied, either based on the initial set of allowed tuples
 * or the current one (in the dynamic version).  This computation is
 * performed n times (with n the number of uninstantiated variables),
 * each time with a different variable and its constraints being taken
 * out of the set, so that we can calculate the probability of finding
 * a solution in the remaining problem.  Obviously, both the static
 * and the dynamic version of this heuristic are very expensive.
 */
/// Minimum/maximum solution probability variable ordering.
class CSP_API SolutionProbability :
    public VariableOrderingHeuristic
{
  public:
#ifdef SP_VAR_LOOK_AROUND
    /// A floating point number used to represent solution probabilities.
    typedef mpf_class Real;
#else
    /// A floating point number used to represent solution probabilities.
    typedef long double Real;
#endif

    /// Possible preferences.
    enum Preference
    {
        /// Prefer the least probable solutions.
        Minimum,

        /// Prefer the most probable solutions.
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
     * @param preference the solution probability preference.
     * @param dynamic `true' if the probability of a solution in the
     * remaining subproblem is to be computed dynamically, `false'
     * otherwise.
     */
    SolutionProbability(
        Solver& solver,
        const vector<pair<double, double> >& intervals,
        double quality = 1,
        double equivalence = 0,
        Preference preference = Minimum,
        bool dynamic = false);

    /**
     * Select the variables with the best solution probability,
     * according to the current preference.
     *
     * @param selectable the list of variables to select from.
     * @param selected selected variables should be moved here.
     */
    virtual void select(vlist_type& selectable, vlist_type& selected);

    /// Clear the cache.
    virtual void clearCache();

  private:
    /// Copy constructor.  Not supported.
    SolutionProbability(const SolutionProbability&);

    /// Assignment operator.  Not supported.
    SolutionProbability& operator=(const SolutionProbability&);

    /**
     * Compute the theoretical maximum number of tuples a constraint
     * can allow.
     *
     * @param constraint the constraint to be looked at.
     * @return the maximum number of tuples.
     */
    ulonglong maxTuples(const Constraint& constraint);

    /**
     * Compute a constraint's probability of being satisfied.
     *
     * @param the constraint to be looked at.
     * @return the probability of the constraint being satisfied.
     */
    Real constraintProbability(const Constraint& constraint);

    /**
     * Compute the table of constraint probabilities for all the
     * active constraints.
     *
     * @param acs the set of active constraints.
     * @param acs the set of active variables.
     */
    void computeProbabilities(
        const Solver::ActiveConstraintsSet& acs,
        const Solver::ActiveVariablesSet& avs);

    /**
     * Compute the maximum number of tuples for the active constraints.
     *
     * @param acs the set of active constraints.
     */
    void computeMaxTuples(
        const Solver::ActiveConstraintsSet& acs);

    /**
     * Compute the value probabilities for all the values in the set
     * of active variables.
     *
     * @param avs the set of active variables.
     */
    void computeValueProbabilities(
        const Solver::ActiveVariablesSet& avs);

    /**
     * Compute the probability of a solution in the subproblem made up
     * by a set of constraints.
     *
     * @param acs the set of constraints.
     * @return the subproblem's probability.
     */
    Real subproblemSolutionProbability(
        const Solver::ActiveConstraintsSet& acs) const;

    /**
     * Compute the product of the probabilities of all active
     * constraints in which the given variable is involved.
     *
     * @param variable the variable whose active constraints
     * probabilities are to be multiplied.
     */
    Real multiplyProbabilities(const Variable& variable) const;

    /// Cache of constraint probabilities.
    typedef hash_map<const Constraint*, Real> cp_type;

    /// Cache of constraint maximum number of tuples.
    typedef hash_map<const Constraint*, ulonglong> mt_type;

    /// Hash table containing a value's probability.
    typedef hash_map<const Value*, Real> vp_type;

    /// Hash table containing the probability of each active variable's value.
    typedef hash_map<const Variable*, vp_type*> vs_type;

    /// A cache of constraint probabilities.
    cp_type m_constraintProbabilities;

    /// A cache for the maximum number of tuples in each constraint.
    mt_type m_maxTuples;

    /// A cache of value probabilities.
    vs_type m_valueProbabilities;

    /// A cache for domain sizes.
    caches::DomainSizes m_domainSizes;

    /// The solution probability preference.
    Preference m_preference;

    /**
     * `true' if the heuristic is to compute the constraint
     * probabilities dynamically, `false' otherwise.
     */
    bool m_dynamic;

    /**
     * A solution probability is considered "better" than another one if
     * it is greater/smaller by at least SP_VAR_PRECISION (depending on
     * the preference setting.
     */
    Real m_precision;
};


CSP_NAMESPACE_END(variables);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);


#endif // _CSP_HEURISTICS_VARIABLE_SolutionProbability_H

// Local Variables:
// mode: C++
// End:
