// RefutationAnalysis.cc -- The implementation of the class analyzing
// refutations of an insoluble (sub)tree.

/*
 * Copyright (C) 2003-2005 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: RefutationAnalysis.cc,v 1.29 2009/05/06 05:33:52 tudor Exp $

#include <csp.h>
#include "RefutationAnalysis.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(branchings);


#define ILOG(level, message)\
    CSP_LOG(L"csp::branchings::RefutationAnalysis", level, message)


RefutationAnalysis::RefutationAnalysis(Problem& problem) :
    Branching(L"Refutation Analysis", L"RA", problem),
    m_depthUpperBound(problem.uninstantiatedVariables()),
    m_flexibility(problem.uninstantiatedVariables()),
    m_depthLimit(INT_MAX),
    m_iterativeDeepening(true),
    m_lookAheadLevel(2),
    m_depthLimitReached(false),
    m_lowerBoundLookAheadLevel(3),
    m_dynamicUpperBoundThreshold(SIZE_T_MAX),
    m_initialRefutationSizeLowerBound(0),
    m_refutationExtraCostLowerBound(0),
    m_tooManyAssignments(false),
    m_refutationDepth(0),
    m_refutationsFound(0),
    m_refutationsLimit(ULONGLONG_MAX),
    m_refutationSizeGoal(1),
    m_refutationNodesUpperBound(ULONGLONG_MAX),
    m_optimalRefutationCaching(false),
    m_optimalRefutationsCacheLookups(0),
    m_optimalRefutationsCacheHits(0),
    m_optimalRefutationsCacheQuasiHits(0),
    m_progressReportingDepthLimit(1),
    m_optimismPercentage(0),
    m_refutationCallback(0)
{
}


bool
RefutationAnalysis::init()
{
    ILOG(Debug0, L"init()");

    if (m_refutationCallback == 0)
    {
        ILOG(Error,
             L"No refutation callback set!" << endl <<
             L"Refutation analysis branching failed to initialize!");
        return false;
    }

    m_depthLimit = INT_MAX;
    m_depthLimitReached = false;
    m_refutationExtraCostLowerBound = 0;
    m_tooManyAssignments = false;
    m_refutationDepth = 0;
    m_refutationsFound = 0;
    m_refutationVariables.clear();
    m_refutationValues.clear();
    m_refutationMinimumAssignments.clear();

    m_shortestRefutation.init();

    m_optimalRefutationsCacheLookups = 0;
    m_optimalRefutationsCacheHits = 0;
    m_optimalRefutationsCacheQuasiHits = 0;

    m_alternativesLeft.clear();

    // Gathering statistics would not be very useful when looking
    // for optimal refutations, and would only slow us down.
    // We're slow enough as it is. :-( So here we just make sure
    // the statistics flags are properly filtered.
    m_solver->setStatistics(m_solver->statistics().get());

    return true;
}


void
RefutationAnalysis::done()
{
    clearOptimalRefutationsCache();
}


bool
RefutationAnalysis::setStatistics(const BitFlags::Flags flags)
{
    // Only certain statistics are permitted here when looking for
    // optimal refutations (some are actually required): Nodes
    // (required), LastPathSelections (required).
    BitFlags::Flags invalid =
        flags & ~(Solver::Nodes | Solver::LastPathSelections);

    if (invalid)
    {
        ILOG(Warning,
             L"The following statistics are not permitted during"
             L" optimal refutation search: " << invalid);
        return false;
    }

    return true;
}


bool
RefutationAnalysis::setFeatures(const BitFlags::Flags /*flags*/)
{
    if (m_solver->features().any(Solver::AllFeatures))
    {
        ILOG(Warning, L"Can't activate features in optimal refutation search");
        return false;
    }

    return true;
}


ulonglong
RefutationAnalysis::setRefutationsLimit(ulonglong refutationsLimit)
{
    ulonglong previous = m_refutationsLimit;
    m_refutationsLimit = refutationsLimit;
    return previous;
}


ulonglong
RefutationAnalysis::setRefutationSizeGoal(ulonglong refutationSizeGoal)
{
    ulonglong previous = m_refutationSizeGoal;
    m_refutationSizeGoal = refutationSizeGoal;
    return previous;
}


ulonglong
RefutationAnalysis::refutationAssignments() const
{
    ulonglong nodes = 0;
    for (size_t d = 0; d < m_refutationValues.size(); d++)
        nodes += m_refutationValues[d].size();
    return nodes;
}


bool
RefutationAnalysis::refutationSizeGoalAchieved() const
{
    return m_shortestRefutation.m_nodes <= m_refutationSizeGoal;
}


ulonglong
RefutationAnalysis::uncertainAssignments(const markers_type& markers) const
{
    ulonglong nodes = 0;
    int depth = m_solver->depth();
    int limit = depth + int(markers.size());
    for (int d = depth; d < limit; d++)
        nodes += m_refutationValues[d].size() - markers[d - depth];
    int bottom = int(m_refutationValues.size());
    for (int d = limit; d < bottom; d++)
        nodes += m_refutationValues[d].size();
    return nodes;
}


bool
RefutationAnalysis::tooManyAssignments(
    const markers_type& markers,
    size_t extraAssignments) const
{
    int depth = m_solver->depth();
    ulonglong n = uncertainAssignments(markers) + extraAssignments;

    for (int d = depth; d >= 0; d--)
        if (n > m_refutationMinimumAssignments[d])
            return true;

    return false;
}


ulonglong
RefutationAnalysis::refutationSizeLowerBound(int lookAheadLevel)
{
    if (lookAheadLevel == 0)
    {
        // The following condition depends on whether we use iterative
        // deepening or not.  If we do, then obviously we have
        // searched all previous depths without finding smaller
        // refutations, but if we don't, we haven't, so we can't
        // assume that.
        return
            (m_iterativeDeepening ? m_depthLimit : 0) +
            m_refutationExtraCostLowerBound;
    }

    ulonglong m = ULONGLONG_MAX;
    vlist_type unselectableVariables;

    while (true)
    {
        Variable& variable = *selectVariable(
            Solver::ReselectProhibited, unselectableVariables);

        if (&variable == 0)
            break;

        ILOG(Debug0, L"Looking at variable " << variable.id());
        unselectableVariables.push_back(&variable);
        assert(!variable.isInstantiated());

        // FIXME: Why is this necessary here?  Why isn't the
        // variable's domain already sorted at this point?
        if (g_predictable)
            variable.sortDomain();

        Domain& domain = variable.domain();
        assert(!domain.empty());
        Domain copy;
        domain.swap(copy);

        hash_map<const Value*, size_t> costs;

        if (lookAheadLevel >= 2)
            computeMinimumValueCosts(
                variable, copy, costs, lookAheadLevel);

        size_t n = minimumVariableCost(copy, costs, lookAheadLevel);
        ILOG(Debug,
             L"  minimumVariableCost(" << variable.id() << L")=" << n);
        if (n < m)
            m = n;

        domain.swap(copy);
        unselectVariable(variable);
    }

    return m;
}


bool
RefutationAnalysis::partialRefutationIsConsistent() const
{
    return (m_refutationVariables.size() == m_refutationValues.size());
}


unsigned char*
RefutationAnalysis::optimalRefutationCacheKey(int maxDepth) const
{
    ostringstream message;

    // We want the key to contain the variables (and their domains)
    // sorted by id.
    vector<const Variable*> sorted;

    const vlist_type& uninstantiatedVariables =
        m_solver->uninstantiatedVariables();
    vlist_const_iterator vi = uninstantiatedVariables.begin();
    vlist_const_iterator ve = uninstantiatedVariables.end();
    for (; vi != ve; ++vi)
        sorted.push_back(*vi);

    sort(sorted.begin(), sorted.end(), id_less<const Variable*>());

    // Make sure we take the depth limit into account as well,
    // otherwise a refutation of depth 3 would be considered the best
    // (without further search) even when looking for refutations of
    // greater depth.
    message << maxDepth << ":";

    vector<const Variable*>::const_iterator svi = sorted.begin();
    vector<const Variable*>::const_iterator sve = sorted.end();
    for (; svi != sve; ++svi)
    {
        const Variable& variable = **svi;
        message << variable.id() << "[";
        // Sort a copy of the domain.
        Domain domain = variable.domain();
        domain.sort(id_less<const Value*>());
        Domain::const_iterator di = domain.begin();
        Domain::const_iterator de = domain.end();
        for (; di != de; ++di)
        {
            message << (**di).id();
            Domain::const_iterator tmp = di; ++tmp;
            if (tmp != de)
                message << ",";
        }
        vector<const Variable*>::const_iterator tmp = svi; ++tmp;
        message << "]";
        if (tmp != sve)
            message << " ";
    }

    MD5 m(const_cast<unsigned char*>(
              reinterpret_cast<const unsigned char*>(
                  message.str().c_str())));
    return m.rawDigest();
}


void
RefutationAnalysis::clearOptimalRefutationsCache()
{
    while (!m_optimalRefutationsCache.empty())
    {
        OptimalRefutationsCache::iterator i =
            m_optimalRefutationsCache.begin();
        const unsigned char* key = i->first;
        OptimalRefutationData* ord = i->second;
        m_optimalRefutationsCache.erase(i);

        delete[] key;
        delete ord->m_variables;
        delete ord->m_values;
        delete ord;
    }
}


void
RefutationAnalysis::printOptimalRefutationsCacheStatistics()
{
    wostringstream totals;
    totals << L"Refutation analysis cache size/lookups/hits/quasi-hits: "
           << m_optimalRefutationsCache.size() << L"/"
           << m_optimalRefutationsCacheLookups << L"/"
           << m_optimalRefutationsCacheHits << L"/"
           << m_optimalRefutationsCacheQuasiHits;

    wostringstream stats;
    vector<OptimalRefutationData*> sorted;

    OptimalRefutationsCache::iterator i =
        m_optimalRefutationsCache.begin();
    for (; i != m_optimalRefutationsCache.end(); ++i)
        sorted.push_back(i->second);
    sort(sorted.begin(), sorted.end(), OptimalRefutationSizeLessThan());

    vector<OptimalRefutationData*>::iterator j = sorted.begin();
    ulonglong count = 0;
    ulonglong assignments = 0;
    ulonglong hits = 0;
    ulonglong quasiHits = 0;
    bool tty = csp::Log::outputToTTY();
    wstring separator = (tty ? L" " : L"");

    if (!tty)
        stats << L"(";

    for (; j != sorted.end(); ++j, ++count)
    {
        OptimalRefutationData& r = **j;

        if (assignments == 0)
        {
            // First element.
            hits += r.m_hits;
            quasiHits += r.m_quasiHits;
        }
        else
        {
            if (r.m_assignments == assignments)
            {
                hits += r.m_hits;
                quasiHits += r.m_quasiHits;
                continue;
            }
            else
            {
                if (hits)
                {
                    if (tty) stats << L"    ";
                    stats << assignments << L":" << separator
                          << count << L"/" << hits << L"/" << quasiHits;
                    if (tty)
                        stats << endl;
                    else
                        stats << L" ";
                    count = 0;
                }
                hits = r.m_hits;
                quasiHits = r.m_quasiHits;
            }
        }

        assignments = r.m_assignments;
    }

    if (hits)
    {
        if (tty) stats << L"    ";
        stats << assignments << L":" << separator
              << count << L"/" << hits << L"/" << quasiHits;
        if (tty) stats << endl;
    }

    wstring s = stats.str();
    wstring::size_type l = s.size();

    if (tty)
    {
        // Remove the trailing newline, if any.
        if (s[l - 1] == L'\n')
            s.resize(l - 1);
    }
    else
    {
        // Remove the trailing space, if any.
        if (s[l - 1] == L' ')
            s.resize(l - 1);
        s += L")";
    }

    if (l > 2) // L"()"
    {
        if (tty)
        {
            ILOG(Notice, totals.str() << endl << s);
        }
        else
        {
            ILOG(Notice, totals.str() << L" " << s);
        }
    }
    else
    {
        ILOG(Notice, totals.str());
    }
}


ulonglong
RefutationAnalysis::dynamicNodesUpperBound()
{
    // Don't do this for small trees.
    if (size_lt(m_solver->uninstantiatedVariables(),
                m_dynamicUpperBoundThreshold))
        return m_refutationNodesUpperBound;

#if 0
    // FIXME: Here we would have to temporarily replace this branching
    // method with the original one!  Not sure how simple this would be.

    // Compute an upper bound for this problem using the same
    // algorithm as the search for optimal refutations.
    m_solver->m_searching = false;
    m_solver->setFeatures(m_solver->features().get());
    m_solver->setStatistics(m_solver->statistics().get() | Nodes);
    m_solver->m_searching = true;

    propagateAndSearch();
    ulonglong upperBound =
        min(m_solver->totalNodes(), m_refutationNodesUpperBound);
    ILOG(Debug0,
         L"    Adjusting nodes upper bound to min(" <<
         m_solver->totalNodes() << L"," <<
         m_refutationNodesUpperBound << L")=" << upperBound);
    m_solver->clearNodes();

    m_solver->m_searching = false;
    m_solver->setStatistics(m_solver->statistics().get() & ~Nodes);
    m_solver->setFeatures(features().get());
    m_solver->m_searching = true;

    return upperBound;
#endif
    return ULONGLONG_MAX;
}


void
RefutationAnalysis::updatePercentage(
    double completed,
    double total,
    csp::Resources& resources,
    bool print)
{
    wostringstream msg;
    int depth = m_solver->depth();

    vector<double> percentageArray(depth + 1);
    vector<double> remainingArray(depth + 1);

    msg << L"Depth/%/ETC: ";

    resources.record();

    pair<double, double> ct(completed, total);
    m_alternativesLeft[depth] =
        pair<pair<double, double>, Resources*>(ct, &resources);

    timeval tt = resources.totalTime();
    double fraction = 0;
    ulonglong elapsed = 0; // In microseconds.
    for (; depth >= 0; depth--)
    {
        pair<double, double> ct = m_alternativesLeft[depth].first;
        Resources& r = *m_alternativesLeft[depth].second;
        timeval tv = r.totalTime();
        elapsed += tv.tv_sec * ULLN(1000000) + tv.tv_usec;
        double c = ct.first;
        double t = ct.second;
        double unit = 1 / t;
        fraction = (c / t + unit * fraction);
        double totalTime = (fraction > 0) ? elapsed / fraction : 0;
        percentageArray[depth] = fraction * 100;
        remainingArray[depth] = (totalTime - elapsed) / 1000000;

        if (remainingArray[depth] < 0)
            remainingArray[depth] = 0;
    }

    if (print)
    {
        int precision = msg.precision();

        for (depth = 0; depth <= m_solver->depth(); depth++)
        {
            msg << depth << L"/";
            msg << setprecision(3) << fixed /*<< setw(7) << setfill(L'0')*/
                << percentageArray[depth] << L"%/"
                << setprecision(precision);

            // This code is to help us estimate very long execution
            // times, so most of the time we don't care to clutter the
            // output with microsecond-accuracy times.
            double t = remainingArray[depth];
            int days = int(t / (24 * 60 * 60));
            int hours = int(t / (60 * 60) - (days * 24));
            int minutes = int((t / 60) - (days * 24 * 60) - (hours * 60));
            double seconds =
                t - (days * 24 * 60 * 60) - (hours * 60 * 60) - (minutes * 60);

            if (days)
                msg << days << L"d"
                    << setw(2) << setfill(L'0') << hours << L"h"
                    << setw(2) << setfill(L'0') << minutes << L"m"
                    << setw(2) << setfill(L'0') << int(seconds) << L"s";
            else if (hours)
                msg << setw(2) << setfill(L'0') << hours << L"h"
                    << setw(2) << setfill(L'0') << minutes << L"m"
                    << setw(2) << setfill(L'0') << int(seconds) << L"s";
            else if (minutes)
                msg << setw(2) << setfill(L'0') << minutes << L"m"
                    << setw(2) << setfill(L'0') << int(seconds) << L"s";
            else
            {
                msg << setprecision(3) << setw(2)
                    << remainingArray[depth] << L"s"
                    << setprecision(precision);
            }

            if (depth < m_solver->depth())
                msg << L" ";
        }

        ILOG(Notice, msg.str())
    }
}


void
RefutationAnalysis::computeChosenVariables(
    size_t maxVariables,
    vlist_type& chosen)
{
    vlist_type undesirables;
    bool restricted = !m_restrictedRefutationVariables.empty();

    // Preselect, then unselect the variables, so that we can estimate
    // the amount of work to be done.
    for (size_t x = 0; x < maxVariables;)
    {
        Variable& variable = *selectVariable(
            Solver::ReselectProhibited, undesirables);
        if (&variable == 0)
            break;
        undesirables.push_back(&variable);
        if (!restricted ||
            member(m_restrictedRefutationVariables, variable))
        {
            chosen.push_back(&variable);
            x++;
        }
        unselectVariable(variable);
    }
}


void
RefutationAnalysis::branchForRefutationAnalysis()
{
    ILOG(Debug0, L"branchForRefutationAnalysis() begin");

    int depth = m_solver->depth();

    markers_type markersForVariables;
    markers_type markersForValues;
    mark(markersForVariables, m_refutationVariables);
    mark(markersForValues, m_refutationValues);

    if (int(m_refutationVariables.size()) < depth + 1)
        m_refutationVariables.resize(depth + 1);
    if (int(m_refutationValues.size()) < depth + 1)
        m_refutationValues.resize(depth + 1);
    if (int(m_refutationMinimumAssignments.size()) < depth + 1)
        m_refutationMinimumAssignments.resize(depth + 1);

    bool found = false;
    ulonglong contribution = 0;
    m_refutationMinimumAssignments[depth] = m_refutationNodesUpperBound;

    vector<vector<id_t> > bestVariables;
    vector<vector<id_t> > bestValues;

    ulonglong previousUpperBound = m_refutationNodesUpperBound;

    if (m_optimalRefutationCaching &&
        !m_solver->uninstantiatedVariables().empty())
    {
        m_optimalRefutationsCacheLookups++;
        unsigned char* key = optimalRefutationCacheKey(m_depthLimit - depth);
        OptimalRefutationsCache::const_iterator ri =
            m_optimalRefutationsCache.find(key);
        delete[] key;
        ILOG(Debug0,
             L"Looking for key " <<
             L" in cache of size " << m_optimalRefutationsCache.size());

        if (ri != m_optimalRefutationsCache.end())
        {
            OptimalRefutationData& r = *ri->second;

            m_depthLimitReached = false;
            m_tooManyAssignments =
                tooManyAssignments(markersForValues, size_t(r.m_assignments));
            if (m_tooManyAssignments)
            {
                ILOG(Debug0,
                     L"branchForRefutationAnalysis() end " <<
                     L"(in cache, but too big)");
                return;
            }

            r.m_hits++;

            // Don't call restoreBest() directly on *(r.m_*) because
            // it will move the values in m_refutation* and destroy the
            // cache.
#ifndef NDEBUG
            ulonglong before = refutationAssignments();
#endif
            bestVariables = *(r.m_variables);
            bestValues = *(r.m_values);
            restoreBest(m_refutationVariables, bestVariables);
            restoreBest(m_refutationValues, bestValues);
#ifndef NDEBUG
            ulonglong after = refutationAssignments();
            assert(before + r.m_assignments == after);
#endif

            if (depth == 0)
            {
                m_shortestRefutation.m_variables = m_refutationVariables;
                m_shortestRefutation.m_values = m_refutationValues;
                m_shortestRefutation.m_assignments = refutationAssignments();
            }

            m_tooManyAssignments = false;
            m_optimalRefutationsCacheHits++;
            ILOG(Debug0, L"branchForRefutationAnalysis() end (in cache)");
            return;
        }
        else
        {
            int currentDepthLimit = m_depthLimit - depth;

            ILOG(Debug0,
                 L"Not found in cache for depth limit " <<
                 currentDepthLimit);

            // Ok, we couldn't find anything in the cache that has
            // been obtained with the proper depth limit, but maybe we
            // can find something that has been found with a smaller
            // depth limit - the size of such a refutation can be used
            // as an upper bound.

            int depthLimit = currentDepthLimit - 1;
            for (; depthLimit > 0; depthLimit--)
            {
                unsigned char* key = optimalRefutationCacheKey(depthLimit);
                ri = m_optimalRefutationsCache.find(key);
                delete[] key;

                if (ri != m_optimalRefutationsCache.end())
                {
                    OptimalRefutationData& r = *ri->second;
                    if (r.m_assignments < m_refutationNodesUpperBound)
                    {
                        m_refutationNodesUpperBound = r.m_assignments;
                        ILOG(Debug0,
                             L"    Cache quasi-hit for depth limit " <<
                             currentDepthLimit << L" at depth limit " <<
                             depthLimit <<
                             L"; upper bound temporarily decreased from " <<
                             previousUpperBound << L" to " <<
                             r.m_assignments);
                        r.m_quasiHits++;
                        m_optimalRefutationsCacheQuasiHits++;
                    }
                    break;
                }
            }

            if (depthLimit <= 0)
                ILOG(Debug0,
                     L"Not found in cache for any depth limit < " <<
                     currentDepthLimit);
        }
    }

    size_t nSteps = 0;
    size_t nStepsCompleted = 0;
    Resources* resources = 0;
    bool mustReport = (depth <= m_progressReportingDepthLimit);
    size_t lastRecordedStep = SIZE_T_MAX;

    bool restricted = !m_restrictedRefutationVariables.empty();
    size_t size =
        restricted ?
        min(m_restrictedRefutationVariables.size(),
            m_solver->uninstantiatedVariables().size()) :
        m_solver->uninstantiatedVariables().size();
    size_t maxVariables = size_t(size * (100 - m_optimismPercentage) / 100);

    vlist_type chosen;
    computeChosenVariables(maxVariables, chosen);

    if (mustReport)
    {
        // Compute the sum of all the domain sizes of the selectable
        // variables at this depth.
        vlist_type::const_iterator vi = chosen.begin();
        vlist_type::const_iterator vie = chosen.end();
        for (size_t n = 0; vi != vie && n < maxVariables; ++vi, n++)
            nSteps += (**vi).values();

        resources = new Resources;

        int depth = m_solver->depth();
        if (int(m_alternativesLeft.size()) != depth + 1)
            m_alternativesLeft.resize(depth + 1);

        updatePercentage(0, nSteps, *resources);
    }

    assert(!chosen.empty());
    vlist_type::iterator vi = chosen.begin();
    vlist_type::iterator vie = chosen.end();
    for (; vi != vie; ++vi)
    {
        Variable& variable = **vi;
        selectVariable(variable);

        ILOG(Debug0, L"Looking at variable " << variable.id());
        m_depthLimitReached = false;
        assert(!variable.isInstantiated());

        // FIXME: Why is this necessary here?  Why isn't the
        // variable's domain already sorted at this point?
        if (g_predictable)
            variable.sortDomain();

        Domain& domain = variable.domain();
        assert(!domain.empty());
        Domain src, dest;
        domain.swap(src);

        // Compute a lower bound for the minimum cost associated with
        // each value.  If the sum of the costs associated with the
        // values in this variable makes the tree too big, don't even
        // start trying them.  This leads to a very significant
        // performance improvement.
        hash_map<const Value*, size_t> costs;
        if (m_lookAheadLevel >= 2)
            computeMinimumValueCosts(
                variable, src, costs, m_lookAheadLevel);

        bool stopped = m_tooManyAssignments =
            tooManyAssignments(
                markersForValues,
                minimumVariableCost(src, costs, m_lookAheadLevel));

        if (!stopped)
        {
            id_t id = variable.id();
            ILOG(Debug0, L"Trying variable " << id);
            m_refutationVariables[depth].push_back(id);
        }

        // Invariant: dest + domain + src = the original domain.
        while (!stopped && moreWork() && !src.empty())
        {
            Value& value = *selectValue(variable, src);
            id_t id = value.id();
            domain.push_back(&value);
            ILOG(Debug0, L"  Trying value " << id);
            m_refutationValues[depth].push_back(id);

            ulonglong tmp = m_refutationNodesUpperBound;
            m_refutationNodesUpperBound = dynamicNodesUpperBound();
            propagateAndSearch();
            m_refutationNodesUpperBound = tmp;

            if (mustReport)
            {
                updatePercentage(++nStepsCompleted, nSteps, *resources);
                lastRecordedStep = nStepsCompleted;
            }

            assert(domain.front() == &value);
            unselectValue(dest, &value);
            domain.erase(domain.begin());

            stopped =
                m_depthLimitReached ||
                (m_refutationsFound >= m_refutationsLimit) ||
                refutationSizeGoalAchieved() ||
                m_solver->solutions() ||
                m_solver->timeLimitExceeded() ||
                m_tooManyAssignments;

            if (!stopped)
                stopped = m_tooManyAssignments =
                    tooManyAssignments(
                        markersForValues,
                        minimumVariableCost(src, costs, m_lookAheadLevel));
        }

        if (mustReport)
        {
            size_t extra = src.size();
            nStepsCompleted += extra;
            updatePercentage(nStepsCompleted, nSteps, *resources, extra > 0);
            if (extra > 0)
                lastRecordedStep = nStepsCompleted;
        }

        domain.swap(dest);
        domain.splice(domain.end(), src);
        unselectVariable(variable);

        if (stopped)
        {
            ILOG(Debug0,
                 L"Refutation analysis stopped for variable id=" <<
                 variable.id() <<
                 L"; depth=" <<
                 (m_depthLimitReached ? L"exceeded" : L"ok") <<
                 L", size=" <<
                 (m_tooManyAssignments ? L"exceeded" : L"ok") <<
                 L", refutations_limit=" <<
                 ((m_refutationsFound >= m_refutationsLimit) ?
                  L"exceeded" : L"ok") <<
                 L", time=" <<
                 (m_solver->timeLimitExceeded() ? L"exceeded" : L"ok") <<
                 L", size_goal=" <<
                 (refutationSizeGoalAchieved() ? L"achieved" : L"ok"));
            undo(markersForVariables, m_refutationVariables);
            undo(markersForValues, m_refutationValues);

            if (m_solver->solutions() ||
                m_solver->timeLimitExceeded() ||
                (m_refutationsFound >= m_refutationsLimit) ||
                refutationSizeGoalAchieved())
                break;
        }
        else
        {
            // We found a way to prove this (sub)tree insoluble.
            // However, this may not be the best solution (in terms of
            // number of nodes), so we have to continue looking.
            assert(uncertainAssignments(markersForValues) <=
                   m_refutationMinimumAssignments[depth]);
            m_refutationMinimumAssignments[depth] =
                uncertainAssignments(markersForValues);

            if (depth == 0)
            {
                ulonglong assignments = refutationAssignments();
                ILOG(Debug0,
                     L"  Checking refutation candidate made of " <<
                     assignments << L" assignment(s)");

                assert(!m_solver->timeLimitExceeded());
                assert(partialRefutationIsConsistent());

                assert(m_refutationCallback);
                m_solver->resources().stop();
                bool countResources = false;
                bool good = m_refutationCallback(*m_solver, countResources);
                m_solver->resources().resume(countResources);

                if (good)
                {
                    m_refutationsFound++;

                    // We really found a better (shorter) refutation.
                    // Some parameters of the best refutation are
                    // filled in by the callback.  The other ones are
                    // set here.
                    m_shortestRefutation.m_variables = m_refutationVariables;
                    m_shortestRefutation.m_values = m_refutationValues;
                    m_shortestRefutation.m_assignments = assignments;

                    // FIXME: The computation of `contribution' can be
                    // optimized!
                    contribution = refutationAssignments();
                    saveBest(
                        markersForVariables,
                        m_refutationVariables,
                        bestVariables);
                    saveBest(
                        markersForValues,
                        m_refutationValues,
                        bestValues);
                    contribution -= refutationAssignments();
                    found = true;

                    if (m_optimalRefutationCaching)
                        printOptimalRefutationsCacheStatistics();

                    if (m_shortestRefutation.m_nodes ==
                        refutationSizeLowerBound(0))
                        break;
                }
                else
                {
                    // Note here that a refutation may be better in
                    // terms of assignments, but if it is not better
                    // in terms of number of nodes, we will discard
                    // it.  That is because we want to measure against
                    // the initial refutation, for which the only
                    // measure available is the number of nodes.
                    ILOG(Debug0, L"  Sorry baby, rejected (too many nodes)");
                    undo(markersForVariables, m_refutationVariables);
                    undo(markersForValues, m_refutationValues);
                }
            }
            else
            {
                ILOG(Debug0, L"Best at this depth");
                // FIXME: The computation of `contribution' can be
                // optimized!!!
                contribution = refutationAssignments();
                saveBest(
                    markersForVariables,
                    m_refutationVariables,
                    bestVariables);
                saveBest(
                    markersForValues,
                    m_refutationValues,
                    bestValues);
                contribution -= refutationAssignments();
                found = true;
            }
        }
    }

    if (mustReport)
    {
        if (lastRecordedStep != nSteps)
            updatePercentage(nStepsCompleted, nSteps, *resources);
    }

    delete resources;
    m_refutationNodesUpperBound = previousUpperBound;

    if (found)
    {
        if (m_optimalRefutationCaching)
        {
            // Save the optimal refutation in the hash.
            unsigned char* key =
                optimalRefutationCacheKey(m_depthLimit - depth);
            OptimalRefutationData* optimalRefutationData =
                new OptimalRefutationData(
                    new vector<vector<id_t> >(bestVariables),
                    new vector<vector<id_t> >(bestValues),
                    contribution,
                    m_depthLimit,
                    m_solver->uninstantiatedVariables().size());
            m_optimalRefutationsCache.insert(
                pair<const unsigned char*, OptimalRefutationData*>(
                    key, optimalRefutationData));
            ILOG(Debug0, L"Inserted key into cache");
        }

        // Reinstate the optimal refutation.
        restoreBest(m_refutationVariables, bestVariables);
        restoreBest(m_refutationValues, bestValues);
        m_depthLimitReached = false;
        m_tooManyAssignments = false;
    }

    ILOG(Debug0, L"branchForRefutationAnalysis() end");
}


void
RefutationAnalysis::recordRefutationParameters(
    const ulonglong ccks,
    const ulonglong nodes,
    const Resources& resources,
    const int height)
{
    m_shortestRefutation.m_ccks = ccks;
    m_shortestRefutation.m_nodes = nodes;
    m_shortestRefutation.m_resources = resources;
    m_shortestRefutation.m_height = height;
}


void
RefutationAnalysis::currentRefutation(
    vector<vector<id_t> >& variables,
    vector<vector<id_t> >& values)
{
    variables = m_refutationVariables;
    values = m_refutationValues;
}


bool
RefutationAnalysis::shortestRefutation(Refutation& refutation) const
{
    if (m_shortestRefutation.m_variables.empty())
        return false;

    refutation = m_shortestRefutation;
    return true;
}


void
RefutationAnalysis::setRefutationHeightUpperBound(
    int heightUpperBound, int flexibility)
{
    m_depthUpperBound =
        max(0, min(heightUpperBound, int(m_problem.uninstantiatedVariables())));

    if (flexibility >= 0)
        m_flexibility = flexibility;

    if (m_restrictedRefutationVariables.empty())
        return;

    // Don't search (in the iterative deepening loop) at depths
    // greater than the number of variables we want to restrict the
    // search to (the search for optimal refutations, that is).
    size_t x = m_restrictedRefutationVariables.size();
    if (int(x) < m_depthUpperBound)
        m_depthUpperBound = x;
}


void
RefutationAnalysis::setRestrictedRefutationVariables(
    const vlist_type& restrictedRefutationVariables)
{
    // Make sure there are no duplicates by filtering through a hash.
    vhash_type unique;
    copy(restrictedRefutationVariables.begin(),
         restrictedRefutationVariables.end(),
         inserter(unique, unique.begin()));
    copy(unique.begin(), unique.end(),
         back_inserter(m_restrictedRefutationVariables));

    if (g_predictable)
        m_restrictedRefutationVariables.sort(
            id_less<const Variable*>());

    if (m_restrictedRefutationVariables.empty())
        return;

    // Reduce the maximum depth limit appropriately.
    size_t x = m_restrictedRefutationVariables.size();
    if (int(x) < m_depthUpperBound)
        m_depthUpperBound = x;
}


void
RefutationAnalysis::mark(markers_type& markers, vector<vector<id_t> >& data)
{
    int depth = m_solver->depth();
    int limit = min(m_depthLimit + 1, int(data.size()));

    markers.resize(limit - depth);

    for (int d = depth; d < limit; d++)
        markers[d - depth] = data[d].size();
}


void
RefutationAnalysis::undo(const markers_type& markers, vector<vector<id_t> >& data)
{
    int depth = m_solver->depth();
    int limit = depth + int(markers.size());
    int bottom = int(data.size());

    assert(limit <= bottom);

    for (int d = depth; d < limit; d++)
        data[d].resize(markers[d - depth]);

    for (int d = limit; d < bottom; d++)
        data[d].clear();
}


void
RefutationAnalysis::saveBest(
    const markers_type& markers,
    vector<vector<id_t> >& data,
    vector<vector<id_t> >& best)
{
    int depth = m_solver->depth();
    int limit = depth + int(markers.size());
    int bottom = int(data.size());

    best.clear();
    best.resize(bottom - depth);

    assert(limit <= bottom);

    for (int d = depth; d < limit; d++)
    {
        size_t m = markers[d - depth];
        size_t n = data[d].size() - m;
        assert(size_t(d - depth) < best.size());
        best[d - depth].resize(n);
        memcpy(&best[d - depth][0], &data[d][m], sizeof(id_t) * n);
        data[d].resize(m);
    }

    for (int d = limit; d < bottom; d++)
    {
        best[d - depth] = data[d];
        data[d].clear();
    }
}


void
RefutationAnalysis::restoreBest(
    vector<vector<id_t> >& data,
    vector<vector<id_t> >& best)
{
    int depth = m_solver->depth();
    int limit = depth + int(best.size());

#if 0
    ILOG(Debug,
         L"depth=" << depth <<
         L" data.size()=" << data.size() <<
         L" best.size()=" << best.size() <<
         L" limit=" << limit);
    for (size_t i = 0; i < best.size(); i++)
        for (size_t j = 0; j < best[i].size(); j++)
            ILOG(Debug, L"b[" << i << L"][" << j << L"]=" << best[i][j]);
#endif

    if (int(data.size()) < limit)
        data.resize(limit);

    for (int d = depth; d < limit; d++)
    {
        size_t m = data[d].size();
        size_t n = best[d - depth].size();
        data[d].resize(m + n);
        memcpy(&data[d][m], &best[d - depth][0], sizeof(id_t) * n);
        best[d - depth].clear();
    }

    best.clear();
}


void
RefutationAnalysis::computeMinimumValueCosts(
    Variable& variable,
    Domain& copy,
    hash_map<const Value*, size_t>& costs,
    int level,
    bool minimum)
{
    Domain& domain = variable.domain();
    assert(domain.empty());
    domain.swap(copy);
    assert(!g_predictable || isSortedById(domain));
    m_solver->branching(variable, costs, level, minimum);
    domain.swap(copy);
}


size_t
RefutationAnalysis::minimumVariableCost(
    Domain& domain,
    hash_map<const Value*, size_t>& costs,
    int lookAheadLevel) const
{
    size_t cost = 0;

    switch (lookAheadLevel)
    {
        case 0:
            cost = 0;
            break;

        case 1:
            cost = domain.size();
            break;

        default:
            Domain::iterator di = domain.begin();
            Domain::iterator die = domain.end();
            for (; di != die; ++di)
            {
                Value& value = **di;
                hash_map<const Value*, size_t>::const_iterator hi =
                    costs.find(&value);
                assert(hi != costs.end());
                cost += hi->second;
            }
            break;
    }

    return cost;
}


void
RefutationAnalysis::branch()
{
    // FIXME: We may have to actually sort the domains here, rather
    // than just assert they are sorted, in case a branching method
    // calls `search()' directly from `branch()'.
#ifndef NDEBUG
    if (g_predictable)
        assertDomainsAreSorted();
#endif // NDEBUG

    bool restricted = !m_restrictedRefutationVariables.empty();
    int depth = m_solver->depth();

    if (depth >= m_depthLimit)
    {
        //ILOG(Warning, L"Depth limit reached!");
        m_depthLimitReached = true;
        return;
    }
    else if (depth > 0)
    {
        branchForRefutationAnalysis();
    }
    else // depth == 0.
    {
        size_t nVariables = m_problem.uninstantiatedVariables();
        int endDepthLimit = min(int(nVariables), m_depthUpperBound);
        m_depthLimit = m_iterativeDeepening ? 1 : endDepthLimit;
        int maximumDepthLimit, previousMaximumDepthLimit;

        if (m_refutationNodesUpperBound > m_refutationExtraCostLowerBound)
            endDepthLimit =
                int(min(static_cast<ulonglong>(endDepthLimit),
                        m_refutationNodesUpperBound -
                        m_refutationExtraCostLowerBound));
        else
            endDepthLimit =
                int(min(static_cast<ulonglong>(endDepthLimit),
                        m_refutationNodesUpperBound - 1));

        maximumDepthLimit = endDepthLimit;

        ulonglong previousRefutationNodesUpperBound =
            m_refutationNodesUpperBound;

        m_initialRefutationSizeLowerBound =
            refutationSizeLowerBound(m_lowerBoundLookAheadLevel);
        m_refutationExtraCostLowerBound =
            (m_initialRefutationSizeLowerBound >
             m_lowerBoundLookAheadLevel) ?
            (m_initialRefutationSizeLowerBound -
             m_lowerBoundLookAheadLevel) :
            0;

        ILOG(Notice,
             L"Searching for a refutation size lower bound " <<
             L"with at most " << m_lowerBoundLookAheadLevel <<
             L" level(s) of look-ahead (may take a while)...");
        ILOG(Notice,
             L"Refutation size lower bound when looking ahead at most " <<
             m_lowerBoundLookAheadLevel <<
             L" level(s) is " <<
             m_initialRefutationSizeLowerBound <<
             L" (extra cost is " <<
             m_refutationExtraCostLowerBound << L")");
        ILOG(Notice,
             L"Refutation size upper bound set to " <<
             m_refutationNodesUpperBound);
        ILOG(Notice,
             L"Maximum depth limit set to " <<
             maximumDepthLimit);

        for (; m_depthLimit <= endDepthLimit; m_depthLimit++)
        {
            assert(!m_depthLimitReached);
            assert(!m_tooManyAssignments);

            previousMaximumDepthLimit = maximumDepthLimit;
            maximumDepthLimit =
                int(min(static_cast<ulonglong>(maximumDepthLimit),
                        m_shortestRefutation.m_assignments -
                        m_refutationExtraCostLowerBound));
            if (maximumDepthLimit < previousMaximumDepthLimit)
                ILOG(Notice,
                     L"Maximum depth limit set to " << maximumDepthLimit <<
                     L" (shorter refutation discovered)");
            if (m_refutationNodesUpperBound <
                previousRefutationNodesUpperBound)
            {
                ILOG(Notice,
                     L"Refutation size upper bound set to " <<
                     m_refutationNodesUpperBound);
                previousRefutationNodesUpperBound =
                    m_refutationNodesUpperBound;
            }

            // Stop if we already found a refutation whose size is
            // smaller than the current depth limit.
            if (m_shortestRefutation.m_assignments -
                m_refutationExtraCostLowerBound <
                static_cast<ulonglong>(m_depthLimit))
            {
                ILOG(Notice,
                     L"Stopped: depth limit (" << m_depthLimit <<
                     L") > shortest refutation assignments (" <<
                     m_shortestRefutation.m_assignments <<
                     L") - extra cost (" <<
                     m_refutationExtraCostLowerBound << L")");
                if (!restricted)
                    m_shortestRefutation.m_isOptimal = true;
                break;
            }

            previousMaximumDepthLimit = maximumDepthLimit;
            maximumDepthLimit =
                int(min(static_cast<ulonglong>(maximumDepthLimit),
                        m_refutationNodesUpperBound -
                        m_refutationExtraCostLowerBound));
            if (maximumDepthLimit < previousMaximumDepthLimit)
                ILOG(Notice,
                     L"Maximum depth limit set to " << maximumDepthLimit <<
                     L" (new upper bound on # of nodes)");

            // Stop if the upper bound on the number of nodes is
            // smaller than the current depth limit.
            if (m_refutationNodesUpperBound -
                m_refutationExtraCostLowerBound <
                static_cast<ulonglong>(m_depthLimit))
            {
                ILOG(Notice,
                     L"Stopped: depth limit (" << m_depthLimit <<
                     L") > upper bound on # of nodes (" <<
                     m_refutationNodesUpperBound <<
                     L") - extra cost (" <<
                     m_refutationExtraCostLowerBound << L")");
                break;
            }

            ILOG(Notice, L"Setting depth limit to " << m_depthLimit);

            // NOTE: We shouldn't do this if we ever decide to
            // store a "vector of optimal refutations".
            m_refutationVariables.clear();
            m_refutationValues.clear();

            // Make sure these don't get reallocated, so that our
            // markers remain valid throughout
            // branchForRefutationAnalysis().
            m_refutationVariables.reserve(m_depthLimit + 1);
            m_refutationValues.reserve(m_depthLimit + 1);

            branchForRefutationAnalysis();

            if (m_optimalRefutationCaching)
                printOptimalRefutationsCacheStatistics();

            if (m_solver->timeLimitExceeded())
            {
                ILOG(Notice,
                     L"Stopped: optimal refutation search timed out" <<
                     (m_refutationsFound > 0 ?
                      L"" : L" (no improvement)") << L"!");
                // Clean up the incomplete refutation that may
                // have been left laying around.
                m_refutationVariables.clear();
                m_refutationValues.clear();
                break;
            }

            if (m_solver->solutions())
            {
                ILOG(Error, L"Stopped: unexpected solution found!");
                assert(m_shortestRefutation.m_variables.empty());
                assert(0);
                abort();
            }

            // Stop if we found the required number of "better" refutations.
            if (m_refutationsFound >= m_refutationsLimit)
            {
                ILOG(Notice,
                     L"Stopped: refutations limit reached (" <<
                     m_refutationsFound << L")");
                break;
            }

            // Stop if we found the refutation size goal has been achieved.
            if (refutationSizeGoalAchieved())
            {
                ILOG(Notice,
                     L"Stopped: refutation size goal achieved (" <<
                     refutationAssignments() << L")");
                break;
            }

            if (m_shortestRefutation.m_nodes == refutationSizeLowerBound(0))
            {
                ILOG(Notice,
                     L"Stopped: refutation size lower bound reached (" <<
                     refutationSizeLowerBound(0) << L")");
                if (!restricted)
                    m_shortestRefutation.m_isOptimal = true;
                break;
            }

            if (m_iterativeDeepening &&
                !m_shortestRefutation.m_variables.empty())
            {
                int aggressiveDepthLimit =
                    m_shortestRefutation.m_height + m_flexibility;
                if (m_depthLimit >= aggressiveDepthLimit)
                {
                    ILOG(Notice,
                         L"Stopped: aggressive depth limit reached (" <<
                         aggressiveDepthLimit << L")");
                    break;
                }
            }

            m_depthLimitReached = false;
            m_tooManyAssignments = false;
        }

        m_shortestRefutation.m_lowerBound = refutationSizeLowerBound(0);

        if (m_depthLimit > endDepthLimit)
        {
            ILOG(Notice,
                 L"Stopped: depth limit (" << endDepthLimit << L") reached");
            if (m_depthLimit > int(nVariables))
                if (!restricted)
                    m_shortestRefutation.m_isOptimal = true;
            // FIXME: Write an explanation for this!
            if (m_shortestRefutation.m_lowerBound > 0)
                m_shortestRefutation.m_lowerBound--;
        }
    }

    if (g_predictable)
        sortDomains(m_solver->uninstantiatedVariables());
}


CSP_NAMESPACE_END(branchings);
CSP_NAMESPACE_END(csp);
