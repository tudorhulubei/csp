// AC3x.cc -- The AC-3x filter implementation.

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

// $Id: AC3x.cc,v 1.25 2006/10/10 19:00:58 tudor Exp $

#include <csp.h>
#include "AC3x.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(filters);


#define ILOG(level, message) CSP_LOG(L"csp::filters::AC3x", level, message)


// The "already failed" optimization is turned on by this.
// Unfortunately, the code seems to be faster with it turned off.
//#define AF_OPTIMIZATION 1


/// Compare the number of consistent tuples in 2 Constraint pointers.
struct tuples_more
{
    /**
     * The actual comparison operator.
     *
     * @param x the first constraint.
     * @param y the second constraint.
     * @return `true' if x has more consistent tuples than y,
     * `false' otherwise.
     */
    bool operator()(const Constraint* x, const Constraint* y) const
    {
        return x->consistentTuples() > y->consistentTuples();
    }
};


bool
AC3x::init(
    const vlist_type& uninstantiatedVariables,
    bool propagate)
{
    ILOG(Debug0, L"init(" << (propagate ? L"true" : L"false") << L")");
    bool success = Filter::init(uninstantiatedVariables);

    if (success && propagate)
    {
        Constraint::Changes changes;
        return AC3x::propagate(uninstantiatedVariables, changes);
    }

    return success;
}


void
AC3x::queueInit()
{
    if (m_optimizeCC)
        make_heap(m_heap.begin(), m_heap.end(), tuples_more());
}


void
AC3x::queueClear()
{
    if (m_optimizeCC)
        m_heap.clear();
    else
        m_queue.clear();
}


void
AC3x::queueMaintain()
{
    /* We need to make sure m_queue is still a heap.  When we remove
       values from the domain of a variable involved in this
       constraint we might affect the number of consistent tuples in
       an arbitrary number of constraints.  This is slow...  */
    if (m_optimizeCC)
        make_heap(m_heap.begin(), m_heap.end(), tuples_more());
}


void
AC3x::queuePush(Constraint& c)
{
    if (m_optimizeCC)
    {
        m_heap.push_back(&c);
        push_heap(m_heap.begin(), m_heap.end(), tuples_more());
    }
    else
        m_queue.push_back(&c);
}


void
AC3x::queuePop()
{
    if (m_optimizeCC)
    {
        pop_heap(m_heap.begin(), m_heap.end(), tuples_more());
        m_heap.pop_back();
    }
    else
        m_queue.pop_front();
}


Constraint&
AC3x::queueTop() const
{
    return m_optimizeCC ? *m_heap.front() : *m_queue.front();
}


bool
AC3x::queueEmpty() const
{
    return m_optimizeCC ? m_heap.empty() : m_queue.empty();
}


void
AC3x::addActiveConstraints(const Variable& variable)
{
    Variable::constraint_iterator i = variable.beginConstraints();
    Variable::constraint_iterator e = variable.endConstraints();
    for (; i != e; ++i)
    {
        Constraint& c = **i;

        if (m_inQueue.find(&c) == m_inQueue.end())
        {
            queuePush(c);
            m_inQueue.insert(&c);
        }
    }
}


void
AC3x::addRelatedConstraints(Constraint& c, Variable& v)
{
    Variable::constraint_iterator i = v.beginConstraints();
    Variable::constraint_iterator e = v.endConstraints();
    for (; i != e; ++i)
    {
        Constraint& o = **i;

        if (&o != &c)
        {
            if (m_inQueue.find(&o) == m_inQueue.end())
            {
                queuePush(o);
                m_inQueue.insert(&o);
            }
        }
    }
}


bool
AC3x::pruneUnaryConstraint(Constraint& constraint)
{
    assert(m_diffs.empty());
    Variable& variable = **constraint.beginVariables();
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
    assert(!g_predictable || isSortedById(variable.domain()));
    return true;
}


bool
AC3x::pruneBinaryConstraint(Constraint& c)
{
    assert(c.order() == 2);
    assert(m_diffs.empty());

    Constraint::variable_iterator vi = c.beginVariables();
    Variable& v0 = **vi++;
    Variable& v1 = **vi;
    Domain& d0 = v0.domain();
    Domain& d1 = v1.domain();
    size_t s0 = d0.size();
    size_t s1 = d1.size();
    assert(s0 && s1);

    vector<bool> checked(s1);		// global with max s1?
    vector<Value*> x0(s0);		// global with max s0?
#ifdef AF_OPTIMIZATION
    vector<vector<char> > table(s0);	// global with max s0xs1?
#else
    size_t index = 0;
    Domain::iterator i1c = d1.begin();
#endif

    /*
     * table[i][j]:
     * 0 - We don't know yet if the values support each other.
     * 1 - The values don't support each other.
     * 2 - The values support each other.
     *
     * In order to minimize the number of constraint checks for the
     * current X-Y constraint we can keep track of what pairs of
     * values succeeded and what pairs failed.  We initialize the
     * table when looking in Y for supports for the values in X.
     * Later on (in the second big `for' loop, where we are looking in
     * X for support for values in Y) we skip the constraints for
     * which the result is known.
     *
     * If we're not using the table (i.e. AF_OPTIMIZATION is undefined),
     * another optimization is possible.  We can place the values in
     * the Y for which we know there is a support at the beginning of
     * the domain, and never look at them again in the second `for'
     * loop.  Theoretically we can apply this optimization when using
     * the table too (whithout copying vectors around) by keeping
     * track in an additional vector of the values that have changed
     * places.  But it doesn't look like it is worth it...
     */

    size_t j0, j1;
    Domain::iterator i0 = d0.begin();
    Domain::iterator e0 = d0.end();
    Domain::iterator next;
    for (j0 = 0; i0 != e0; i0 = next, ++j0)
    {
        next = i0; ++next;
        x0[j0] = *i0;
#ifdef AF_OPTIMIZATION
        table[j0].resize(s1, 0);
#endif

        Domain::iterator i1 = d1.begin();
        Domain::iterator e1 = d1.end();
        for (j1 = 0; i1 != e1; ++i1, ++j1)
            if (c.tryOut(v0, **i0, v1, **i1))
            {
                // `i1' supports `i0' iff `i0' supports `i1'.
#ifdef AF_OPTIMIZATION
                table[j0][j1] = 2;
                checked[j1] = true;
#else
                if (j1 < index)
                    break;

                if (j1 == index)
                    ++i1c;
                else
                {
                    // This will screw up the sorted order!
                    d1.splice(i1c, d1, i1);
                }

                checked[index++] = true;
#endif
                break;
            }
#ifdef AF_OPTIMIZATION
            else
                table[j0][j1] = 1;
#endif

        if (j1 == s1)
        {
            // No support for **i0.  Remove it.
            merge<Value>(m_diffs, d0, i0);
            if (d0.empty())
                break;
        }
    }

    if (!m_diffs.empty())
    {
        if (d0.empty())
        {
            d0.swap(m_diffs);
            recordFailure(v0, c);
            if (g_predictable)
            {
                v0.sortDomain();
                v1.sortDomain();
            }
            return false;
        }
        else
            recordDomainChange(v0, c);

        v0.addDiffs(m_diffs);
        if (g_predictable)
            v0.sortDomain();
        addRelatedConstraints(c, v0);
    }

    assert(m_diffs.empty());

    /* At this point we haven't removed anything from `d1', but we do
       know all the values that provided support for values in `d0' in
       the previous loop (check[] is true for those).  We're not going
       to recheck them.  The other values have to have support among
       whatever values are left in `d0'.  */
#ifdef AF_OPTIMIZATION
    j1 = 0;
    Domain::iterator i1 = d1.begin();
#else
    j1 = index;
    Domain::iterator i1 = i1c;
#endif
    Domain::iterator e1 = d1.end();
    for (; i1 != e1; i1 = next, j1++)
    {
        next = i1; ++next;

#ifndef AF_OPTIMIZATION
        assert(!checked[j1]);
#else
        if (!checked[j1])
#endif
        {
            for (j0 = 0; j0 < s0; j0++)
#ifdef AF_OPTIMIZATION
                if (table[j0][j1] == 0)
#endif
                    if (c.tryOut(v0, *x0[j0], v1, **i1))
                        break;

            if (j0 == s0)
            {
                // No support for **i1.  Remove it.
                merge<Value>(m_diffs, d1, i1);
                if (d1.empty())
                    break;
            }
        }
    }

    if (m_diffs.empty())
    {
        if (g_predictable)
        {
            v0.sortDomain();
            v1.sortDomain();
        }
        return true;
    }

    if (d1.empty())
    {
        d1.swap(m_diffs);
        recordFailure(v1, c);
        if (g_predictable)
        {
            v0.sortDomain();
            v1.sortDomain();
        }
        return false;
    }
    else
        recordDomainChange(v1, c);

    v1.addDiffs(m_diffs);
    if (g_predictable)
    {
        v0.sortDomain();
        v1.sortDomain();
    }
    addRelatedConstraints(c, v1);
    return true;
}


bool
AC3x::propagate(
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
            addActiveConstraints(variable);
        }
    }
    else
    {
        /* Initialize the queue to contain all the active constraints
           of the variables that have been recently modified (note
           that we insert both C(i,j) and C(j,i)).  */
        Constraint::Changes::const_iterator i = changes.begin();
        Constraint::Changes::const_iterator e = changes.end();
        for (; i != e; ++i)
        {
            Variable& variable = *(*i).first;
            assert(&variable && !variable.domain().empty());
            addActiveConstraints(variable);
        }

        deallocateChanges(changes);
    }

    for (queueInit(); !queueEmpty(); queueMaintain())
    {
        Constraint& constraint = queueTop();
        queuePop();
        assert(constraint.order() > 0);
        assert(m_inQueue.find(&constraint) != m_inQueue.end());
        m_inQueue.erase(&constraint);

        if (constraint.order() == 1)
        {
            if (pruneUnaryConstraint(constraint))
                continue;
        }
        else
        {
            if (pruneBinaryConstraint(constraint))
                continue;
        }

        m_inQueue.clear();
        queueClear();
        assert(!subProblemIsGAC(true));
        restoreState(uninstantiatedVariables);
        ILOG(Debug0, L"propagate() failed");
        return false;
    }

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


#undef AF_OPTIMIZATION


CSP_NAMESPACE_END(filters);
CSP_NAMESPACE_END(csp);
