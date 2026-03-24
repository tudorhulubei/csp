// LCMC.h -- The LC-MC branching method interface.

/*
 * Copyright (C) 2003 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: LCMC.h,v 1.3 2006/09/01 04:18:36 tudor Exp $

#ifndef _CSP_BRANCHINGS_LCMC_H
#define _CSP_BRANCHINGS_LCMC_H


#include "branchings/LC.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(branchings);


/**
 * The LC-MC branching method, i.e. local changes using binary
 * branching and MAC-like additional propagations upon value removals.
 */
/// Local changes branching method using MAC-like tricks.
class CSP_API LCMC :
    public LC
{
  public:
    /**
     * Constructor.
     *
     * @param problem the problem to be solved.
     */
    LCMC(Problem& problem);

  private:
    /// Copy constructor.  Not supported.
    LCMC(const LCMC&);

    /// Assignment operator.  Not supported.
    LCMC& operator=(const LCMC&);
};


CSP_NAMESPACE_END(branchings);
CSP_NAMESPACE_END(csp);


#endif // _CSP_BRANCHINGS_LCMC_H

// Local Variables:
// mode: C++
// End:
