// Propagate.cc -- The implementation of the propagate()-based filter.

/*
 * Copyright (C) 1998, 2006 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Propagate.cc,v 1.20 2007/03/07 18:53:23 tudor Exp $

#include <csp.h>
#include "Propagate.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(filters);


#define ILOG(level, message)\
    CSP_LOG(L"csp::filters::Propagate", level, message)


// Note: This filter works only if the propagate() method of all the
// constraints involved is implemented!


bool
Propagate::init(
    const vlist_type& uninstantiatedVariables,
    bool propagate)
{
    ILOG(Debug0, L"init(" << (propagate ? L"true" : L"false") << L")");
    bool success = Filter::init(uninstantiatedVariables);

    if (success && propagate)
    {
        Constraint::Changes changes;
        return Propagate::propagate(uninstantiatedVariables, changes);
    }

    return success;
}


bool
Propagate::computeGACBehavior() const
{
    // Determine if the filter restores generalized arc consistency.
    Problem::constraint_iterator ci = m_problem.beginConstraints();
    Problem::constraint_iterator cie = m_problem.endConstraints();
    for (; ci != cie; ++ci)
        if (!(**ci).restoresGAC())
            return false;

    return true;
}


/**
 * Insert the constraints associated with the variables in
 * `changes' in `todo', if not already there, grouping them by
 * constraint.
 *
 * @param changes the changes detected in the constraint network.
 * @param todo the changes, grouped by constraint.
 */
static void
groupChangesByConstraint(
    Constraint::Changes& changes,
    hash_map<Constraint*, Constraint::Changes>& todo,
    Constraint* constraintToSkip = 0)
{
    Constraint::Changes::const_iterator vi = changes.begin();
    Constraint::Changes::const_iterator vie = changes.end();
    for (; vi != vie; ++vi)
    {
        Variable& variable = *(*vi).first;
        Domain& diffs = *(*vi).second;

        if (&variable == 0)
        {
            assert(&diffs == 0);
            continue;
        }

        assert(&diffs);
        csp::Variable::constraint_iterator ci = variable.beginConstraints();
        csp::Variable::constraint_iterator cie = variable.endConstraints();
        for (; ci != cie; ++ci)
        {
            Constraint& constraint = **ci;
            if (&constraint == constraintToSkip)
                continue;

            hash_map<Constraint*, Constraint::Changes>::iterator x =
                todo.find(&constraint);
            if (x == todo.end())
            {
                todo[&constraint].insert(
                    pair<Variable*, Domain*>(&variable, new Domain(diffs)));
                assert(todo.find(&constraint) != todo.end());
            }
            else
            {
                Constraint::Changes& cc = (*x).second;
                Constraint::Changes::iterator y = cc.find(&variable);
                if (y == cc.end())
                    cc.insert(
                        pair<Variable*, Domain*>(
                            &variable, new Domain(diffs)));
                else
                    copy(diffs.begin(), diffs.end(),
                         back_inserter(*(*y).second));
            }
        }

        delete &diffs;
    }

    changes.clear();
}


static void
markAsGarbage(Constraint::Changes& changes, hash_set<Domain*>& garbage)
{
    Constraint::Changes::iterator i = changes.begin();
    Constraint::Changes::iterator e = changes.end();
    for (; i != e; ++i)
    {
        Domain& diffs = *(*i).second;
#ifndef NDEBUG
        hash_set<Domain*>::const_iterator x = garbage.find(&diffs);
        if (x != garbage.end())
            assert(**x == diffs);
        else
#endif
        garbage.insert(&diffs);
    }
}


static void
markAsGarbage(
    hash_map<Constraint*, Constraint::Changes>& todo,
    hash_set<Domain*>& garbage)
{
    hash_map<Constraint*, Constraint::Changes>::iterator ti = todo.begin();
    hash_map<Constraint*, Constraint::Changes>::iterator tie = todo.end();
    for (; ti != tie; ++ti)
        markAsGarbage((*ti).second, garbage);
}


static void
collectGarbage(hash_set<Domain*>& garbage)
{
    hash_set<Domain*>::iterator gi = garbage.begin();
    hash_set<Domain*>::iterator gie = garbage.end();
    for (; gi != gie; ++gi)
        delete *gi;
}



static hash_map<Constraint*, Constraint::Changes>::iterator
selectConstraint(hash_map<Constraint*, Constraint::Changes>& todo)
{
    hash_map<Constraint*, Constraint::Changes>::iterator ti;

    if (g_predictable)
    {
        // Select the constraint with the maximum number of tuples, to
        // make things more predictable.  Minimum would do just as
        // fine, in fact any ordering other than random would be ok.
        ulonglong maximumConsistentTuples = 0;
        hash_map<Constraint*, Constraint::Changes>::iterator i;
        for (ti = i = todo.begin(); i != todo.end(); ++i)
        {
            ulonglong ct = (*i).first->consistentTuples();
            if (maximumConsistentTuples < ct)
            {
                maximumConsistentTuples = ct;
                ti = i;
            }
        }
    }
    else
        ti = todo.begin();

    return ti;
}


bool
Propagate::propagate(
    const vlist_type& uninstantiatedVariables,
    Constraint::Changes& changes,
    const bool keepChanges)
{
    ILOG(Debug0, L"propagate(" <<
         (keepChanges ? L"KeepChanges" : L"DiscardChanges") << L"):"
         << endl <<
         L"    Uninstantiated (" << uninstantiatedVariables.size() << L"):" <<
         csp::print(uninstantiatedVariables) << endl <<
         L"    Modified (" << changes.size() << L"):" <<
         print(changes));

    bool success = true;
    hash_set<Constraint*> seen;
    clearPrunedVariables();
    saveState(uninstantiatedVariables);

    // Given the set of modified variables, put in `todo' the set of
    // all the constraints on which we should propagate and their
    // corresponding changes.  Wrt memory management, the same diffs
    // object may appear in several constraints, once for each
    // constraint in which the corresponding variable is involved in.
    hash_map<Constraint*, Constraint::Changes> todo;
    hash_set<Domain*> garbage;

    if (changes.empty())
    {
        // This is the initial filtration (i.e. no changes yet).  We
        // have to establish GAC.  Run establishConsistency() once for
        // each constraint and let the effects.
        Problem::constraint_iterator ci = m_problem.beginConstraints();
        Problem::constraint_iterator cie = m_problem.endConstraints();
        for (; ci != cie; ++ci)
            todo.insert(
                pair<Constraint*, Constraint::Changes>(
                    *ci, Constraint::Changes()));
    }
    else
        groupChangesByConstraint(changes, todo);

    ILOG(Debug0, L"Propagating...");
    for (; !todo.empty();)
    {
        // FIXME: Pick the constraint most likely to fail.
        hash_map<Constraint*, Constraint::Changes>::iterator ti =
            selectConstraint(todo);

        Constraint& constraint = *(*ti).first;
        Constraint::Changes& constraintChanges = (*ti).second;

        if (seen.find(&constraint) == seen.end())
        {
            // First time we encounter this constraint.
            // Establish consistency and mark it as seen.
            if (!constraint.establishConsistency(*this, changes))
            {
                markAsGarbage(constraintChanges, garbage);
                goto fail;
            }
            seen.insert(&constraint);
            groupChangesByConstraint(changes, todo, &constraint);
        }

        // Make sure all diffs objects are accounted for so that we
        // can erase them when done.
        markAsGarbage(constraintChanges, garbage);

        if (!constraintChanges.empty())
        {
            if (!constraint.propagate(*this, constraintChanges, changes))
                goto fail;

            constraintChanges.clear();
        }

        todo.erase(ti);

        // In `changes' we now have the list of variables that have
        // been affected by the propagation, together with the values
        // removed from their domain.
        groupChangesByConstraint(changes, todo, &constraint);
        assert(todo.find(&constraint) == todo.end());
        continue;

      fail:
        todo.erase(ti);

        // Make sure `todo' is up to date, for memory management.
        groupChangesByConstraint(changes, todo);

        restoreState(uninstantiatedVariables);
        ILOG(Debug0, L"propagate() failed");
        success = false;
        goto end;
    }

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

  end:
    // Add whetever is left in `todo' to `garbage', to avoid multiple
    // deletes, then deallocate everything.
    if (success)
        assert(todo.empty());
    else
        markAsGarbage(todo, garbage);

    collectGarbage(garbage);
    assert(!success || m_problem.isGAC());
    return success;
}


CSP_NAMESPACE_END(filters);
CSP_NAMESPACE_END(csp);
