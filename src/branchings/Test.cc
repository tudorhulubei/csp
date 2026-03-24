// Test.cc -- The implementation of branching method used for testing.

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

// $Id: Test.cc,v 1.5 2006/05/06 20:57:22 tudor Exp $

#include <csp.h>
#include "Test.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(branchings);


#define ILOG(level, message) CSP_LOG(L"csp::branchings::Test", level, message)

#define SEARCH_ENDTEST_CLEAN\
        propagateAndSearch();\
        if (!moreWork())\
            goto done;\
        domain0.clear();\
        domain1.clear();\


void
Test::branch()
{
    int depth = m_solver->depth();
    ILOG(Debug0, L"branch() at depth " << depth);
    Variable& variable0 = *selectVariable();
    assert(&variable0);
    assert(!variable0.isInstantiated());
    Domain& domain0 = variable0.domain();
    assert(!domain0.empty());
    Variable* vp = selectVariable(Solver::ReselectProhibited);

    // We will only try to "test" if certain conditions are met:
    // 1. We can select at the current level at least 2 variables.
    // 2. Each variable has at least 7 values in its domain.
    size_t minValues = 7;
    bool testCapable = false;
    if (vp)
    {
        Variable& variable1 = *vp;
        Domain& domain1 = variable1.domain();
        testCapable =
            (domain0.size() >= minValues) &&
            (domain1.size() >= minValues);
    }

    if (testCapable)
    {
        // Be very careful not to lose solutions or get duplicate ones!
        ILOG(Debug, L"We're test capable!");
        Variable& variable1 = *vp;
        assert(&variable0 != &variable1);
        Domain& domain1 = variable1.domain();

        Domain copy0 = domain0;
        Domain copy1 = domain1;

        Domain::const_iterator i0 = domain0.begin();
        Domain::const_iterator i1 = domain1.begin();
        Value* value00 = *i0++;
        Value* value01 = *i0++;
        Value* value02 = *i0++;
        Value* value03 = *i0++;
        Value* value04 = *i0++;
        Value* value05 = *i0++;
        Value* value06 = *i0++;
        Value* value10 = *i1++;
        Value* value11 = *i1++;
        Value* value12 = *i1++;
        Value* value13 = *i1++;
        Value* value14 = *i1++;
        Value* value15 = *i1++;
        Value* value16 = *i1++;
        Domain rest0;
        Domain rest1;
        rest0.swap(domain0);
        rest1.swap(domain1);
        for (size_t i = 0; i < minValues; i++)
        {
            rest0.erase(rest0.begin());
            rest1.erase(rest1.begin());
        }

        // See Solver::prePropagation().
        // U = Snmodified.
        // M = Modified.
        // S = Singleton.

        // [0]+[0-n]:
        // Case 1b(U->S) for variable0 and
        // Case 3b(U->U) for variable1.
        ILOG(Debug, L"Case [0]+[0-n]: 1b(U->S) & 3b(U->U)");
        domain0.push_back(value00);
        domain1 = copy1;
        SEARCH_ENDTEST_CLEAN;

        // [1]+[0-2]:
        // Case 1a(M->S) for variable0 and
        // Case 2b(U->M) for variable1.
        ILOG(Debug, L"Case [1]+[0-2]: 1a(M->S) & 2b(U->M)");
        domain0.push_back(value01);
        domain1.push_back(value10);
        domain1.push_back(value11);
        domain1.push_back(value12);
        SEARCH_ENDTEST_CLEAN;

        // [1]+[3-n]:
        // Case 1a(M->S) for variable0 and
        // Case 2b(M->M) for variable1.
        ILOG(Debug, L"Case [1]+[3-n]: 1a(M->S) & 2b(M->M)");
        domain0.push_back(value01);
        domain1.push_back(value13);
        domain1.push_back(value14);
        domain1.push_back(value15);
        domain1.push_back(value16);
        domain1.insert(domain1.end(), rest1.begin(), rest1.end());
        SEARCH_ENDTEST_CLEAN;

        // [2]+[0]:
        // Case 1a(M->S) for variable0 and
        // Case 1a(M->S) for variable1.
        ILOG(Debug, L"Case [2]+[0]: 1a(M->S) & 1a(M->S)");
        domain0.push_back(value02);
        domain1.push_back(value10);
        SEARCH_ENDTEST_CLEAN;

        // [2]+[2-n]:
        // Case 1a(M->S) for variable0 and
        // Case 2a(M->M) with variable1.
        ILOG(Debug, L"Case [2]+[2-n]: 1a(M->S) & 2a(M->M)");
        domain0.push_back(value02);
        domain1.push_back(value12);
        domain1.push_back(value13);
        domain1.push_back(value14);
        domain1.push_back(value15);
        domain1.push_back(value16);
        domain1.insert(domain1.end(), rest1.begin(), rest1.end());
        SEARCH_ENDTEST_CLEAN;

        // [2]+[1]:
        // Case 1a(M->S) for variable0 and
        // Case 1a(M->S) for variable1.
        ILOG(Debug, L"Case [2]+[1]: 1a(M->S) & 1a(M->S)");
        domain0.push_back(value02);
        domain1.push_back(value11);
        SEARCH_ENDTEST_CLEAN;

        // [3]+[0-n]:
        // Case 1a(M->S) for variable0 and
        // Case 3a(M->U) for variable1.
        ILOG(Debug, L"Case [3]+[0-n]: 1a(M->S) & 3a(M->U)");
        domain0.push_back(value03);
        domain1 = copy1;
        SEARCH_ENDTEST_CLEAN;

        // [4]+[0,1]:
        // Case 1a(M->S) for variable0 and
        // Case 2b(U->M) for variable1.
        ILOG(Debug, L"Case [4]+[0,1]: 1a(M->S) & 2b(U->M)");
        domain0.push_back(value04);
        domain1.push_back(value10);
        domain1.push_back(value11);
        SEARCH_ENDTEST_CLEAN;

        // [4]+[2-n]:
        // Case 1a(M->S) for variable0 and
        // Case 2a(M->M) for variable1.
        ILOG(Debug, L"Case [4]+[2-n]: 1a(M->S) & 2a(M->M)");
        domain0.push_back(value04);
        domain1.push_back(value12);
        domain1.push_back(value13);
        domain1.push_back(value14);
        domain1.push_back(value15);
        domain1.push_back(value16);
        domain1.insert(domain1.end(), rest1.begin(), rest1.end());
        SEARCH_ENDTEST_CLEAN;

        // [5-n]+[0-n]:
        // Case 2a(M->M) for variable0 and
        // Case 3a(M->U) for variable1.
        ILOG(Debug, L"Case [5-n]+[0-n]: 2a(M->M) & 3a(M->U)");
        domain0.push_back(value05);
        domain0.push_back(value06);
        domain0.insert(domain0.end(), rest0.begin(), rest0.end());
        domain1 = copy1;
        SEARCH_ENDTEST_CLEAN;

      done:
        // Restore both domains.
        domain0 = copy0;
        domain1 = copy1;
    }
    else
    {
        Domain src, dest;
        domain0.swap(src);

        while (moreWork() && !src.empty())
        {
            domain0.push_back(selectValue(variable0, src));
            propagateAndSearch();
            unselectValue(dest, domain0.front());
            domain0.erase(domain0.begin());
        }

        domain0.swap(dest);
        domain0.splice(domain0.end(), src);
    }

    unselectVariable(variable0);
    if (vp)
        unselectVariable(*vp);

    ILOG(Debug0, L"return from branch() at depth " << depth);
}


CSP_NAMESPACE_END(branchings);
CSP_NAMESPACE_END(csp);
