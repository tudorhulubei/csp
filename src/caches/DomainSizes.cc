// DomainSizes.cc -- The implementation of a cache of domain sizes.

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

// $Id: DomainSizes.cc,v 1.3 2006/05/07 17:07:15 tudor Exp $

#include <csp.h>
#include "DomainSizes.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(caches);


#define ILOG(level, message)\
    CSP_LOG(L"csp::caches::DomainSizes", level, message)


size_t
DomainSizes::domainSize(const Variable& variable)
{
    ds_type::const_iterator dsi = m_values.find(&variable);

    if (dsi == m_values.end())
    {
        size_t values = variable.values();
        m_values.insert(pair<const Variable*, size_t>(&variable, values));
        return values;
    }

    assert(dsi->second == variable.values());
    return dsi->second;
}


void
DomainSizes::updateDomainSize(const Variable& variable)
{
    size_t values = variable.values();
    ds_type::iterator dsi = m_values.find(&variable);

    if (dsi == m_values.end())
        m_values.insert(pair<const Variable*, size_t>(&variable, values));
    else
        dsi->second = values;
}


CSP_NAMESPACE_END(caches);
CSP_NAMESPACE_END(csp);
