// NC.cc -- The Network Consistency branching method implementation.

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

// $Id: NC.cc,v 1.4 2006/05/06 20:57:22 tudor Exp $

#include <csp.h>
#include "NC.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(branchings);


#define ILOG(level, message) CSP_LOG(L"csp::branchings::NC", level, message)


void
NC::branch()
{
    int depth = m_solver->depth();
    ILOG(Debug0, L"branch() at depth " << depth);

    Variable& variable = *selectVariable();
    assert(&variable);
    assert(!variable.isInstantiated());
    Domain& domain = variable.domain();
    assert(!domain.empty());

    /* Select half of the values, based on the heuristics in
       place, i.e. (the preferred ones).  */
    Domain domain2;
    size_t size = domain.size();

    // We use (size+1)/2 here to make sure the first half is not empty.
    for (size_t i = 0; i < (size + 1) / 2; i++)
        domain2.push_back(selectValue(variable, domain));
    domain.swap(domain2);

    propagateAndSearch();

    if (moreWork() && !domain2.empty())
    {
        domain.swap(domain2);
        propagateAndSearch();
    }

    domain.splice(domain.end(), domain2);
    unselectVariable(variable);

    ILOG(Debug0, L"return from branch() at depth " << depth);
}


CSP_NAMESPACE_END(branchings);
CSP_NAMESPACE_END(csp);
