// Filter.cc -- The implementation of the base class of all CSP
// filters.

/*
 * Copyright (C) 1998,1999,2003-2005 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Filter.cc,v 1.45 2006/09/18 22:52:34 tudor Exp $

#include <csp.h>


CSP_NAMESPACE_BEGIN(csp);


#define ILOG(level, message) CSP_LOG(L"csp::Filter", level, message)


bool
Filter::init(
    const vlist_type& /*uninstantiatedVariables*/,
    bool /*propagate*/)
{
    m_restoresGAC = computeGACBehavior();
    return true;
}


void
Filter::restrict(const vlist_type& /*variables*/)
{
}


void
Filter::recordDomainChange(Variable& variable, Constraint& constraint)
{
    m_prunedVariables.insert(&variable);
    m_retraction.recordDomainChange(variable, constraint);
}


void
Filter::recordFailure(
    Variable& variable,
    Constraint& constraint)
{
    constraint.incrementWeight();
    variable.incrementDomainWipeouts();
    m_retraction.recordFailure(variable, constraint);
}


void
Filter::updateValueFailures(Domain& diffs)
{
    for_each(diffs.begin(), diffs.end(),
             mem_fun(&Value::incrementFailures));
}


void
Filter::saveState(const list<Variable*>& variables)
{
    for_each(variables.begin(), variables.end(),
             mem_fun(&Variable::saveDiffs));
}


void
Filter::restoreState(const list<Variable*>& variables)
{
    for_each(variables.begin(), variables.end(),
             mem_fun(&Variable::restoreDiffs));
}


void
Filter::postponeState(const list<Variable*>& variables)
{
    for_each(variables.begin(), variables.end(),
             mem_fun(&Variable::postponeDiffs));
}


bool
Filter::subProblemIsGAC(bool debugging) const
{
    ILOG(Debug,
         L"Checking whether the subproblem is generalized arc-consistent...");

    bool previousDebuggingMode = g_debugging;

    if (debugging)
        g_debugging = true;

    Problem::constraint_iterator ci = m_problem.beginConstraints();
    Problem::constraint_iterator cie = m_problem.endConstraints();
    for (; ci != cie; ++ci)
    {
        Constraint& constraint = **ci;
        if (!constraint.isActive())
            continue;

        if (!constraint.isGAC())
        {
            if (debugging)
                g_debugging = previousDebuggingMode;

            ILOG(Debug,
                 L"Subproblem is not GAC because of " << constraint << L"!");
            return false;
        }
    }

    if (debugging)
        g_debugging = previousDebuggingMode;

    ILOG(Debug, L"GAC successfully verified.");
    return true;
}


wstring
Filter::print(const Constraint::Changes& changes)
{
    wostringstream wos;
    Constraint::Changes::const_iterator i = changes.begin();
    Constraint::Changes::const_iterator e = changes.end();

    for (; i != e; ++i)
    {
        if ((*i).first)
        {
            wos << endl << L"    " << *(*i).first;
            if ((*i).second)
                wos << L" -:[" << *(*i).second << "]";
            wos << endl;
        }
    }

    return wos.str();
}


void
Filter::deallocateChanges(csp::Constraint::Changes& changes)
{
    csp::Constraint::Changes::iterator i = changes.begin();
    csp::Constraint::Changes::iterator e = changes.end();
    for (; i != e; ++i)
        delete (*i).second;

    changes.clear();
}


CSP_NAMESPACE_END(csp);
