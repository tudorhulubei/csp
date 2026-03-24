// ValueOrderingHeuristic.cc -- The implementation of the base class
// of all CSP value ordering heuristics.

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

// $Id: ValueOrderingHeuristic.cc,v 1.8 2006/10/19 06:55:29 tudor Exp $

#include <csp.h>


CSP_NAMESPACE_BEGIN(csp);


#define ILOG(level, message)\
    CSP_LOG(L"csp::ValueOrderingHeuristic", level, message)


#include <iostream>

using namespace std;


ValueOrderingHeuristic::ValueOrderingHeuristic(
    const wstring& name,
    Solver& solver,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence,
    bool analysis) :
    OrderingHeuristic(name, solver, intervals, quality, equivalence),
    m_analysis(analysis),
    m_distance(0),
    m_usefulCalls(0),
    m_uselessCalls(0),
    m_mistakeCount(0),
    m_previousVariable(0)
{
    m_selectionSizes.resize(1 + solver.problem().maxDomainSize(), 0);
}


void
ValueOrderingHeuristic::rememberGoodSubtree(shash_type& goodSolutions)
{
    hash_set<const Variable*>::const_iterator vi =
        m_instantiatedVariables.begin();
    hash_set<const Variable*>::const_iterator vie =
        m_instantiatedVariables.end();

    for (; vi != vie; ++vi)
    {
        const Variable& variable = **vi;
        const Value& value = variable.value();
        m_goodVariables.insert(&variable);
        m_goodValues.insert(
            pair<const Variable*, const Value*>(&variable, &value));
    }

    m_goodSolutions.swap(goodSolutions);
}


void
ValueOrderingHeuristic::forgetKnownGoodSubtree()
{
    m_goodVariables.clear();
    m_goodValues.clear();
    m_goodSolutions.clear();
}


bool
ValueOrderingHeuristic::inKnownSubtree(
    const hash_set<const Variable*>& variables,
    const hash_map<const Variable*, const Value*>& values) const
{
    if (variables.empty())
        return false;

    // Did the assignment change?  In order to see that, we get the
    // current list of instantiated variables from the Solver object,
    // and see if the list of assigned variables kept in this object
    // is still a subset.
    assert(variables.size() == values.size());
    hash_set<const Variable*>::const_iterator vi = variables.begin();
    hash_set<const Variable*>::const_iterator vie = variables.end();
    for (; vi != vie; ++vi)
    {
        const Variable& variable = **vi;

        // If one of the variables leading to the subtree is no longer
        // instantiated, we're clearly out of that subtree.
        if (!size_eq(variable.domain(), 1))
            return false;

        const Value& value = variable.value();
        if ((m_instantiatedVariables.find(&variable) ==
             m_instantiatedVariables.end()) ||
            (values.find(&variable)->second != &value))
        {
            // Can't find the variable or it has a different value.
            // We're out of the subtree.
            return false;
        }
    }

    return true;
}


bool
ValueOrderingHeuristic::inKnownGoodSubtree() const
{
    return inKnownSubtree(m_goodVariables, m_goodValues);
}


void
ValueOrderingHeuristic::rememberBadSubtree()
{
    assert(m_badVariables.empty());
    assert(m_badValues.empty());

    hash_set<const Variable*>::const_iterator vi =
        m_instantiatedVariables.begin();
    hash_set<const Variable*>::const_iterator vie =
        m_instantiatedVariables.end();
    for (; vi != vie; ++vi)
    {
        const Variable& variable = **vi;
        const Value& value = variable.value();
        m_badVariables.insert(&variable);
        m_badValues.insert(
            pair<const Variable*, const Value*>(&variable, &value));
    }
}


void
ValueOrderingHeuristic::forgetKnownBadSubtree()
{
    m_badVariables.clear();
    m_badValues.clear();
}


bool
ValueOrderingHeuristic::inKnownBadSubtree() const
{
    return inKnownSubtree(m_badVariables, m_badValues);
}


int
ValueOrderingHeuristic::distance(
    vector<Value*>& preferred,
    hash_set<const Value*>& perfect) const
{
    int distance = 0;
    vector<Value*>::const_iterator i = preferred.begin();
    for (; i != preferred.end(); ++i, ++distance)
        if (find(perfect.begin(), perfect.end(), *i) != perfect.end())
            break;
    assert(i != preferred.end());

    return distance;
}


void
ValueOrderingHeuristic::updateStatistics(
    vector<Value*>& preferred,
    hash_set<const Value*>& perfect)
{
    int depth = m_solver.depth();
    size_t requiredSize = depth + 1;
    int distance = ValueOrderingHeuristic::distance(preferred, perfect);
    size_t nPreferred = preferred.size();

    double quality = (1 - (double(distance) / nPreferred));
    ulonglong calls = m_usefulCalls[depth];
    if (m_averageQuality.size() < requiredSize)
        m_averageQuality.resize(requiredSize);
    m_averageQuality[depth] =
        (quality + (m_averageQuality[depth] * calls)) / (calls + 1);

    if (m_qualityRange.size() < requiredSize)
    {
        m_qualityRange.resize(requiredSize);
        m_qualityRange[depth].first = 1;
        m_qualityRange[depth].second = 0;
    }
    if (quality <= m_qualityRange[depth].first)
        m_qualityRange[depth].first = quality;
    if (quality >= m_qualityRange[depth].second)
        m_qualityRange[depth].second = quality;
}


void
ValueOrderingHeuristic::getNewlyInstantiatedVariables(
    hash_set<const Variable*>& newlyInstantiatedVariables) const
{
    // We're gonna have to compare the list of instantiated variables with
    // m_goodVariables.
    hash_set<const Variable*>::const_iterator i =
        m_instantiatedVariables.begin();
    hash_set<const Variable*>::const_iterator e =
        m_instantiatedVariables.end();
    for (; i != e; ++i)
    {
        hash_set<const Variable*>::const_iterator j =
            m_goodVariables.find(*i);

        if (j == m_goodVariables.end())
            newlyInstantiatedVariables.insert(*i);
        else
            assert(&(*i)->value() == &(*j)->value());
    }
}


void
ValueOrderingHeuristic::init(const vlist_type& /*uninstantiatedVariables*/)
{
    m_previousVariable = 0;
    m_mistakeCount = 0;
}


void
ValueOrderingHeuristic::dynamicInit(
    Variable& /*variable*/,
    Domain& /*selectable*/)
{
}


void
ValueOrderingHeuristic::dynamicDone(Variable& /*variable*/)
{
}


void
ValueOrderingHeuristic::sanityChecks(
    vector<Value*>&
#ifndef NDEBUG
    preferred
#endif
    ,
    hash_set<const Value*>&
#ifndef NDEBUG
    perfect
#endif
)
{
#ifndef NDEBUG
    size_t nPreferred = preferred.size();
    ILOG(Debug,
         L"Preferred values (" << nPreferred <<
         L"): " << printIds(preferred));
    ILOG(Debug,
         L"Perfect values (" << perfect.size() <<
         L"): " << printIds(perfect));

    hash_set<const Value*>::const_iterator j = perfect.begin();
    hash_set<const Value*>::const_iterator je = perfect.end();
    for (; j != je; j++)
    {
        // All perfect values should still be in this variable's
        // domain.
        vector<Value*>::const_iterator i = preferred.begin();
        for (; i != preferred.end(); ++i)
            if (*i == *j)
                break;
        if (i == preferred.end())
        {
            ILOG(Debug, (*j)->id());
            assert(0);
            abort();
        }
    }
#endif
}


void
ValueOrderingHeuristic::solutionFound(const Solution& solution)
{
    // We need to know when a solution has been found so that we can remove
    // it from m_goodSolutions.  It matters when we have solutions that differ
    // only in the value assigned to the last variable.  The KGS doesn't
    // change, but the list of known good solutions gets smaller and smaller
    // and we don't want to re-use values that are not longer possible for
    // the last variable.
    shash_type::iterator si = m_goodSolutions.begin();
    shash_type::iterator sie = m_goodSolutions.end();
    for (; si != sie; ++si)
        if (**si == solution)
        {
            m_goodSolutions.erase(si);
            break;
        }
    assert(si != sie || m_goodSolutions.empty());
}


void
ValueOrderingHeuristic::printPerfectPositions(
    vector<Value*>& preferred,
    hash_set<const Value*>& perfect) const
{
    size_t nPreferred = preferred.size();

    int n = 0;
    for (size_t i = 0, ei = nPreferred; i < ei; i++)
        if (perfect.find(preferred[i]) != perfect.end())
            ILOG(Notice,
                 L"Perfect position #" << n++ <<
                 L" for domain_size=" << nPreferred <<
                 L" at index=" << i);
}


wostringstream&
ValueOrderingHeuristic::printScores(
    wostringstream& wos,
    Variable& variable,
    vector<Value*>& preferred)
{
    Domain& domain = variable.domain();
    Domain copy;
    copy.swap(domain);
    size_t nPreferred = preferred.size();

    for (size_t p = 0; p < nPreferred; p++)
    {
        domain.push_back(preferred[p]);
        if (p)
            wos << L" ";
        wos << score(variable, *preferred[p]);
        domain.pop_back();
    }

    assert(domain.empty());
    domain.swap(copy);
    return wos;
}


int
ValueOrderingHeuristic::analyze(
    const Variable& variable,
    vector<Value*>& preferred)
{
    /*
     * Looking up known solutions at every call would be extremely
     * expensive in terms of CPU time, and it would also be useless
     * because we can only find solutions when we're in a subtree that
     * has some.  The purpose of this method is to detect those cases
     * (or at least some of them) where looking up solutions can be
     * avoided, thus speeding up the evaluation.  We keep here two
     * partial assignments describing subtrees in the search tree,
     * called the known good subtree and the known bad subtree, KGS
     * and KBS.  A KGS is a subtree known to have solutions, while a
     * KBS is a subtree known not to.  During search, this method will
     * attempt to look at the current set of instantiated variables
     * and keep track of a KGS, KBS, or both in an attempt to perform
     * as few calls to the expensive Solver::getKnownSolutions()
     * method as possible.
     *
     * Here are the possible cases, which pretty much mirror the logic
     * of this method:
     *
     * 1. We're in the KBS.  Adding another variable to the list of
     * instantiated variables that led us to this KBS would just led
     * to another subtree that doesn't have any solutions, so for as
     * long as we're somewhere in this KBS there is no point in
     * looking up known solutions.  There aren't any.
     *
     * 2. We're not in the KBS anymore.  Erase it, it's useless.
     *
     * 2.1. We're not in the KGS either.  Erase it, it's useless.
     * Obtain the list of known solutions and set the KBS or the KGS
     * accordingly.  The lack of any known solutions for the current
     * subtree would cause us to set the current subtree as our KBS.
     * Otherwise, we'll set the current subtree as our KGS.
     *
     * 2.2. We're in a KGS. Depending on how many additional variables
     * got instantiated since the time we first entered this KGS, we
     * can now be in a good or bad subtree inside our KGS.
     *
     * 2.2.1. If we're in a good subtree of our KGS, we're gonna set
     * our KGS to be this new good subtree.
     *
     * 2.2.2. If we're in a bad subtree of our KGS, we're gonna keep
     * the info describing the KGS around (the assignments it's made of
     * as well as the solutions), and we'll remember this bad subtree
     * as our KBS.
     */
    int distance;
    double percentage, probability;
    size_t nPreferred = preferred.size();
    int depth = m_solver.depth();
    size_t requiredSize = depth + 1;

    if (m_uselessCalls.size() < requiredSize)
        m_uselessCalls.resize(requiredSize);

    m_instantiatedVariables.clear();
    m_solver.getInstantiatedVariables(m_instantiatedVariables);
    assert(!member(m_instantiatedVariables, variable));
    Variable& v = *const_cast<Variable*>(&variable);
    v.domain().push_back(preferred.front());
    m_instantiatedVariables.insert(&variable);

    if (inKnownBadSubtree())
    {
        m_uselessCalls[depth]++;
        ILOG(Debug, L"inKnownBadSubtree()..." << variable);
        v.domain().clear();
        return -1;
    }

    hash_set<const Value*> perfect;

    if (m_usefulCalls.size() < requiredSize)
        m_usefulCalls.resize(requiredSize);

    forgetKnownBadSubtree();

    shash_type goodSolutions;
    shash_type badSolutions;

    if (inKnownGoodSubtree())
    {
        m_solver.getPerfectValues(variable, perfect, m_goodSolutions);
        sanityChecks(preferred, perfect);
        updateStatistics(preferred, perfect);

        distance = ValueOrderingHeuristic::distance(preferred, perfect);
        percentage = ((double(distance) / nPreferred)) * 100;
        probability = static_cast<double>(perfect.size()) / nPreferred;
        if (&variable != m_previousVariable)
            printPerfectPositions(preferred, perfect);

        // Figure out the newly instantiated variables (more variables
        // may have been instantiated than just the current one since
        // the last time the heuristic was called).
        hash_set<const Variable*> newlyInstantiatedVariables;
        getNewlyInstantiatedVariables(newlyInstantiatedVariables);

        // Filter out the solutions.
        m_solver.getKnownSolutions(
            newlyInstantiatedVariables,
            m_goodSolutions,
            goodSolutions,
            badSolutions);

        m_usefulCalls[depth]++;
        wostringstream wos;
        wstring scores(printScores(wos, v, preferred).str());

        if (goodSolutions.empty())
        {
            // We're in a new bad subtree.  Remember it for later.
            rememberBadSubtree();
            m_mistakeCount++;

            ILOG(Notice,
                 L"Miss in KGS (mistake " << m_mistakeCount <<
                 L"): " << variable.id() <<
                 L"={" << variable.value().id() <<
                 L"} (proximity=" << percentage <<
                 L"%/" << distance <<
                 L", perfect_values=" << perfect.size() <<
                 L", domain_size=" << nPreferred <<
                 L", probability=" << 1 - probability <<
                 L", score=" << score(v, variable.value()) <<
                 L", scores=" << scores << L")");
        }
        else
        {
            assert(distance == 0);
            // Replace the set of old known good solutions with the one we
            // just computed.
            rememberGoodSubtree(goodSolutions);

            ILOG(Notice,
                 L"Hit in KGS: " << variable.id() <<
                 L"={" << variable.value().id() <<
                 L"} (perfect_values=" << perfect.size() <<
                 L", domain_size=" << nPreferred <<
                 L", probability=" << probability <<
                 L", score=" << score(v, variable.value()) <<
                 L", scores=" << scores << L")");
        }

        v.domain().clear();
        m_previousVariable = &variable;
        return goodSolutions.empty() ? 0 : 1;
    }

    forgetKnownGoodSubtree();

    // We can only get to this point the first time we make a good
    // decision, the first time we make a bad one, and on the fringe,
    // I think... :-)

    // So, we don't know anything about this subtree.  Find out if it
    // was good or bad _before_ the instantiation of the current
    // variable.  This second part of the analyze is the non-cached
    // version.  The first part exists only to speed up things.
    m_instantiatedVariables.clear();
    m_solver.getInstantiatedVariables(m_instantiatedVariables);
    assert(!member(m_instantiatedVariables, variable));
    v.domain().clear();

    m_solver.getKnownSolutions(
        m_instantiatedVariables,
        m_solver.solutionsLeft(),
        goodSolutions,
        badSolutions);

    if (goodSolutions.empty())
    {
        m_uselessCalls[depth]++;
        ILOG(Debug, L"inInsolubleSubtree()..." << variable);
        return -1;
    }

    m_solver.getPerfectValues(variable, perfect, goodSolutions);

    sanityChecks(preferred, perfect);
    updateStatistics(preferred, perfect);

    distance = ValueOrderingHeuristic::distance(preferred, perfect);
    percentage = ((double(distance) / nPreferred)) * 100;
    probability = static_cast<double>(perfect.size()) / nPreferred;
    if (&variable != m_previousVariable)
        printPerfectPositions(preferred, perfect);

    // Now re-add the current variable and see what's the state we're
    // gonna be in after it will be instantiated.
    v.domain().push_back(preferred.front());
    m_instantiatedVariables.insert(&variable);

    m_goodSolutions.swap(goodSolutions);
    m_solver.getKnownSolutions(
        m_instantiatedVariables,
        m_goodSolutions,
        goodSolutions,
        badSolutions);

    m_usefulCalls[depth]++;

    wostringstream wos;
    wstring scores(printScores(wos, v, preferred).str());

    if (goodSolutions.empty())
    {
        // We're in a new bad subtree.  Remember it for later.
        rememberBadSubtree();
        m_mistakeCount++;

        ILOG(Notice,
             L"Miss (mistake " << m_mistakeCount <<
             L"): " << variable.id() <<
             L"={" << variable.value().id() <<
             L"} (proximity=" << percentage <<
             L"%/" << distance <<
             L", perfect_values=" << perfect.size() <<
             L", domain_size=" << nPreferred <<
             L", probability=" << 1 - probability <<
             L", score=" << score(v, variable.value()) <<
             L", scores=" << scores << L")");
    }
    else
    {
        ILOG(Notice,
             L"Hit: " << variable.id() <<
             L"={" << variable.value().id() <<
             L"} (perfect_values=" << perfect.size() <<
             L", domain_size=" << nPreferred <<
             L", probability=" << probability <<
             L", score=" << score(v, variable.value()) <<
             L", scores=" << scores << L")");
        assert(distance == 0);
        rememberGoodSubtree(goodSolutions);
    }

    v.domain().clear();
    m_previousVariable = &variable;
    return goodSolutions.empty() ? 0 : 1;
}


void
ValueOrderingHeuristic::advancedSelect(
    const Variable& variable,
    Domain& selectable,
    Domain& selected,
    StrictWeakValueOrdering& better,
    StrictWeakValueOrdering& equal)
{
    vector<Value*> sorted;
    copy(selectable.begin(), selectable.end(), back_inserter(sorted));
    selectable.clear();

    // Sort the selectable variables according to the preferred
    // criterion.
    std::sort(sorted.begin(), sorted.end(),
              StrictWeakValueOrderingWrapper(better));

    // Compute the indexes in the sorted vector where distinct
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

    // Figure out the distance to closest "perfect" value.
    int type = -1;
    if (m_analysis)
        type = analyze(variable, sorted);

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
        selectable.sort(id_less<const Value*>());
        selected.sort(id_less<const Value*>());
    }

    size_t nSelected = endSelectedIndex - beginSelectedIndex;
    m_selectionSizes[nSelected]++;

    if (m_analysis && (type >= 0))
    {
        ILOG(Notice,
             L"Value ordering tie-breaking for " <<
             ((type == 0) ? L"miss" : L"hit") << L": " << nSelected);
    }

    assert(!g_predictable || isSortedById(selectable));
    assert(!g_predictable || isSortedById(selected));
    assert(!selected.empty());
}


void
ValueOrderingHeuristic::selectByDistance(
    const Variable& /*variable*/,
    Domain& selectable,
    Domain& selected,
    StrictWeakValueOrdering& better)
{
    vector<Value*> sorted;
    copy(selectable.begin(), selectable.end(), back_inserter(sorted));
    selectable.clear();

    // Sort the selectable variables according to the preferred
    // criterion.
    std::sort(sorted.begin(), sorted.end(),
              StrictWeakValueOrderingWrapper(better));

    // Figure out the set of "preferred" values based on the
    // current distance setting.
    assert(!sorted.empty());
    size_t nSorted = sorted.size();
    size_t selectedIndex = m_distance;

    if (selectedIndex >= nSorted)
        selectedIndex = nSorted - 1;

    size_t beginSelectedIndex = selectedIndex;
    size_t endSelectedIndex = selectedIndex + 1;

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
        selectable.sort(id_less<const Value*>());
        selected.sort(id_less<const Value*>());
    }

    m_selectionSizes[endSelectedIndex - beginSelectedIndex]++;

    assert(!g_predictable || isSortedById(selectable));
    assert(!g_predictable || isSortedById(selected));
    assert(!selected.empty());
}


bool
ValueOrderingHeuristic::better(
    const Value& /*value0*/,
    const Value& /*value1*/)
{
    // FIXME: See comment in the header.  This should be pure virtual.
    abort();
    return false;
}


bool
ValueOrderingHeuristic::equal(
    const Value& /*value0*/,
    const Value& /*value1*/)
{
    // FIXME: See comment in the header.  This should be pure virtual.
    abort();
    return false;
}


void
ValueOrderingHeuristic::sort(
    Domain& /*original*/,
    Domain& /*sorted*/,
    Variable& /*variable*/)
{
    // FIXME: See comment in the header.  This should be pure virtual.
    abort();
}


void
ValueOrderingHeuristic::sort(
    Domain& original,
    Domain& sorted,
    Variable& /*variable*/,
    StrictWeakValueOrdering& better,
    StrictWeakValueOrdering& /*equal*/)
{
    vector<Value*> vsorted;
    copy(original.begin(), original.end(), back_inserter(vsorted));

    // Sort the selectable variables according to the preferred
    // criterion.
    std::sort(vsorted.begin(), vsorted.end(),
              StrictWeakValueOrderingWrapper(better));

    copy(vsorted.begin(), vsorted.end(), back_inserter(sorted));
}


wostream&
ValueOrderingHeuristic::print(wostream& wos) const
{
    OrderingHeuristic::print(wos);

    if (m_analysis)
    {
        size_t depth;
        ulonglong totalUsefulCalls = 0;
        ulonglong totalUselessCalls = 0;

        wos << endl;
        wos << L"    Useful calls per depth:";
        for (depth = 0; depth < m_usefulCalls.size(); depth++)
        {
            totalUsefulCalls += m_usefulCalls[depth];
            wos << L" " << m_usefulCalls[depth];
        }
        wos << endl;

        wos << L"    Useless calls per depth:";
        for (depth = 0; depth < m_uselessCalls.size(); depth++)
        {
            totalUselessCalls += m_uselessCalls[depth];
            wos << L" " << m_uselessCalls[depth];
        }
        wos << endl;

        ulonglong totalCalls = totalUsefulCalls + totalUselessCalls;
        wos << L"    Total Useful/Useless calls: "
            << totalUsefulCalls << L"/" << totalUselessCalls;
        if (totalCalls)
            wos << L" ("
                << (double(totalUsefulCalls) * 100) / totalCalls << L"%/"
                << (double(totalUselessCalls) * 100) / totalCalls << L"%)";
        wos << endl;

        wos << L"    Mistakes: " << m_mistakeCount << endl;

        double globalAverageQuality = 0;
        wos << L"    Average quality per depth:";
        for (depth = 0; depth < m_averageQuality.size(); depth++)
        {
            globalAverageQuality +=
                m_averageQuality[depth] * m_usefulCalls[depth];
            wos << L" " << m_averageQuality[depth];
        }
        wos << endl;

        wos << L"    Global average quality: ";
        if (totalUsefulCalls)
            wos << globalAverageQuality / totalUsefulCalls;
        else
            wos << L"N/A";
        wos << endl;

        double globalQualityRangeMin = 1;
        double globalQualityRangeMax = 0;
        wos << L"    Quality range per depth:";
        for (depth = 0; depth < m_qualityRange.size(); depth++)
        {
            if (m_qualityRange[depth].first < globalQualityRangeMin)
                globalQualityRangeMin = m_qualityRange[depth].first;

            if (m_qualityRange[depth].second > globalQualityRangeMax)
                globalQualityRangeMax = m_qualityRange[depth].second;

            wos << L" " << m_qualityRange[depth].first
                << L"-" << m_qualityRange[depth].second;
        }
        wos << endl;

        wos << L"    Global quality range:";
        if (!m_qualityRange.empty())
            wos << L" "
                << globalQualityRangeMin << L"-"
                << globalQualityRangeMax;
    }

    return wos;
}


CSP_NAMESPACE_END(csp);
