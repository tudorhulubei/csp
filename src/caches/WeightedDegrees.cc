// WeightedDegrees.cc -- The implementation of a cache of variable degrees.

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

// $Id: WeightedDegrees.cc,v 1.2 2006/04/25 00:34:02 tudor Exp $

#include <csp.h>
#include "WeightedDegrees.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(caches);


#define ILOG(level, message)\
    CSP_LOG(L"csp::caches::WeightedDegrees", level, message)


ulonglong
WeightedDegrees::weightedDegree(const Variable& variable)
{
    vd_type::const_iterator vdi = m_weightedDegrees.find(&variable);

    if (vdi == m_weightedDegrees.end())
    {
        ulonglong weightedDegree = variable.weightedDegree();
        m_weightedDegrees.insert(
            pair<const Variable*, ulonglong>(
                &variable, weightedDegree));
        return weightedDegree;
    }

    assert(vdi->second == variable.weightedDegree());
    return vdi->second;
}


void
WeightedDegrees::updateWeightedDegree(const Variable& variable)
{
    ulonglong weightedDegree = variable.weightedDegree();
    vd_type::iterator vdi = m_weightedDegrees.find(&variable);

    if (vdi == m_weightedDegrees.end())
        m_weightedDegrees.insert(
            pair<const Variable*, ulonglong>(
                &variable, weightedDegree));
    else
        vdi->second = weightedDegree;
}


CSP_NAMESPACE_END(caches);
CSP_NAMESPACE_END(csp);
