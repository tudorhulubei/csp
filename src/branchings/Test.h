// Test.h -- The interface to a branching algorithm used for testing.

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

// $Id: Test.h,v 1.2 2006/05/06 20:57:22 tudor Exp $

#ifndef _CSP_BRANCHINGS_Test_H
#define _CSP_BRANCHINGS_Test_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(branchings);


/**
 * The test branching method.  This attempts to generate all possible
 * legal combinations of variable changes in a branching.  See
 * csp::Branching::prePropagation() for details.
 */
/// Branching method used for testing.
class CSP_API Test :
    public Branching
{
  public:
    /**
     * Constructor.
     *
     * @param problem the problem to be solved.
     */
    Test(
        Problem& problem) :
        Branching(
            L"Test",
            L"Test",
            problem) {}

  private:
    /// Copy constructor.  Not supported.
    Test(const Test&);

    /// Assignment operator.  Not supported.
    Test& operator=(const Test&);

    /// Test braching, try to generate each possible legal situation.
    virtual void branch();
};


CSP_NAMESPACE_END(branchings);
CSP_NAMESPACE_END(csp);


#endif // _CSP_BRANCHINGS_Test_H

// Local Variables:
// mode: C++
// End:
