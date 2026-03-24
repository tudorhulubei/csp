// AllDifferent.cc -- The `all-different' n-ary constraint implementation.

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

/*
 * NOTE: This is an interal header file.
 * You should not attempt to use it directly.
 */

// $Id: AllDifferent.cc,v 1.11 2006/09/21 01:19:44 tudor Exp $

#include <csp.h>
#include "AllDifferent.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(constraints);


#define ILOG(level, message)\
    CSP_LOG(L"csp::constraints::AllDifferent", level, message)


void
AllDifferent::open()
{
    csp::constraints::Table::open();
}


void
AllDifferent::close()
{
    // We either keep a separate array (waste of space), or use the
    // one in Table but build it early so that it is ready for
    // fillTuples() to build the permutations.
    buildSortedVariables();

    // Explicitly enumerate all the possible tuples.
    ILOG(Debug0, L"Enumerating...");
    vector<Value*> values;
    fillTuples(values, 0);
    ILOG(Debug0, L"Enumerating... done");

    csp::constraints::Table::close();
}


void
AllDifferent::fillTuples(vector<Value*>& values, size_t index)
{
    size_t m = variables();
    assert(index < m);
    Domain& domain = sortedVariables(index)->domain();

    // Add, in turn, a tuple that contains at position `index' each
    // value in the corresponding variable's domain.
    Domain::const_iterator di = domain.begin();
    Domain::const_iterator die = domain.end();
    for (; di != die; ++di)
    {
        Value& value = **di;
        values.push_back(&value);
        vector<std::pair<Variable*, Value*> > removed;

        // Remove `value' from the domains of all the variables
        // in `sortedVariables()' that come after `index'.
        for (size_t i = index + 1; i < m; i++)
        {
            Variable& variable = *sortedVariables(i);
            Domain& futureDomain = variable.domain();
            Domain::iterator fdi = futureDomain.begin();
            Domain::iterator fdie = futureDomain.end();
            for (Domain::iterator next; fdi != fdie; fdi = next)
            {
                next = fdi; ++next;
                if ((*fdi)->equal(value))
                {
                    removed.push_back(
                        std::pair<Variable*, Value*>(&variable, *fdi));
                    futureDomain.erase(fdi);
                    break;
                }
            }
        }

        if (index + 1 < m)
            fillTuples(values, index + 1);
        else
            addUnique(*new Tuple(values), true);

        // Add back the values removed earlier.
        for (size_t i = 0; i < removed.size(); i++)
            removed[i].first->domain().push_back(removed[i].second);

        values.pop_back();
    }
}


bool
AllDifferent::propagate(
    Filter& filter,
    const Changes& changes,
    Changes& effects)
{
    // FIXME: This is a very inefficient implementation, based on Table.
    ILOG(Debug, L"AllDifferent::propagate()");
    bool success = csp::constraints::Table::propagate(
        filter, changes, effects);
    ILOG(Debug, L"AllDifferent::propagate(): " <<
         (success ? L"succeeded" : L"failed"));
    return success;
}


CSP_NAMESPACE_END(constraints);
CSP_NAMESPACE_END(csp);
