// Retraction.h -- An interface to objects monitoring domain changes and
// filter failures.

/*
 * Copyright (C) 1998,2004 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Retraction.h,v 1.8 2006/05/06 20:57:24 tudor Exp $

#ifndef _CSP_KERNEL_Retraction_H
#define _CSP_KERNEL_Retraction_H


CSP_NAMESPACE_BEGIN(csp);


/**
 * A retraction is an object that monitors the changes performed by
 * the filter in order to guide the back jumping process.
 */
/// Base class for all retractions.
class CSP_API Retraction
{
  public:
    /**
     * Constructor.
     *
     * @param name the name of the retraction.
     * @param problem the problem the retraction is being applied to.
     */
    Retraction(const wstring& name, Problem& problem) :
        m_name(name),
        m_problem(problem),
        m_solver(0),
        m_filter(0) {}

    /// Destructor.
    virtual ~Retraction() {}

    /// Return the retraction's name.
    const wstring& name() const { return m_name; }

    /// Return the problem to solve.
    const Problem& problem() const { return m_problem; }

    /// Return the problem to solve.
    Problem& problem() { return m_problem; }

    /// Return the solver to which the retraction reports.
    const Solver& solver() const
    {
        assert(m_solver);
        return *m_solver;
    }

    /// Return the solver to which the retraction reports.
    Solver& solver()
    {
        assert(m_solver);
        return *m_solver;
    }

    /// Return the monitored filter.
    const Filter& filter() const
    {
        assert(m_filter);
        return *m_filter;
    }

    /// Return the monitored filter.
    Filter& filter()
    {
        assert(m_filter);
        return *m_filter;
    }

    /// Prepare the retraction for a new search.
    virtual void init() {}

    /// Clean up the retraction after a search.
    virtual void done() {}

    /** This function should be called before the constraint
        propagation.  */
    virtual void start() {}

    /** This function should be called after the constraint
        propagation.  */
    virtual void stop() {}

    /**
     * Notify the monitor that values have been removed from the
     * domain of `variable' (but no dwo='domain wipe out').  This
     * function adds to the conflict set of `variable' all the
     * variables modified at the current depth of the search.
     *
     * @param variable the variable whose domain has changed.
     * @param constraint the constraint that caused the domain change.
     */
    virtual void recordDomainChange(
        Variable& variable,
        Constraint& constraint) = 0;

    /**
     * Record a failure in the filter.
     *
     * @param variable the variable whose domain has been wiped out.
     * @param constraint the constraint that caused the failure.
     */
    virtual void recordFailure(
        Variable& variable,
        Constraint& constraint) = 0;

    /**
     * Merge the conflict sets of all the variables modified at
     * the current depth in all the variables modified at the
     * depth we want to jump to.
     *
     * @param jumpDepth the depth we want to jump to.
     */
    virtual void unifyConflictSets(int jumpDepth);

    /**
     * Erase the conflict sets of all the variables whose modification
     * depth is greater than the depth we want to jump to and less
     * than or equal to the current depth.
     *
     * @param jumpDepth the depth we want to jump to.
     */
    virtual void eraseConflictSets(int jumpDepth);

    /**
     * Return the back jumping depth based on the conflict set of the
     * variables modified at the current depth.  We have to parse all
     * of them and select the deepest variable that could have caused
     * a conflict.
     *
     * @param chronological if `true', this function is supposed to
     * return the depth corresponding to a chronological back jump.
     */
    virtual int computeJump(bool chronological = true) const = 0;

    /**
     * Print information about the monitor at the given stream.
     *
     * @param wos the output stream to print to.
     * @return the given stream.
     */
    virtual wostream& print(wostream& wos) const
    {
        return wos << L"Retraction: " << m_name << endl;
    }

    /**
     * Output operator.
     *
     * @param wos the stream to output to.
     * @param retraction the Retraction object to be printed.
     * @return wos.
     */
    friend CSP_API wostream& operator<<(
        wostream& wos, const Retraction& retraction)
    {
        return retraction.print(wos);
    }

  private:
    /// The algorithm's name.
    const wstring m_name;

  protected:
    /// The problem.
    Problem& m_problem;

    /// The solver guided by this retraction.
    Solver* m_solver;

    /// The filter monitored by this retraction.
    Filter* m_filter;

  private:
    friend class Solver;

    /**
     * Set the solver to be used by this retraction.
     *
     * @param solver the solver to be used by this retraction.
     */
    void setSolver(Solver& solver)
    {
        m_solver = &solver;
    }

    /**
     * Set the filter to be used by this retraction.
     *
     * @param solver the filter to be used by this retraction.
     */
    void setFilter(Filter& filter)
    {
        m_filter = &filter;
    }
};


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_Retraction_H

// Local Variables:
// mode: C++
// End:
