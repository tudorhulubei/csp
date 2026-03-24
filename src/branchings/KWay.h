// KWay.h -- The k-way branching method interface.

/*
 * Copyright (C) 1997, 1998, 2005 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: KWay.h,v 1.3 2006/05/06 20:57:22 tudor Exp $

#ifndef _CSP_BRANCHINGS_KWay_H
#define _CSP_BRANCHINGS_KWay_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(branchings);


/**
 * The k-way branching method.  Selecting a variable creates k
 * branches in the tree (all at the current depth), with k the current
 * domain size of the variable.
 */
/// K-way branching method.
class CSP_API KWay :
    public Branching
{
  public:
    /// Constructor for the k-way branching method.
    KWay(Problem& problem) :
        Branching(L"K-Way", L"KW", problem) {}

    /// Destructor.
    virtual ~KWay() {}

  private:
    /// Copy constructor.  Not supported.
    KWay(const KWay&);

    /// Assignment operator.  Not supported.
    KWay& operator=(const KWay&);

    /// K-way branching, simply try each value.
    virtual void branch();
};


CSP_NAMESPACE_END(branchings);
CSP_NAMESPACE_END(csp);


#endif // _CSP_BRANCHINGS_KWay_H

// Local Variables:
// mode: C++
// End:
