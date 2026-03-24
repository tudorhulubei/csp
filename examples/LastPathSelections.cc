// LastPathSelections.cc -- Implementation of the code manipulating
// data structures holding the last path selections.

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

// $Id: LastPathSelections.cc,v 1.9 2006/10/19 06:55:29 tudor Exp $

// Always first header, it may be precompiled.
#include <mycsp.h>

#ifndef _MSC_VER
#ifdef CSP_HAVE_UNISTD_H
#include <unistd.h>
#endif
#endif // !_MSC_VER


#include <stdexcept>
#include "LastPathSelections.h"


#define ILOG(level, message) CSP_LOG(L"main", level, message)


// Avoid the std:: madness!
using namespace std;

// GNU C++ defines the hash_* classes in the __gnu_cxx namespace.
#ifdef __GNUG__
using namespace __gnu_cxx;
#endif

// Visual C++ .Net 2003 defines the hash_* classes in the stdext namespace.
#if defined(_MSC_VER) && (_MSC_VER >= 1310)
using namespace stdext;
#endif


void
lpsDeallocate(lps_type& lps)
{
    for (size_t i = 0, e = lps.size(); i < e; i++)
    {
        vlps_type& d = lps[i];
        vlps_type::iterator vi = d.begin();
        vlps_type::iterator vie = d.end();
        for (; vi != vie; ++vi)
        {
            const csp::Variable* lpsVariable = (*vi).m_variable;
            const csp::Domain* lpsDomain = (*vi).m_domain;

            if (lpsVariable && lpsDomain)
                delete lpsDomain;
        }
    }

    lps.clear();
}


void
lpsCopy(lps_type& dest, const lps_type& src)
{
    lpsDeallocate(dest);
    dest = src;

    // Make a copy of the domains, because they will change.
    for (size_t i = 0, e = dest.size(); i < e; i++)
    {
        vlps_type& d = dest[i];
        vlps_type::iterator vi = d.begin();
        vlps_type::iterator vie = d.end();
        for (; vi != vie; ++vi)
        {
            const csp::Variable* lpsVariable = (*vi).m_variable;
            const csp::Domain* lpsDomain = (*vi).m_domain;

            if (lpsVariable && lpsDomain)
                (*vi).m_domain = new csp::Domain(*lpsDomain);
        }
    }
}
