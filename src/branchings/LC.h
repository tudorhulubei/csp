// LC.h -- The LC (Local Changes) branching method interface.

/*
 * Copyright (C) 2003 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: LC.h,v 1.3 2006/05/06 20:57:22 tudor Exp $

#ifndef _CSP_BRANCHINGS_LC_H
#define _CSP_BRANCHINGS_LC_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(branchings);


/**
 * The LC branching method.  Please see "Solution Reuse in Dynamic
 * Constraint Satisfaction Problems" by Gerard Verfaillie and Thomas
 * Schiex.  Pseudo-code included in LC.cc.
 */
/// Local changes branching method.
class CSP_API LC :
    public Branching
{
  public:
    /**
     * Constructor.
     *
     * @param problem the problem to be solved.
     */
    LC(Problem& problem);

    /// Destructor.
    ~LC();

  protected:
    /**
     * Constructor for variations of the LC branching method.
     *
     * @param fullName the full name of the variation.
     * @param shortName the short name of the variation.
     * @param problem the problem to be solved.
     */
    LC(const wstring& fullName,
       const wstring& shortName,
       Problem& problem) :
        Branching(
            fullName,
            shortName,
            problem),
        m_mcExtension(false) {}

    /// Flag controlling the activation of the MC extension.
    bool m_mcExtension;

  private:
    /// Copy constructor.  Not supported.
    LC(const LC&);

    /// Assignment operator.  Not supported.
    LC& operator=(const LC&);

    /// Initialize the data structures.
    virtual bool init();

    /**
     * Branch according to the heuristic defined in "Solution Reuse in
     * Dynamic Constraint Satisfaction Problems" by Gerard Verfaillie
     * and Thomas Schiex.
     */
    virtual void branch();

    /**
     * Add a given variable to the set of variables considered
     * uncertain at this depth.
     *
     * @param variable the variable to be added as `uncertain'.
     */
    void addUncertainVariable(Variable& variable);

    /**
     * Uncertain variables are kept untouched util a need to verify
     * that their assignment is consistent arises.  The values
     * associated with the uncertain values are kept separately from
     * their domain, in a data structure associated with the LC
     * branching method (see m_uncertainValues below).  When this
     * function is called, all the variables considered `uncertain' at
     * this depth are assigned their corresponding values, while their
     * previous domain is saved so that it can be restored later.
     *
     * @param depth the depth for which uncertain variables have to be
     * assigned.
     */
    void assignUncertainVariables(int depth);

    /**
     * Undo the effects of `assignUncertainVariables()'.
     *
     * @param depth the depth for which the assignments of uncertain
     * variables performed by `assignUncertainVariables()' have to be
     * undone.
     */
    void unassignUncertainVariables(int depth);

    /**
     * Calculate the set of uncertain variables whose assignments are
     * consistent with the assignment of the given variable.
     *
     * @param variable the current variable.
     * @param consistentUncertainVariables a container where the
     * consistent uncertain variables should be placed.
     */
    void getConsistentUncertainVariables(
        Variable& variable,
        vlist_type& consistentUncertainVariables);

    /**
     * Restrict the problem to the set of instantiated and uncertain
     * variables plus the given variable and see if that subproblem is
     * consistent given the current assignments of the variables
     * involved.  Of course, consistency means "consistent according to
     * the current filter".
     *
     * @param variable the current variable.
     * @return `true' if the subproblem is consistent, `false' otherwise.
     */
    bool propagateWithUncertainVariables(Variable& variable);

    /**
     * Restrict the problem to the set of instantiated variables plus
     * the given variable and see if that subproblem is consistent
     * given the current assignments of the variables involved.  Of
     * course, consistency means "consistent according to the current
     * filter".  This is not called if the filter installed restores
     * arc consistency.
     *
     * @param variable the current variable.
     * @return `true' if the subproblem is consistent, `false' otherwise.
     */
    bool propagateWithInstantiatedVariables(Variable& variable);

    /**
     * Select all uncertain variables, so that we can operate on them
     * (change their domain, etc.).  Just as a reminder, unless a
     * variable is explicitly selected at a given depth, the library
     * won't consider it as `modified' and won't pass it as such to
     * the filter, causing it to potentially be ignored, depending on
     * the nature of the filter.
     */
    void selectUncertainVariables();

    /**
     * Search for a solution in a subproblem made up of the given
     * variable, the variables instantiated so far and the set of
     * uncertain variables.
     *
     * @param variable the current variable.
     * @return `true' if a solution could be found, `false' otherwise.
     */
    bool searchSubProblem(Variable& variable);

    /**
     * This function will perform an additional filtration as soon as
     * a value in the domain of the given variable has been tried and
     * failed.
     *
     * @param variable the current variable.
     * @param failed a domain containing all the variables from the
     * domain of `variable' that have been tried and failed.
     * @return `true' in case the propagation succeeds, `false'
     * otherwise.
     */
    bool mcPropagation(Variable& variable, Domain& failed);

    /**
     * Try values in the domain of the given variable and see if a
     * solution can be found.  If the MC extension is turned on,
     * return after the first variable, so that another variable can
     * be selected.
     *
     * @param variable the current variable.
     * @return 0 on failure, 1 on success, 2 if the current value
     * failed, there are still values that can be tried, but the MC
     * extension has been turned on and we need to pick a new variable.
     */
    int branchOnVariable(Variable& variable);

    /**
     * Try to see if the current variable's assignment is consistent
     * with the instantiated and uncertain variables.  If it's not,
     * call searchSubProblem(variable) to search recursively for a
     * solution to a subproblem as defined in `searchSubProblem()'.
     *
     * @param variable the current variable.
     * @return `true' if the current assignment of `variable' is
     * consistent with the set of instantiated and uncertain
     * variables, or if the uncertain variables can be reassigned
     * without changing the assignment of `variable', `false'
     * otherwise.
     */
    bool branchOnValue(Variable& variable);

    /// Variables that are assigned, but not fixed, at every depth.
    vector<vlist_type> m_uncertainVariables;

    /**
     * The data structure type used to keep track of values assigned
     * to uncertain variables.
     */
    typedef hash_map<Variable*, Value*> vv_type;

    /// A hash containing a value for each uncertain variables.
    vv_type m_uncertainValues;
};


CSP_NAMESPACE_END(branchings);
CSP_NAMESPACE_END(csp);


#endif // _CSP_DECOMPOSITIONS_LC_H

// Local Variables:
// mode: C++
// End:
