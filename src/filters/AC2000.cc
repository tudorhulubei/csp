// AC2000.cc -- The AC-2000 filter implementation.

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

// $Id: AC2000.cc,v 1.31 2006/09/18 22:52:34 tudor Exp $

#include <csp.h>
#include "AC2000.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(filters);


#define ILOG(level, message) CSP_LOG(L"csp::filters::AC2000", level, message)


bool
AC2000::init(
    const vlist_type& uninstantiatedVariables,
    bool propagate)
{
    ILOG(Debug0, L"init(" << (propagate ? L"true" : L"false") << L")");
    bool success = Filter::init(uninstantiatedVariables);

    if (success && propagate)
    {
        Constraint::Changes changes;
        return AC2000::propagate(uninstantiatedVariables, changes);
    }

    return success;
}


void
AC2000::insertInQueue(Variable& variable)
{
    assert(!isInQueue(variable));
    m_queue.push_back(&variable);
    assert(m_inQueue.find(&variable) == m_inQueue.end());
    m_inQueue.insert(&variable);
}


void
AC2000::removeFromQueue(Variable& variable)
{
    m_queue.pop_front();
    assert(m_inQueue.find(&variable) != m_inQueue.end());
    m_inQueue.erase(&variable);
}


bool
AC2000::isInQueue(const Variable& variable)
{
    return (m_inQueue.find(&variable) != m_inQueue.end());
}


Value*
AC2000::findSupportInDomain(
    Variable& variable,
    Value& value,
    const Constraint& constraint,
    Variable& pair,
    Domain& subDomain)
{
    Domain& pd = pair.domain();
    pd.swap(subDomain);
    Value* support = variable.findSupport(value, constraint, pair);
    pd.swap(subDomain);
    return support;
}


void
AC2000::clearDeltas()
{
    for (dhash_type::iterator di = m_deltas.begin();
         di != m_deltas.end(); ++di)
        delete di->second;

    m_deltas.clear();
}


// Note: This code is heavily based on csp::Variable::prune().
void
AC2000::prune(
    Variable& variable,
    const Constraint& constraint,
    Domain& diffs,
    Domain& delta,
    bool lazy)
{
    Domain& domain = variable.domain();
    assert(!domain.empty());

    Domain src, dest;
    src.swap(domain);

    // Handle unary constraints.
    if (constraint.order() == 1)
    {
        while (!src.empty())
        {
            // Restrict the domain to the current value.
            domain.splice(domain.begin(), src, src.begin());

            if (constraint.isSatisfied())
                dest.splice(dest.end(), domain, domain.begin());
            else
                diffs.splice(diffs.end(), domain, domain.begin());
        }

        domain.swap(dest);
        return;
    }

    Variable& pair = constraint.pair(variable);
    assert(pair.domain().size());

    if (size_eq(pair.domain(), 1))
    {
        /* This is a very common case (the pair has just one value),
           and we want to make it as fast as possible.  */
        while (!src.empty())
        {
            if (lazy &&
                !findSupportInDomain(
                    variable, *src.front(), constraint, pair, delta))
            {
                dest.splice(dest.end(), src, src.begin());
                continue;
            }

            // Restrict the domain to the current value.
            domain.splice(domain.begin(), src, src.begin());

            if (constraint.isSatisfied())
                dest.splice(dest.end(), domain, domain.begin());
            else
                diffs.splice(diffs.end(), domain, domain.begin());
        }
    }
    else
    {
        /* The domain of the pair contains more than one value.  We
           want to remove from the domain of this variable all the
           values that are not supported by the pair.  */
        while (!src.empty())
        {
            if (lazy &&
                !findSupportInDomain(
                    variable, *src.front(), constraint, pair, delta))
            {
                dest.splice(dest.end(), src, src.begin());
                continue;
            }

            if (variable.findSupport(*src.front(), constraint, pair))
                dest.splice(dest.end(), src, src.begin());
            else
                diffs.splice(diffs.end(), src, src.begin());
        }
    }

    domain.swap(dest);
}


bool
AC2000::propagate(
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
            // We don't insert domains in `m_deltas' for the initial
            // set of variables because we don't have access to the
            // list of values that have been removed.
        }

        deallocateChanges(changes);
    }

    // FIXME: Pick the constraint most likely to fail.
    while (!m_queue.empty())
    {
        assert(m_queue.size() == m_inQueue.size());

        Variable& v = *m_queue.front();
        removeFromQueue(v);

        dhash_type::iterator vdi = m_deltas.find(&v);
        Domain* vDelta = (vdi != m_deltas.end()) ? vdi->second : 0;
        bool lazy = vDelta && (vDelta->size() < (m_ratio * v.domain().size()));
        if (vDelta)
            m_deltas.erase(vdi);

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
            prune(p, c, m_diffs, *vDelta, lazy);

            if (m_diffs.empty())
                continue;

            if (p.domain().empty())
            {
                recordFailure(p, c);
                p.domain().swap(m_diffs);
                m_queue.clear();
                m_inQueue.clear();
                delete vDelta;
                clearDeltas();
                assert(!subProblemIsGAC(true));
                restoreState(uninstantiatedVariables);
                ILOG(Debug0, L"propagate() failed");
                return false;
            }

            recordDomainChange(p, c);

            // Update p's delta.  Create it if it doesn't exist.
            dhash_type::iterator pdi = m_deltas.find(&p);
            if (pdi == m_deltas.end())
            {
                // New delta.
                m_deltas.insert(
                    pair<const Variable*, Domain*>(
                        &p, new Domain(m_diffs)));
            }
            else
            {
                // Update existing delta with the new removed values.
                copy(m_diffs.begin(),
                     m_diffs.end(),
                     back_inserter(*pdi->second));
            }

            p.addDiffs(m_diffs);

            // Insert `p' in the queue if not already there.
            if (!isInQueue(p))
                insertInQueue(p);
        }

        delete vDelta;
    }

    assert(m_diffs.empty());
    assert(m_queue.empty());
    assert(m_inQueue.empty());
    assert(m_deltas.empty());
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
