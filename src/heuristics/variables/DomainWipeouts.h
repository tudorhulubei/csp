// DomainWipeouts.h -- The 'maximum/minimum domain wipeouts' variable
// ordering heuristic.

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

// $Id: DomainWipeouts.h,v 1.16 2006/10/10 19:00:58 tudor Exp $


#ifndef _CSP_HEURISTICS_VARIABLE_DomainWipeouts_H
#define _CSP_HEURISTICS_VARIABLE_DomainWipeouts_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(variables);


/**
 * Function object checking whether or not the number of domain
 * wipeouts of a variable is smaller than the number of domain
 * wipeouts of another variable.  A cache is used, for efficiency.
 */
/// Functor for DomainWipeouts(Variable0) < DomainWipeouts(Variable1).
class DomainWipeoutsLT :
    public StrictWeakVariableOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param filter the filter in use.
     */
    DomainWipeoutsLT(Filter& filter) : m_filter(filter) {}

    /**
     * The actual comparison operator.
     *
     * @param variable0 pointer to the first variable.
     * @param variable1 pointer to the second variable.
     * @return `true' if variable0 has caused a smaller number of domain
     * wipeouts than variable1.
     */
    virtual bool operator()(Variable* variable0, Variable* variable1)
    {
        return variable0->domainWipeouts() < variable1->domainWipeouts();
    }

  private:
    Filter& m_filter;
};


/**
 * Function object checking whether or not the number of domain
 * wipeouts of a variable is greater than the number of domain
 * wipeouts of another variable.  A cache is used, for efficiency.
 */
/// Functor for DomainWipeouts(Variable0) > DomainWipeouts(Variable1).
class DomainWipeoutsGT :
    public StrictWeakVariableOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param filter the filter in use.
     */
    DomainWipeoutsGT(Filter& filter) : m_filter(filter) {}

    /**
     * The actual comparison operator.
     *
     * @param variable0 pointer to the first variable.
     * @param variable1 pointer to the second variable.
     * @return `true' if variable0 has caused a greater number of domain
     * wipeouts than variable1.
     */
    virtual bool operator()(Variable* variable0, Variable* variable1)
    {
        return variable0->domainWipeouts() > variable1->domainWipeouts();
    }

  private:
    Filter& m_filter;
};


/**
 * Function object checking whether or not the number of domain
 * wipeouts of a variable is the same as the number of domain
 * wipeouts of another variable.  A cache is used, for efficiency.
 */
/// Functor for DomainWipeouts(Variable0) == DomainWipeouts(Variable1).
class DomainWipeoutsEQ :
    public StrictWeakVariableOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param filter the filter in use.
     */
    DomainWipeoutsEQ(Filter& filter) :
        m_filter(filter),
        m_previousVariable0(0),
        m_previousVariable1(0),
        m_previousDomainWipeouts0(0),
        m_previousDomainWipeouts1(0) {}

    /**
     * The actual comparison operator.
     *
     * @param variable0 pointer to the first variable.
     * @param variable1 pointer to the second variable.
     * @return `true' if variable0 has caused the same number of domain
     * wipeouts as variable1.
     */
    virtual bool operator()(Variable* variable0, Variable* variable1);

    /// Forget the values previously looked up in the cache.
    void reset()
    {
        m_previousVariable0 = 0;
        m_previousVariable1 = 0;
        m_previousDomainWipeouts0 = 0;
        m_previousDomainWipeouts1 = 0;
    }

  private:
    Filter& m_filter;

    const Variable* m_previousVariable0;
    const Variable* m_previousVariable1;

    ulonglong m_previousDomainWipeouts0;
    ulonglong m_previousDomainWipeouts1;
};


/**
 * This variable ordering heuristic selects the variables with the
 * highest/lowest number of domain wipeouts (i.e. the number of times
 * its domain has been wiped out as a result of propagation).
 */
/// Domain wipeouts variable ordering.
class CSP_API DomainWipeouts :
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
    DomainWipeouts(
        Solver& solver,
        const vector<pair<double, double> >& intervals,
        double quality = 1,
        double equivalence = 0,
        Preference preference = Maximum);

    /**
     * Select the variables having the best number of domain
     * wipeouts, according to the current preference.
     *
     * @param selectable the list of variables to select from.
     * @param selected selected variables should be moved here.
     */
    virtual void select(vlist_type& selectable, vlist_type& selected);

  private:
    /// Copy constructor.  Not supported.
    DomainWipeouts(const DomainWipeouts&);

    /// Assignment operator.  Not supported.
    DomainWipeouts& operator=(const DomainWipeouts&);

    /// The degree preference.
    Preference m_preference;

    /// Binary predicate determining which one of two variables has a
    /// smaller degree.
    DomainWipeoutsLT m_compareLT;

    /// Binary predicate determining which one of two variables has a
    /// greater degree.
    DomainWipeoutsGT m_compareGT;

    /// Binary predicate comparing two variables for equal degrees.
    DomainWipeoutsEQ m_compareEQ;
};


CSP_NAMESPACE_END(variables);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);


#endif // _CSP_HEURISTICS_VARIABLE_DomainWipeouts_H

// Local Variables:
// mode: C++
// End:
