// Binary.cc -- The binary branching method implementation.

/*
 * Copyright (C) 1998, 2003 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Binary.cc,v 1.5 2006/05/07 17:07:14 tudor Exp $

#include <csp.h>
#include "Binary.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(branchings);


#define ILOG(level, message)\
    CSP_LOG(L"csp::branchings::Binary", level, message)


void
Binary::branch()
{
    int depth = m_solver->depth();
    ILOG(Debug0, L"branch() at depth " << depth);

    for (Domain tmp; moreWork();)
    {
        // Select a variable and instantiate it.
        Variable& variable = *selectVariable();
        assert(&variable);
        assert(!variable.isInstantiated());
        Domain& domain = variable.domain();

        assert(tmp.empty());
        tmp.swap(domain);
        domain.push_back(selectValue(variable, tmp));

        propagateAndSearch();

        // Restore the variable to its previous domain w/o the selected value.
        domain.swap(tmp);

        // No extra filtration if we're done, or after the last value.
        if (!moreWork() || domain.empty())
        {
            unselectValue(domain, tmp.front());
            unselectVariable(variable);
            break;
        }

        assert(!domain.empty());

        variable.saveDiffs();
        variable.addDiffs(tmp);

#if 1
        // Calling propagate() just once for all the removed values
        // (both the tried-&-failed and the bad ones) seems faster.
        if (dynamicOptimismPercentage() > 0)
            hideBadValues(variable);
#endif

#if 0
        // If we don't want to perform the MAC-specific propagation we
        // need to make sure the removed value will be restored upon
        // return to the previous depth in the solver.
        variable.postponeDiffs();
#else
        // At this point we removed the selected value from the domain
        // of the variable and thus we're left with fewer values in
        // its domain.  This MAC-specific propagation makes sure that
        // the problem is still consistent even without that value.
        ILOG(Debug0, L"Performing MAC-specific propagation...");
        if (propagate())
        {
#if 0
            // FIXME: This seems slower!
            if (!variable.isInstantiated() &&
                (dynamicOptimismPercentage() > 0))
            {
                // We're could have hidden the "bad" values right after setting
                // back the domain to the original set of values minus the one
                // already tried, and performed one single call to propagate(),
                // but in doing so, we could have removed in hideBadValues()
                // values that would have been removed by propagate() anyway.
                // We want to make sure that hideBadValues() removes values
                // from those that propagate() wouldn't.
                if (hideBadValues(variable) && !propagate())
                {
                    variable.restoreDiffs();
                    unselectVariable(variable);
                    break;
                }
            }
#endif
            variable.postponeDiffs();
        }
        else
        {
            variable.restoreDiffs();
            unselectVariable(variable);
            break;
        }
#endif
    }

    ILOG(Debug0, L"return from branch() at depth " << depth);
}


CSP_NAMESPACE_END(branchings);
CSP_NAMESPACE_END(csp);
