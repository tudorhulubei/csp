// OrderingHeuristic.cc -- The implementation of the base class of all CSP
// ordering heuristics.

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

// $Id: OrderingHeuristic.cc,v 1.9 2006/05/06 20:57:24 tudor Exp $

#include <csp.h>


CSP_NAMESPACE_BEGIN(csp);


#define ILOG(level, message) CSP_LOG(L"csp::OrderingHeuristic", level, message)


OrderingHeuristic::OrderingHeuristic(
    const wstring& name,
    Solver& solver,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence) :
    m_name(name),
    m_solver(solver),
    m_intervals(intervals),
    m_quality(quality),
    m_equivalence(equivalence),
    m_invocations(0)
{
    if (quality < 1 && equivalence > 0)
    {
        ILOG(Error,
             L"Quality and equivalence are mutually "
             L"exclusive for heuristic `" << name << L"'!");
        abort();
    }
}


wostream&
OrderingHeuristic::print(wostream& wos) const
{
    wos << L"  " << name() << endl;
    wos << L"    Invocations: " << invocations() << endl;

    wos << L"    Selection sizes:";
    for (size_t i = 0, ie = m_selectionSizes.size(); i < ie; i++)
        if (m_selectionSizes[i])
            wos << L" " << i << L"x" << m_selectionSizes[i];

    return wos;
}


bool
OrderingHeuristic::inRange() const
{
    // If the percentage of variables left uninstantiated not within
    // the given intervals, don't do anything.  No intervals: 0-100%.
    if (m_intervals.empty())
        return true;

    double p = m_solver.percentageOfInstantiatedVariables();
    for (size_t i = 0, e = m_intervals.size(); i < e; i++)
    {
        pair<double, double> interval = m_intervals[i];
        if (interval.first <= p && p <= interval.second)
            return true;
    }

    ILOG(Debug, L"Heuristic `" << m_name <<
         L"' is outside operational range (depth=" << p << L"%)");
    return false;
}


CSP_NAMESPACE_END(csp);
