// VariableOrderingHeuristic.cc -- The implementation of the base
// class of all CSP variable ordering heuristics.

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

// $Id: VariableOrderingHeuristic.cc,v 1.6 2006/05/06 20:57:24 tudor Exp $

#include <csp.h>


CSP_NAMESPACE_BEGIN(csp);


#define ILOG(level, message)\
    CSP_LOG(L"csp::VariableOrderingHeuristic", level, message)


VariableOrderingHeuristic::VariableOrderingHeuristic(
    const wstring& name,
    Solver& solver,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence) :
    OrderingHeuristic(name, solver, intervals, quality, equivalence)
{
    m_selectionSizes.resize(
        1 + solver.problem().variables(), 0);
}


void
VariableOrderingHeuristic::init(const vlist_type& /*uninstantiatedVariables*/)
{
}


void
VariableOrderingHeuristic::advancedSelect(
    vlist_type& selectable,
    vlist_type& selected,
    StrictWeakVariableOrdering& better,
    StrictWeakVariableOrdering& equal)
{
    vector<Variable*> sorted;
    copy(selectable.begin(), selectable.end(), back_inserter(sorted));
    selectable.clear();

    // Sort the selectable variables according to the preferred
    // criterion.
    sort(sorted.begin(), sorted.end(),
         StrictWeakVariableOrderingWrapper(better));

    // Calculate the indexes in the sorted vector where distinct
    // values begin.
    size_t head = 0;
    vector<size_t> distinct;
    distinct.push_back(0);
    size_t nSorted = sorted.size();
    for (size_t i = 1; i < nSorted; i++)
    {
        if (!equal(sorted[head], sorted[i]))
        {
            head = i;
            distinct.push_back(i);
        }
    }

    // Quality and equivalence are mutually exclusive.
    assert(m_quality == 1 || m_equivalence == 0);

    // Figure out the set of "preferred" values based on the
    // current quality setting.
    assert(!distinct.empty());
    size_t nDistinct = distinct.size();
    size_t selectedIndex =
        (m_equivalence > 0) ?
        size_t(m_equivalence * nDistinct) :
        size_t((1 - m_quality) * nDistinct);
    assert(selectedIndex <= nDistinct);

    if (selectedIndex == nDistinct)
        selectedIndex--;

    size_t beginSelectedIndex =
        (m_equivalence > 0) ?
        0 :
        distinct[selectedIndex];
    size_t endSelectedIndex =
        (selectedIndex == nDistinct - 1) ?
        nSorted :
        distinct[selectedIndex + 1];

    copy(&sorted[0],
         &sorted[beginSelectedIndex],
         back_inserter(selectable));

    copy(&sorted[beginSelectedIndex],
         &sorted[endSelectedIndex],
         back_inserter(selected));

    copy(&sorted[endSelectedIndex],
         &sorted[nSorted],
         back_inserter(selectable));

    if (g_predictable)
    {
        // Re-sort by id.
        selectable.sort(id_less<const Variable*>());
        selected.sort(id_less<const Variable*>());
    }

    m_selectionSizes[endSelectedIndex - beginSelectedIndex]++;

    assert(!g_predictable || isSortedById(selectable));
    assert(!g_predictable || isSortedById(selected));
    assert(!selected.empty());
}


wostream&
VariableOrderingHeuristic::print(wostream& wos) const
{
    // No need for this, just a placeholder for variable ordering
    // specific stuff.
    return OrderingHeuristic::print(wos);
}


CSP_NAMESPACE_END(csp);
