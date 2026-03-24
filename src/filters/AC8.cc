// AC8.cc -- The AC-8 filter implementation.

/*
 * Copyright (C) 2003-2004 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: AC8.cc,v 1.25 2006/09/18 22:52:34 tudor Exp $

#include <csp.h>
#include "AC8.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(filters);


#define ILOG(level, message) CSP_LOG(L"csp::filters::AC8", level, message)


bool
AC8::init(
    const vlist_type& uninstantiatedVariables,
    bool propagate)
{
    ILOG(Debug0, L"init(" << (propagate ? L"true" : L"false") << L")");
    bool success = Filter::init(uninstantiatedVariables);

    if (success && propagate)
    {
        Constraint::Changes changes;
        return AC8::propagate(uninstantiatedVariables, changes);
    }

    return success;
}


void
AC8::insertInQueue(Variable& variable)
{
    assert(!isInQueue(variable));
    m_queue.push_back(&variable);
    assert(m_inQueue.find(&variable) == m_inQueue.end());
    m_inQueue.insert(&variable);
}


void
AC8::removeFromQueue(Variable& variable)
{
    m_queue.pop_front();
    assert(m_inQueue.find(&variable) != m_inQueue.end());
    m_inQueue.erase(&variable);
}


bool
AC8::isInQueue(const Variable& variable)
{
    return (m_inQueue.find(&variable) != m_inQueue.end());
}


bool
AC8::propagate(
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
        // have to establish AC.  Add all the constraints.
        Problem::variable_iterator vi = m_problem.beginVariables();
        Problem::variable_iterator vie = m_problem.endVariables();
        for (; vi != vie; ++vi)
        {
            Variable& variable = **vi;
            assert(&variable && !variable.domain().empty());
            insertInQueue(variable);
        }
    }
    else
    {
        /* Initialize `m_queue' to contain all the variables that have
           been recently modified.  */
        Constraint::Changes::const_iterator i = changes.begin();
        Constraint::Changes::const_iterator e = changes.end();
        for (; i != e; ++i)
        {
            Variable& variable = *(*i).first;
            assert(&variable && !variable.domain().empty());
            insertInQueue(variable);
        }

        deallocateChanges(changes);
    }

    // FIXME: Pick the constraint most likely to fail.
    while (!m_queue.empty())
    {
        assert(m_queue.size() == m_inQueue.size());

        Variable& v = *m_queue.front();
        removeFromQueue(v);

        Variable::constraint_iterator bci = v.beginConstraints();
        Variable::constraint_iterator eci = v.endConstraints();
        for (Variable::constraint_iterator ci = bci; ci != eci; ++ci)
        {
            Constraint& c = **ci;
            size_t order = c.order();

            if (order == 1)
                continue;

            if (order > 2)
            {
                ILOG(Error, name() <<
                     L": Arc-consistency only works for binary constraints!");
                abort();
            }

            Variable& p = c.Constraint::pair(v);
            p.prune(c, m_diffs);

            if (m_diffs.empty())
                continue;

            if (p.domain().empty())
            {
                recordFailure(p, c);
                p.domain().swap(m_diffs);
                m_queue.clear();
                m_inQueue.clear();
                assert(!subProblemIsGAC(true));
                restoreState(uninstantiatedVariables);
                ILOG(Debug0, L"propagate() failed");
                return false;
            }

            recordDomainChange(p, c);
            p.addDiffs(m_diffs);

            // Insert `p' in the queue if not already there.
            if (!isInQueue(p))
                insertInQueue(p);
        }
    }

    assert(m_diffs.empty());
    assert(m_queue.empty());
    assert(m_inQueue.empty());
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
