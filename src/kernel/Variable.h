// Variable.h -- The interface to the base class of all CSP
// variables.

/*
 * Copyright (C) 1997-1998, 2003-2006 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Variable.h,v 1.85 2006/08/11 18:47:10 tudor Exp $

#ifndef _CSP_KERNEL_Variable_H
#define _CSP_KERNEL_Variable_H


CSP_NAMESPACE_BEGIN(csp);
class CSP_API Variable;
CSP_NAMESPACE_END(csp);


#if defined(__GNUG__)
namespace __gnu_cxx
{
    template<> struct hash<const csp::Variable*> {
        size_t operator()(const csp::Variable* variable) const {
            return reinterpret_cast<size_t>(variable); }
    };

    template<> struct hash<csp::Variable*> {
        size_t operator()(const csp::Variable* variable) const {
            return reinterpret_cast<size_t>(variable); }
    };
}
#endif // __GNUG__


CSP_NAMESPACE_BEGIN(csp);


/// A id-based hash of variable pointers.
#if defined(__GNUG__)
typedef hash_set<
    csp::Variable*,
    csp::hash_id<csp::Variable*>,
    csp::equal_id<csp::Variable*> > vhash_type;
#elif defined(_MSC_VER)
typedef hash_set<
    csp::Variable*,
    hash_compare<
        csp::Variable*,
        csp::less_id<csp::Variable*> > > vhash_type;
#endif

/// Non-constant iterator through a hash of Variable pointers.
typedef vhash_type::iterator vhash_iterator;

/// Constant iterator through a hash of Variable pointers.
typedef vhash_type::const_iterator vhash_const_iterator;


/// A list of Variable pointers.
typedef list<Variable*> vlist_type;

/// Non-constant iterator through a list of Variable pointers.
typedef vlist_type::iterator vlist_iterator;

/// Constant iterator through a list of Variable pointers
typedef vlist_type::const_iterator vlist_const_iterator;


class CSP_API Problem;
class CSP_API Constraint;


/**
 * The base class of all the CSP variables.
 */
/// Base class for CSP variables.
class CSP_API Variable
{
  public:
    /// Iterator through a vector of constraints.
    typedef FastVector<Constraint*>::const_iterator constraint_iterator;

    /**
     * Create a variable object.
     *
     * @param problem the problem in which the variable is involved.
     */
    Variable(const Problem& problem);

    /// Destructor.  Values must be deallocated here.
    virtual ~Variable();

    /// Return the variable's id.
    id_t id() const { return m_id; }

    /**
     * Return the variable's name, if the derived class decided to
     * assign it one.  The default is to return the variable's id
     * as a string.
     *
     * @return the variable's name.
     */
    virtual wstring name() const;

    /**
     * Return the variable's drawing color, if the derived class decided
     * to assign it one.  The default color is "gray".
     *
     * @return the variable's color.
     */
    virtual wstring color() const { return L"gray"; }

    /**
     * Return the variable's text color, if the derived class decided
     * to assign it one.  The default color is "black".
     *
     * @return the variable's text color.
     */
    virtual wstring textColor() const { return L"black"; }

    /**
     * Return the variable's drawing shape, if the derived class decided
     * to assign it one.  The default color is "ellipse".
     *
     * @return the variable's shape.
     */
    virtual wstring shape() const { return L"ellipse"; }

    /// Set the variable's id.
    void setId(id_t id) { m_id = id; }

    /**
     * Hook to allow the solver to mark this variable as belonging to
     * a backdoor.  This can be used to change the variable's
     * graphical attributes for more useful graphs.  The Solver object
     * calls this hook to update the variable's status whenever a new
     * solution is found.
     *
     * @param status `true' if the variable is a backdoor, `false'
     * otherwise.
     */
    virtual void setBackdoorStatus(bool status);

    /**
     * Hook to allow the solver to mark this variable as a backdoor
     * key.  This can be used to change the variable's graphical
     * attributes for more useful graphs.  The Solver object calls
     * this hook to update the variable's status whenever a new
     * solution is found.
     *
     * @param status `true' if the variable is a backdoor key,
     * `false' otherwise.
     */
    virtual void setBackdoorKeyStatus(bool status);

    /**
     * Hook to allow the solver to mark this variable as a branching
     * variable.  This can be used to change the variable's graphical
     * attributes for more useful graphs.  The Solver object calls
     * this hook to update the variable's status whenever a new
     * solution is found.
     *
     * @param status `true' if the variable is a branching variable,
     * `false' otherwise.
     */
    virtual void setBranchingStatus(bool status);

    /// Return the problem to which this variable belongs to.
    const Problem& problem() const { return m_problem; }

    /**
     * Add a new constraint to this variable.
     *
     * @param constraint the constraint to be added.
     * @return the iterator where the constraint was inserted.
     */
    constraint_iterator add(Constraint& constraint)
    {
        return m_activeConstraints.insert(&constraint);
    }

    /**
     * Remove a constraint from this variable.
     *
     * @param constraint the constraint to be removed.
     * @param recursive `true' if this variable is to be removed
     * from constraint also.
     */
    void remove(Constraint& constraint, bool recursive = false);

    /// Return the number of values in the domain of the variable.
    size_t values() const { return m_domain.size(); }

    /**
     * Return the value of the variable.  Should only be used after
     * the variable has been instantiated.
     */
    Value& value() const
    {
        assert(size_eq(m_domain, 1));
        return *m_domain.front();
    }

    /**
     * Return the value with the given id.
     *
     * @param id the id of the value to be looked for.
     * @return a reference to the value found.
     */
    Value& value(id_t id) const;

    /// Return an iterator to the first value.
    Domain::iterator beginValues() { return m_domain.begin(); }

    /// Return an iterator past the last value.
    Domain::iterator endValues() { return m_domain.end(); }

    /// Return an iterator to the first value.
    Domain::const_iterator beginValues() const { return m_domain.begin(); }

    /// Return an iterator past the last value.
    Domain::const_iterator endValues() const { return m_domain.end(); }

    /// Return an iterator to the first active constraint.
    constraint_iterator beginConstraints() const
    {
        return m_activeConstraints.begin();
    }

    /// Return an iterator past the last active constraint.
    constraint_iterator endConstraints() const
    {
        return m_activeConstraints.end();
    }

    /// Return an iterator to the first inactive constraint.
    constraint_iterator beginInactiveConstraints() const
    {
        return m_inactiveConstraints.begin();
    }

    /// Return an iterator past the last inactive constraint.
    constraint_iterator endInactiveConstraints() const
    {
        return m_inactiveConstraints.end();
    }

    /// Get the domain of a variable.
    Domain& domain() { return m_domain; }

    /// Get the domain of a variable.
    const Domain& domain() const { return m_domain; }

    /// Return the number of active constraints in this variable.
    size_t constraints() const { return m_activeConstraints.size(); }

    /// Return the number of inactive constraints in this variable.
    size_t inactiveConstraints() const { return m_inactiveConstraints.size(); }

    /// Return the number of hidden constraints in this variable.
    size_t hiddenConstraints() const;

    /**
     * Return the current degree of this variable.  Note that this is the
     * same as constraints(), since the degree of the variable is given
     * by the number of active constraints related to it.
     */
    size_t degree() const { return constraints(); }

    /**
     * Return the current weighted degree of this variable.  The
     * weight of a constraint is 1 plus the number of times that
     * constraint has failed.  The weighted degree of a variable is
     * the sum of all the weights of all the constraints involving
     * that variable and at least one other unassigned variable.
     */
    ulonglong weightedDegree() const;

    /// Increment the number of domain wipe-outs for this variable.
    void incrementDomainWipeouts() { m_domainWipeouts++; }

    /// Return the number of domain wipe-outs for this variable.
    ulonglong domainWipeouts() const { return m_domainWipeouts; }

    /// Return `true' if this is a `past' variable.
    bool isPast() const { return m_past; }

    /// Return `true' if this is a `current' variable.
    bool isCurrent() const { return m_current; }

    /// Return `true' if this is a `future' variable.
    bool isFuture() const { return m_future; }

    /// Return `true' if the variable is instantiated.
    bool isInstantiated() const {
        return m_instantiationDepth != DepthOfUninstantiated; }

    /// Return the instantiation depth.
    int instantiationDepth() const { return m_instantiationDepth; }

    /// Return `true' if the variable is marked as pre-instantiated.
    bool isPreInstantiated() const {
        return m_instantiationDepth == DepthOfPreInstantiated; }

    /// Return the set of values that have been removed from the
    /// current variable (per depth).
    const vector<Domain*>& diffs() const { return m_savedDiffs; }

    /**
     * This method doesn't actually save the current state of the
     * variable, it just records the fact that the corresponding
     * `restoreDiffs()' call should restore the domain of the variable
     * to the state it was in at the time `saveDiffs()' was called.
     * Note however that this should not be thought of as a general
     * mechanism for saving/restoring variables - it is just a
     * mechanism that allows the library to control the modifications
     * done by filters to the domains of uninstantiated variables.
     *
     * The basic idea is this.  In the branching algorithm a variable
     * is selected according to the heuristics in place and
     * instantiated, then the state of all the remaining
     * (uninstantiated) variables is saved.  The next thing to do is
     * check whether or not the instantiation breaks any constraint,
     * so the filter gets called.  It saves the current state of all
     * the uninstantiated variables and then attempts to restore
     * consistency by trying to eliminate all the values that are no
     * longer supported, potentially modifying the domains of the
     * variables.
     *
     * If the filter fails to restore consistency, then it undoes all
     * the changes to the domains of the variables.  However, if the
     * filter succeeds, the restauration of the domain of the
     * variables has to be postponed until the resulting subproblem is
     * solved because the subproblem has to be solved with the
     * modifications performed by the filter in place.
     *
     * Note that the mechanism for saving/restoring/postponing the
     * state of variables is capable of figuring out the exact state
     * that needs to be restored.  That is, a call to restoreDiffs()
     * does not necessarily match a call to saveDiffs() - it can
     * restore the changes performed by a number of addDiffs()s at
     * different depths, such that the state matches the previous
     * state at that depth.  That's because a filter can modify a
     * variable several times during a single call, since the values
     * of a variable can be inconsistent with different constraints.
     */
    void saveDiffs() { m_depth++; }

    /**
     * Restore the domain of the variable to the domain it had at the
     * time `saveDiffs()' was called for it.
     */
    void restoreDiffs();

    /**
     * Postpone the latest saved differences for the domain of this
     * variable.  This usually happens when the algorithm can succesfully
     * propagate the constraints on a variable.  The differencess are
     * merged into the previous level differences on the stack of saved
     * domain differences.
     */
    void postponeDiffs();

    /**
     * This method does the actual saving of the domain of the variable.
     * It should be called only when the variable is actually modified,
     * to avoid unnecessary save/restore operations.  The `domain' passed
     * as an argument contains the values that have been removed from the
     * variable's domain in the current modification.  We only save the
     * difference between the old state of the domain and the new one, to
     * keep memory usage within reasonable limits.  `addDiffs()' can be
     * called multiple times - the values are merged with the previously
     * saved values.  `addDiffs()' will _move_ the values from the domain
     * specified as a parameter to its stack of removed values.
     *
     * @param diffs a domain containing the values removed.
     */
    void addDiffs(Domain& diffs);

    /**
     * Given a value from the domain of this variable and a constraint
     * in which this variable is involved, this function looks for
     * a support on that constraint.  This is done by temporary setting
     * the domain of this variable to `value' and the domain of its
     * pair, in turn, to all its values.
     *
     * @param value the value requiring a support.
     * @param constraint the constraint related to this variable.
     * @param pair the pair of this variable on the given constraint,
     * for efficiency reasons.
     * @return pointer to a value in pair's domain supporting `value',
     * or 0 if no such value exists.
     */
    Value* findSupport(
        Value& value,
        const Constraint& constraint,
        Variable& pair);

    /// Pre-instantiate the variable.  Using postUninstantiate() to
    /// undo this when done is required.
    void preInstantiate() { instantiate(DepthOfPreInstantiated); }

    /// Uninstantiate a (pre-instantiated) variable.
    void postUninstantiate() { uninstantiate(DepthOfUninstantiated); }

    /**
     * Move from the domain of the variable into `diffs' all the
     * values that are `consistent' or `inconsistent' with the given
     * constraint.  Beware that it is possible for this method to
     * empty the domain of the current variable.  Such a situation is
     * normal and should be taken care of by the calling method.
     *
     * @param constraint the constraint to be checked.
     * @param diffs the `Domain' object where changes should be stored.
     * @param consistent `true' if you want to prune consistent
     * values, `false' otherwise.
     * @return the number of values removed (i.e. diffs.size()).
     */
    size_t prune(
        const Constraint& constraint,
        Domain& diffs,
        bool consistent = false);

    /**
     * Sort the domain of the variable in increasing order of ID of
     * the values.
     */
    void sortDomain() { m_domain.sort(id_less<const Value*>()); }

    /// Print the variable at the given stream.
    virtual wostream& print(wostream& wos) const;

    /// Print the variable at the given stream.
    friend CSP_API wostream& operator<<(
        wostream& wos, const Variable& variable)
    {
        return variable.print(wos);
    }

  protected:
    static const int DepthOfUninstantiated = INT_MIN;
    static const int DepthOfPreInstantiated = -1;

    /// Add a new value to this variable's domain.
    void add(Value& v)
    {
        if (v.id() == NoId)
            v.setId(m_nextValueId++);

        m_domain.push_back(&v);
    }

    /// Remove a value from this variable's domain.
    void remove(Value& v)
    {
        Domain::iterator i = find(m_domain.begin(), m_domain.end(), &v);
        assert(i != m_domain.end());
        assert(*i == &v);
        v.setId(NoId);
        m_domain.erase(i);
        m_nextValueId--;
    }

  private:
    /// Copy constructor.  Not supported.
    Variable(const Variable&);

    /// Assignment operator.  Not supported.
    Variable& operator=(const Variable&);

    /// This method activates the given constraint for this variable.
    void activateConstraint(const Constraint& constraint);

    /// This method deactivates the given constraint for this variable.
    void deactivateConstraint(const Constraint& constraint);

    /// This method hides the given constraint for this variable.
    void hideConstraint(const Constraint& constraint);

    /// This method unhides the given constraint for this variable.
    void unhideConstraint(const Constraint& constraint);

    /////////////////////////////////////////////////
    // These should only be called from `Solver'.  //
    /////////////////////////////////////////////////

    friend class Solver;

    /// Set the `past' flag of this variable.
    void setPastFlag(bool past) { m_past = past; }

    /// Set the `current' flag of this variable.
    void setCurrentFlag(bool current) { m_current = current; }

    /// Set the `future' flag of this variable.
    void setFutureFlag(bool future) { m_future = future; }

    /**
     * Instantiate the variable.
     *
     * @param depth the depth at which the instantiation occured.
     */
    void instantiate(int depth);

    /**
     * Uninstantiate the variable.
     *
     * @param depth the depth to mark the variable with.
     */
    void uninstantiate(int depth = DepthOfUninstantiated);

    /**
     * Hide all the constraints that are active in this variable at
     * the current depth.  Hide them in the other variables involved
     * in them too.
     */
    void hideConstraints();

    /**
     * Bring the active constraints at the given depth back from hiding.
     *
     * @param depth the hiding depth for which hidden constraints should
     * be reactivated.
     */
    void unhideConstraints(int depth);

    /**
     * Append to the given hash of variables all the variables that can
     * be reached directly from this variable through active constraints.
     *
     * @param reachableVariables the hash to append reachable variables to.
     */
    void getReachableVariables(vhash_type& reachableVariables) const;

    /**
     * Add one more hiding level to the stack of hiding levels
     * associated with this variable, in preparation for restricting
     * the search to a subset of variables that excludes some variables
     * connected to it through constraints.
     */
    void createHidingDepth();

    /**
     * Return the current hiding depth of this variable.
     *
     * @return the hiding depth of this variable.
     */
    int hidingDepth() const { return m_hiddenConstraints.size() - 1; }

    //////////////////////////////////////////////////
    // These should only be called from `Problem'.  //
    //////////////////////////////////////////////////

    /// The Problem class needs access to some of the Variable's internals.
    friend class Problem;

    /**
     * This function performs whatever initializations are necessary
     * for the variable before starting a new search.  Right now it
     * resets the variable's temporal flags.  Make sure you call it
     * from derived classes.
     */
    virtual void init()
    {
        m_past = false;
        m_current = false;
        m_future = true;
        m_domainWipeouts = 0;
    }

    /// Cleanup.  Make sure you call this from derived classes.
    virtual void done() {}

    /**
     * Return `true' if the variable is internally consistent,
     * i.e. there are no inactive constraints connecting it to active
     * variables.  Used for debugging only.
     *
     * @return `true' if the variable is internally consistent.
     */
    bool isInternallyConsistent();

    /// The variable's id.
    id_t m_id;

    /// The variable's problem.
    const Problem& m_problem;

    /// The set of active constraints.
    FastVector<Constraint*> m_activeConstraints;

    /// The set of inactive constraints.
    FastVector<Constraint*> m_inactiveConstraints;

    /// This variable's domain of values.
    Domain m_domain;

    /// The current depth of the variable in the save/restore stack.
    int m_depth;

    /// The instantiation depth.
    int m_instantiationDepth;

    /// The depths where diffs were saved.
    vector<int> m_savedDepths;

    /// Diffs from previous depths.
    vector<Domain*> m_savedDiffs;

    /// The next available id for a value belonging to this variable.
    id_t m_nextValueId;

    /// `true' for past variables.
    bool m_past;

    /// `true' for current variables.
    bool m_current;

    /// `true' for future variables.
    bool m_future;

    /**
     * This vector stores constraints that were active at the time
     * this variable was marked as hidden in the solver.  Active
     * constraints in hidden variables need to be deactivated and
     * hidden so that hidden variables cannot be reached through them.
     * A variable can only be hid once (from a certain depth down),
     * which at first might make it look as one vector of hidden
     * constraints per variable would be enough.  However, when a
     * constraint is marked as hidden, it is marked as such in all the
     * variables it involves.  Such variables may or may not be
     * hidden, and when we return from recursion, we want to be able
     * to unhide only those constraints (in a certain variable) that
     * have been disabled at that level in the recursion, and avoid
     * unhiding those other constraints that might have accumulated
     * from other variables at other depths.  Finally, as a solver
     * doesn't have to `restrict()' the search at every depth, the
     * `depth' in this vector doesn't necessarily match the depth of
     * the solver.
     */
    vector<vector<Constraint*>*> m_hiddenConstraints;

    // FIXME: It wouldn't be a bad idea to store the following fields
    // in a separate data structure that is only allocated when these
    // fields are actually needed.  They're used by heuristics.

    /**
     * This stores the number of times the variable's domain has been
     * wiped out as a result of propagations.
     */
    ulonglong m_domainWipeouts;
};


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_Variable_H

// Local Variables:
// mode: C++
// End:
