// Filter.h -- The interface to the base class of all CSP filters.

/*
 * Copyright (C) 1997, 1998 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Filter.h,v 1.68 2007/01/23 06:24:14 tudor Exp $

#ifndef _CSP_KERNEL_Filter_H
#define _CSP_KERNEL_Filter_H


CSP_NAMESPACE_BEGIN(csp);


class CSP_API Retraction;


/**
 * The base class of all the filters.
 */
/// Base class of all CSP filters.
class CSP_API Filter
{
  public:
    /**
     * Constructor for various filters.
     *
     * @param fullName the name of the filter flavor.
     * @param shortName the name of the filter flavor.
     * @param problem the problem to be solved.
     * @param retraction the retraction method to be used.
     */
    Filter(
        const wstring& fullName,
        const wstring& shortName,
        Problem& problem,
        Retraction& retraction) :
        m_fullName(fullName),
        m_shortName(shortName),
        m_problem(problem),
        m_retraction(retraction),
        m_restoresGAC(false) {}

    virtual ~Filter() {}

    /// Return the filter's name.
    const wstring name() const {
        return m_fullName + L" (" + m_shortName + L")"; }

    /// Return the filter's full name.
    const wstring& fullName() const { return m_fullName; }

    /// Return the filter's short name.
    const wstring& shortName() const { return m_shortName; }

    /// Return the problem being filtered.
    const Problem& problem() const { return m_problem; }

    /// Return the problem being filtered.
    Problem& problem() { return m_problem; }

    /**
     * Return the retraction method to which the filter reports domain
     * changes and failures.
     */
    const Retraction& retraction() const { return m_retraction; }

    /**
     * Return the retraction method to which the filter reports domain
     * changes and failures.
     */
    Retraction& retraction() { return m_retraction; }

    /**
     * Record a domain change.  Report it to the retraction, if any.
     *
     * @param variable the variable whose domain has been changed.
     * @param constraint the constraint that caused the domain change.
     */
    void recordDomainChange(
        Variable& variable,
        Constraint& constraint);

    /**
     * Record a filter failure.  Report it to the retraction, if any.
     * Also update the domain wipe-out counter associated with `variable'.
     *
     * @param variable the variable whose domain has been wiped out.
     * @param constraint the constraint causing the failure.
     */
    void recordFailure(
        Variable& variable,
        Constraint& constraint);

    /**
     * Update the number of failures for all the values involved in
     * the constraint check that caused the filter to fail.  Their
     * presence in the domain of their corresponding variable was
     * insufficient to keep the problem consistent.
     *
     * @param diffs the values that caused trouble.
     */
    void updateValueFailures(Domain& diffs);

    /**
     * Return `true' if this is a `GAC' filter, i.e. it always
     * restores generalized arc-consistency.  This is a very important
     * characteristic of a filter, mainly because the solver needs to
     * know whether or not the filter does that.  If the filter
     * restores generalized arc consistency, the solver can deactivate
     * constraints that connect current variables with past ones (thus
     * avoiding unnecessary constraint checks).
     *
     * To better understand the problem, you have to remember that the
     * library allows the solver to modify more than one variable at a
     * given depth.  That is, there is no guarantee that there will be
     * a unique `current' variable at any given depth.  One could
     * presumably write a branching method where at every depth it
     * instantiates an arbitrary number of variables.
     *
     * The reason backward constraints cannot be deactivated in
     * filters that do not restore generalized arc consistency has to
     * do with the case when more than one variable is modified at a
     * given depth (and the filter is ran with `modified' containing
     * more than one variable.  Take `forward pruning' for an example.
     * In theory, it is a forward filter, so we don't need to look
     * back at the past variables.  But if more than one variable is
     * modified at a given depth, then we can come up with a small
     * example where forward prunning would allow the solver to add to
     * the partial solution instantiations that are not consistent
     * with each other (even though they are consistent with all the
     * past and future variables).  This can happen for instance if at
     * depth `d' we select variable X and Y, run the `forward pruning'
     * filter and if that succedes, we add X and Y to the partial
     * solution.  If X and Y are indirectly linked one iteration
     * through (X Y) might not make the subproblem generalized
     * arc-consistent.
     *
     * `backward checking' works by verifying after each instantiation
     * that the instantiation of the currently selected variable is
     * consistent with the instantiations of all the previously
     * instantiated variables.  Thus, if we remove the back
     * constraints, `backward checking' will not work.
     *
     * `backward checking' and `forward pruning' are not `GAC' filters.
     * filters because they do not restore generalized arc consistency.
     *
     * The returned value of this function is valid only between calls
     * to `init()' and `done()'.
     *
     * @return `true' if the filter restores generalized arc consistency,
     * `false' otherwise.
     */
    bool restoresGAC() const { return m_restoresGAC; }

    /**
     * There are two ways in which consistency can be restored.  One
     * is to verify that each value in the domain of each variable has
     * support in the domains of the other variables involved in each
     * constraint.  This works reasonably well for binary constraints
     * and is the method used in implementing arc-consistency (AC)
     * filters, as well as backward checking (BC) and forward pruning
     * (FP).  This however can be extremely inefficient for higher
     * arity constraints, due to their combinatorial nature.  To
     * address this issue, an alternative method of restoring
     * consistency can be implemented using the propagate() method of
     * each constraint, which can re-establish consistency for each
     * type of constraint using an algorithm that is specific to that
     * constraint, and can thus be far more efficient.
     *
     * The downside of a filter based on Constraint::propagate() is
     * that to be efficient it requires the set of values that have
     * been removed from each variable.  This way it can only call
     * Constraint::propagate() for the relevant constraints.  Ever
     * since the inception of this library, the idea was to allow the
     * branching method to manipulate the Domain object of each
     * variable in whatever way it sees fit, and thus the burden of
     * determining what has been removed is with the library's core.
     * propagate()-based filters require that the library provides the
     * sets of values removed from the domain of each variable that
     * has been selected and modified at the current depth.  This is
     * extra work for the library, and this method specifies whether
     * or not it is actually needed.
     *
     * @return `true' if the filter requires diffs, `false' otherwise.
     */
    virtual bool diffsRequired() const { return false; }

    /**
     * Return `true' if the current subproblem is generalized arc
     * consistent.
     *
     * @param debugging set to `true' if called in debug-only code so
     * that constraints that are not normally called in production
     * code are not counted.
     */
    bool subProblemIsGAC(bool debugging) const;

    /**
     * Return `true' if the filter performs no consistency checks
     * whatsoever.  This is important because it can lead the search
     * to a fringe node even when a solution has not been found.
     */
    virtual bool isDummy() const { return false; }

    /**
     * Initializate the filter.  Obviously, the search can be
     * restarted and we need to reinitialize the filter every time
     * that happens.  This method can be overwritten if its default
     * implementation is not suitable for a particular filter, but you
     * should call it anyway from the derived class' init() method (as
     * the first thing you do there!).
     *
     * @param uninstantiatedVariables the list of uninstantiated variables.
     * @param propagate `true' if propagate() should be called.
     * @return `true' if the initialization succeeded, `false' otherwise.
     */
    virtual bool init(
        const vlist_type& uninstantiatedVariables,
        bool propagate = true);

     /**
     * Clean up the filter.  This method can be overwritten if its
     * default implementation (which doesn't do anything) is not
     * suitable for a particular filter, but you should call it anyway
     * from the derived class' done() method.
     */
    virtual void done() { m_restoresGAC = false; }

    /**
     * This method does the actual constraint propagation.  The
     * `changes' data structure has a crucial role in the structure of
     * a filter.  Forward pruning removes from the domains of the
     * uninstantiated variables all the values inconsistent with the
     * variables that have just been instantiated/modified (which
     * should be in `changes').  Backward checking works by ensuring
     * that the variables that have just been instantiated are
     * consistent with all the variables instantiated before it.
     * Without `changes', none of these filters would work.
     *
     * Even more advanced filters (like AC-3) might use it, for
     * instance if it is possible to restore arc consistency only
     * locally.
     *
     * Note that propagate() should check constraints between
     * instantiated variables too, if those instantiated variables are
     * marked as current.  See Solver::autoSelectVariables() for
     * details.
     *
     * Variables whose domains get reduced to a single value in
     * propagate() will not be considered instantiated until
     * Solver::branch() is called recursively.
     *
     * This function shouldn't attempt to modified instantiated
     * variables.  It can inspect them, their domains and/or
     * constraints, but it's not allowed to change them.
     *
     * @param uninstantiatedVariables the list of variables that are not
     * yet instantiated.
     * @param changes the set of variables whose domain have been
     * modified since this method has last been called, together with
     * a Domain object containing those changes.  It is the
     * responsability of this method to deallocate those domains.
     * Upon return from this function, `changes' will be empty.
     * @param keepChanges if `false', propagate will restore the domains of
     * all variables regardless of whether or not the propagation was
     * successful.  This can be useful if the solver just wants
     * to know whether or not a successful propagation would be possible,
     * w/o actually causing the changes immediately.
     * @return `true' on success, `false' on failure.
     */
    virtual bool propagate(
        const vlist_type& uninstantiatedVariables,
        Constraint::Changes& changes,
        const bool keepChanges = true) = 0;

    /**
     * Return the list of variables whose domains have been modified
     * in the most recent call to propagate().
     *
     * @return the list of variables whose domains have been
     * modified in the most recent call to propagate().
     */
    const hash_set<const Variable*>& prunedVariables() const
    {
        return m_prunedVariables;
    }

    /**
     * Notify the filter that the solver decided to restrict the
     * problem to a certain subset of variables (in addition to the
     * variables that have already been instantiated, of course).
     *
     * @param variables the set of uninstantiated variables to
     * restrict the search to.
     */
    virtual void restrict(const vlist_type& variables);

    /**
     * Notify the filter that the effects of the latest call to
     * `restrict()' are to be undone.
     */
    virtual void unrestrict() {}

    /**
     * Print algorithm information at the given stream.
     *
     * @param wos the output stream to print to.
     * @return the given stream.
     */
    virtual wostream& print(wostream& wos) const
    {
        return wos << L"Filter: " << name() << endl;
    }

    /**
     * Output operator for a filter.
     *
     * @param wos the stream to print the filter to.
     * @param filter the filter to print.
     * @return wos.
     */
    friend CSP_API wostream& operator<<(wostream& wos, const Filter& filter)
    {
        return filter.print(wos);
    }

    /**
     * Save the state (current domain) of all the variables in the given
     * list.  That list contains all the variables that presumably the filter
     * can modify.
     *
     * @param variables the list of variables for which the state is
     * to be saved.
     */
    static void saveState(const list<Variable*>& variables);

    /**
     * Restore the state (current domain) of all the variables in the given
     * list.  That list contains all the variables that presumably the filter
     * could have modified.
     *
     * @param variables the list of variables for which the state is
     * to be restored.
     */
    static void restoreState(const list<Variable*>& variables);

    /**
     * Postpone restauration of the state (current domain) of all the
     * variables in the given list.  That list contains all the variables
     * that presumably the filter could have modified.
     *
     * @param variables the list of variables for which the state is
     * to be postponed.
     */
    static void postponeState(const list<Variable*>& variables);

  private:
    /// The algorithm's full name.
    const wstring m_fullName;

    /// The algorithm's short/abbreviated name.
    const wstring m_shortName;

  protected:
    /// The problem at hand.
    Problem& m_problem;

    /// The retraction to which the filter reports failures.
    Retraction& m_retraction;

    /// Clear the list of pruned variables.  Call this early in propagate().
    void clearPrunedVariables() { m_prunedVariables.clear(); }

    /// Deallocate a csp::Constraint::Changes data strucure.
    static void deallocateChanges(csp::Constraint::Changes& changes);

    /**
     * Return a textual description of the changes specified in the
     * given data structure.
     *
     * @param changes a data structure containing domain changes
     * for various variables.
     * @return a string containing a textual description of the
     * data in `changes'.
     */
    static wstring print(const Constraint::Changes& changes);

  private:
    /// Copy constructor.  Not supported.
    Filter(const Filter&);

    /// Assignment operator.  Not supported.
    Filter& operator=(const Filter&);

    /**
     * Determine if the filter will restore generalized arc
     * consistency by querying all the constraints involved.
     *
     * @return `true' if the filter will restore generalized arc
     * consistency, `false' otherwise.
     */
    virtual bool computeGACBehavior() const = 0;

    /**
     * The set of variables that have been pruned by the most recent
     * propagate().
     */
    hash_set<const Variable*> m_prunedVariables;

    /// This keeps track of whether or not the filter restores GAC.
    /// It is (re)calculated on init().
    bool m_restoresGAC;
};


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_Filter_H

// Local Variables:
// mode: C++
// End:
