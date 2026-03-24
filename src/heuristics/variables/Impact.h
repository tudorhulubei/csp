// Impact.h -- The `maximum/minimum impact' variable ordering
// heuristic interface.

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

// $Id: Impact.h,v 1.13 2006/10/10 19:00:58 tudor Exp $

#ifndef _CSP_HEURISTICS_VARIABLE_Impact_H
#define _CSP_HEURISTICS_VARIABLE_Impact_H


#include "../../caches/ConflictCounts.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(variables);


/**
 * Function object checking whether or not the number of conflicts
 * counts of a variable is smaller than the number of conflict counts
 * of another variable.  A cache is used, for efficiency.
 */
/// Functor for ConflictCounts(Variable0) < ConflictCounts(Variable1).
class ImpactLT :
    public StrictWeakVariableOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param conflictCounts a cache of conflict counts.
     */
    ImpactLT(caches::ConflictCounts& conflictCounts) :
        m_conflictCounts(conflictCounts) {}

    /**
     * The actual comparison operator.
     *
     * @param variable0 pointer to the first variable.
     * @param variable1 pointer to the second variable.
     * @return `true' if variable0 has a smaller number of conflicts than
     * variable1.
     */
    virtual bool operator()(Variable* variable0, Variable* variable1);

  private:
    caches::ConflictCounts& m_conflictCounts;
};


/**
 * Function object checking whether or not the number of conflicts
 * counts of a variable is greater than the number of conflict counts
 * of another variable.  A cache is used, for efficiency.
 */
/// Functor for ConflictCounts(Variable0) > ConflictCounts(Variable1).
class ImpactGT :
    public StrictWeakVariableOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param conflictCounts a cache of conflict counts.
     */
    ImpactGT(caches::ConflictCounts& conflictCounts) :
        m_conflictCounts(conflictCounts) {}

    /**
     * The actual comparison operator.
     *
     * @param variable0 pointer to the first variable.
     * @param variable1 pointer to the second variable.
     * @return `true' if variable0 has a greater number of conflicts than
     * variable1.
     */
    virtual bool operator()(Variable* variable0, Variable* variable1);

  private:
    caches::ConflictCounts& m_conflictCounts;
};


/**
 * Function object checking whether or not the number of conflicts
 * counts of a variable is equal to the number of conflict counts
 * of another variable.  A cache is used, for efficiency.
 */
/// Functor for ConflictCounts(Variable0) == ConflictCounts(Variable1).
class ImpactEQ :
    public StrictWeakVariableOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param conflictCounts a cache of conflict counts.
     */
    ImpactEQ(caches::ConflictCounts& conflictCounts) :
        m_conflictCounts(conflictCounts),
        m_previousVariable0(0),
        m_previousVariable1(0),
        m_previousTotalConflictCount0(0),
        m_previousTotalConflictCount1(0) {}

    /**
     * The actual comparison operator.
     *
     * @param variable0 pointer to the first variable.
     * @param variable1 pointer to the second variable.
     * @return `true' if variable0 has the same number of conflicts as
     * variable1.
     */
    virtual bool operator()(Variable* variable0, Variable* variable1);

    /// Forget the values previously looked up in the cache.
    void reset()
    {
        m_previousVariable0 = 0;
        m_previousVariable1 = 0;
        m_previousTotalConflictCount0 = 0;
        m_previousTotalConflictCount1 = 0;
    }

  private:
    caches::ConflictCounts& m_conflictCounts;

    const Variable* m_previousVariable0;
    const Variable* m_previousVariable1;

    size_t m_previousTotalConflictCount0;
    size_t m_previousTotalConflictCount1;
};


/**
 * This variable ordering heuristic should select the variables with
 * the highest/lowest conflict count (over all their values).
 */
/// Minimum/maximum conflict counts variable ordering.
class CSP_API Impact :
    public VariableOrderingHeuristic
{
  public:
    /// Possible preferences.
    enum Preference
    {
        /// Prefer the variables with the minimum impact.
        Minimum,

        /// Prefer the variables with the maximum impact.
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
     * @param preference the impact preference.
     * @param dynamic `true' if the total conflict counts are to
     * be computed dynamically, `false' otherwise.
     */
    Impact(
        Solver& solver,
        const vector<pair<double, double> >& intervals,
        double quality = 1,
        double equivalence = 0,
        Preference preference = Maximum,
        bool dynamic = false);

    /// Destructor.
    ~Impact();

    /// Heuristic re-initialization.
    virtual void init(const vlist_type& /*uninstantiatedVariables*/);

    /// Clean up the work done by `init()'.
    virtual void done();

    /**
     * Select the variables with the best impact, according to the
     * current preference.
     *
     * @param selectable the list of variables to select from.
     * @param selected selected variables should be moved here.
     */
    virtual void select(vlist_type& selectable, vlist_type& selected);

    /// Clear the cache.
    virtual void clearCache() { m_conflictCounts.clear(); }

  private:
    /// Copy constructor.  Not supported.
    Impact(const Impact&);

    /// Assignment operator.  Not supported.
    Impact& operator=(const Impact&);

    /// The impact preference.
    Preference m_preference;

    /**
     * `true' if the heuristic is to compute the conflict counts
     * dynamically, `false' otherwise.
     */
    bool m_dynamic;

    /// The conflict count cache.
    caches::ConflictCounts m_conflictCounts;

    /// Binary predicate determining which one of two variables has a
    /// smaller total conflict count.
    ImpactLT m_compareLT;

    /// Binary predicate determining which one of two variables has a
    /// greater total conflict count.
    ImpactGT m_compareGT;

    /// Binary predicate comparing two variables for equal total
    /// conflict counts.
    ImpactEQ m_compareEQ;
};


CSP_NAMESPACE_END(variables);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);


#endif // _CSP_HEURISTICS_VARIABLE_Impact_H

// Local Variables:
// mode: C++
// End:
