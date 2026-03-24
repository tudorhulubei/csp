// Domain.h -- The `minimum/maximum domain' variable ordering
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

// $Id: Domain.h,v 1.19 2006/10/10 19:00:58 tudor Exp $

#ifndef _CSP_HEURISTICS_VARIABLE_Domain_H
#define _CSP_HEURISTICS_VARIABLE_Domain_H


#include "../../caches/DomainSizes.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(heuristics);
CSP_NAMESPACE_BEGIN(variables);


/**
 * Function object checking whether or not the domain of a variable is
 * smaller than the domain of another variable.  A cache is used, for
 * efficiency.
 */
/// Functor for DomainSize(Variable0) < DomainSize(Variable1).
class DomainSizeLT :
    public StrictWeakVariableOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param domainSizes a cache of domain sizes.
     */
    DomainSizeLT(caches::DomainSizes& domainSizes) :
        m_domainSizes(domainSizes) {}

    /**
     * The actual comparison operator.
     *
     * @param variable0 pointer to the first variable.
     * @param variable1 pointer to the second variable.
     * @return `true' if variable0 has a greater domain size than variable1.
     */
    virtual bool operator()(Variable* variable0, Variable* variable1)
    {
        return
            m_domainSizes.domainSize(*variable0) <
            m_domainSizes.domainSize(*variable1);
    }

  private:
    caches::DomainSizes& m_domainSizes;
};


/**
 * Function object checking whether or not the domain of a variable is
 * greater than the domain of another variable.  A cache is used, for
 * efficiency.
 */
/// Functor for DomainSize(Variable0) > DomainSize(Variable1).
class DomainSizeGT :
    public StrictWeakVariableOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param domainSizes a cache of domain sizes.
     */
    DomainSizeGT(caches::DomainSizes& domainSizes) :
        m_domainSizes(domainSizes) {}

    /**
     * The actual comparison operator.
     *
     * @param variable0 pointer to the first variable.
     * @param variable1 pointer to the second variable.
     * @return `true' if variable0 has a smaller domain size than variable1.
     */
    virtual bool operator()(Variable* variable0, Variable* variable1)
    {
        return
            m_domainSizes.domainSize(*variable0) >
            m_domainSizes.domainSize(*variable1);
    }

  private:
    caches::DomainSizes& m_domainSizes;
};


/**
 * Function object checking whether or not the domain of a variable
 * contains the same number of elements as the domain of another
 * variable.  A cache is used, for efficiency.
 */
/// Functor for DomainSize(Variable0) == DomainSize(Variable1).
class DomainSizeEQ :
    public StrictWeakVariableOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param domainSizes a cache of domain sizes.
     */
    DomainSizeEQ(caches::DomainSizes& domainSizes) :
        m_domainSizes(domainSizes),
        m_previousVariable0(0),
        m_previousVariable1(0),
        m_previousDomainSize0(0),
        m_previousDomainSize1(0) {}

    /**
     * The actual comparison operator.
     *
     * @param variable0 pointer to the first variable.
     * @param variable1 pointer to the second variable.
     * @return `true' if variable0 has the same domain size as variable1.
     */
    virtual bool operator()(Variable* variable0, Variable* variable1);

    /// Forget the values previously looked up in the cache.
    void reset()
    {
        m_previousVariable0 = 0;
        m_previousVariable1 = 0;
        m_previousDomainSize0 = 0;
        m_previousDomainSize1 = 0;
    }

  private:
    caches::DomainSizes& m_domainSizes;

    const Variable* m_previousVariable0;
    const Variable* m_previousVariable1;

    size_t m_previousDomainSize0;
    size_t m_previousDomainSize1;
};


/**
 * This variable ordering heuristic should return the list of variables
 * with the smallest/largest domain.
 */
/// Minimum/maximum domain size variable ordering.
class CSP_API Domain :
    public VariableOrderingHeuristic
{
  public:
    /// Possible preferences.
    enum Preference
    {
        /// Prefer the smallest domains.
        Minimum,

        /// Prefer the biggest domains.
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
     * @param preference the domain size preference.
     */
    Domain(
        Solver& solver,
        const vector<pair<double, double> >& intervals,
        double quality = 1,
        double equivalence = 0,
        Preference preference = Minimum);

    /**
     * Select the variables with the best domain size, according to
     * the current preference.
     *
     * @param selectable the list of variables to select from.
     * @param selected selected variables should be moved here.
     */
    virtual void select(vlist_type& selectable, vlist_type& selected);

    /// Clear the cache.
    virtual void clearCache() { m_domainSizes.clear(); }

  private:
    /// Copy constructor.  Not supported.
    Domain(const Domain&);

    /// Assignment operator.  Not supported.
    Domain& operator=(const Domain&);

    /// The domain size preference.
    Preference m_preference;

    /// A domain size cache.
    caches::DomainSizes m_domainSizes;

    /// Binary predicate determining which one of two variables has a
    /// smaller domain size.
    DomainSizeLT m_compareLT;

    /// Binary predicate determining which one of two variables has a
    /// greater domain size.
    DomainSizeGT m_compareGT;

    /// Binary predicate comparing two variables for equal domain sizes.
    DomainSizeEQ m_compareEQ;
};


CSP_NAMESPACE_END(variables);
CSP_NAMESPACE_END(heuristics);
CSP_NAMESPACE_END(csp);


#endif // _CSP_HEURISTICS_VARIABLE_Domain_H

// Local Variables:
// mode: C++
// End:
