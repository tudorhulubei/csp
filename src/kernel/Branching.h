// Branching.h -- The interface to the base class of all the
// branching methods.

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

/*
 * NOTE: This is an interal header file.
 * You should not attempt to use it directly.
 */

// $Id: Branching.h,v 1.5 2006/05/06 20:57:23 tudor Exp $

#ifndef _CSP_KERNEL_Branching_H
#define _CSP_KERNEL_Branching_H


CSP_NAMESPACE_BEGIN(csp);


/**
 * The base class of all the branching methods.
 */
/// Base class of CSP branching methods.
class CSP_API Branching
{
  public:
    /**
     * Constructor for the base class of all branching methods.
     *
     * @param fullName the full name of the method.
     * @param shortName the short name of the method.
     * @param problem the problem object in use.
     */
    Branching(
        const wstring& fullName,
        const wstring& shortName,
        Problem& problem) :
        m_fullName(fullName),
        m_shortName(shortName),
        m_problem(problem),
        m_solver(0),
        m_filter(0) {}

    /// Destructor.
    virtual ~Branching() {}

    /// Implement the branching method.
    virtual void branch() = 0;

    /// Return the problem to solve.
    const Problem& problem() const { return m_problem; }

    /// Return the problem to solve.
    Problem& problem() { return m_problem; }

    /// Return the solver to which this branching method is connected.
    const Solver& solver() const
    {
        assert(m_solver);
        return *m_solver;
    }

    /// Return the solver to which this branching method is connected.
    Solver& solver()
    {
        assert(m_solver);
        return *m_solver;
    }

    /// Return the filter in use.
    const Filter& filter() const
    {
        assert(m_filter);
        return *m_filter;
    }

    /// Return the filter in use.
    Filter& filter()
    {
        assert(m_filter);
        return *m_filter;
    }

    /**
     * Prepare the branching method for a new search.  Derived classes
     * overwriting this should always call it!
     *
     * @return `true' on success, `false' otherwise.
     */
    virtual bool init();

    /**
     * Finalize a search.  Derived classes overwriting this should
     * always call it!
     */
    virtual void done();

    /// Return the name of the branching method.
    const wstring name() const {
        return m_fullName + L" (" + m_shortName + L")"; }

    /// Return the full name of the branching method.
    const wstring& fullName() const { return m_fullName; }

    /// Return the short name of the branching method.
    const wstring& shortName() const { return m_shortName; }

  protected:
    // We may as well make Branching a friend of Solver...

    /// See Solver::selectVariable().
    Variable* selectVariable(
        const bool reselectOk = Solver::ReselectAllowed,
        const vlist_type& undesirables = Solver::s_empty);

    /// See Solver::selectVariable().
    Variable& selectVariable(Variable& variable);

    /// See Solver::unselectVariable().
    void unselectVariable(Variable& variable);

    /// See Solver::selectValue().
    Value* selectValue(Variable& variable, Domain& domain);

    /// See Solver::unselectValue().
    void unselectValue(Domain& domain, Value* value);

    /// See Solver::propagate().
    bool propagate(
        const bool keepChanges = Solver::KeepChanges,
        const vlist_type& instantiables = Solver::s_all);

    /// See Solver::propagateAndSearch().
    bool propagateAndSearch(
        const vlist_type& instantiable = Solver::s_all);

    /// See Solver::hideBadValues().
    bool hideBadValues(Variable& variable) const;

    /// See Solver::dynamicOptimismPercentage().
    double dynamicOptimismPercentage() const;

    /// See Solver::moreWork().
    bool moreWork();

    /// See Solver::discardableSubtree().
    bool discardableSubtree();

    /// See Solver::atJumpDepth().
    bool atJumpDepth() const;

    /// See Solver::restrict().
    void restrict(const vlist_type& variables);

    /// See Solver::unrestrict().
    void unrestrict();

    /// See Solver::sortDomains().
    void sortDomains(const vlist_type& variables);

    /// See Solver::assertDomainsAreSorted().
    void assertDomainsAreSorted() const;

    /// The method's full name.
    const wstring m_fullName;

    /// The method's short/abbreviated name.
    const wstring m_shortName;

    /// The problem.
    Problem& m_problem;

    /// The solver object using this branching method.
    Solver* m_solver;

    /// The filter monitored by this monitor.
    Filter* m_filter;

  private:
    friend class Solver;

    void setSolver(Solver& solver)
    {
        m_solver = &solver;
    }

    void setFilter(Filter& filter)
    {
        m_filter = &filter;
    }

    bool setStatistics(const BitFlags::Flags /*flags*/)
    {
        return true;
    }

    bool setFeatures(const BitFlags::Flags /*flags*/)
    {
        return true;
    }
};


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_Branching_H

// Local Variables:
// mode: C++
// End:
