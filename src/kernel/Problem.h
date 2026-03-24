// Problem.h -- The interface to the base class of all the Constraint
// Satisfaction Problems.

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

// $Id: Problem.h,v 1.69 2006/08/10 17:51:04 tudor Exp $

#ifndef _CSP_KERNEL_Problem_H
#define _CSP_KERNEL_Problem_H


CSP_NAMESPACE_BEGIN(csp);


/**
 * The base class of all the CSPs.
 */
/// Base class of all CSPs.
class CSP_API Problem
{
  public:
    /// Constant iterator through the set of variables.
    typedef vhash_type::const_iterator variable_iterator;
    /// Constant iterator through the set of constraints.
    typedef chash_type::const_iterator constraint_iterator;
    /// Constant iterator through the set of solutions.
    typedef shash_type::const_iterator solution_iterator;

#ifdef _MSC_VER
// No warnings about unknown warnings.
#pragma warning(disable: 4615)
// No warnings about using `this' in base member initializer list.
#pragma warning(disable: 4355)
#endif

    /// Default constructor.
    Problem(RandomSequence& randomSequence);

#ifdef _MSC_VER
#pragma warning(enable: 4355)
#pragma warning(enable: 4615)
#endif

    /// Destructor.
    virtual ~Problem();

    /**
     * Return the problem's name, if the derived class decided to
     * assign it one.  The default is to return the string L"Problem".
     *
     * @return the problem's name.
     */
    virtual wstring name() const { return L"Problem"; }

    /**
     * Compute the problem's signature.  Useful to compare outputs
     * and make sure we're running different algorithms against the
     * same problem.
     */
    virtual wstring signature() const;

    /**
     * Return the number of variables in the problem.
     *
     * @return the number of variables in the problem.
     */
    size_t variables() const { return m_variables.size(); }

    /**
     * Return the number of constraints in the problem.
     *
     * @return the number of constraints in the problem.
     */
    size_t constraints() const { return m_constraints.size(); }

    /**
     * Return the number of precomputed solutions known to the problem.
     *
     * @return the number of solutions known to the problem.
     */
    size_t solutions() const { return m_solutions.size(); }

    /// Return an iterator to the first variable in the problem.
    const variable_iterator beginVariables() const
    {
        return m_variables.begin();
    }

    /// Return an iterator past the last variable in the problem.
    const variable_iterator endVariables() const
    {
        return m_variables.end();
    }

    /// Return an iterator to the first constraint in the problem.
    const constraint_iterator beginConstraints() const
    {
        return m_constraints.begin();
    }

    /// Return an iterator past the last constraint in the problem.
    const constraint_iterator endConstraints() const
    {
        return m_constraints.end();
    }

    /// Return an iterator to the first precomputed solution to the problem.
    const solution_iterator beginSolutions() const
    {
        return m_solutions.begin();
    }

    /// Return an iterator past the last precomputed solution to the problem.
    const solution_iterator endSolutions() const
    {
        return m_solutions.end();
    }

    /// Return the variable with the given id.
    Variable& variable(id_t id);

    /// Return the variable with the given id.
    const Variable& variable(id_t id) const;

    /// Return the constraint with the given id.
    Constraint& constraint(id_t id);

    /// Return the constraint with the given id.
    const Constraint& constraint(id_t id) const;

    /// Return the number of instantiated variables.
    size_t instantiatedVariables() const;

    /// Return the number of uninstantiated variables.
    size_t uninstantiatedVariables() const;

    /**
     * Check that the current assignment of variables in this problem is
     * a solution.  This is a default implementation that checks to see
     * that all the variables are instantiated and all the constraints
     * satisfied.  If some other checks are needed to ensure that we have
     * a solution, this method should be overwritten, although it is a
     * good idea to call this anyway.
     *
     * @return `true' if we have a solution, `false' otherwise.
     */
    virtual bool isSolution() const;

    /**
     * Check that the problem is internally consistent, i.e. there
     * are no inactive constraints connecting active variables.
     */
    bool isInternallyConsistent() const;

    /**
     * Check if the problem is in an generalized arc-consistent state.
     * This is useful mainly during debugging, as we can independently
     * check whether a filter that claims to restore generalized arc
     * consistency actually does so.
     *
     * @return `true' if the problem is in a generalized
     * arc-consistent state, `false' otherwise.
     */
    bool isGAC() const;

    /// Print the problem's solution to an output stream.
    virtual wostream& printSolution(wostream& wos) const;

    /**
     * This function should be called whenever a new search is started.
     * It resets the constraint check counters in all the constraints,
     * and resets the temporal flags in all the variables.
     */
    virtual void init();

    /**
     * Clean up the problem after a search.
     */
    virtual void done();

    /// Open all the constraints in the problem so that they can be
    /// modified.
    void openConstraints();

    /// Close all the constraints in the problem.
    void closeConstraints();

    /**
     * Return the size of the largest domain among the variables in
     * the problem.
     */
    size_t maxDomainSize() const;

    /// Return the RandomSequence object used by this problem instance.
    RandomSequence& randomSequence() const { return m_randomSequence; }

    /**
     * Print problem information at the given stream.
     *
     * @param wos the output stream to print to.
     */
    virtual wostream& print(wostream& wos) const;

    /**
     * Generate the problem's graph in AT&T's Graphviz DOT format.
     *
     * @param wos an output stream to output the graph to.
     */
    virtual void generateGraph(wostream& wos) const;

    /**
     * Output operator.
     *
     * @param wos the stream to output to.
     * @param problem the problem to print.
     * @return wos.
     */
    friend CSP_API wostream& operator<<(wostream& wos, const Problem& problem)
    {
        return problem.print(wos);
    }

    /**
     * Dump the problem in text format at the given stream.
     *
     * @param wofs the stream to dump the problem to
     */
    virtual void save(wofstream& wofs) const;

    /**
     * Save the current solution to the given stream.
     *
     * @param wofs the stream to write the solution to.
     */
    virtual void saveSolution(wofstream& wofs) const;

    /**
     * Add a new variable to the problem.
     *
     * @param variable the variable to be added.
     * @return an iterator pointing to the new variable.
     */
    variable_iterator add(Variable& variable);

    /**
     * Remove a variable from the problem.
     *
     * @param variable the variable to be removed.
     */
    void remove(Variable& variable);

    /**
     * Add a new constraint to the problem.
     *
     * @param constraint the constraint to be added.
     * @return an iterator pointing to the new constraint.
     */
    constraint_iterator add(Constraint& constraint);

    /**
     * Remove a constraint from the problem.
     *
     * @param constraint the constraint to be removed.
     */
    void remove(Constraint& constraint);

    /**
     * Return the number of constraint checks performed so far on this
     * problem instance by the solver using it.  Note that this is
     * mostly useful for binary constraints, since n-ary
     * representations do not rely on constraint checks, but on
     * Constraint::propagate() because the filters have no knowledge
     * of the semantics of each type of n-ary constraints, and they
     * would be very inefficient if they relied on
     * Constraint::check().
     *
     * @return the total number of constraint checks.
     */
    ulonglong totalCCKS() const;

    /**
     * Return the current number of constraint check failures.
     *
     * @return the number of constraint check failures
     */
    ulonglong failedCCKS() const;

    /**
     * Return the total number of constraint propagations performed.
     *
     * @param propagations a hash map where the total number of
     * constraint propagations for each constraint arity will be stored.
     * @return the total number of constraint propagations.
     */
    ulonglong totalPropagations(
        hash_map<size_t, ulonglong>& propagations) const;

    /**
     * Return the total number of constraint propagations that failed.
     *
     * @param failedPropagations a hash map where the total number of
     * constraint propagation failures for each constraint arity will
     * be stored.
     * @return the total number of constraint propagation failures.
     */
    ulonglong failedPropagations(
        hash_map<size_t, ulonglong>& failedPropagations) const;

  protected:
    /**
     * Copy constructor.  Only copies the predefined random number
     * sequence so that the problem could be properly reproduced when
     * random numbers are used.  No other fields are copied.  Remember
     * to call RandomSequence::next() in the derived constructors.
     *
     * @param problem the problem to be copied.
     */
    Problem(const Problem& problem);

    /**
     * Add a precomputed solution to the problem's list of known
     * solutions.
     */
    void add(Solution& solution);

  private:
    /// Assignment operator.  Not supported.
    Problem& operator=(const Problem&);

    /// Delete a hash of pointers, deallocating the referred objects.
    template<class T>
#if defined(__GNUG__)
    void delete_hash(hash_set<T*, hash_id<T*>, equal_id<T*> >& container)
#elif defined(_MSC_VER)
    void delete_hash(hash_set<T*, hash_compare<T*, less_id<T*> > >& container)
#endif
    {
#if defined(__GNUG__)
        typename hash_set<T*, hash_id<T*>, equal_id<T*> >::iterator
            ci, next;
#elif defined(_MSC_VER)
        typename hash_set<T*, hash_compare<T*, less_id<T*> > >::iterator
            ci, next;
#endif
        for (ci = container.begin(); !container.empty(); ci = next)
        {
            next = ci;
            ++next;
            T* p = *ci;
            container.erase(ci);
            delete p;
        }
    }

    /// Delete a vector of pointers, deallocating the referred objects.
    template<class T>
    void delete_vector(vector<T*>& container)
    {
        typename vector<T*>::iterator ci = container.begin();
        for (; ci != container.end(); ++ci)
            delete *ci;
        container.resize(0);
    }

    /**
     * The problem's variables.  We store them as pointers because we
     * want to be able to have variables and constraints of different
     * types.  We also prefer hash tables to lists and vectors since
     * they allow O(1) search & removals w/o any need for address
     * readjustment.
     */
    vhash_type m_variables;

    /// The problem's constraints.
    chash_type m_constraints;

    /**
     * Precomputed solutions, i.e. solutions that have been found
     * previously and have been now reloaded so that we can study the
     * behavior of the search.
     */
    shash_type m_solutions;

    /// The next available id for a variable belonging to this problem.
    id_t m_nextVariableId;

    /// The next available id for a constraint belonging to this problem.
    id_t m_nextConstraintId;

    /// The next available id for a solution to to this problem.
    id_t m_nextSolutionId;

    /// The random number sequence object to be used for generating
    /// new numbers or re-playing previously generated sequences.
    RandomSequence& m_randomSequence;
};


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_Problem_H

// Local Variables:
// mode: C++
// End:
