// AC2001.cc -- The AC-2001 filter implementation.

/*
 * Copyright (C) 2004 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: AC2001.cc,v 1.34 2009/04/28 00:08:22 tudor Exp $

#include <csp.h>
#include "AC2001.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(filters);


#define ILOG(level, message) CSP_LOG(L"csp::filters::AC2001", level, message)


bool
AC2001::init(
    const vlist_type& uninstantiatedVariables,
    bool propagate)
{
    ILOG(Debug0, L"init(" << (propagate ? L"true" : L"false") << L")");
    bool success = Filter::init(uninstantiatedVariables);

    if (success && propagate)
    {
        Constraint::Changes changes;
        return AC2001::propagate(uninstantiatedVariables, changes);
    }

    return success;
}


void
AC2001::insertInQueue(Variable& variable)
{
    assert(!isInQueue(variable));
    m_queue.push_back(&variable);
    assert(m_inQueue.find(&variable) == m_inQueue.end());
    m_inQueue.insert(&variable);
}


void
AC2001::removeFromQueue(Variable& variable)
{
    m_queue.pop_front();
    assert(m_inQueue.find(&variable) != m_inQueue.end());
    m_inQueue.erase(&variable);
}


bool
AC2001::isInQueue(const Variable& variable)
{
    return (m_inQueue.find(&variable) != m_inQueue.end());
}


// Note: This code is heavily based on csp::Variable::findSupport().
// The reason to copy it here is that AC-2001 depends on checking
// supports in lexical order and we want to be able to change that in
// Variable::findSupport() without having to worry about AC-2001's
// correctness.
Value*
AC2001::findSupport(
    Variable& variable,
    Value& value,
    const Constraint& constraint,
    Variable& pair)
{
    assert(&pair == &constraint.pair(variable));
    assert(find(variable.beginConstraints(),
                variable.endConstraints(),
                &constraint) !=
           variable.endConstraints());

    Value* support = 0;
    Domain& td = variable.domain();
    Domain& pd = pair.domain();

    Domain ttmp; ttmp.swap(td);
    Domain ptmp; ptmp.swap(pd);

    // Temporarily set the domain of `*this' to `value'.
    td.push_back(&value);

    Domain::const_iterator i = ptmp.begin();
    Domain::const_iterator e = ptmp.end();
    for (; i != e; ++i)
    {
        pd.push_back(*i);
        if (constraint.isSatisfied())
        {
            support = *i;
            break;
        }
        pd.pop_back();
    }

    // Restore the domains of both variables.
    td.swap(ttmp);
    pd.swap(ptmp);

    return support;
}


Value*
AC2001::findSupportInDomain(
    Variable& variable,
    Value& value,
    const Constraint& constraint,
    Variable& pair,
    Domain& subDomain)
{
    Domain& pd = pair.domain();
    pd.swap(subDomain);
    Value* support = findSupport(variable, value, constraint, pair);
    pd.swap(subDomain);
    return support;
}


void
AC2001::clearSupports()
{
    for (thash_type::iterator ti = m_supports.begin();
         ti != m_supports.end(); ++ti)
    {
        phash_type* phash = ti->second;
        for (phash_type::iterator pi = phash->begin();
             pi != phash->end(); ++pi)
            delete pi->second;
        delete phash;
    }

    m_supports.clear();
}


void
AC2001::clearDomains()
{
    for (dhash_type::iterator di = m_domains.begin();
         di != m_domains.end(); ++di)
        delete di->second;

    m_domains.clear();
}


// Note: This code is heavily based on csp::Variable::prune().
void
AC2001::prune(
    Variable& variable,
    const Constraint& constraint,
    Domain& diffs)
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
            // NOTE: Preserving the order of the values in the domain
            // is important here too!!!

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
    Domain& pDomain = pair.domain();
    assert(pDomain.size());

    if (size_eq(pDomain, 1))
    {
        /* This is a very common case (the pair has just one value),
           and we want to make it as fast as possible.  */
        while (!src.empty())
        {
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
        thash_type::iterator li = m_supports.find(&variable);
        phash_type* phash;
        if (li == m_supports.end())
        {
            phash = new phash_type;
            m_supports.insert(
                std::pair<const Variable*, phash_type*>(&variable, phash));
        }
        else
            phash = li->second;

        phash_type::iterator pi = phash->find(&constraint);
        shash_type* shash;
        if (pi == phash->end())
        {
            shash = new shash_type;
            phash->insert(
                std::pair<const Constraint*, shash_type*>(&constraint, shash));
        }
        else
            shash = pi->second;

        /* The domain of the pair contains more than one value.  We
           want to remove from the domain of this variable all the
           values that are not supported by the pair.  */
        while (!src.empty())
        {
            Value* currentValue = src.front();
            shash_type::iterator si = shash->find(currentValue);
            Value* oldSupport = (si == shash->end()) ? 0 : si->second;
            Value* newSupport;

            if (oldSupport == 0)
            {
                // No known previous support.  We have to look for one
                // in the entire domain.
                newSupport =
                    findSupport(variable, *currentValue, constraint, pair);
            }
            else
            {
                // If the support we found previously for variable's
                // current value in pair's domain is still there, it is
                // still good, so we move over to the next value.
                Domain::iterator pi =
                    find(pDomain.begin(), pDomain.end(), oldSupport);
                if (pi != pDomain.end())
                {
                    dest.splice(dest.end(), src, src.begin());
                    continue;
                }

                // Find an unmodified copy of pair's domain.
                dhash_type::const_iterator di = m_domains.find(&pair);
                assert(di != m_domains.end());
                Domain& pDomainCopy = *di->second;

                // Find the old support in it.
                pi = find(pDomainCopy.begin(), pDomainCopy.end(), oldSupport);
                assert(pi != pDomainCopy.end());

                // Create a `Domain' object containing every value
                // that is still in pair's domain and comes (in the
                // original copy of the domain) _after_ the support we
                // found previously (`oldSupport').  We can assume
                // here that the relative order of the elements
                // doesn't change, so that we can calculate the
                // intersection faster.
                Domain pSubDomain;
                Domain::iterator x = pDomain.begin();
                Domain::iterator y = ++pi;
                for (; x != pDomain.end(); ++x, ++y)
                {
                    for (; *x != *y; ++y) {}
                    pSubDomain.push_back(*x);
                }

                // Look in that subdomain for a new support.
                newSupport = findSupportInDomain(
                    variable, *currentValue, constraint, pair, pSubDomain);

                assert(newSupport ==
                       findSupport(variable, *currentValue, constraint, pair));
            }

            if (newSupport)
            {
                if (oldSupport)
                    si->second = newSupport;
                else
                    shash->insert(
                        std::pair<const Value*, Value*>(
                            currentValue, newSupport));

                dest.splice(dest.end(), src, src.begin());
            }
            else
            {
                //assert(!variable.findSupport(
                    //*currentValue, constraint, pair));
                diffs.splice(diffs.end(), src, src.begin());
            }
        }
    }

    domain.swap(dest);
}


bool
AC2001::propagate(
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
        // Initialize `m_queue' to contain all the variables that have
        // been recently modified.
        Constraint::Changes::const_iterator mvi = changes.begin();
        Constraint::Changes::const_iterator mve = changes.end();
        for (; mvi != mve; ++mvi)
        {
            Variable& variable = *(*mvi).first;
            assert(&variable && !variable.domain().empty());
            insertInQueue(variable);
        }

        deallocateChanges(changes);
    }

    // Make copies of the domains of all the uninstantiated variables.
    vlist_const_iterator uvi = uninstantiatedVariables.begin();
    vlist_const_iterator uve = uninstantiatedVariables.end();
    for (; uvi != uve; ++uvi)
    {
        Variable& variable = **uvi;
        Domain* domainCopy = new Domain(variable.domain());
        m_domains.insert(std::pair<Variable*, Domain*>(&variable, domainCopy));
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
            prune(p, c, m_diffs);

            if (m_diffs.empty())
                continue;

            if (p.domain().empty())
            {
                recordFailure(p, c);
                p.domain().swap(m_diffs);
                m_queue.clear();
                m_inQueue.clear();
                clearSupports();
                clearDomains();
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

    clearSupports();
    clearDomains();

    assert(m_diffs.empty());
    assert(m_queue.empty());
    assert(m_inQueue.empty());
    assert(m_supports.empty());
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
