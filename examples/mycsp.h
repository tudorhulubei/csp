// mycsp.h -- Precompiled version of csp.h.

/*
 * Copyright (C) 2003 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: mycsp.h,v 1.3 2004/02/25 14:12:21 tudor Exp $

// We use this separate header so that we can precompile csp.h.
// We can't use the precompiled version of csp.h in src because
// it has been precompiled with CSP_INTERNALS turned on.
#include <csp.h>

// Local Variables:
// mode: C++
// End:
