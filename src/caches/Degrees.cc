// Degrees.cc -- The implementation of a cache of variable degrees.

/*
 * Copyright (C) 2004 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Degrees.cc,v 1.2 2006/04/25 00:34:02 tudor Exp $

#include <csp.h>
#include "Degrees.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(caches);


#define ILOG(level, message) CSP_LOG(L"csp::caches::Degrees", level, message)


size_t
Degrees::degree(const Variable& variable)
{
    vd_type::const_iterator vdi = m_degrees.find(&variable);

    if (vdi == m_degrees.end())
    {
        size_t degree = variable.degree();
        m_degrees.insert(pair<const Variable*, size_t>(&variable, degree));
        return degree;
    }

    assert(vdi->second == variable.degree());
    return vdi->second;
}


void
Degrees::updateDegree(const Variable& variable)
{
    size_t degree = variable.degree();
    vd_type::iterator vdi = m_degrees.find(&variable);

    if (vdi == m_degrees.end())
        m_degrees.insert(pair<const Variable*, size_t>(&variable, degree));
    else
        vdi->second = degree;
}


CSP_NAMESPACE_END(caches);
CSP_NAMESPACE_END(csp);
