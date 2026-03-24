// Table.h -- Table-based global constraint interface.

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

// $Id: Table.h,v 1.28 2006/10/10 19:00:58 tudor Exp $

#ifndef _CSP_CONSTRAINTS_Table_H
#define _CSP_CONSTRAINTS_Table_H


#include "Tuple.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(constraints);


/**
 * Extensional "allowed" n-ary constraint.  This implements
 * GAC-Scheme.  See "Arc consistency for general constraint networks:
 * preliminary results" by Christian Bessiere and Jean-Charles Regin.
 * At some stage it might go further and implement an improved version
 * of that, as described in "A Fast Arc Consistency Algorithm for
 * n-ary Constraints" by Olivier Lhomme and Jean-Charles Regin.  In
 * fact, the implementation here does make the same assumption of
 * sorted tuples as in the latter paper, so that's what you should
 * read if you want to understand what's going on here.
 */
/// Global table-based constraint based on GAC-Schema.
class CSP_API Table :
    public Constraint
{
  public:
    /**
     * Implementation of a less-than ordering for Tuple objects.
     */
    /// Functor checking that tuple1 < tuple2.
    class CSP_API TupleLT
    {
      public:
        /// Constructor.
        TupleLT() {}

        /**
         * The actual comparison operator.
         *
         * @param tuple1 the first tuple.
         * @param tuple2 the second tuple.
         * @return `true' if the tuple1 comes before tuple2, `false' otherwise.
         */
        bool operator()(const Tuple* tuple1, const Tuple* tuple2);
    };

    /// Constructor.
    Table() : Constraint() {}

    /// Destructor.  Tuples must be deallocated here.
    virtual ~Table();

    /**
     * Propagate the effect of removing a given value from a given
     * variable.
     *
     * @param filter the filter to report changes to.
     * @param variable the variable from which the value is to be removed.
     * @param value the value that has to be removed.
     * @param effects placeholder for the effects of the removal.
     * @return `true' if the filtration has been successful, `false' if as
     * a result of the removal the constraint became unsatisfiable.
     */
    bool removeOneValue(
        Filter& filter,
        const Variable& variable,
        const Value& value,
        Changes& effects);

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

    /// This constraint restores global arc-consistency.
    virtual bool restoresGAC() const { return true; }

    /**
     * Propagate a set of changes on a given variable.
     *
     * @param filter the filter to report changes to.
     * @param variable the variable to propagate on.
     * @param removed the values that have been removed from the
     * variable's domain and whose effects need to be propagated.
     * @param effects placeholder for the effects of the propagation.
     * @return `true' if the propagation succeeded, `false'
     * otherwise.
     */
    bool propagateVariable(
        Filter& filter,
        const Variable& variable,
        const Domain& removed,
        Changes& effects);
        
    /**
     * Propagate a given set of changes.
     *
     * @param filter the filter to report changes to.
     * @param changes the set of changes that happened before
     * the call and which have to be propagated.
     * @param effects placeholder for the effects of the propagation.
     * @return `true' if the propagation succeeded, `false' otherwise.
     */
    virtual bool propagate(
        Filter& filter,
        const Changes& changes,
        Changes& effects);

    /**
     * Add a new allowed tuple to the constraint.  The Value object at
     * index `i' belongs to the domain of the Variable object at index
     * `i' in an imaginary vector made up of the variables involved in
     * this constraint, sorted by id.
     *
     * It would most certainly save time if tuples were added in a
     * sorted order, according to TupleLT.
     *
     * @param tuple the tuple to be added.
     */
    void add(Tuple& tuple) { addUnique(tuple, false); }

    /**
     * Remove a tuple from the set of tuples the constraint allows.
     *
     * @param tuple the tuple to be removed.
     */
    void remove(const Tuple& tuple);

    /**
     * Look for a given tuple in the set of tuples allowed by the
     * constraint.
     *
     * @param tuple the tuple to look for.
     * @param index the index of the tuple, if found.
     * @return true if the tuple was found, false otherwise.
     */
    bool find(const Tuple& tuple, size_t& index) const;

    /**
     * Return the number of variables involved in the constraint.  We
     * override the default to ensure constant time even if the
     * implementation of the default changes.
     *
     * @return the number of variables involved in the constraint.
     */
    size_t variables() const { return m_sortedVariables.size(); }

    /// Open the constraint (i.e. allow new variables and tuples to be
    /// added and removed.
    virtual void open();

    /// Close the constraint (i.e. disallow new variables and tuples
    /// from being added or removed.
    virtual void close();

    /**
     * Establish consistency for this constraint, without any
     * assumption that the constraint was consistent before the call.
     *
     * @param filter the filter to report changes to.
     * @param effects placeholder for the effects of the propagation.
     */
    virtual bool establishConsistency(
        Filter& filter,
        Changes& effects);

    /// Return the number of tuples allowed by the constraint.
    ulonglong tuples() const { return m_tuples.size(); }

    /**
     * Return the number of consistent tuples currently allowed by the
     * constraint.
     *
     * @return the number of consistent tuples currently allowed by
     * the constraint.
     */
    virtual ulonglong consistentTuples() const;

    /**
     * Return `true' if a tuple is consistent, `false' otherwise.  A
     * tuple is consistent if all the values still exist in the
     * domains of their corresponding variables.
     *
     * @param tuple the tuple to be checked.
     * @return `true' if the tuple is consistent, `false' otherwise.
     */
    bool isConsistent(const Tuple& tuple) const;

    /**
     * Return `true' if a tuple is consistent, `false' otherwise.  A
     * tuple is consistent if all the values still exist in the
     * domains of their corresponding variables.
     *
     * @param index the index of the tuple to be checked.
     * @return `true' if the tuple is consistent, `false' otherwise.
     */
    bool isConsistent(const size_t index) const;

    /**
     * Return the tuple at the given index.
     *
     * @param index the index of the tuple to be returned.
     * @return a reference to the tuple at the given index.
     */
    Tuple& tuple(const size_t index)
    {
        assert(index < tuples());
        return *m_tuples[index];
    }

    /**
     * Return the tuple at the given index.
     *
     * @param index the index of the tuple to be returned.
     * @return a reference to the tuple at the given index.
     */
    const Tuple& tuple(const size_t index) const
    {
        assert(index < tuples());
        return *m_tuples[index];
    }

    /**
     * This always returns `false', because determining whether or not
     * the constraint is loose would be too expensive.
     *
     * @return `false'.
     */
    virtual bool isLoose() const { return false; }

    /// Print the tuples allowed by this constraint at the given stream.
    virtual wostream& print(wostream& wos) const;

    /// Print the tuples allowed by this constraint at the given stream.
    friend CSP_API wostream& operator<<(
        wostream& wos, const Table& table)
    {
        return table.print(wos);
    }

  protected:
    /**
     * Add a new allowed tuple to the constraint.  The Value object at
     * index `i' belongs to the domain of the Variable object at index
     * `i' in an imaginary vector made up of the variables involved in
     * this constraint, sorted by id.
     *
     * This is the same as add(), except it allows the caller to
     * decide whether or not to check for duplicates, i.e. that
     * `tuple' doesn't already exist in the table.  This is done for
     * efficiency, and it is only available to derived classes.
     *
     * @param tuple the tuple to be added.
     * @param knownToBeUnique `true' if the tuple is known to be
     * unique, `false' otherwise.
     */
    void addUnique(Tuple& tuple, bool knownToBeUnique);

    /// Create an internal sorted list with all the variables involved
    /// in the constraint.  This ordering of variables will be used to
    /// map values in tuples to variables.
    void buildSortedVariables();

    /**
     * Return the variable corresponding to a given index in the list
     * of sorted variables.
     *
     * @param i the index of the variable in the sorted list.
     * @return a pointer to the ith variable in the sorted list.
     */
    inline Variable* sortedVariables(size_t i) { return m_sortedVariables[i]; }

  private:
    /// Miscellaneous data types.
    typedef hash_multimap<const Value*, const Tuple*> ValueToSupports;
    typedef std::pair<size_t, Value*> VariableValue;
    typedef hash_multimap<const Tuple*, VariableValue> SupportToValues;

    /// Value used by some functions to signal that no tuple
    /// satisfying the required condition could be found.
    static const size_t NoTuple;

    /**
     * Check that there exists a consistent tuple in this constraint,
     * one matching the current assignments to the variables involved.
     *
     * @return `true' if the constraint is satisfied, `false'
     * otherwise.
     */
    virtual bool check() const;

    /**
     * Given a tuple, a position and a value in that tuple, return the
     * next tuple that has the same value on the given position.  The
     * position corresponds to a variable.
     *
     * @param index the index of the tuple where the search should start.
     * @param limit the upper limit of the search.
     * @param position the position of a variable.
     * @param value the value to be searched for.
     * @return the index of the next tuple.
     */
    size_t next(
        const size_t index,
        const size_t limit,
        const size_t position,
        const Value& value) const;

    /**
     * For every variable, compute the maximum id of any value in its
     * domain.
     *
     * @param maxIds the vector of ids where the maximums is to be
     * stored.
     */
    void computeMaxIds(vector<id_t>& maxIds) const;

    /**
     * Compute an upper bound (a tuple) on the consistent tuples
     * involving a certain variable-value pair.
     *
     * @param position the position of the variable in the tuple.
     * @param value the value in the variable-value pair.
     * @return the index of the upper bound.
     */
    size_t computeUpperBound(const size_t position, const Value& value);

    /**
     * Seek an inferable valid support for the given variable-value
     * pair.  We're only passing the value since there is an implicit
     * assumption across the library that values are not shared among
     * variables, and so there is no posibility for confusion.
     *
     * @param value the variable-value pair (the variable is implicit).
     * @return the index of the valid support (a tuple), or NoTuple if
     * no such support exists.
     */
    size_t seekInferableConsistentSupport(const Value& value);

    /**
     * Seek a valid support for the given variable-value pair.  As
     * in seekInferableConsistentSupport(), the variable is implicit.
     *
     * @param position the position of the variable in the tuple.
     * @param value the variable-value pair (the variable is implicit).
     * @return the index of the valid support (a tuple), or NoTuple if
     * no such support exists.
     */
    size_t seekConsistentSupport(const size_t position, const Value& value);

    /**
     * Insert a support for a (variable,value) pair, unless already there.
     *
     * @param tuple the support.
     * @param data the (variable,value) pair.
     */
    void insertSupport(const Tuple& tuple, const VariableValue& data);

    /**
     * Remove a support for a (variable,value) pair.
     *
     * @param variable the variable in the (variable,value) pair.
     * @param value the value in the (variable,value) pair.
     * @param tuple the tuple to be removed as support.
     */
    void removeSupport(
        Variable& variable,
        Value& value,
        const Tuple& tuple);

    /**
     * Find a support for a (variable,value) pair.
     *
     * @param filter the filter to report changes to.
     * @param position an index into the sorted list of variables,
     * giving the variable in the (variable,value) pair.
     * @param value the value in the (variable,value) pair.
     * @param effects placeholder for the effects of the search for
     * a support (which may include removal of unsupported values).
     * @return `true' if a support could be found, `false' otherwise.
     */
    bool findSupport(
        Filter& filter,
        size_t position,
        Value& value,
        Changes& effects);

    /**
     * Insert the changes contained in `source' into `destination'.
     *
     * @param destination the destination data structure.
     * @param source the source data structure.
     */
    static void accumulateEffects(Changes& destination, Changes& source);

    /// The variables involved in the constraint.  We duplicate the
    /// vector in `csp::Constraint' here because we need to make sure
    /// that the first value in `m_tuples' corresponds to the first
    /// variable, etc.  The order of variables in `m_variables' in the
    /// parent object changes all the time, while in this copy they're
    /// always sorted by id.
    vector<Variable*> m_sortedVariables;

    /// The tuples allowed by this constraint.
    vector<Tuple*> m_tuples;

    /// Multimap storing the tuples that are the current support for
    /// some (variable,value) pair.  Since distinct variables have
    /// distinct Value objects, we only use a Value* as the key.
    ValueToSupports m_value2supports;

    /// Multimap storing, for each tuple, the (variable,value) pairs
    /// that tuple is a support for.
    SupportToValues m_support2values;

    /// For each (variable,value) pair, this contains the index of the
    /// last tuple returned by seekConsistentSupport().
    hash_map<const Value*, size_t> m_last;

    /// The maximum id of a value in the domain of each variable in
    /// `m_sortedVariables'.
    vector<id_t> m_maxIds;
};


CSP_NAMESPACE_END(constraints);
CSP_NAMESPACE_END(csp);


#endif // _CSP_CONSTRAINTS_Table_H

// Local Variables:
// mode: C++
// End:
