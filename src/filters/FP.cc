// FP.cc -- The forward pruning filter implementation.

/*
 * Copyright (C) 1998 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: FP.cc,v 1.63 2006/09/18 22:52:34 tudor Exp $

#include <csp.h>
#include "FP.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(filters);


#define ILOG(level, message) CSP_LOG(L"csp::filters::FP", level, message)


bool
FP::init(
    const vlist_type& uninstantiatedVariables,
    bool propagate)
{
    ILOG(Debug0, L"init(" << (propagate ? L"true" : L"false") << L")");
    bool success = Filter::init(uninstantiatedVariables);

    if (success && propagate)
    {
        Constraint::Changes changes;
        return FP::propagate(uninstantiatedVariables, changes);
    }

    return success;
}


bool
FP::prune(Constraint& constraint, Variable& variable)
{
    Variable* pair;
    assert(m_diffs.empty());
    assert(constraint.order() > 0);

    if (constraint.isUnary() == 1)
        pair = &variable;
    else
    {
        pair = &constraint.pair(variable);

        /*
         * We only prune the other variable involved in this
         * constraint if it hasn't been instantiated yet (i.e. it is
         * still a future variable), or has been instantiated at the
         * current depth (i.e. it is a current variable).  In the
         * latter case we do it because the decomposition might
         * instantiate several variables at the current depth w/o
         * actually checking the constraints between them (see
         * Decomposition::autoSelectSingletons()).
         */
        if (!(pair->isCurrent() || pair->isFuture()))
            return true;
    }

    pair->prune(constraint, m_diffs);

    if (m_diffs.empty())
        return true;

    Domain& domain = pair->domain();

    if (domain.empty())
    {
        recordFailure(*pair, constraint);
        domain.swap(m_diffs);
        return false;
    }

    recordDomainChange(*pair, constraint);
    pair->addDiffs(m_diffs);
    return true;
}


bool
FP::propagate(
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

    if (changes.empty())
    {
        // This is the initial filtration (i.e. no changes yet).  We
        // have to establish AC.  Add all the variables.
        Problem::variable_iterator vi = m_problem.beginVariables();
        Problem::variable_iterator vie = m_problem.endVariables();
        for (; vi != vie; ++vi)
        {
            Variable& variable = **vi;
            assert(&variable && !variable.domain().empty());
            changes.insert(std::pair<Variable*, Domain*>(&variable, 0));
        }
    }
   
    Constraint::Changes::const_iterator vi = changes.begin();
    Constraint::Changes::const_iterator e = changes.end();
    for (; vi != e; ++vi)
    {
        Variable& variable = *(*vi).first;
        assert(&variable && !variable.domain().empty());

        // FIXME: Pick the constraint most likely to fail.
        vector<Constraint*>::const_iterator ci = variable.beginConstraints();
        vector<Constraint*>::const_iterator cie = variable.endConstraints();
        for (; ci != cie; ++ci)
            if (!prune(**ci, variable))
            {
                restoreState(uninstantiatedVariables);
                ILOG(Debug0, L"propagate() failed");
                deallocateChanges(changes);
                return false;
            }
    }

    deallocateChanges(changes);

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
