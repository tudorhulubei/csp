// LastPathSelections.h -- Interface to code manipulating data
// structures holding the last path selections.

/*
 * Copyright (C) 2004-2005 Tudor Hulubei <tudor@hulubei.net>.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as
 * published by the Free Software Foundation; either version 2, or (at
 * your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA,
 * 02111-1307, USA.
 */

// $Id: LastPathSelections.h,v 1.3 2006/09/11 21:44:42 tudor Exp $

#ifndef _CSP_EXAMPLES_LastPathSelections_H
#define _CSP_EXAMPLES_LastPathSelections_H


#include "Types.h"


void lpsDeallocate(lps_type& lps);
void lpsCopy(lps_type& dest, const lps_type& src);


#endif // _CSP_EXAMPLES_LastPathSelections_H

// Local Variables:
// mode: C++
// End:
