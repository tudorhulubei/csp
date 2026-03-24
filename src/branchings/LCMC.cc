// LCMC.cc -- The LC-MC (Local Changes w/ MC) branching method
// implementation.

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

// $Id: LCMC.cc,v 1.3 2006/05/06 20:57:22 tudor Exp $

#include <csp.h>
#include "LCMC.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(branchings);


#define ILOG(level, message)\
    CSP_LOG(L"csp::branchings::LCMC", level, message)


LCMC::LCMC(
    Problem& problem) :
    LC(L"Local Changes w/ MC",
       L"LC-MC",
       problem)
{
    m_mcExtension = true;
}


CSP_NAMESPACE_END(branchings);
CSP_NAMESPACE_END(csp);
