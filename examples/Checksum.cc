// Checksum.cc -- Implementation of some useful checksum-related functions.

/*
 * Copyright (C) 2005 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Checksum.cc,v 1.2 2006/10/19 17:22:04 tudor Exp $

// Always first header, it may be precompiled.
#include <mycsp.h>

#include <string>
#include <string.h>
#include "MD5.h"

#include "Conversions.h"
#include "Checksum.h"


#if defined(_MSC_VER) && (_MSC_VER >= 1400)
#define strdup _strdup
#endif


std::wstring
checksum(csp::Problem& problem)
{
    std::wstring result;

    // Compute the problem's signature.
    unsigned char* sz =
        reinterpret_cast<unsigned char*>(
            strdup(
                const_cast<char *>(
                    wstring2string(problem.signature()).c_str())));
    MD5 m(sz);
    char* s = m.hexDigest();
    result = string2wstring(s);

    delete[] s;
    free(sz);

    return result;
}
