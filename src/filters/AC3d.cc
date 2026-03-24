// AC3d.cc -- The AC-3d filter implementation.

/*
 * Copyright (C) 1998,2004 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: AC3d.cc,v 1.31 2006/09/18 22:52:34 tudor Exp $

#include <csp.h>
#include "AC3d.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(filters);


#define ILOG(level, message) CSP_LOG(L"csp::filters::AC3d", level, message)


bool
AC3d::init(
    const vlist_type& uninstantiatedVariables,
    bool propagate)
{
    ILOG(Debug0, L"init(" << (propagate ? L"true" : L"false") << L")");
    bool success = Filter::init(uninstantiatedVariables);

    if (success && propagate)
    {
        Constraint::Changes changes;
        return AC3d::propagate(uninstantiatedVariables, changes);
    }

    return success;
}


void
AC3d::clearQueue()
{
    for (vh_type::iterator i = m_queue.begin(); i != m_queue.end(); ++i)
        delete i->second;

    m_queue.clear();
}


void
AC3d::insertInQueue(
    Variable& variable0,
    Variable& variable1,
    Constraint& constraint)
{
    // Store the domain sizes in a hash - they're expensive to
    // calculate and we're gonna need them many times.
    if (m_values.find(&variable0) == m_values.end())
        m_values.insert(
            pair<const Variable*, size_t>(
                &variable0, variable0.values()));
    if (m_values.find(&variable1) == m_values.end())
        m_values.insert(
            pair<const Variable*, size_t>(
                &variable1, variable1.values()));

    vh_type::iterator vhi = m_queue.find(&variable0);
    ch_type* ch;
    if (vhi == m_queue.end())
    {
        ch = new ch_type;
        m_queue.insert(pair<Variable*, ch_type*>(&variable0, ch));
    }
    else
    {
        ch = vhi->second;
        assert(ch);
        if (ch->find(&constraint) != ch->end())
            return;
    }

    ch->insert(&constraint);
}


bool
AC3d::removeIfInQueue(
    Variable& variable0,
    Variable& /*variable1*/,
    Constraint& constraint)
{
    vh_type::iterator vhi = m_queue.find(&variable0);
    if (vhi == m_queue.end())
        return false;
    ch_type* ch = vhi->second;
    assert(ch);
    ch_type::iterator chi = ch->find(&constraint);
    if (chi == ch->end())
        return false;

    ch->erase(chi);
    if (ch->empty())
    {
        delete ch;
        m_queue.erase(vhi);
    }

    return true;
}


int
AC3d::compareVariables(
    const Variable* variable0,
    const Variable* variable1) const
{
    if (variable0 == variable1)
        return 0;

    // Look up the domain sizes in the hash, it's cheaper.
    size_t values0 = m_values.find(variable0)->second;
    size_t values1 = m_values.find(variable1)->second;
    assert(values0 == variable0->values());
    assert(values1 == variable1->values());

    if (values0 < values1)
        return -1;
    if (values0 > values1)
        return 1;

    size_t degree0 = variable0->degree();
    size_t degree1 = variable1->degree();

    if (degree0 > degree1)
        return -1;
    if (degree0 < degree1)
        return 1;

    if (variable0 < variable1)
        return -1;

    return 1;
}


void
AC3d::extractBestFromQueue(
    Variable*& variable0,
    Variable*& variable1,
    Constraint*& constraint)
{
    assert(!m_queue.empty());

    vh_type::iterator vi = m_queue.begin();
    vh_type::iterator ve = m_queue.end();
    vh_type::iterator vx = vi;
    variable0 = vx->first;

    for (++vi; vi != ve; ++vi)
        if (compareVariables(variable0, vi->first) > 0)
            variable0 = (vx = vi)->first;

    ch_type* ch = vx->second;
    assert(ch);
    assert(!ch->empty());

    ch_type::iterator ci = ch->begin();
    ch_type::iterator ce = ch->end();
    ch_type::iterator cx = ci;
    variable1 = &(*cx)->pair(*variable0);

    for (++ci; ci != ce; ++ci)
    {
        Variable* candidate = &(*ci)->pair(*variable0);
        if (compareVariables(variable1, candidate) > 0)
        {
            cx = ci;
            variable1 = candidate;
        }
    }

    constraint = *cx;

    // Remove from queue.
    ch->erase(cx);
    if (ch->empty())
    {
        delete ch;
        m_queue.erase(vx);
    }
}


void
AC3d::addActiveConstraintPairs(Variable& variable)
{
    Variable::constraint_iterator ci = variable.beginConstraints();
    Variable::constraint_iterator cie = variable.endConstraints();
    for (; ci != cie; ++ci)
    {
        Constraint& constraint = **ci;
        size_t order = constraint.order();

        if (order == 1)
        {
            insertInQueue(variable, variable, constraint);
        }
        else if (order == 2)
        {
            Variable& other = constraint.pair(variable);
            insertInQueue(variable, other, constraint);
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
AC3d::addRelatedConstraints(Variable& variable, const Constraint& unwanted)
{
    Variable::constraint_iterator ci = variable.beginConstraints();
    Variable::constraint_iterator cie = variable.endConstraints();
    for (; ci != cie; ++ci)
    {
        Constraint &constraint = **ci;
        size_t order = constraint.order();

        if (order == 1)
        {
            insertInQueue(variable, variable, constraint);
        }
        else if (order == 2)
        {
            Variable& other = constraint.pair(variable);

            if (&constraint != &unwanted)
            {
                assert(&other != &variable);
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


/*
 * Notes from the original paper:
 *
 * 1. rKind[r] != DoubleSupportCheck and rSupport[r] == Unsupported iff
 *    for every column c the constraint check has been carried out and
 *    failed.
 * 2. rKind[r] != DoubleSupportCheck and rSupport[r] != Unsupported
 *    iff r's support was established with a single-support
 *    check.  Note that for every unsupported column c the constraint
 *    check has already been carried out while we tried to establish
 *    support for r using double-support checks.
 * 3. rKind[r] == DoubleSupportCheck iff r's support was established
 *    with a double-support check.  Note that for every unsupported
 *    column c <= rSupport[r] the constraint check has already been
 *    carried out and that for every unsupported column c >
 *    rSupport[r] the constraint check has not been carried out.
 */
void
AC3d::pruneBinaryConstraint(
    const Constraint& constraint,
    Variable& variable0,
    Variable& variable1,
    Domain& diffs0,
    Domain& diffs1)
{
    assert(constraint.order() == 2);

    Constraint::variable_iterator vi = constraint.beginVariables();
    Domain& d0 = variable0.domain();
    Domain& d1 = variable1.domain();

    // Look up the domain sizes in the hash, it's cheaper.
    ds_type::iterator ds0i = m_values.find(&variable0);
    ds_type::iterator ds1i = m_values.find(&variable1);
    assert(ds0i != m_values.end());
    assert(ds1i != m_values.end());
    size_t s0 = ds0i->second;
    size_t s1 = ds1i->second;
    assert(s0 == d0.size());
    assert(s1 == d1.size());
    assert(s0 && s1);

    // variable0's values are associated with rows.
    // variable1's values are associated with columns.

    // Only vectors of byte-sized objects have specializations that
    // use memset() to initialize the buffer.  To squeeze a bit more
    // performance out of this we could use get_temporary_buffer() to
    // allocate memory and then call memset().  Kinda ugly.
    vector<int> rKind(s0, Unsupported);
    vector<int> rSupport(s0, Unsupported);
    vector<int> cSupport(s1, Unsupported);
    vector<size_t> rRemoved;
    vector<size_t> cRemoved;

    size_t r, c;
    Domain::const_iterator vi0;
    Domain::const_iterator vi1;

    // Find row-support.
    for (r = 0, vi0 = d0.begin(); r < s0; r++, ++vi0)
    {
        assert(vi0 != d0.end());
        assert(rKind[r] == Unsupported);
        assert(rSupport[r] == Unsupported);

        // First try to find support for r using double-support checks.
        for (c = 0, vi1 = d1.begin();
             c < s1 && rSupport[r] == Unsupported;
             c++, ++vi1)
        {
            assert(vi1 != d1.end());
            if (cSupport[c] == Unsupported)
                if (constraint.tryOut(variable0, **vi0, variable1, **vi1))
                {
                    rKind[r] = DoubleSupportCheck;
                    rSupport[r] = c;
                    cSupport[c] = r;
                }
        }

        // If r is still unsupported try using single-support checks.
        for (c = 0, vi1 = d1.begin();
             c < s1 && rSupport[r] == Unsupported;
             c++, ++vi1)
        {
            assert(vi1 != d1.end());
            if (cSupport[c] != Unsupported)
                if (constraint.tryOut(variable0, **vi0, variable1, **vi1))
                {
                    rKind[r] = SingleSupportCheck;
                    rSupport[r] = c;
                }
        }

        if (rSupport[r] == Unsupported)
            rRemoved.push_back(r);
    }

    // Complete column-support.
    for (c = 0, vi1 = d1.begin(); c < s1; c++, ++vi1)
    {
        assert(vi1 != d1.end());
        for (r = 0, vi0 = d0.begin();
             r < s0 && cSupport[c] == Unsupported;
             r++, ++vi0)
        {
            assert(vi0 != d0.end());
            if (rSupport[r] < static_cast<int>(c) &&
                rKind[r] == DoubleSupportCheck)
                if (constraint.tryOut(variable0, **vi0, variable1, **vi1))
                {
                    cSupport[c] = r;
                    rSupport[r] = c;
                }
        }

        if (cSupport[c] == Unsupported)
            cRemoved.push_back(c);
    }

    if (!rRemoved.empty())
    {
        // Move the variable0's unsupported values into diffs0.
        size_t rri = 0, rrs = rRemoved.size();
        Domain::iterator nri, ri = d0.begin();
        for (r = 0; r < s0 && rri < rrs; r++, ri = nri)
        {
            nri = ri;
            ++nri;
            if (r == rRemoved[rri])
            {
                rri++;
                diffs0.splice(diffs0.end(), d0, ri);
            }
        }

        // Update the variable's domain size in the hash table.
        ds0i->second = s0 - rRemoved.size();
        assert(ds0i->second == variable0.values());
    }

    if (!cRemoved.empty())
    {
        // Move variable1's unsupported values into diffs1.
        size_t rci = 0, crs = cRemoved.size();
        Domain::iterator nci, ci = d1.begin();
        for (c = 0; c < s1 && rci < crs; c++, ci = nci)
        {
            nci = ci;
            ++nci;
            if (c == cRemoved[rci])
            {
                rci++;
                diffs1.splice(diffs1.end(), d1, ci);
            }
        }

        // Update the variable's domain size in the hash table.
        ds1i->second = s1 - cRemoved.size();
        assert(ds1i->second == variable1.values());
    }

#ifndef NDEBUG
    // Sanity checks: Make sure each value has a support.
    Domain::const_iterator x;
    for (x = d0.begin(); x != d0.end(); ++x)
        assert(variable0.findSupport(**x, constraint, variable1));
    for (x = d1.begin(); x != d1.end(); ++x)
        assert(variable1.findSupport(**x, constraint, variable0));
#endif
}


bool
AC3d::propagate(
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
            addActiveConstraintPairs(variable);
        }
    }
    else
    {
        /* Initialize `m_queue' to contain all the active constraints
           of the variables that have been recently modified (note
           that we insert both C(i,j) and C(j,i)).  This is important,
           as we only prune from the domain of the first variable in a
           constraint when the "reversed" constraint is not in the
           queue (see below), and we need to be able to find the same
           constraint with the other one as the first variable in case
           the dependency graph is such that it requires us to change
           it.  */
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

    while (!m_queue.empty())
    {
        Variable* v0;
        Variable* v1;
        Constraint* c;
        extractBestFromQueue(v0, v1, c);
        size_t order = c->order();

        Domain& d0 = v0->domain();
        Domain& d1 = v1->domain();
        assert(!d0.empty());
        assert(!d1.empty());

        // Look for the "reversed" edge and remove it if present.
        if (removeIfInQueue(*v1, *v0, *c))
        {
            // Prune bidirectionally (both constraints are in the queue).
            //removeFromQueue(*v1, *v0, *c);
            pruneBinaryConstraint(*c, *v0, *v1, m_diffs0, m_diffs1);

            if (!m_diffs0.empty())
            {
                if (d0.empty())
                {
                    // Failure.
                    recordFailure(*v0, *c);
                    d0.swap(m_diffs0);
                    // FIXME: Should we do this?
                    //if (d1.empty())
                    //    recordFailure(*v1, *c);
                    d1.splice(d1.end(), m_diffs1);
                    goto fail;
                }

                recordDomainChange(*v0, *c);
                v0->addDiffs(m_diffs0);
                /* Put in the queue all of v0's constraints except the one
                   that we just worked on.  */
                addRelatedConstraints(*v0, *c);
            }

            if (!m_diffs1.empty())
            {
                if (d1.empty())
                {
                    // Failure.
                    recordFailure(*v1, *c);
                    d1.swap(m_diffs1);
                    d0.splice(d0.end(), m_diffs0);
                    goto fail;
                }

                recordDomainChange(*v1, *c);
                v1->addDiffs(m_diffs1);
                /* Put in the queue all of v1's constraints except the one
                   that we just worked on.  */
                addRelatedConstraints(*v1, *c);
            }
        }
        else
        {
            // Prune unidirectionally, just like AC-3.
            size_t removed = v0->prune(*c, m_diffs0);

            if (m_diffs0.empty())
                continue;

            if (d0.empty())
            {
                recordFailure(*v0, *c);
                d0.swap(m_diffs0);
                goto fail;
            }

            recordDomainChange(*v0, *c);
            v0->addDiffs(m_diffs0);

            // Update the domain size in the hash table.
            ds_type::iterator dsi = m_values.find(v0);
            assert(dsi != m_values.end());
            dsi->second -= removed;
            assert(dsi->second == v0->values());

            if (order == 2)
            {
                /* Put in the queue all of v0's constraints except the one
                   that we just worked on.  */
                addRelatedConstraints(*v0, *c);
            }
        }
    }

    m_values.clear();
    assert(m_diffs0.empty());
    assert(m_diffs1.empty());
    assert(m_queue.empty());
    assert(subProblemIsGAC(true));

    if (keepChanges)
        postponeState(uninstantiatedVariables);
    else
        restoreState(uninstantiatedVariables);

    ILOG(Debug0, L"propagate() succeeded");

#ifndef NDEBUG
    {
        vlist_type all;
        copy(m_problem.beginVariables(),
             m_problem.endVariables(),
             back_inserter(all));
        ILOG(Debug, L"    Status:" << csp::print(all));
        ILOG(Debug, L"    Pruned: " << csp::printIds(prunedVariables()));
    }
#endif

    return true;

  fail:
    m_values.clear();
    clearQueue();
    assert(!subProblemIsGAC(true));
    restoreState(uninstantiatedVariables);
    ILOG(Debug0, L"propagate() failed");
    return false;
}


CSP_NAMESPACE_END(filters);
CSP_NAMESPACE_END(csp);
