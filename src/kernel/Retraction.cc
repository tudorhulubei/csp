// Retraction.cc -- The implementation of the objects monitoring
// domain changes and filter failures.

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

// $Id: Retraction.cc,v 1.1 2006/05/06 18:15:40 tudor Exp $

#include <csp.h>


CSP_NAMESPACE_BEGIN(csp);


#define ILOG(level, message)\
    CSP_LOG(L"csp::Retraction", level, message)


#include <iostream>

using namespace std;


void
Retraction::unifyConflictSets(int /*jumpDepth*/)
{
}


void
Retraction::eraseConflictSets(int /*jumpDepth*/)
{
}


void
eraseConflictSets(int /*jumpDepth*/)
{
}


CSP_NAMESPACE_END(csp);
