// Dummy.cc -- The dummy filter implementation.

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

// $Id: Dummy.cc,v 1.11 2006/09/18 22:52:34 tudor Exp $

#include <csp.h>
#include "Dummy.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(filters);


#define ILOG(level, message) CSP_LOG(L"csp::filters::Dummy", level, message)


// Note that although technically this filter can be combined with any
// decomposition, LC won't find any solution with it in most cases
// simply because it is not designed to look for multiple solutions.
// If it ends up at the fringe of the search tree w/o a solution, it
// won't continue.

bool
Dummy::propagate(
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

    // Do nothing.
    clearPrunedVariables();

    deallocateChanges(changes);

    ILOG(Debug0, L"propagate() succeeded");
    return true;
}


CSP_NAMESPACE_END(filters);
CSP_NAMESPACE_END(csp);
