// Binary.h -- The binary branching method interface.

/*
 * Copyright (C) 1997-1998,2003,2005 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Binary.h,v 1.2 2006/05/06 20:57:22 tudor Exp $

#ifndef _CSP_BRANCHINGS_Binary_H
#define _CSP_BRANCHINGS_Binary_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(branchings);


/**
 * The binary branching method (the branching employed by the MAC
 * search algorithm).  Selecting a variable creates two branches in
 * the search tree (at the current depth).
 */
/// Binary branching method.
class CSP_API Binary :
    public Branching
{
  public:
    /**
     * Constructor.
     *
     * @param problem the problem to be solved.
     */
    Binary(Problem& problem) :
        Branching(L"Binary", L"2W", problem) {}

  private:
    /// Copy constructor.  Not supported.
    Binary(const Binary&);

    /// Assignment operator.  Not supported.
    Binary& operator=(const Binary&);

    /**
     * If the value that we tried for `variable' failed, we remove it
     * from the domain and try to propagate the constraints again.
     * Then we select anoter variable and another value.
     */
    virtual void branch();
};


CSP_NAMESPACE_END(branchings);
CSP_NAMESPACE_END(csp);


#endif // _CSP_BRANCHINGS_Binary_H

// Local Variables:
// mode: C++
// End:
