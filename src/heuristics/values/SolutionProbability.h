// SolutionProbability.h -- The `maximum/minimum solution probability'
// value ordering heuristic interface.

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

// $Id: SolutionProbability.h,v 1.24 2006/09/04 18:08:26 tudor Exp $

#ifndef _CSP_HEURISTICS_VALUE_SolutionProbability_H
#define _CSP_HEURISTICS_VALUE_SolutionProbability_H


#include "../../caches/DomainSizes.h"


//#define SP_VAL_LOOK_AROUND 1


#ifdef SP_VAL_LOOK_AROUND
#include <gmpxx.h>
#endif


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(values);


class SolutionProbability;


/**
 * Function object checking whether or not a value has a probability
 * of leading to a solution that is smaller than another value's
 * probability of leading to a solution.
 */
/// Functor for SolutionProbability(Value0) < SolutionProbability(Value1).
class SolutionProbabilityLT :
    public StrictWeakValueOrdering
{
  public:
    /// Constructor.
    SolutionProbabilityLT() :
        m_variable(0),
        m_domain(0),
        m_heuristic(0),
        m_avs(0),
        m_acs(0) {}

    /// (Re-)initialize the function object.
    void init(
        Variable& variable,
        Domain& domain,
        SolutionProbability& heuristic,
        const Solver::ActiveVariablesSet& avs,
        const Solver::ActiveConstraintsSet& acs)
    {
        m_variable = &variable;
        m_domain = &domain;
        m_heuristic = &heuristic;
        m_avs = &avs;
        m_acs = &acs;
    }

    /**
     * The actual comparison operator.
     *
     * @param value0 pointer to the first value.
     * @param value1 pointer to the second value.
     * @return `true' if value0 has a smaller solution probability than value1.
     */
    bool operator()(const Value* value0, const Value* value1);

  private:
    Variable* m_variable;
    Domain* m_domain;
    SolutionProbability* m_heuristic;
    const Solver::ActiveVariablesSet* m_avs;
    const Solver::ActiveConstraintsSet* m_acs;
};


/**
 * Function object checking whether or not a value has a probability
 * of leading to a solution that is greater than another value's
 * probability of leading to a solution.
 */
/// Functor for SolutionProbability(Value0) > SolutionProbability(Value1).
class SolutionProbabilityGT :
    public StrictWeakValueOrdering
{
  public:
    /// Constructor.
    SolutionProbabilityGT() :
        m_variable(0),
        m_domain(0),
        m_heuristic(0),
        m_avs(0),
        m_acs(0) {}

    /// (Re-)initialize the function object.
    void init(
        Variable& variable,
        Domain& domain,
        SolutionProbability& heuristic,
        const Solver::ActiveVariablesSet& avs,
        const Solver::ActiveConstraintsSet& acs)
    {
        m_variable = &variable;
        m_domain = &domain;
        m_heuristic = &heuristic;
        m_avs = &avs;
        m_acs = &acs;
    }

    /**
     * The actual comparison operator.
     *
     * @param value0 pointer to the first value.
     * @param value1 pointer to the second value.
     * @return `true' if value0 has a greater solution probability than value1.
     */
    bool operator()(const Value* value0, const Value* value1);

  private:
    Variable* m_variable;
    Domain* m_domain;
    SolutionProbability* m_heuristic;
    const Solver::ActiveVariablesSet* m_avs;
    const Solver::ActiveConstraintsSet* m_acs;
};


/**
 * Function object checking whether or not a value has a probability
 * of leading to a solution that is equal to another value's
 * probability of leading to a solution.
 */
/// Functor for SolutionProbability(Value0) == SolutionProbability(Value1).
class SolutionProbabilityEQ :
    public StrictWeakValueOrdering
{
  public:
    /// Constructor.
    SolutionProbabilityEQ() :
        m_variable(0),
        m_domain(0),
        m_heuristic(0),
        m_avs(0),
        m_acs(0),
        m_previousValue0(0),
        m_previousValue1(0),
        m_previousSolutionProbability0(0),
        m_previousSolutionProbability1(0) {}

    /// (Re-)initialize the function object.
    void init(
        Variable& variable,
        Domain& domain,
        SolutionProbability& heuristic,
        const Solver::ActiveVariablesSet& avs,
        const Solver::ActiveConstraintsSet& acs)
    {
        m_variable = &variable;
        m_domain = &domain;
        m_heuristic = &heuristic;
        m_avs = &avs;
        m_acs = &acs;
    }

    /// Forget the values previously looked up in the cache.
    void reset()
    {
        m_previousValue0 = 0;
        m_previousValue1 = 0;
        m_previousSolutionProbability0 = 0;
        m_previousSolutionProbability1 = 0;
    }

    /**
     * The actual comparison operator.
     *
     * @param value0 pointer to the first value.
     * @param value1 pointer to the second value.
     * @return `true' if value0 has the same solution probability as value1.
     */
    bool operator()(const Value* value0, const Value* value1);

  private:
#ifdef SP_VAL_LOOK_AROUND
    typedef mpf_class Real;
#else
    typedef long double Real;
#endif

    Variable* m_variable;
    Domain* m_domain;
    SolutionProbability* m_heuristic;
    const Solver::ActiveVariablesSet* m_avs;
    const Solver::ActiveConstraintsSet* m_acs;

    const Value* m_previousValue0;
    const Value* m_previousValue1;

    Real m_previousSolutionProbability0;
    Real m_previousSolutionProbability1;
};


/**
 * This value ordering heuristic returns the list of values that, when
 * selected, maximize/minimize the probability of finding a solution
 * in the remaining subproblem, after consistency is restored.
 * Because of the requirement of restoring consistency, this heuristic
 * is very expensive.
 */
/// Minimum/maximum solution probability value ordering.
class CSP_API SolutionProbability :
    public ValueOrderingHeuristic
{
  public:
#ifdef SP_VAL_LOOK_AROUND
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
     * @param analysis flag turning the heuristic analysis code on/off.
     */
    SolutionProbability(
        Solver& solver,
        const vector<pair<double, double> >& intervals,
        double quality = 1,
        double equivalence = 0,
        Preference preference = Maximum,
        bool analysis = false);

    /**
     * Select the values with the best probability of finding a
     * solution, given the current preference (min/max).
     *
     * @param selectable the domain to select values from.
     * @param selected selected values should be moved here.
     * @param variable the variable for which the selection is done.
     */
    virtual void select(
        Domain& selectable,
        Domain& selected,
        Variable& variable);

    /**
     * Compare two values.
     *
     * @param value0 the first value.
     * @param value1 the second value.
     * @return `true' if value0 is strictly better than value1,
     * `false' otherwise.
     */
    virtual bool better(const Value& value0, const Value& value1);

    /**
     * Compare two values for equality.
     *
     * @param value0 the first value.
     * @param value1 the second value.
     * @return `true' if value0 is as good as value1, `false' otherwise.
     */
    virtual bool equal(const Value& value0, const Value& value1);

    /**
     * Sort the domain of the variable and place the result in a new Domain
     * object.
     */
    virtual void sort(
        Domain& original,
        Domain& sorted,
        Variable& variable);

    /**
     * Return the score of a value.  The score is a number based on
     * which the value's position is determined in
     * Solver::selectValue().  The better the value, the
     * greater the score should be.  Here the score is computed based
     * on the solution probability.
     *
     * @param variable the variable to which the value belongs.
     * @param value the value whose score is to be calculated.
     * @return the value's score, as a floating point number.
     */
    virtual long double score(Variable& variable, const Value& value);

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
    ulonglong maxTuples(const Constraint& constraint) const;

    /**
     * Compute a constraint's probability of being satisfied.
     *
     * @param the constraint to be looked at.
     * @return the probability of the constraint being satisfied.
     */
    Real constraintProbability(const Constraint& constraint) const;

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

    /// Deallocate the memory allocated for caches.
    void clearCaches();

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
     * Compute the probability of a solution in the subproblem made up
     * by a set of active variables and constraints when a given
     * variable is instantiated to a certain value.
     *
     * @param variable the variable to be instantiated.
     * @param value the value to be assigned to `variable'.
     * @param avs the set of active variables.
     * @param acs the set of active constraints.
     * @return the probability of a solution if consistency can be
     * restored, or (-1-variable.id()) if it can't.
     */
    Real valueSubproblemSolutionProbability(
        Variable& variable,
        Value& value,
        const Solver::ActiveVariablesSet& avs,
        const Solver::ActiveConstraintsSet& acs);

    /// Cache of constraint probabilities.
    typedef hash_map<const Constraint*, Real> cp_type;

    /// Cache of constraint maximum number of tuples.
    typedef hash_map<const Constraint*, ulonglong> mt_type;

    /// Hash table containing a value's probability.
    typedef hash_map<const Value*, Real> vp_type;

    /// Hash table containing the probability of each active variable's value.
    typedef hash_map<const Variable*, vp_type*> vs_type;

    /// The domain of the current variable upon entry in select().
    Domain m_domain;

    /// A cache of constraint probabilities.
    cp_type m_constraintProbabilities;

    /// A cache for the maximum number of tuples in each constraint.
    mt_type m_maxTuples;

    /// A cache of value probabilities.
    vs_type m_valueProbabilities;

    /// A cache for domain sizes.
    mutable caches::DomainSizes m_values;

    /// The solution probability preference.
    Preference m_preference;

    /**
     * A solution probability is considered "better" than another one
     * if it is greater/smaller by at least m_precision (depending on
     * the preference setting.
     */
    Real m_precision;

    /// Binary predicate determining which one of two values has a
    /// smaller solution probability.
    SolutionProbabilityLT m_compareLT;

    /// Binary predicate determining which one of two values has a
    /// greater solution probability.
    SolutionProbabilityGT m_compareGT;

    /// Binary predicate comparing two values for equal solution
    /// probabilities.
    SolutionProbabilityEQ m_compareEQ;

    friend bool SolutionProbabilityLT::operator()(
        const Value* value0, const Value* value1);
    friend bool SolutionProbabilityGT::operator()(
        const Value* value0, const Value* value1);
    friend bool SolutionProbabilityEQ::operator()(
        const Value* value0, const Value* value1);
};


CSP_NAMESPACE_END(values);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);


#endif // _CSP_HEURISTICS_VALUE_SolutionProbability_H

// Local Variables:
// mode: C++
// End:
