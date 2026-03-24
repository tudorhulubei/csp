// Constraint.h -- The interface of the abstract base class of all
// CSP constraints.

/*
 * Copyright (C) 1997, 1998, 2003-2006 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Constraint.h,v 1.80 2006/09/04 18:08:26 tudor Exp $

#ifndef _CSP_KERNEL_Constraint_H
#define _CSP_KERNEL_Constraint_H


CSP_NAMESPACE_BEGIN(csp);
class CSP_API Constraint;
CSP_NAMESPACE_END(csp);


#if defined(__GNUG__)
namespace __gnu_cxx
{
    template<> struct hash<const csp::Constraint*> {
        size_t operator()(const csp::Constraint* constraint) const {
            return reinterpret_cast<size_t>(constraint); }
    };

    template<> struct hash<csp::Constraint*> {
        size_t operator()(const csp::Constraint* constraint) const {
            return reinterpret_cast<size_t>(constraint); }
    };
}
#endif // __GNUG__


CSP_NAMESPACE_BEGIN(csp);


/// A id-based hash of constraint pointers.
#if defined(__GNUG__)
typedef hash_set<
    csp::Constraint*,
    csp::hash_id<csp::Constraint*>,
    csp::equal_id<csp::Constraint*> > chash_type;
#elif defined(_MSC_VER)
typedef hash_set<
    csp::Constraint*,
    hash_compare<
        csp::Constraint*,
        csp::less_id<csp::Constraint*> > > chash_type;
#endif

/// Non-constant iterator through a hash of Constraint pointers.
typedef chash_type::iterator chash_iterator;

/// Constant iterator through a hash of Constraint pointers.
typedef chash_type::const_iterator chash_const_iterator;


/// A list of Constraint pointers.
typedef list<Constraint*> clist_type;

/// Non-constant iterator through a list of Constraint pointers.
typedef clist_type::iterator clist_iterator;

/// Constant iterator through a list of Constraint pointers.
typedef clist_type::const_iterator clist_const_iterator;


class Filter;


/**
 * Abstract base class for defining CSP constraints.  Constraints are
 * of two types: intensional and extensional.
 *
 * Intensional constraints are described by a formula implemented in
 * their `check()' method.  `check()' should only be called when all
 * the variables involved in the constraint have been reduced to
 * singletons.  `check()' is called either from a binary filter like
 * AC3, or from `propagate()'.  If the constraints are binary, filters
 * like AC3 can use `check()' to propagate changes and restore
 * consistency.  However, for global constraints, trying all the
 * possible combinations of values would be impractical, and so the
 * filters expect `propagate()' to use knowledge about the semantic of
 * the constraint to restore generalized arc consistency (GAC) for
 * that constraint.  All-Different is an example of such a constraint.
 *
 * The default implementation of `propagate()' restores GAC for binary
 * constraints, so that propagate()-based filters such as
 * `csp::filters::Propagate' work with binary intensional constraints
 * but if knowledge about the semantic of the constraint can speed up
 * propagation, overriding the default `propagate()' is highly
 * recommended.
 *
 * Extensional constraints store the tuples of values that are allowed
 * or disallowed by the constraint.  One example is the Table
 * constraint, which implements GAC-Schema.  They have a `check()'
 * method that can be called from the filter for verification
 * purposes, however, unless the constraints are binary (in which case
 * a binary filter such as AC can do the propagation based on
 * `check()'), `propagate()' must do the filtration.
 */
/// Base class for CSP constraints.
class CSP_API Constraint
{
  public:
    /// Data structure used to store domain changes for variables.
    typedef hash_map<Variable*, Domain*> Changes;

    /// Iterator through the set of variables invovled in the constraint.
    typedef FastVector<Variable*>::const_iterator variable_iterator;

    /// Value used to mean the number of tuples allowed is not known.
    static const ulonglong UnknownTuples;

    /// Constructor.
    Constraint();

    /// Destructor.
    virtual ~Constraint();

    /**
     * Add a variable to the list of variables in this constraint.
     *
     * @param variable the variable to be added.
     * @return an iterator to the variable's position.
     */
    variable_iterator add(Variable& variable)
    {
        // FIXME: Throw exception!
        if (!m_open)
            abort();
        return m_variables.insert(&variable);
    }

    /**
     * Remove a variable from the list of variables involved in
     * this constraint.
     *
     * @param variable the variable to be removed.
     * @param recursive `true' if this constraint is to be
     * removed from `variable', `false' otherwise.
     */
    void remove(Variable& variable, bool recursive = false);

    /**
     * Open the constraint to more additions and removals of variables
     * and other operations that are supposed to be performed only
     * before the search starts.
     */
    virtual void open() { assert(!m_open); m_open = true; }

    /**
     * Mark the constraint as closed, i.e. disallow additions and
     * removals of variables.  Derived classes can decide to restrict
     * access to a closed constraint even more.
     */
    virtual void close() { assert(m_open); m_open = false; }

    /// Return `true' if the constraint is open, `false' otherwise.
    bool isOpen() const { return m_open; }

    /// Set the constraint's id.
    void setId(id_t id) { m_id = id; }

    /// Return the constraint's id.
    id_t id() const { return m_id; }

    /**
     * Return the constraint's name, if the derived class decided to
     * assign it one.  The default is to return the constraint's id
     * as a string.
     *
     * @return the constraint's name.
     */
    virtual wstring name() const;

    /**
     * Return the constraint's drawing color, if the derived class decided
     * to assign it one.  The default color is "black".
     *
     * @return the constraint's color.
     */
    virtual wstring color() const { return L"black"; }

     /**
     * Return the constraint's text color, if the derived class decided
     * to assign it one.  The default color is "black".
     *
     * @return the constraint's text color.
     */
    virtual wstring textColor() const { return L"black"; }

   /**
     * Return the constraint's active status.
     *
     * @return `true' if the constraint is active, `false' otherwise.
     */
    bool isActive() const { return m_active; }

    /// Activate the constraint.
    void activate() { assert(!isActive()); m_active = true; }

    /// Deactivate the constraint.
    void deactivate() { assert(isActive()); m_active = false; }

    /**
     * A constraint is considered `complete' if all the variables
     * involved have been instantiated.
     *
     * @return `true' if the constraint is `complete'.
     */
    bool isComplete() const
    {
        return m_instantiatedVariables == variables();
    }

    /**
     * Return `true' if this constraint involves the given variable,
     * `false' otherwise.
     *
     * @param variable the variable to be found in the list of variables
     * involved in this constraint.
     * @return return `true' if the given variable is found, `false' otherwise.
     */
    bool involves(const Variable& variable) const
    {
        return find(m_variables.begin(), m_variables.end(), &variable) !=
            m_variables.end();
    }

    /**
     * Given one variable involved in this (assumed binary) constraint,
     * this method will return the other variable (the pair).
     *
     * @param variable one of the variables involved in the constraint.
     * @return the other variable involved in the constraint.
     */
    Variable& pair(const Variable& variable) const
    {
        assert(variables() == 2);
        assert(m_variables[0]);
        assert(m_variables[1]);
        assert(m_variables[0] != m_variables[1]);
        assert(&variable == m_variables[0] || &variable == m_variables[1]);
        return (&variable == m_variables[0]) ?
            *m_variables[1] : *m_variables[0];
    }

    /**
     * Return the number of variables involved in the constraint.
     *
     * @return the number of variables involved in the constraint.
     */
    size_t variables() const { return m_variables.size(); }

    /// Same as `variables()'.  Return the order of the constraint.
    size_t order() const { return variables(); }

    /// Return `true' if the constraint has no variables.  More
    /// efficient than `order()==0' for higher-arity constraints.
    bool isEmpty() const { return m_variables.empty(); }

    /// Return `true' if the constraint is unary.  More efficient
    /// than `order()==1' for higher-arity constraints.
    bool isUnary() const { return size_eq(m_variables, 1); }

    /// Return `true' if the constraint is binary.  More efficient
    /// than `order()==2' for higher-arity constraints.
    bool isBinary() const { return size_eq(m_variables, 2); }

    /// Return `true' if the constraint is of a certain order.  More
    /// efficient than `order()==n' for higher-arity constraints.
    bool isOrder(size_t n) { return size_eq(m_variables, n); }

    /// Return an iterator to the first variable in this constraint.
    const variable_iterator beginVariables() const
    {
        return m_variables.begin();
    }

    /// Return an interator past the last variable in this constraint.
    const variable_iterator endVariables() const
    {
        return m_variables.end();
    }

    /**
     * Return the first instantiated/uninstantiated variable in the
     * constraint.  At least one such variable should exist at the
     * time of the call.
     *
     * @param instantiated `false' if looking for uninstantiated
     * variables, `true' if looking for instantiated variables.
     * @return the first matching variable.
     */
    Variable& findVariable(bool instantiated = false) const;

    /**
     * Check whether or not the constraint is satisfied by the current
     * assignments of its variables and update the constraint check
     * counters.  The implementation should work if the variables
     * involved have had their domain reduced to a single value,
     * regardless of wether they have been instantiated or not.
     * Calling this method is the proper way of verifying that a
     * constraint is satisfied.
     *
     * @return `true' if the constraint is satisfied, `false' otherwise.
     */
    bool isSatisfied() const
    {
        if (!g_debugging) m_checks++;
        if (check()) return true;
        if (!g_debugging) m_checkFailures++;
        return false;
    }

    /**
     * Return `true' if the constraint is generalized arc-consistent,
     * i.e. if any value in the domain of a variable involved in this
     * constraint is supported by at least one tuple that is currently
     * allowed by the constraint.  This method can be costly, and is
     * mainly used for debugging.
     *
     * @return `true' if the constraint is generalized arc-consistent,
     * `false' otherwise.
     */
    virtual bool isGAC();

    /**
     * Propagate this constraint.  If you decide to overwrite this
     * function, make sure the new implementation increments
     * m_propagations and m_propagationFailures.  The default
     * implementation returns `true' for empty and unary constraints,
     * performs propagation for binary constraints and aborts for
     * higher arity constraints (to force a proper implementation).
     *
     * @param filter the filter used; required to store diffs.
     * @param changes the set of variables involved in
     * this constraint that have been modified before the call.
     * Only these changes will be propagated.
     * @param effects if given, will be used to store the effects
     * of the propagation.
     * @return `true' if the propagation was successful, `false'
     * otherwise.
     */
    virtual bool propagate(
        csp::Filter& filter,
        const Changes& changes,
        Changes& effects = *static_cast<Changes*>(0));

    /**
     * Return `true' if `propagate()' always restores Generalized Arc
     * Consistency, `false' otherwise.  The default implementation
     * returns `true' for constraints with arity less than or equal to
     * 2, `false' otherwise.  This should be kept in sync with the
     * behavior of `propagate()'.
     */
    virtual bool restoresGAC() const;

    /**
     * Check if the constraint is satisfied by the assignment of
     * `value' to `variable'.  This is for unary constraints.
     *
     * @param variable the variable involved in the unary constraint.
     * @param value the value to be assigned to the variable.
     * @return `true' if the assignment is allowed, `false' otherwise.2
     */
    bool tryOut(
        Variable& variable,
        Value& value) const;

    /**
     * Check if the constraint is satisfied by the assignment of
     * `value0' to `variable0' and `value1' to `variable1'.  This is
     * for binary constraints.
     *
     * @param variable0 one of the variables involved in the binary
     * constraint.
     * @param value0 the value to be assigned to `variable0'.
     * @param variable1 the other variable involved in the binary
     * constraint.
     * @param value1 the value to be assigned to `variable1'.
     * @return `true' if the tuple formed by the two assignments is
     * allowed by the constraint, `false' otherwise.
     */
    bool tryOut(
        Variable& variable0,
        Value& value0,
        Variable& variable1,
        Value& value1) const;

    /**
     * Return the number of tuples currently allowed by the
     * constraint.  If the constraint is unary, the value returned is
     * the number of values in the domain of the only variable
     * involved.  For binary constraints, the default behavior is to
     * actually try out all the possible combinations and compute the
     * exact number.  These are the most common cases, so it makes
     * sense to implement them.  All other types of constraints must
     * provide an alternative implementation, as the default
     * implementation simply returns Constraint::UnknownTuples.
     *
     * Little in the library code depends on this, the number of
     * consistent tuples is only printed in the textual description of
     * the constraint, so when computing it is too expensive it is
     * safe to simply return Constraint::UnknownTuples.
     * Solver::constrainedness() will return a bogus value, but that's
     * pretty much it.
     *
     * @return the number of consistent tuples currently allowed by
     * the constraint.
     */
    virtual ulonglong consistentTuples() const;

    /**
     * Return the maximum number of tuples allowed by the constraint,
     * which is the product of the domain sizes of all the variables
     * involved in the constraint.
     */
    ulonglong maxTuples() const;

    /**
     * Return the constraint's tightness, i.e.
     * 1-consistentTuples()/maxTuples().
     */
    long double tightness() const
    {
        return 1 - static_cast<long double>(consistentTuples()) / maxTuples();
    }

    /**
     * Return `true' if the constraint's tightness is 0 (i.e. all
     * tuples are allowed), `false' otherwise.  The default
     * implementation works for unary and binary constraints, and
     * simply returns `false' for higher arity constraints, because in
     * general, for such constraints it would be impractical to verify
     * all the allowed tuples without additional knowledge about the
     * constraint's semantics.  However, the function is virtual and
     * can be overwritten in a derived class if an efficient method of
     * determining the number of allowed tuples can be implemented.
     *
     * Removing loose constraints was something I thought at some
     * point might speed up things but didn't turn out to be so
     * spectacular, so unless it can be computed very quickly, you're
     * better off returning false.
     *
     * @return `true' if the constraint is loose, `false' otherwise.
     */
    virtual bool isLoose() const;

    /**
     * Return the number of tuples disallowed by the constraint.
     */
    virtual ulonglong inconsistentTuples() const
    {
        return maxTuples() - consistentTuples();
    }

    /**
     * Return the number of constraint checks for this constraint.
     *
     * @return the number of constraint checks for this constraint.
     */
    ulonglong checks() const { return m_checks; }

    /**
     * Return the number of constraint check failures for this constraint.
     *
     * @return the number of constraint check failures for this constraint.
     */
    ulonglong failures() const { return m_checkFailures; }

    /**
     * Return the number of constraint propagations for this constraint.
     *
     * @return the number of constraint propagations for this constraint.
     */
    ulonglong propagations() const { return m_propagations; }

    /**
     * Return the number of constraint propagation failures for this
     * constraint.
     *
     * @return the number of constraint propagation failures for this
     * constraint.
     */
    ulonglong propagationFailures() const { return m_propagationFailures; }

    /**
     * This performs a few initializations that are required before
     * starting a new search.  Make sure you call this from derived
     * classes.
     */
    virtual void init()
    {
        m_checks = 0;
        m_checkFailures = 0;
        m_propagations = 0;
        m_propagationFailures = 0;
        m_weight = 0;
    }

    /// Cleanup.  Make sure you call this from derived classes.
    virtual void done() {}

    /**
     * This method should be called early in Filter::propagate() to
     * establish initial consistency for this constraint.
     *
     * @param filter the filter to report changes to.
     * @param effects placeholder for the effects of establishing
     * consistency for the constraint.
     */
    virtual bool establishConsistency(Filter& filter, Changes& effects);

    /**
     * Return the number of instantiated variables involved
     * in this constraint.
     *
     * @return the number of instantiated variables involved
     * in this constraint.
     */
    size_t instantiatedVariables() const { return m_instantiatedVariables; }

    /**
     * Return the number of uninstantiated variables involved
     * in this constraint.
     *
     * @return the number of uninstantiated variables involved
     * in this constraint.
     */
    size_t uninstantiatedVariables() const
    {
        return variables() - m_instantiatedVariables;
    }

    /**
     * Update the internals of the constraint to reflect changes in
     * the domains of the variables involved.  This can be necessary
     * if the constraint keeps pointers to Value objects and those
     * pointers are no longer valid.
     */
    virtual void update() {}

    /// Increment the number of instantiated variables.
    void inc() { m_instantiatedVariables++; }

    /// Decrement the number of instantiated variables.
    void dec() { m_instantiatedVariables--; }

    /// Increment the constraint's weight.
    void incrementWeight() { m_weight++; }

    /// Adjust the weight by dividing with a fixed constant.
    void adjustWeight(double c);

    /**
     * Return the constraint's weight.
     *
     * @return the constraint's weight.
     */
    ulonglong weight() const { return m_weight; }

    /**
     * Print the constraint at the given stream.
     *
     * @param wos the output stream to print to.
     * @return the given stream.
     */
    virtual wostream& print(wostream& wos) const;

    /// The constraint's output operator.
    friend CSP_API wostream& operator<<(
        wostream& wos, const Constraint& constraint)
    {
        return constraint.print(wos);
    }

  protected:
    /**
     * Record the fact that certain values have been removed from the
     * domain of a variable.  This basically updates the data structure
     * used by propagate to pass around changes causing and caused by
     * propagation.
     *
     * @param variable the variable whose domain has been reduced.
     * @param diffs the set of values that have been removed.
     * @param effects the data structure that needs to be updated to
     * reflect the change.
     */
    static void recordRemovalInPropagate(
        Variable& variable,
        Domain& diffs,
        Changes& effects);

    /**
     * Save the state (current domain) of all the variables involved
     * in the constraint.
     */
    void saveState() const;

    /**
     * Restore the state (current domain) of all the variables
     * involved in the constraint.
     */
    void restoreState() const;

    /**
     * We keep a separate counter of constraint checks for each
     * constraint in order to allow at some point a local (or per
     * variable) analysis of the number of constraint checks.
     */
    mutable ulonglong m_checks;

    /**
     * We keep a separate counter of constraint check failures for
     * each constraint in order to allow at some point a local (or per
     * variable) analysis of the number of constraint check failures.
     */
    mutable ulonglong m_checkFailures;

    /**
     * We keep a separate counter of constraint propagations for each
     * constraint in order to allow at some point a local (or per
     * variable) analysis of the number of constraint propagations.
     * This should be incremented in each call to `propagate()'.
     */
    mutable ulonglong m_propagations;

    /**
     * We keep a separate counter of constraint propagation failures
     * for each constraint in order to allow at some point a local (or
     * per variable) analysis of the number of constraint
     * propagations.  This should be incremented in each failed call
     * to `propagate()'.
     */
    mutable ulonglong m_propagationFailures;

  private:
    /// Copy constructor.  Not supported.
    Constraint(const Constraint&);

    /// Assignment operator.  Not supported.
    Constraint& operator=(const Constraint&);

    /*
     * This method must be implemented by all constraint classes.  It
     * should check whether or not the constraint is satisfied by the
     * current assignments of its variables.  The implementation
     * should work if the variables involved have had their domain
     * reduced to a single value, regardless of wether they have been
     * instantiated or not.
     *
     * @return `true' if the constraint is satisfied, `false' otherwise.
     */
    virtual bool check() const = 0;

    /**
     * This method is used internally to propagate unary constraints.
     * Same parameters and returned value as propagate().
     */
    bool propagateUnary(
        csp::Filter& filter,
        const Changes& changes,
        Changes& effects);

    /**
     * This method is used internally to propagate binary constraints.
     * Same parameters and returned value as propagate().
     */
    bool propagateBinary(
        csp::Filter& filter,
        const Changes& changes,
        Changes& effects);

    /// The constraint's id.
    int m_id;

    /// `true' if the constraint is active, `false' otherwise.
    bool m_active;

    /// The variables involved in the constraint.
    FastVector<Variable*> m_variables;

    /// The number of instantiated variables in `m_variables'.
    size_t m_instantiatedVariables;

    /// `true' if the constraint is open, i.e. variables can be added
    /// and removed, `false' otherwise.
    bool m_open;

    /**
     * The constraint's weight, given by the number of times the
     * constraint has been violated (when using backwards-checking),
     * or the number of domain wipe-outs caused (when using
     * forward-prunning or arc-consistency).  This is updated on
     * Filter::recordFailure().
     */
    ulonglong m_weight;
};


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_Constraint_H

// Local Variables:
// mode: C++
// End:
