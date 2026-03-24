// LC.cc -- The LC (Local Changes) branching method implementation.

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

// $Id: LC.cc,v 1.6 2006/05/06 20:57:22 tudor Exp $

#include <csp.h>
#include "LC.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(branchings);


#define ILOG(level, message) CSP_LOG(L"csp::branchings::LC", level, message)


/*
 * This is the original LC algorithm, as specified in the "Solution
 * Reuse in Dynamic Constraint Satisfaction Problems" paper by Gerard
 * Verfaillie and Thomas Schiex.  My comments are between [].  --Tudor
 *
 * lc(csp)
 *     return lc-variables(EMPTY, EMPTY, variables(csp))
 *
 * lc-variables(V1, V2, V3)
 * ; V1 is a set of assigned and fixed variables
 * ; V2 is a set of assigned and not fixed variables
 * ; [We're gonna call them (those in V2) `uncertain' variables].
 * ; V3 is a set of unassigned variables
 *
 *     if V3 = EMPTY
 *     then return success
 *     else let v be a variable chosen in V3
 *          let d be its domain
 *          if lc-variable(V1, V2, v, d) = failure
 *          then return failure
 *          else return lc-variables(V1, V2+{v}, V3-{v})
 *
 *  lc-variable(V1, V2, v, d)
 *      if d = EMPTY
 *      then return failure
 *      else
 *          let val be a value chosen in d
 *          save-assignments(V2)
 *          assign-variable(v, val)
 *          if lc-value(V1, V2, v, val) = success
 *          then return success
 *          else
 *              unassign-variable(v)
 *              restore-assignments(V2)
 *              return lc-variable(V1, V2, v, d-{val})
 *
 *  lc-value(V1, V2, v, val)
 *      let be A1 = assignment(V1)
 *      let be A12 = assignment(V1 + V2)
 *      ; [The following is not necessary if we're using an
 *      ; AC filter, as we already know `val' is supported].
 *      if A1 + {(v, val)} is inconsistent
 *      then return failure
 *      else
 *          if A12+{(v, val)} is consistent
 *          then return success
 *          else
 *              ; [V3 below is not the same as V3 in lc-variables()
 *              ; The recursive call to lc-variables() will work on
 *              ; a subset of the original problem].
 *              let V3 a non empty subset of V2 such that
 *                  let A123 = assignment(V1+V2-V3)
 *                  A123+{(v, val)} is consistent
 *              unassign-variables(V3)
 *              return lc-variables(V1+{v}, V2-V3, V3)
 */


// Note: Won't work with a Dummy filter.  See filters/Dummy.cc for a
// brief explanation.

// TODO:
//  - Investigate the propagation on V1 + V2 + v with & without
//    the restriction in the random problem experiments.
//  - Unselect all selected variables by calling unselectVariable().
//    Not really critical, but it would be nice from a consistency
//    standpoint, most of the other branching methods do so.


LC::LC(
    Problem& problem) :
    Branching(
        L"Local Changes",
        L"LC",
        problem)
{
}


LC::~LC()
{
    // Some sanity checks.
    assert(size_eq(m_uncertainVariables, 1));
}


bool
LC::init()
{
    ILOG(Error, L"LC::init()");

    if (!Branching::init())
        return false;

    // Upon entry in branch() at depth 0 the set of uncertain
    // variables is empty.
    m_uncertainVariables.resize(1);

    return true;
}


void
LC::addUncertainVariable(Variable& variable)
{
    int currentDepth = m_solver->depth();

    assert(size_eq(variable.domain(), 1));
    assert(!variable.isInstantiated());
    ILOG(Debug, L"addUncertainVariable(" << variable <<
         L") at depth " << m_solver->depth());

    m_uncertainVariables[currentDepth].push_back(&variable);
    m_uncertainValues[&variable] = &variable.value();
    assert(m_uncertainValues[&variable] == &variable.value());
}


void
LC::assignUncertainVariables(int depth)
{
    ILOG(Debug, L"assignUncertainVariables(" << depth << L")");
    vlist_type& uncertainVariables = m_uncertainVariables[depth];

    vlist_const_iterator i = uncertainVariables.begin();
    vlist_const_iterator e = uncertainVariables.end();
    for (; i != e; ++i)
    {
        Variable& variable = **i;
        assert(m_uncertainValues.find(&variable) != m_uncertainValues.end());
        Value& value = *m_uncertainValues[&variable];
        ILOG(Debug, L"    " << variable << L" to value " << value);
        assert(!variable.isInstantiated());
        Domain& domain = variable.domain();
        variable.saveDiffs();
        variable.addDiffs(domain);
        domain.push_back(&value);
    }
}


void
LC::unassignUncertainVariables(int depth)
{
    ILOG(Debug, L"unassignUncertainVariables(" << depth << L")");
    vlist_type& uncertainVariables = m_uncertainVariables[depth];

    vlist_const_iterator i = uncertainVariables.begin();
    vlist_const_iterator e = uncertainVariables.end();
    for (; i != e; ++i)
    {
        Variable& variable = **i;
        ILOG(Debug, L"    " << variable);
        assert(!variable.isInstantiated());
        variable.domain().pop_back();
        assert(variable.domain().empty());
        variable.restoreDiffs();
        ILOG(Debug, L" -> " << variable);
    }
}


void
LC::getConsistentUncertainVariables(
    Variable& variable,
    vlist_type& consistentUncertainVariables)
{
    assert(size_eq(variable.domain(), 1));
    assert(consistentUncertainVariables.empty());

    Domain tmp;
    vlist_type& uncertainVariables =
        m_uncertainVariables[m_solver->depth()];

    vlist_const_iterator i = uncertainVariables.begin();
    vlist_const_iterator e = uncertainVariables.end();
    for (; i != e; ++i)
    {
        Variable& uncertainVariable = **i;
        Value& uncertainValue = *m_uncertainValues[&uncertainVariable];

        // Find all the constraints connecting `uncertainVariable' to
        // `variable', and only add `uncertainVariable' to the set of
        // consistent uncertain variables if all such constraints are
        // satisfied.
        Variable::constraint_iterator ci =
            uncertainVariable.beginConstraints();
        Variable::constraint_iterator cie =
            uncertainVariable.endConstraints();
        for (; ci != cie; ++ci)
        {
            Constraint& constraint = **ci;
            if (&constraint.pair(uncertainVariable) == &variable)
            {
                assert(tmp.empty());
                tmp.swap(uncertainVariable.domain());
                uncertainVariable.domain().push_back(&uncertainValue);

                bool satisfied = constraint.isSatisfied();
                uncertainVariable.domain().pop_back();
                uncertainVariable.domain().swap(tmp);
                assert(tmp.empty());

                if (!satisfied)
                {
                    ILOG(Debug, L"    variable " << uncertainVariable <<
                         L" is not propagated as uncertain");
                    break;
                }
            }
        }

        if (ci == cie)
            consistentUncertainVariables.push_back(&uncertainVariable);
    }
}


bool
LC::propagateWithUncertainVariables(Variable& variable)
{
    int currentDepth = m_solver->depth();
    assignUncertainVariables(currentDepth);

    vlist_type subset;
    subset.push_back(&variable);
    copy(m_uncertainVariables[currentDepth].begin(),
         m_uncertainVariables[currentDepth].end(),
         back_inserter(subset));
    restrict(subset);

#ifndef NDEBUG
    ILOG(Debug, L"Trying to propagate with " <<
         m_uncertainVariables[currentDepth].size() <<
         L" uncertain variable(s):");
    vlist_const_iterator i = m_uncertainVariables[currentDepth].begin();
    vlist_const_iterator e = m_uncertainVariables[currentDepth].end();
    for (; i != e; ++i)
        ILOG(Debug, L"    " << **i);
#endif

    bool success = propagate(Solver::DiscardChanges, vlist_type());
    unrestrict();
    unassignUncertainVariables(currentDepth);
    return success;
}


bool
LC::searchSubProblem(Variable& variable)
{
    ILOG(Debug, L"Searching in subproblem" << endl <<
         L"    currently selected variable is " << variable);

    // Look for the smallest subset X of uncertain
    // variables such that (partial problem + variable +
    // uncertain variables - X) is consistent, and prepare
    // the set of uncertain variables for the next depth
    // as (uncertain variables - X).
    int currentDepth = m_solver->depth();
    int nextDepth = currentDepth + 1;
    m_uncertainVariables.resize(nextDepth + 1);
    assert(m_uncertainVariables[nextDepth].empty());
    getConsistentUncertainVariables(variable, m_uncertainVariables[nextDepth]);

    // Limit the search to a subproblem made of the
    // variables instantiated so far, the current
    // variable and the variables considered uncertain
    // at this depth, including those that have been
    // rejected by getConsistentUncertainVariables().
    vlist_type subset;
    subset.push_back(&variable);
    copy(m_uncertainVariables[currentDepth].begin(),
         m_uncertainVariables[currentDepth].end(),
         back_inserter(subset));
    ILOG(Debug, L"  Restricting problem to a subset of size " <<
         subset.size());
#ifndef NDEBUG
    vlist_const_iterator i = subset.begin();
    vlist_const_iterator e = subset.end();
    for (; i != e; ++i)
        ILOG(Debug, L"    " << **i);
#endif

    // The number of solutions for restricted problems
    // is calculated separately from the number of
    // solutions to the original problem, for obvious
    // reasons, thus we can see if
    // propagateAndSearch() succeeded by verifying
    // that it found at least one solution.
    vlist_type instantiables;
    instantiables.push_back(&variable);

    // Note that we shouldn't attempt to assign the next depth's
    // uncertain variables here, because they may cause the
    // propagate() in propagateAndSearch() to fail and LC needs to
    // look inside that problem regardless.

#ifndef NDEBUG
    size_t size = m_uncertainVariables[nextDepth].size();
#endif

    restrict(subset);
    propagateAndSearch(instantiables);
    assert(m_solver->solutions() <= 1);
    bool solutionFound = (m_solver->solutions() == 1);

#ifndef NDEBUG
    if (solutionFound)
    {
        ILOG(Debug, L"  Found solution in subproblem!");
        ILOG(Debug, L"  Must change the assignments of:");
        vlist_const_iterator i = subset.begin();
        vlist_const_iterator e = subset.end();
        for (; i != e; ++i)
            if ((*i != &variable) &&
                (!member(m_uncertainVariables[nextDepth], **i)))
                ILOG(Debug, L"    " << **i);
    }
#endif

    unrestrict();
    assert(size == m_uncertainVariables[nextDepth].size());

    assert(m_solver->solutions() == 0);
    instantiables.pop_back();

    m_uncertainVariables.resize(nextDepth);

    return solutionFound;
}


bool
LC::propagateWithInstantiatedVariables(Variable& variable)
{
    vlist_type subset;
    subset.push_back(&variable);
    restrict(subset);
    bool success = propagate(Solver::DiscardChanges, vlist_type());
    unrestrict();
    return success;
}


bool
LC::branchOnValue(Variable& variable)
{
    ILOG(Debug1, L"    > branchOnValue(" << variable.value() << L")");

    // If the filter we use restores arc consistency, it doesn't make
    // any sense to propagate on the subset of variables made up of
    // `variable' and the variables that have already been
    // instantiated - the problem is already arc consistent.
    int currentDepth = m_solver->depth();
    if (filter().restoresGAC())
    {
        if (m_uncertainVariables[currentDepth].empty() ||
            propagateWithUncertainVariables(variable))
            return true;
    }
    else
    {
#if 1
        // This is the order specified in the original algorithm.

        // See if `variable' makes the problem inconsistent when
        // added to the set of variables instantiated so far,
        if (!propagateWithInstantiatedVariables(variable))
            return false;

        if (m_uncertainVariables[currentDepth].empty() ||
            propagateWithUncertainVariables(variable))
            return true;
#else
        // This is equivalent, but seems to work slightly better.

        if (propagateWithUncertainVariables(variable))
            return true;

        // See if `variable' makes the problem inconsistent when
        // added to the set of variables instantiated so far,
        if (!propagateWithInstantiatedVariables(variable))
            return false;
#endif
    }

    ILOG(Debug1, L"    > branchOnValue(" <<
         variable.value() << L") in subproblem");
    bool success = searchSubProblem(variable);
    ILOG(Debug1, L"    < branchOnValue(" <<
         variable.value() << L") in subproblem: " <<
         (success ? L"success" : L"failure"));
    return success;
}


bool
LC::mcPropagation(Variable& variable, Domain& failed)
{
    ILOG(Debug1, L"mcPropagation(" << variable << L")");
    if (variable.domain().empty())
        return false;

    variable.saveDiffs();
    variable.addDiffs(failed);
    assert(failed.empty());

    // At this point we removed the selected value from the domain
    // of the variable and thus we're left with fewer values in
    // its domain.  This MC-specific propagation makes sure that
    // the problem is still consistent even without that value.
    ILOG(Debug, L"Performing MC-specific propagation...");
    if (propagate(true, vlist_type()))
    {
        variable.postponeDiffs();
        // Remember that `propagate(true)' unselects all
        // selected variables.  We have to reselect them.
        selectVariable(variable);
        selectUncertainVariables();
    }
    else
    {
        variable.restoreDiffs();
        return false;
    }

    return true;
}


int
LC::branchOnVariable(Variable& variable)
{
    int success = 0;
    Domain unchecked, failed;
    Domain& domain = variable.domain();
    ILOG(Debug1, L"    > branchOnVariable(" << variable << L")");

    while (!domain.empty())
    {
        vv_type tmp = m_uncertainValues;

        assert(unchecked.empty());
        domain.swap(unchecked);
        domain.push_back(selectValue(variable, unchecked));

        if (branchOnValue(variable))
        {
            addUncertainVariable(variable);
            success = 1;
            goto end;
        }

        m_uncertainValues = tmp;

        // The current value failed.  Remember it for later.
        failed.splice(failed.end(), domain);

        // Restore the domain of `variable' to the original values
        // minus the values we tried and failed.
        domain.splice(domain.end(), unchecked);

        if (m_mcExtension)
        {
            if (mcPropagation(variable, failed))
                success = 2;
            break;
        }
    }

    // If none of the values in the current variable's domain
    // worked, we can't extend the current assignment of
    // variables, so we return to the previous level.

  end:
    domain.splice(domain.end(), unchecked);
    domain.splice(domain.end(), failed);
    ILOG(Debug1, L"    < branchOnVariable(" << variable << L") " <<
         ((success == 0) ? L"failure" :
          ((success == 1) ? L"success" : L"to be continued")));
    return success;
}


void
LC::selectUncertainVariables()
{
    // We'll have to assign later the uncertain variables at this
    // depth.  Make sure we select them first, so that even filters
    // like BC (which check against past & current variables) will
    // work (selected variables are considered current, obviously).

    int currentDepth = m_solver->depth();

    vlist_iterator i = m_uncertainVariables[currentDepth].begin();
    vlist_iterator e = m_uncertainVariables[currentDepth].end();
    for (; i != e; ++i)
        selectVariable(**i);
}


void
LC::branch()
{
    int currentDepth = m_solver->depth();

    ILOG(Debug0, L"branch() at depth " << currentDepth <<
         L" w/ " << m_uncertainVariables[currentDepth].size() <<
         L" uncertain variable(s)");

    // We'll have to assign the uncertain variables at this depth.
    // Make sure we select them first.
    selectUncertainVariables();

    // If the evaluation function tells us that there are no solutions
    // in this subtree, or if we're not at the depth specified by the
    // current retraction as the backjumping target, return.
    if (discardableSubtree() || !atJumpDepth())
        return;

    while (true)
    {
        // Select a variable and instantiate it.
        Variable& variable = *selectVariable(
            Solver::ReselectAllowed,
            m_uncertainVariables[currentDepth]);

        assert(!member(m_uncertainVariables[currentDepth], variable));
        if (&variable == 0)
        {
            // No more variables to select.  By the nature of the LC
            // branching method, that means that all the variables
            // are either instantiated or uncertain.  If a solution
            // has been found, a call to propagateAndSearch() (or even
            // just propagate()) will detect it and call the
            // appropriate solution callback, if any.  The reason
            // we're calling `propagateAndSearch()' here is so that
            // the uncertain variables are uninstantiated upon return,
            // thus allowing us to always assert they are
            // uninstantiated in `unassignUncertainVariables()'.
            // Obscure.
            assignUncertainVariables(currentDepth);
            propagateAndSearch();
            unassignUncertainVariables(currentDepth);
            return;
        }

        assert(!member(m_uncertainVariables[currentDepth], variable));
        assert(!variable.isInstantiated());

        int ret = branchOnVariable(variable);

        if (ret == 1)
        {
            branch();
            ILOG(Debug0, L"return (successfully) from branch() " <<
                 L"at depth " << currentDepth);
            assert(!m_uncertainVariables[currentDepth].empty());
            m_uncertainVariables[currentDepth].pop_back();
            break;
        }
        else if (ret == 0)
        {
            ILOG(Debug0, L"return (unsuccessfully) from branch() " <<
                 L"at depth " << currentDepth);
            break;
        }
        // else (ret == 2)
        // LC-MC only, select another variable.
    }
}


CSP_NAMESPACE_END(branchings);
CSP_NAMESPACE_END(csp);
