// Objective.h -- Interface to a generic objective function.

/*
 * Copyright (C) 2006 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Objective.h,v 1.7 2009/04/28 00:08:22 tudor Exp $

#ifndef _CSP_KERNEL_Objective_H
#define _CSP_KERNEL_Objective_H


CSP_NAMESPACE_BEGIN(csp);


class Problem;


/**
 * The Objective class implements the interface to a generic objective
 * function that can be combined with any decomposition to bound
 * search.
 */
/// Interface to an objective function.
class CSP_API Objective
{
  public:
    /**
     * Constructor.
     *
     * @param name the name of the objective.
     */
    Objective(const wstring& name) :
        m_name(name),
        m_calls(0),
        m_failures(0),
        m_problem(0) {}

    /// Destructor.
    virtual ~Objective() {}

    /// Make a copy of this object that is not attached to a Problem.
    virtual Objective* clone() const = 0;

    /**
     * Connect the objective to the given problem.  Called before a
     * new search.  This resets the m_calls and m_failures counters.
     *
     * @param problem the problem with which this objective is associated.
     */
    virtual void connect(Problem& problem)
    {
        m_calls = 0;
        m_failures = 0;
        m_problem = &problem;
    }

    /**
     * Disconnect the objective from the problem object it is
     * connected to.  Called at the end of a search.
     */
    virtual void disconnect() { m_problem = 0; }

    /**
     * Check that the objective is satisfied.  The derived class
     * implementing this should update m_calls and m_failures.
     */
    virtual bool isSatisfied() const = 0;

    /**
     * Return the current state of the objective, i.e. a generic
     * pointer to a data structure to be defined in the derived
     * object, storing whatever is needed to restore the state of this
     * objective later on.  This is useful in the refutation analysis,
     * where we'll need to restore the state of the objective when
     * analyzing the leftovers' refutation.
     */
    virtual void* getState() const = 0;

    /**
     * Restore the state of the objective function to what it was at
     * the time getState() was called.
     *
     * @return state a pointer to the location where the state was
     * stored.
     */
    virtual void restoreState(void* state) = 0;

    /**
     * Deallocate the buffer used to store a state.  This method
     * exists to allow Objectives to store objects in that buffer and
     * be able to properly call the destructors for those objects.
     */
    virtual void clearState(void* state) const = 0;

    /// Return the name of the objective.
    const wstring& name() const { return m_name; }

    /// Return the number of times the objective has been called.
    ulonglong calls() const { return m_calls; }

    /// Return the number of times the objective has failed.
    ulonglong failures() const { return m_failures; }

    /// Return the problem object to which this objective is attached.
    const Problem& problem() const { return *m_problem; }

    /// Print the objective at the given stream.
    virtual wostream& print(wostream& wos) const
    {
        wos << L"Objective function '" << name()
            << L"': calls=" << calls()
            << L", failures=" << failures() << endl;
        return wos;
    }

    /// Output operator.
    friend CSP_API wostream& operator<<(
        wostream& wos, const Objective& objective)
    {
        return objective.print(wos);
    }

  protected:
    /// The name of this objective.
    wstring m_name;

    /// The number of times this objective has been called.
    mutable ulonglong m_calls;

    /// The number of times this objective has stopped the search.  We
    /// keep failures rather than successes because we expect fewer of
    /// them (and thus less bookkeeping).
    mutable ulonglong m_failures;

    /// The problem object to which this objective is attached.
    Problem* m_problem;
};


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_Objective_H

// Local Variables:
// mode: C++
// End:
