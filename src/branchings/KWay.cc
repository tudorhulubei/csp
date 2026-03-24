// KWay.cc -- The k-way branching method implementation.

/*
 * Copyright (C) 1997-1998, 2004-2005 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: KWay.cc,v 1.7 2006/08/19 05:36:44 tudor Exp $

#include <csp.h>
#include "KWay.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(branchings);


#define ILOG(level, message) CSP_LOG(L"csp::branchings::KWay", level, message)


void
KWay::branch()
{
    int depth = m_solver->depth();
    ILOG(Debug0, L"branch() at depth " << depth);

    Variable& variable = *selectVariable();

    assert(&variable);
    assert(!variable.isInstantiated());
    Domain& domain = variable.domain();
    assert(!domain.empty());
    Domain src, dest;
    domain.swap(src);

    // Invariant: dest + domain + src = the original domain.
    if (moreWork() && !src.empty())
        while (true)
        {
            domain.push_back(selectValue(variable, src));
            propagateAndSearch();
            unselectValue(dest, domain.front());
            domain.erase(domain.begin());

            if (!moreWork() || src.empty())
                break;
#if 1
            if (dynamicOptimismPercentage() > 0)
            {
                domain.swap(src);
                hideBadValues(variable);
                domain.swap(src);
            }
#endif
        }

    domain.swap(dest);
    domain.splice(domain.end(), src);
    unselectVariable(variable);
    ILOG(Debug0, L"return from branch() at depth " << depth);
}


CSP_NAMESPACE_END(branchings);
CSP_NAMESPACE_END(csp);
