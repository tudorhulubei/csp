// DomainWeightedDegreeRatios.cc -- The implementation of a cache of
// domain/(weighted degree) ratios.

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

// $Id: DomainWeightedDegreeRatios.cc,v 1.2 2006/04/25 00:34:02 tudor Exp $

#include <csp.h>
#include "DomainWeightedDegreeRatios.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(caches);


#define ILOG(level, message)\
    CSP_LOG(L"csp::caches::DomainWeightedDegreeRatios", level, message)


double
DomainWeightedDegreeRatios::domainWeightedDegreeRatio(
    const Variable& variable)
{
    dd_type::const_iterator ddi = m_ratios.find(&variable);

    if (ddi == m_ratios.end())
    {
        ulonglong weightedDegree = variable.weightedDegree();
        size_t values = variable.values();
        double ratio =
            weightedDegree ? values / (double)weightedDegree : values / 0.1;
        m_ratios.insert(pair<const Variable*, double>(&variable, ratio));
        return ratio;
    }

    assert(ddi->second ==
           (variable.weightedDegree() ?
            variable.values() / double(variable.weightedDegree()) :
            variable.values() / 0.1));
    return ddi->second;
}


void
DomainWeightedDegreeRatios::updateDomainWeightedDegreeRatio(
    const Variable& variable)
{
    ulonglong weightedDegree = variable.weightedDegree();
    size_t values = variable.values();
    double ratio =
        weightedDegree ? values / (double)weightedDegree : values / 0.1;
    dd_type::iterator ddi = m_ratios.find(&variable);

    if (ddi == m_ratios.end())
        m_ratios.insert(pair<const Variable*, double>(&variable, ratio));
    else
        ddi->second = ratio;
}


CSP_NAMESPACE_END(caches);
CSP_NAMESPACE_END(csp);
