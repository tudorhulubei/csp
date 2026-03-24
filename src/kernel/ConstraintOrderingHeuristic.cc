// ConstraintOrderingHeuristic.cc -- The implementation of the base class
// of all CSP constraint ordering heuristics.

/*
 * Copyright (C) 2006 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: ConstraintOrderingHeuristic.cc,v 1.3 2006/05/07 17:07:15 tudor Exp $

#include <csp.h>


CSP_NAMESPACE_BEGIN(csp);


#define ILOG(level, message)\
    CSP_LOG(L"csp::ConstraintOrderingHeuristic", level, message)


#include <iostream>

using namespace std;


void
ConstraintOrderingHeuristic::init(
    const vlist_type& /*uninstantiatedVariables*/)
{
}


CSP_NAMESPACE_END(csp);
