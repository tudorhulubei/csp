// AC1.cc -- The AC-1 filter implementation.

/*
 * Copyright (C) 1998,2006 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: AC1.cc,v 1.56 2006/09/18 22:52:34 tudor Exp $

#include <csp.h>
#include "AC1.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(filters);


#define ILOG(level, message) CSP_LOG(L"csp::filters::AC1", level, message)


bool
AC1::init(
    const vlist_type& uninstantiatedVariables,
    bool propagate)
{
    ILOG(Debug0, L"init(" << (propagate ? L"true" : L"false") << L")");
    bool success = Filter::init(uninstantiatedVariables);

    if (success && propagate)
    {
        Constraint::Changes changes;
        return AC1::propagate(uninstantiatedVariables, changes);
    }

    return success;
}


bool
AC1::prune(Constraint& constraint, Variable& variable)
{
    assert(m_diffs.empty());
    assert(constraint.order() > 0);
    variable.prune(constraint, m_diffs);

    if (m_diffs.empty())
        return true;

    Domain& domain = variable.domain();

    if (domain.empty())
    {
        recordFailure(variable, constraint);
        domain.swap(m_diffs);
        return false;
    }

    recordDomainChange(variable, constraint);
    variable.addDiffs(m_diffs);
    m_changed = true;
    return true;
}


bool
AC1::pruneVariablesInList(const vlist_type& vl)
{
    // FIXME: Pick the variable most likely to fail.
    vlist_type::const_iterator vi = vl.begin();
    vlist_type::const_iterator vie = vl.end();
    for (; vi != vie; ++vi)
    {
        Variable& variable = **vi;
        assert(&variable && !variable.domain().empty());

        // FIXME: Pick the constraint most likely to fail.
        Variable::constraint_iterator ci = variable.beginConstraints();
        Variable::constraint_iterator cie = variable.endConstraints();
        for (; ci != cie; ++ci)
            if (!prune(**ci, variable))
                return false;
    }

    return true;
}


bool
AC1::pruneVariablesInList(const Constraint::Changes& vl)
{
    // FIXME: Pick the variable most likely to fail.
    Constraint::Changes::const_iterator vi = vl.begin();
    Constraint::Changes::const_iterator vie = vl.end();
    for (; vi != vie; ++vi)
    {
        Variable& variable = *(*vi).first;
        assert(&variable && !variable.domain().empty());

        // FIXME: Pick the constraint most likely to fail.
        Variable::constraint_iterator ci = variable.beginConstraints();
        Variable::constraint_iterator cie = variable.endConstraints();
        for (; ci != cie; ++ci)
            if (!prune(**ci, variable))
                return false;
    }

    return true;
}


bool
AC1::propagate(
    const vlist_type& uninstantiatedVariables,
    Constraint::Changes& changes,
    const bool keepChanges)
{
    ILOG(Debug0, L"propagate(" <<
         (keepChanges ? L"KeepChanges" : L"DiscardChanges") << L"):" << endl <<
         L"    Uninstantiated (" << uninstantiatedVariables.size() << L"):" <<
         csp::print(uninstantiatedVariables) << endl <<
         L"    Modified (" << changes.size() << L"):" <<
         print(changes));

    clearPrunedVariables();
    saveState(uninstantiatedVariables);

    for (m_changed = true; m_changed;)
    {
        m_changed = false;
        if (!pruneVariablesInList(uninstantiatedVariables) ||
            !pruneVariablesInList(changes))
        {
            assert(!subProblemIsGAC(true));
            restoreState(uninstantiatedVariables);
            deallocateChanges(changes);
            ILOG(Debug0, L"propagate() failed");
            return false;
        }
    }

    deallocateChanges(changes);
    assert(subProblemIsGAC(true));

    if (keepChanges)
        postponeState(uninstantiatedVariables);
    else
        restoreState(uninstantiatedVariables);

    ILOG(Debug0, L"propagate() succeeded");

#ifndef NDEBUG
    vlist_type all;
    copy(m_problem.beginVariables(),
         m_problem.endVariables(),
         back_inserter(all));
    ILOG(Debug, L"    Status:" << csp::print(all));
    ILOG(Debug, L"    Pruned: " << csp::printIds(prunedVariables()));
#endif

    return true;
}


CSP_NAMESPACE_END(filters);
CSP_NAMESPACE_END(csp);
