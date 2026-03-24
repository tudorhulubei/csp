// Types.h -- Various ugly global types.

/*
 * Copyright (C) 2005 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Types.h,v 1.3 2006/08/05 05:01:12 tudor Exp $

#ifndef _CSP_EXAMPLES_Types_H
#define _CSP_EXAMPLES_Types_H


#include <vector>


typedef std::vector<std::pair<csp::Variable*, csp::Domain*> > vvd_type;
typedef std::vector<csp::Solver::LastPathSelection> vlps_type;
typedef std::vector<vlps_type> lps_type;
typedef std::vector<std::vector<csp::vhash_type> > vrv_type;


#endif // _CSP_EXAMPLES_Types_H

// Local Variables:
// mode: C++
// End:
