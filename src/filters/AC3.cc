// AC3.cc -- The AC-3 filter implementation.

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

// $Id: AC3.cc,v 1.70 2006/09/18 22:52:34 tudor Exp $

#include <csp.h>
#include "AC3.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(filters);


#define ILOG(level, message) CSP_LOG(L"csp::filters::AC3", level, message)


bool
AC3::init(
    const vlist_type& uninstantiatedVariables,
    bool propagate)
{
    ILOG(Debug0, L"init(" << (propagate ? L"true" : L"false") << L")");
    bool success = Filter::init(uninstantiatedVariables);

    if (success && propagate)
    {
        Constraint::Changes changes;
        return AC3::propagate(uninstantiatedVariables, changes);
    }

    return success;
}


void
AC3::insertInQueue(
    const Variable& variable0,
    const Variable& variable1,
    Constraint& constraint)
{
    assert(!isInQueue(variable0, variable1, constraint));

    const Edge edge = { &constraint, &variable0 > &variable1 };
    m_queue.push_back(edge);

    // The equality is for unary constraints.
    if (&variable0 <= &variable1)
    {
        assert(m_inQueueAsIJ.find(&constraint) == m_inQueueAsIJ.end());
        m_inQueueAsIJ.insert(&constraint);
    }
    else
    {
        assert(m_inQueueAsJI.find(&constraint) == m_inQueueAsJI.end());
        m_inQueueAsJI.insert(&constraint);
    }
}


void
AC3::popFromQueue(
    const Variable& variable0,
    const Variable& variable1,
    const Constraint& constraint)
{
    m_queue.pop_front();

    // The equality is for unary constraints.
    if (&variable0 <= &variable1)
    {
        assert(m_inQueueAsIJ.find(&constraint) != m_inQueueAsIJ.end());
        m_inQueueAsIJ.erase(&constraint);
    }
    else
    {
        assert(m_inQueueAsJI.find(&constraint) != m_inQueueAsJI.end());
        m_inQueueAsJI.erase(&constraint);
    }
}


bool
AC3::isInQueue(
    const Variable& variable0,
    const Variable& variable1,
    const Constraint& constraint)
{
    // The equality is for unary constraints.
    if (&variable0 <= &variable1)
        return (m_inQueueAsIJ.find(&constraint) != m_inQueueAsIJ.end());
    else
        return (m_inQueueAsJI.find(&constraint) != m_inQueueAsJI.end());
}


void
AC3::addActiveConstraintPairs(const Variable& variable)
{
    Variable::constraint_iterator ci = variable.beginConstraints();
    Variable::constraint_iterator cie = variable.endConstraints();
    for (; ci != cie; ++ci)
    {
        Constraint& constraint = **ci;
        size_t order = constraint.order();

        if (order == 1)
        {
            if (!isInQueue(variable, variable, constraint))
                insertInQueue(variable, variable, constraint);
        }
        else if (order == 2)
        {
            Variable& other = constraint.pair(variable);
            if (!isInQueue(variable, other, constraint))
                insertInQueue(variable, other, constraint);
            if (!isInQueue(other, variable, constraint))
                insertInQueue(other, variable, constraint);
        }
        else
        {
            ILOG(Error, name() <<
                 L": Arc-consistency only works for binary constraints!");
            abort();
        }
    }
}


void
AC3::addRelatedConstraints(Variable& variable, const Constraint& unwanted)
{
    Variable::constraint_iterator ci = variable.beginConstraints();
    Variable::constraint_iterator cie = variable.endConstraints();
    for (; ci != cie; ++ci)
    {
        Constraint &constraint = **ci;
        size_t order = constraint.order();

        if (order == 1)
        {
            if (!isInQueue(variable, variable, constraint))
                insertInQueue(variable, variable, constraint);
        }
        else if (order == 2)
        {
            Variable& other = constraint.pair(variable);

            if (&constraint != &unwanted)
            {
                assert(&other != &variable);
                if (!isInQueue(other, variable, constraint))
                    insertInQueue(other, variable, constraint);
            }
        }
        else
        {
            ILOG(Error, name() <<
                 L": Arc-consistency only works for binary constraints!");
            abort();
        }
    }
}


bool
AC3::propagate(
    const vlist_type& uninstantiatedVariables,
    Constraint::Changes& changes,
    const bool keepChanges)
{
    ILOG(Debug0, L"propagate(" <<
         (keepChanges ? L"KeepChanges" : L"DiscardChanges") << L"):" << endl <<
         L"    Uninstantiated (" << uninstantiatedVariables.size() << L"):" <<
         csp::print(uninstantiatedVariables) << endl <<
         L"    Modified (" << changes.size() << L"):" <<
         Filter::print(changes));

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
            addActiveConstraintPairs(variable);
        }
    }
    else
    {
        /* Initialize `m_queue' to contain all the active constraints
           of the variables that have been recently modified (note
           that we insert both C(i,j) and C(j,i)).  This is important,
           as we only prune from the domain of the first variable in a
           constraint (see below), and we need to be able to find the
           same constraint with the other one as the first variable in
           case the dependency graph is such that it requires us to
           change it.  */
        Constraint::Changes::const_iterator i = changes.begin();
        Constraint::Changes::const_iterator e = changes.end();
        for (; i != e; ++i)
        {
            Variable& variable = *(*i).first;
            assert(&variable && !variable.domain().empty());
            addActiveConstraintPairs(variable);
        }

        deallocateChanges(changes);
    }

    // FIXME: Pick the constraint most likely to fail.
    while (!m_queue.empty())
    {
        assert(m_queue.size() == m_inQueueAsIJ.size() + m_inQueueAsJI.size());

        Variable* v0;
        Variable* v1;
        Edge& edge = m_queue.front();
        Constraint& c = *edge.m_constraint;
        const bool reversed = edge.m_reversed;
        Constraint::variable_iterator vi = c.beginVariables();
        size_t order = c.order();

        if (order == 1)
        {
            v0 = v1 = *vi;
        }
        else if (order == 2)
        {
            // We don't want to rely on the order in which the
            // variables are listed in the constraint.
            v0 = *vi++;
            v1 = *vi;

            if ((v0 > v1) ^ reversed)
            {
                Variable* tmp = v0;
                v0 = v1;
                v1 = tmp;
            }
        }
        else
        {
            ILOG(Error, name() <<
                 L": Arc-consistency only works for binary constraints!");
            abort();
        }

        assert((order == 1) || (order == 2 && v0 != v1));
        Domain& d0 = v0->domain();
        assert(!d0.empty());

        popFromQueue(*v0, *v1, c);
        v0->prune(c, m_diffs);

        if (m_diffs.empty())
            continue;

        //updateValueFailures(m_diffs);

        if (d0.empty())
        {
            recordFailure(*v0, c);
            d0.swap(m_diffs);
            m_queue.clear();
            m_inQueueAsIJ.clear();
            m_inQueueAsJI.clear();
            assert(!subProblemIsGAC(true));
            restoreState(uninstantiatedVariables);
            ILOG(Debug0, L"propagate() failed");
            return false;
        }

        recordDomainChange(*v0, c);
        v0->addDiffs(m_diffs);

        if (order == 2)
        {
            /* Put in the queue all of v0's constraints except the one
               that we just worked on.  */
            addRelatedConstraints(*v0, c);
        }
    }

    assert(m_diffs.empty());
    assert(m_queue.empty());
    assert(m_inQueueAsIJ.empty());
    assert(m_inQueueAsJI.empty());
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


wostream&
AC3::print(wostream& wos) const
{
    csp::Filter::print(wos);
    return wos;
}


CSP_NAMESPACE_END(filters);
CSP_NAMESPACE_END(csp);
