// Random.cc -- The Random problem generator.

/*
 * Copyright (C) 1997-1999,2003-2005 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Random.cc,v 1.126 2006/05/08 01:45:10 tudor Exp $

// Always first header, it may be precompiled.
#include <mycsp.h>

#include <stdexcept>
#include "Conversions.h"
#include "Random.h"
#include "Checksum.h"


#define ILOG(level, message) CSP_LOG(L"Random", level, message)


CSP_NAMESPACE_BEGIN(Random);


Variable::Variable(
    const Problem& problem,
    const int min,
    const int max) :
    Int(problem),
    m_minWeight(1),
    m_maxWeight(0),
    m_isBackdoor(false),
    m_isBackdoorKey(false),
    m_isBranching(false)
{
    assert(min < max);

    for (int i = min; i <= max; i++)
    {
        Value& value =
            *new Value(
                i, problem.randomSequence().next(INT_MAX) / double(INT_MAX));
        double weight = value.weight();
        assert(0 <= weight && weight <= 1);

        add(value);

        if (weight < m_minWeight) m_minWeight = weight;
        if (weight > m_maxWeight) m_maxWeight = weight;
    }

    assert(m_minWeight <= m_maxWeight);
    assert(0 <= m_minWeight && m_minWeight <= 1);
    assert(0 <= m_maxWeight && m_maxWeight <= 1);
}


Constraint::Constraint(Problem& problem) :
    csp::Constraint(),
    m_problem(problem),
    m_minWeight(0),
    m_maxWeight(1),
    m_weights(0)
{
    if (problem.weightSearch())
        m_weights = new hash_map<int, double>;
}


Constraint::Constraint(Problem& problem, const Constraint& constraint) :
    csp::Constraint(),
    m_problem(problem),
    m_minWeight(constraint.m_minWeight),
    m_maxWeight(constraint.m_maxWeight),
    m_weights(0)
{
    setId(constraint.id());
    m_pairs = constraint.m_pairs;

    if (problem.weightSearch())
    {
        m_weights = new hash_map<int, double>;
        m_weights = constraint.m_weights;
    }
}


bool
Constraint::isFlawless() const
{
    // Not very efficient, but we're supposed to use this for
    // debugging purposes only.  It's also not really checking that
    // the constraint is flawless, but rather that each value has a
    // support.
    size_t domainSize = (**beginVariables()).domain().size();
    vector<int> row(domainSize, 0);
    vector<int> column(domainSize, 0);

    for (size_t i = 0; i < domainSize; i++)
        for (size_t j = 0; j < domainSize; j++)
        {
            int bit = m_pairs.bit(i, j) ? 1 : 0;
            row[i] += bit;
            column[j] += bit;
        }

    for (size_t i = 0; i < domainSize; i++)
        if (row[i] == 0)
            return false;

    for (size_t j = 0; j < domainSize; j++)
        if (column[j] == 0)
            return false;

    return true;
}


ulonglong
Constraint::allowedTuples() const
{
    variable_iterator vi = beginVariables();
    size_t domainSize = (**vi).domain().size();

    ulonglong total = 0;

    for (size_t i = 0; i < domainSize; i++)
        for (size_t j = 0; j < domainSize; j++)
            total += m_pairs.bit(i, j) ? 1 : 0;

    return total;
}


void
Constraint::buildAllPairs(vector<Pair>& all)
{
    variable_iterator vi = beginVariables();
    Domain& domain0 = (**vi++).domain();
    Domain& domain1 = (**vi).domain();

    // Create a vector with all the possible combinations of values.
    all.reserve(domain0.size() * domain1.size());

    Domain::const_iterator m = domain0.begin();
    Domain::const_iterator me = domain0.end();
    Domain::const_iterator nb = domain1.begin();
    Domain::const_iterator ne = domain1.end();
    for (; m != me; ++m)
        for (Domain::const_iterator n = nb; n != ne; ++n)
        {
            Pair pair = { static_cast<Value*>(*m), static_cast<Value*>(*n) };
            all.push_back(pair);
        }
}


void
Constraint::buildAllPairs(vector<Pair>& goods, vector<Pair>& rest)
{
    variable_iterator vi = beginVariables();
    Domain& domain0 = (**vi++).domain();
    Domain& domain1 = (**vi).domain();
    size_t domainSize0 = domain0.size();
    size_t domainSize1 = domain1.size();
    assert(domainSize0 == domainSize1);

    // Create a vector with all the possible combinations of values.
    goods.reserve(domainSize0);
    rest.reserve(domainSize0 * domainSize1 - domainSize0);

    Domain::const_iterator m = domain0.begin();
    Domain::const_iterator me = domain0.end();
    Domain::const_iterator nb = domain1.begin();
    Domain::const_iterator ne = domain1.end();
    for (; m != me; ++m)
    {
        Value* support = 0;
        for (Domain::const_iterator n = nb; n != ne; ++n)
        {
            Pair pair = { static_cast<Value*>(*m), static_cast<Value*>(*n) };

            if (!support &&
                (m_problem.randomSequence().next(domainSize1) == 0))
            {
                goods.push_back(pair);
                support = static_cast<Value*>(*n);
            }
            else
                rest.push_back(pair);
        }
        // Random numbers are what they are.  Use the last value as
        // support if no random support was selected.
        if (!support)
        {
            goods.push_back(rest.back());
            rest.pop_back();
        }
    }

    assert(goods.size() == domainSize0);
    assert(rest.size() == domainSize0 * domainSize1 - domainSize0);
}


void
Constraint::buildWeights(int value0, int value1, size_t domainSize)
{
    double weight = m_problem.randomSequence().next(65536) / double(65536);
    std::pair<int, double> p(value0 * domainSize + value1, weight);
    m_weights->insert(p);

    if (weight < m_minWeight)
        m_minWeight = weight;

    if (weight > m_maxWeight)
        m_maxWeight = weight;
}


size_t
Constraint::buildPairsUnconditionally(
    vector<Pair>& source,
    size_t n,
    size_t domainSize)
{
    bool weightSearch = m_problem.weightSearch();

    for (size_t i = 0; i < n; i++)
    {
        // The set of `goods' have been randomly picked, so there's no
        // point in picking them at random when goods.size() < nPairs.
        Pair& p = source[i];
        int value0 = *p.value0;
        int value1 = *p.value1;
        m_pairs.setBit(value0, value1, true);

        if (weightSearch)
            buildWeights(value0, value1, domainSize);
    }

    return n;
}


void
Constraint::addPair(int value0, int value1)
{
    m_pairs.setBit(value0, value1, true);
}


size_t
Constraint::buildFixedNumberOfPairs(
    vector<Pair>& source,
    size_t n,
    size_t domainSize)
{
    bool weightSearch = m_problem.weightSearch();

    for (size_t i = 0; i < n; i++)
    {
        int randomIndex = m_problem.randomSequence().next(source.size());
        Pair& p = source[randomIndex];
        int value0 = *p.value0;
        int value1 = *p.value1;
        m_pairs.setBit(value0, value1, true);
        p = source.back();
        source.pop_back();

        if (weightSearch)
            buildWeights(value0, value1, domainSize);
    }

    return n;
}


void
Constraint::buildEmpty()
{
    assert(variables() >= 2);

    variable_iterator vi = beginVariables();
    Domain& domain0 = (**vi++).domain();
    Domain& domain1 = (**vi).domain();
    size_t domainSize0 = domain0.size();
    size_t domainSize1 = domain1.size();

    assert(domainSize0 == domainSize1);
    m_pairs.resize(domainSize0, domainSize1);
    m_pairs.fill(false);
    m_minWeight = 1;
    m_maxWeight = 0;
}


void
Constraint::build(double probability, size_t nPairs, bool flawed)
{
    if (probability <= 0.00000001)
        throw out_of_range(
            string(__FUNCTION__) +
            "(): no pairs");

    vector<Pair> goods;
    vector<Pair> most;

    if (flawed)
        buildAllPairs(most);
    else
        buildAllPairs(goods, most);

    // Select `nPairs' random pairs.
    variable_iterator vi = beginVariables();
    Domain& domain0 = (**vi++).domain();
    Domain& domain1 = (**vi).domain();
    size_t domainSize0 = domain0.size();
    size_t domainSize1 = domain1.size();

    assert(domainSize0 == domainSize1);
    m_pairs.resize(domainSize0, domainSize1);
    m_pairs.fill(false);
    m_minWeight = 1;
    m_maxWeight = 0;

    bool weightSearch = m_problem.weightSearch();
    size_t pairs = 0;

    if (!flawed)
    {
        // The set of `goods' have been randomly picked, so there's no
        // point in picking them at random when goods.size() < nPairs.
        pairs = buildPairsUnconditionally(
            goods, min(nPairs, goods.size()), domainSize0);

        // We decrease the probability (i.e. increase the tightness)
        // accordingly, to compensate for the fact that we already
        // included the `goods'.
        double t = 1 - probability;
        t = domainSize0 * t / (domainSize0 - 1);
        probability = 1 - t;
    }

    vector<Pair> skipped;
    for (size_t i = 0, n = most.size(); i < n; i++)
    {
        if (m_problem.randomSequence().next(n) >= probability * n)
        {
            skipped.push_back(most[i]);
            continue;
        }

        Pair& p = most[i];
        int value0 = *p.value0;
        int value1 = *p.value1;
        m_pairs.setBit(value0, value1, true);
        pairs++;

        if (weightSearch)
            buildWeights(value0, value1, domainSize0);
    }

    // To make sure the model is indeed flawless, we need to
    // prevent constraints from having less than half the number
    // of possible valid pairs selected.  To somewhat match that
    // with the probability, we're only going to do it when the
    // probability is less than 0.5.
    if (!flawed && probability >= 0.5)
    {
        size_t minPairs = (domainSize0 * domainSize1) / 2;
        if (pairs < minPairs)
            buildFixedNumberOfPairs(skipped, minPairs - pairs, domainSize0);
    }

    assert(flawed || (probability < 0.5) || isFlawless());
}


void
Constraint::build(size_t nPairs, bool flawed)
{
    if (nPairs == 0)
        throw out_of_range(
            string(__FUNCTION__) +
            "(): no pairs");

    vector<Pair> goods;
    vector<Pair> most;

    if (flawed)
        buildAllPairs(most);
    else
        buildAllPairs(goods, most);

    // Select `nPairs' random pairs.
    variable_iterator vi = beginVariables();
    Domain& domain0 = (**vi++).domain();
    Domain& domain1 = (**vi).domain();
    size_t domainSize0 = domain0.size();
    size_t domainSize1 = domain1.size();

    assert(domainSize0 == domainSize1);
    m_pairs.resize(domainSize0, domainSize1);
    m_pairs.fill(false);
    m_minWeight = 1;
    m_maxWeight = 0;

    // The set of `goods' have been randomly picked, so there's no
    // point in picking them at random when goods.size() < nPairs.
    size_t i = buildPairsUnconditionally(
        goods, min(nPairs, goods.size()), domainSize0);
    buildFixedNumberOfPairs(most, nPairs - i, domainSize0);

    assert(flawed || (nPairs < domainSize0 * domainSize0) || isFlawless());
}


void
Constraint::buildWrapper(
    const wstring& model,
    size_t nPairs,
    double probability,
    bool flawed)
{
    if (model == L"A" || model == L"D")
        build(probability, nPairs, flawed);
    else if (model == L"B" || model == L"C")
        build(nPairs, flawed);
    else
    {
        ILOG(Error, L"Invalid random problem generator model: `" <<
             model << L"'");
        abort();
    }
}


bool
Constraint::check() const
{
    /* It is not mandatory that the variables are initialized, but if
       the branchings, filters, and heuristics are fine, then the
       domains should contain just one value.  */
    variable_iterator vi = beginVariables();
    const Value& value0 = static_cast<const Variable&>(**vi++).value();
    const Value& value1 = static_cast<const Variable&>(**vi).value();

    return m_pairs.bit(value0, value1);
}


double
Constraint::weight() const
{
    // FIXME: This only works for binary constraints!
    variable_iterator vi = beginVariables();
    const Value& value0 = static_cast<const Variable&>(**vi++).value();
    const Value& value1 = static_cast<const Variable&>(**vi).value();

    assert(m_pairs.x() == m_pairs.y());
    hash_map<int, double>::const_iterator pos =
        m_weights->find(value0 * m_pairs.x() + value1);
    if (pos != m_weights->end())
        return pos->second;

    ILOG(Error, L"Can't find weight");
    abort();
    return 0;
}


double
Constraint::weight(const Variable& variable, const Value& value) const
{
    // FIXME: This only works for binary constraints!
    variable_iterator vi = beginVariables();
    const Variable& var0 = static_cast<const Variable&>(**vi++);
    const Variable& var1 = static_cast<const Variable&>(**vi);
    assert(variable.id() == var0.id() || variable.id() == var1.id());

    const Value& value0 = (variable.id() == var0.id()) ? value : var0.value();
    const Value& value1 = (variable.id() == var1.id()) ? value : var1.value();

    assert(m_pairs.x() == m_pairs.y());
    hash_map<int, double>::const_iterator pos =
        m_weights->find(value0 * m_pairs.x() + value1);
    if (pos != m_weights->end())
        return pos->second;

    ILOG(Error, L"Can't find weight");
    abort();
    return 0;
}


void
Problem::createCompleteConstraintSet(vector<Pair>& all)
{
    size_t nVariables = variables();

    /* Create the [remaining] constraints.  Add each constraint to the
       list of constraints in the variables involved.  This is
       controlled by the density specification.  Note that by
       substracting the number of existing constraints here we account
       for the case where we use the non-standard definition of
       constraint density that creates an initial chunk of n-1
       constraints to make sure the graph is connected.  */
    all.reserve((nVariables * (nVariables - 1) / 2) - constraints());

    variable_iterator i = beginVariables();
    variable_iterator e = endVariables();
    variable_iterator j;

    if (m_nonStandardDensity)
    {
        // Remember that we already created n-1 constraints, 0 to n-1,
        // with constraint i connecting variable i with variable i+1.
        if (nVariables > 2)
            for (size_t n = nVariables - 2; n; ++i, n--)
                for (j = i, j++, j++; j != e; ++j)
                {
                    Pair pair =
                        {
                            static_cast<Variable*>(*i),
                            static_cast<Variable*>(*j)
                        };
                    all.push_back(pair);
                }
    }
    else
    {
        for (size_t n = nVariables - 1; n; ++i, n--)
            for (j = i, j++; j != e; ++j)
            {
                Pair pair =
                    {
                        static_cast<Variable*>(*i),
                        static_cast<Variable*>(*j)
                    };
                all.push_back(pair);
            }
    }

    assert(constraints() + all.size() ==
           ((nVariables * (nVariables - 1)) / 2));
}


void
Problem::createConstraints(double probability, size_t nPairs)
{
    vector<Pair> all;
    createCompleteConstraintSet(all);

    for (size_t i = 0, n = all.size(); i < n; i++)
    {
        int randomIndex = randomSequence().next(n);
        if (randomIndex >= (probability * n))
            continue;

        Pair& p = all[i];
        Variable& variable0 = *p.variable0;
        Variable& variable1 = *p.variable1;
        Constraint& c = *new Constraint(*this);
        add(c);
        c.add(variable0);
        c.add(variable1);
        variable0.add(c);
        variable1.add(c);
        c.buildWrapper(m_model, nPairs, 1 - m_tightness, m_flawed);
        c.close();
    }
}


void
Problem::createConstraints(size_t nConstraints, size_t nPairs)
{
    vector<Pair> all;
    createCompleteConstraintSet(all);

    for (size_t n = constraints(); n < nConstraints; n++)
    {
        int randomIndex = randomSequence().next(all.size());
        Pair& p = all[randomIndex];
        Variable& variable0 = *p.variable0;
        Variable& variable1 = *p.variable1;
        Constraint& c = *new Constraint(*this);
        add(c);
        c.add(variable0);
        c.add(variable1);
        variable0.add(c);
        variable1.add(c);
        c.buildWrapper(m_model, nPairs, 1 - m_tightness, m_flawed);
        p = all.back();
        all.pop_back();
        c.close();
    }
}


void
Problem::createConnectingConstraints(size_t nPairs)
{
    variable_iterator i = beginVariables();
    variable_iterator e = endVariables();
    variable_iterator j = i;
    for (++j; j != e; ++i, ++j)
    {
        Constraint& c = *new Constraint(*this);
        add(c);
        c.add(**i);
        c.add(**j);
        (**i).add(c);
        (**j).add(c);
        c.buildWrapper(m_model, nPairs, 1 - m_tightness, m_flawed);
        c.close();
    }
}


/*
 * These are the definitions for constraint density and tightness, as
 * given in CP97 - "Understanding and Improving the MAC Algorithm" -
 * Daniel Sabin & Eugene Freuder.
 *
 * CONSTRAINT DENSITY is the fraction of the possible constraints beyond
 * the minimum n-1, that the problem has.  Thus, for a problem with
 * constraint density `D' and `n' variables, the exact number of
 * constraints that the problem has is n-1+D*(n-1)*(n-2)/2.
 *
 * Note however that most people these days use a definition of
 * constraint density that doesn't imply the graph is connected.
 * We'll call that the standard definition, and using it, the number
 * of constraints that the problem has is D*n*(n-1)/2.
 *
 * Our implementation can handle both scenarios, based on the
 * `nonStandardDensity' flag.
 *
 * CONSTRAINT TIGHTNESS is defined as the fraction of all possible pairs
 * of values from the domains of two variables that are not allowed by
 * the constraint.  So, for a domain size of `d' and a constraint
 * tightness of `t', the exact number of pairs allowed by the constraint
 * is (1-t)*d^2.
 */

void
Problem::constructor(
    const wstring& model,
    bool flawed,
    bool weightSearch,
    size_t nVariables,
    size_t domainSize,
    double density,
    double tightness,
    bool nonStandardDensity,
    size_t weakSpots,
    size_t weakSpotConstraints)
{
    m_model = model;
    m_flawed = flawed;
    m_weightSearch = weightSearch;
    m_idealWeight = 0;
    m_minAcceptableWeight = 0;
    m_maxAcceptableWeight = 0;
    m_nVariables = nVariables;
    m_domainSize = domainSize;
    m_density = density;
    m_tightness = tightness;
    m_nonStandardDensity = nonStandardDensity;
    m_weakSpots = weakSpots;
    m_weakSpotConstraints = weakSpotConstraints;

    if (nVariables == 0)
        throw invalid_argument(
            string(__FUNCTION__) +
            "(): invalid number of variables");

    if (domainSize <= 1)
        throw invalid_argument(
            string(__FUNCTION__) +
            "(): invalid domainSize");

    if (density < 0 || 1 < density)
        throw invalid_argument(
            string(__FUNCTION__) +
            "(): invalid density");

    if (tightness < 0 || 1 <= tightness)
        throw invalid_argument(
            string(__FUNCTION__) +
            "(): invalid tightness");

    if (!flawed && tightness >= .5)
        ILOG(Warning, L"Can't create flawless instance when tightness >= 0.5");

    /* Compute the number of constraints according to the density
       specification.  */
    size_t n = nVariables;
    size_t nConstraints =
        nonStandardDensity ?
        size_t((n - 1) + (density * (n - 1) * (n - 2)) / 2) :
        size_t((density * n * (n - 1)) / 2);

    /* Compute the density granularity in a way similar to the one in which
       we computed the tightness granularity below.  */
    if (nonStandardDensity)
        m_densityGranularity = double(2) / ((n - 1) * (n - 2));
    else
        m_densityGranularity = double(2) / (n * (n - 1));

    for (size_t i = 0; i < nVariables; i++)
        add(*new Variable(*this, 0, static_cast<int>(domainSize) - 1));

    /* Compute the set of allowed pairs to each constraint according
       to the tightness specification.  */
    size_t nPairs = size_t((1 - tightness) * (domainSize * domainSize));

    /* Compute the tightness granularity.
       nPairs2-nPairs1=1 (1)
       nPairs2-nPairs1=(1-t2)*d*d-(1-t1)*d*d (2)
       (1)+(2) => |t2-t1|=1/(d*d)  */
    m_tightnessGranularity = double(1) / (domainSize * domainSize);

    /* If using the non-standard definition of constraint density,
       create the default nVariables-1 constraints.  Constraint #i is
       between variable i and variable i+1.  */
    if (nonStandardDensity && nVariables > 1)
        createConnectingConstraints(nPairs);

    if (model == L"A" || model == L"D")
    {
        if (flawed)
            ILOG(Warning, L"Instance may be flawed");
    }
    else if (model == L"B" || model == L"C")
    {
        if (flawed && (tightness >= static_cast<double>(1) / domainSize))
            ILOG(Warning,
                 L"Instance with tightness >= 1 / domainSize may be flawed");
    }
    else
    {
        ILOG(Error, L"Invalid random problem generator model: `" <<
             model << L"'");
        abort();
    }

    if (model == L"A" || model == L"C")
        createConstraints(density, nPairs);
    else //if (model == L"B" || model == L"D")
        createConstraints(nConstraints, nPairs);

    vector<csp::Variable*> vindex;
    copy(beginVariables(), endVariables(), back_inserter(vindex));

    // Create weak spots into the problem.
    for (size_t i = 0; i < m_weakSpots; i++)
    {
        size_t j, vi = 0;

        /* Pick a variable at random until we find one that has more
           than m_weakSpotConstraints constraints.  Careful with
           infinite loops here... :-)  */
        for (j = 0; j < nVariables * 2; j++)
        {
            vi = randomSequence().next(nVariables);

            if (vindex[vi]->constraints() > m_weakSpotConstraints)
                break;
        }

        if (j == nVariables * 2)
            break;

        csp::Variable& v = *vindex[vi];

        vector<csp::Constraint*> cindex;
        copy(v.beginConstraints(), v.endConstraints(), back_inserter(cindex));

        /* Keep removing constraints from the variable chosen until
           the number of constraints becomes m_weakSpotConstraints.  */
        while (v.constraints() > m_weakSpotConstraints)
        {
            size_t r = randomSequence().next(v.constraints());
            remove(*cindex[r]);
            delete cindex[r];
            cindex[r] = cindex[cindex.size() - 1];
            cindex.pop_back();
        }
    }

    m_checksum = checksum(*this);
}


Problem::Problem(
    csp::RandomSequence& randomSequence,
    const wstring& model,
    bool flawed,
    bool weightSearch,
    size_t nVariables,
    size_t domainSize,
    double density,
    double tightness,
    bool nonStandardDensity,
    size_t weakSpots,
    size_t weakSpotConstraints) :
    csp::Problem(randomSequence)
{
    constructor(
        model,
        flawed,
        weightSearch,
        nVariables,
        domainSize,
        density,
        tightness,
        nonStandardDensity,
        weakSpots,
        weakSpotConstraints);
}


Problem::Problem(const Problem& problem) :
    csp::Problem(problem)
{
    constructor(
        problem.m_model,
        problem.m_flawed,
        problem.m_weightSearch,
        problem.m_nVariables,
        problem.m_domainSize,
        problem.m_density,
        problem.m_tightness,
        problem.m_nonStandardDensity,
        problem.m_weakSpots,
        problem.m_weakSpotConstraints);

    // Compute the problem's checksum.
    m_checksum = checksum(*this);

    // Verify it.
    if (m_checksum != problem.m_checksum)
    {
        ILOG(Error, L"MD5 checksums do not match!");
        ILOG(Error, L"Computed: " << m_checksum);
        ILOG(Error, L"Expected: " << problem.m_checksum);
        assert(0);
        abort();
    }
}


Problem::Problem(csp::RandomSequence& randomSequence, wifstream& wifs) :
    csp::Problem(randomSequence)
{
    // The randomSequence object is not saved and restored, because we
    // don't need it when cloning the problem.  That is only because
    // we're not using any constraints and variables other than the
    // basic ones provided by the library.

    ILOG(Info, L"Loading problem...");

    // Load the problems's checksum.
    wifs >> m_checksum;

    // Load the problems's parameters.
    size_t nVariables;
    size_t nConstraints;
    wifs >> nVariables
         >> m_domainSize
         >> m_density
         >> m_tightness
         >> m_densityGranularity
         >> m_tightnessGranularity
         >> m_weakSpots
         >> m_weakSpotConstraints
         >> nConstraints;

    // FIXME: For now...
    m_weightSearch = false;

    m_nVariables = nVariables;

    for (size_t vi = 0; vi < nVariables; vi++)
        add(*new Variable(*this, 0, static_cast<int>(m_domainSize) - 1));

    for (size_t ci = 0; ci < nConstraints; ci++)
    {
        // Read the constraint's id.
        csp::id_t id = 0;
        wifs >> id;

        // Read the id's of the variables involved.
        wchar_t c;
        vector<csp::id_t> vid;
        csp::id_t tmp;
        wifs >> c;
        assert(c == L'[');

        while (true)
        {
            wifs >> tmp >> c;
            vid.push_back(tmp);
            assert(c == L',' || c == L']');

            if (c == L']')
                break;
        }

        Constraint& constraint = *new Constraint(*this);
        constraint.setId(id);
        add(constraint);

        assert(vid.size() >= 2);
        for (size_t k = 0; k < vid.size(); k++)
        {
            constraint.add(variable(vid[k]));
            variable(vid[k]).add(constraint);
        }

        constraint.buildEmpty();

        // Read in the allowed pairs.
        while (true)
        {
            vid.clear();
            wifs >> c;

            if (c != L'(')
            {
                wifs.unget();
                break;
            }

            while (true)
            {
                wifs >> tmp >> c;
                vid.push_back(tmp);
                assert(c == L',' || c == L')');

                if (c == L')')
                    break;
            }

            // Binary stuff only... :-(
            assert(vid.size() == 2);
            constraint.addPair(vid[0], vid[1]);
        }
    }

    // Verify the problem's checksum.
    wstring actualChecksum = checksum(*this);
    if (m_checksum != actualChecksum)
    {
        ILOG(Error, L"MD5 checksums do not match!");
        ILOG(Error, L"Computed: " << actualChecksum);
        ILOG(Error, L"Expected: " << m_checksum);
        assert(0);
        abort();
    }
}


double
Problem::weight() const
{
    double weight = 0;

    constraint_iterator ci = beginConstraints();
    constraint_iterator cie = endConstraints();
    for (; ci != cie; ++ci)
        weight += static_cast<Constraint*>(*ci)->weight();

    variable_iterator vi = beginVariables();
    variable_iterator vie = endVariables();
    for (; vi != vie; ++vi)
        weight += static_cast<Variable*>(*vi)->weight();

    return weight;
}


double
Problem::minWeight() const
{
    double minWeight = 0;

    constraint_iterator ci = beginConstraints();
    constraint_iterator cie = endConstraints();
    for (; ci != cie; ++ci)
        minWeight += static_cast<Constraint*>(*ci)->minWeight();

    variable_iterator vi = beginVariables();
    variable_iterator vie = endVariables();
    for (; vi != vie; ++vi)
        minWeight += static_cast<Variable*>(*vi)->minWeight();

    return minWeight;
}


double
Problem::maxWeight() const
{
    double maxWeight = 0;

    constraint_iterator ci = beginConstraints();
    constraint_iterator cie = endConstraints();
    for (; ci != cie; ++ci)
        maxWeight += static_cast<Constraint*>(*ci)->maxWeight();

    variable_iterator vi = beginVariables();
    variable_iterator vie = endVariables();
    for (; vi != vie; ++vi)
        maxWeight += static_cast<Variable*>(*vi)->maxWeight();

    return maxWeight;
}


double
Problem::currentWeight() const
{
    double weight = 0;

    constraint_iterator ci = beginConstraints();
    constraint_iterator cie = endConstraints();
    for (; ci != cie; ++ci)
        if ((*ci)->isComplete())
            weight += static_cast<Constraint*>(*ci)->weight();

    variable_iterator vi = beginVariables();
    variable_iterator vie = endVariables();
    for (; vi != vie; ++vi)
        if ((*vi)->isInstantiated())
            weight += static_cast<Variable*>(*vi)->weight();

    return weight;
}


double
Problem::minFutureWeight() const
{
    double minFutureWeight = 0;

    constraint_iterator ci = beginConstraints();
    constraint_iterator cie = endConstraints();
    for (; ci != cie; ++ci)
        if (!(*ci)->isComplete())
            minFutureWeight += static_cast<Constraint*>(*ci)->minWeight();

    variable_iterator vi = beginVariables();
    variable_iterator vie = endVariables();
    for (; vi != vie; ++vi)
        if (!(*vi)->isInstantiated())
            minFutureWeight += static_cast<Variable*>(*vi)->minWeight();

    return minFutureWeight;
}


double
Problem::maxFutureWeight() const
{
    double maxFutureWeight = 0;

    constraint_iterator ci = beginConstraints();
    constraint_iterator cie = endConstraints();
    for (; ci != cie; ++ci)
        if (!(*ci)->isComplete())
            maxFutureWeight += static_cast<Constraint*>(*ci)->maxWeight();

    variable_iterator vi = beginVariables();
    variable_iterator vie = endVariables();
    for (; vi != vie; ++vi)
        if (!(*vi)->isInstantiated())
            maxFutureWeight += static_cast<Variable*>(*vi)->maxWeight();

    return maxFutureWeight;
}


void
Problem::computeConstraintAcceptableWeightRange()
{
    double partialWeight = 0;
    int completeConstraints = 0;
    int instantiatedVariables = 0;

    constraint_iterator ci = beginConstraints();
    constraint_iterator cie = endConstraints();
    for (; ci != cie; ++ci)
    {
        const Constraint& c = static_cast<Constraint&>(**ci);

        if (c.isComplete())
        {
            partialWeight += c.weight();
            completeConstraints++;
        }
    }

    variable_iterator vi = beginVariables();
    variable_iterator vie = endVariables();
    for (; vi != vie; ++vi)
    {
        const Variable& v = static_cast<Variable&>(**vi);

        if (v.isInstantiated())
        {
            partialWeight += v.weight();
            instantiatedVariables++;
        }
    }

    double idealWeight =
        (minAcceptableWeight() + maxAcceptableWeight()) / 2 - partialWeight;

    size_t nonContributingObjects =
        (constraints() - completeConstraints) +
        (variables() - instantiatedVariables);

    assert(nonContributingObjects);
    m_idealWeight = idealWeight / nonContributingObjects;
}


wostream&
Problem::print(wostream& wos) const
{
    wos << L"Problem: Random" << endl;
    csp::Problem::print(wos);
    wos << L"Domain size: " << m_domainSize << endl
        << L"Valid pairs per constraint: "
        << (1 - m_tightness) * (m_domainSize * m_domainSize) << endl
        << L"Density: " << m_density << endl
        << L"Tightness: " << m_tightness << endl
        << L"Density granularity: " << m_densityGranularity << endl
        << L"Tightness granularity: " << m_tightnessGranularity << endl
        << L"Weak spots: " << m_weakSpots << endl
        << L"MD5 checksum: " << m_checksum << endl;

    if (m_weakSpots)
        wos << L"Weak spot constraints: "
            << m_weakSpotConstraints << endl;

#if 0
    variable_iterator vi = beginVariables();
    variable_iterator vie = endVariables();
    for (; vi != vie; ++vi)
        wos << **vi << endl;
#endif

#if 0
    constraint_iterator ci = beginConstraints();
    constraint_iterator cie = endConstraints();
    for (; ci != cie; ++ci)
    {
        Constraint& c = static_cast<Constraint&>(**ci);
        Constraint::variable_iterator vi = c.beginVariables();
        csp::Variable& variable0 = *(*vi++);
        csp::Variable& variable1 = *(*vi);

        wos << L" " << setw(2) << variable0.id() << L"  "
            << setw(2) << variable1.id() << L": ";
        Domain::const_iterator di0 = variable0.beginValues();
        Domain::const_iterator di0e = variable0.endValues();
        for (; di0 != di0e; ++di0)
        {
            Domain::const_iterator di1 = variable1.beginValues();
            Domain::const_iterator di1e = variable1.endValues();
            for (; di1 != di1e; ++di1)
                if (c.tryOut(variable0, **di0, variable1, **di1))
                    wos << L"(" << (**di0).id()
                        << L" " << (**di1).id() << L") ";
        }
        wos << endl;
    }
#endif

    return wos;
}


void
Problem::save(wofstream& wofs) const
{
    ILOG(Info, L"Saving problem...");

    // Save the problem's checksum.
    wofs << m_checksum << endl;

    // Save the problem's parameters.
    size_t nVariables = variables();
    size_t nConstraints = constraints();
    wofs << nVariables << L" "
         << m_domainSize << L" "
         << m_density << L" "
         << m_tightness << L" "
         << m_densityGranularity << L" "
         << m_tightnessGranularity << L" "
         << m_weakSpots << L" "
         << m_weakSpotConstraints << L" "
         << nConstraints << L" "
         << endl;

#if 0
    // Save the problem's variables.
    Problem::variable_iterator vi = beginVariables();
    Problem::variable_iterator vie = endVariables();
    for (; vi != vie; ++vi)
    {
        Variable& variable = *dynamic_cast<Variable*>(*vi);
        wofs << variable.id() << L" ";
        Domain::const_iterator di = variable.beginValues();
        Domain::const_iterator die = variable.endValues();
        for (; di != die; ++di)
            wofs << (*di).id() << L" ";
        wofs << endl;
    }
#endif

    // Save the problem's constraints.
    Problem::constraint_iterator ci = beginConstraints();
    Problem::constraint_iterator cie = endConstraints();
    for (; ci != cie; ++ci)
    {
        Constraint& constraint = *dynamic_cast<Constraint*>(*ci);
        wofs << constraint.id() << L" ";

        // Save the constraint's variables.
        Constraint::variable_iterator vi = constraint.beginVariables();
        Constraint::variable_iterator vie = constraint.endVariables();
        Constraint::variable_iterator next;
        wofs << L"[";
        for (; vi != vie; ++vi)
        {
            next = vi; ++next;
            wofs << (*vi)->id();
            if (next != vie)
                wofs << L", ";
        }
        wofs << L"] ";

        // Save the constraint's allowed tuples.
        vi = constraint.beginVariables();
        Variable& variable0 = *dynamic_cast<Variable*>(*vi++);
        Variable& variable1 = *dynamic_cast<Variable*>(*vi);

        Domain::const_iterator di0 = variable0.beginValues();
        Domain::const_iterator di0e = variable0.endValues();
        for (; di0 != di0e; ++di0)
        {
            Domain::const_iterator di1 = variable1.beginValues();
            Domain::const_iterator di1e = variable1.endValues();
            for (; di1 != di1e; ++di1)
                if (constraint.tryOut(variable0, **di0, variable1, **di1))
                    wofs << L"("
                         << (*di0)->id()
                         << L", "
                         << (*di1)->id()
                         << L") ";
        }
        wofs << endl;
    }
}


void
Problem::saveSolution(wofstream& wofs) const
{
    variable_iterator vi = beginVariables();
    variable_iterator vie = endVariables();
    variable_iterator next;
    for (; vi != vie; vi = next)
    {
        next = vi;
        ++next;
        wofs << (*vi)->value().id();
        if (next != vie)
            wofs << L" ";
    }

    wofs << endl;
}


void
Problem::loadSolutions(wifstream& wifs)
{
    ILOG(Info, L"Loading solutions...");
    vector<pair<const csp::Variable*, const csp::Value*> > assignments;
    vector<const csp::Variable*> sortedVariables;
    vector<int> values;

    copy(beginVariables(), endVariables(), back_inserter(sortedVariables));
    sort(sortedVariables.begin(),
         sortedVariables.end(),
         csp::id_less<const csp::Variable*>());

    while (true)
    {
        // The values in the input file are ordered in the increasing
        // order of the ids of the variables to which they are to be
        // assigned.
        values.clear();
        size_t i, nVariables = variables();
        for (i = 0; i < nVariables; i++)
        {
            int v;
            if (!(wifs >> v))
            {
                assert(i == 0);
                break;
            }
            values.push_back(v);
        }

        if (i == nVariables)
        {
            assignments.clear();
            for (size_t j = 0; j < nVariables; j++)
                assignments.push_back(
                    pair<const csp::Variable*, const csp::Value*>(
                        sortedVariables[j],
                        &sortedVariables[j]->value(values[j])));

            csp::Solution& solution = *new csp::Solution(assignments);
            add(solution);
        }
        else
        {
            assert(i == 0);
            assert(values.empty());
        }

        if (i != nVariables)
            break;
    }

    ILOG(Info, L"Loaded " << solutions() << L" solution(s)");
}


wostream&
Problem::printSolution(wostream& wos) const
{
    // Note: We don't use the default implementation because we don't
    // care to see the value ids in the solution.
    // csp::Problem::printSolution(wos);

    variable_iterator vi = beginVariables();
    variable_iterator vie = endVariables();
    variable_iterator next;
    for (; vi != vie; vi = next)
    {
        next = vi;
        ++next;
        csp::Variable& variable = **vi;
        csp::Value& value = variable.value();
        wos << int(*dynamic_cast<csp::values::Int*>(&value));
        if (next != vie)
            wos << L" ";
    }

    if (weightSearch())
    {
        double weight = this->weight();
        double minWeight = this->minWeight();
        double maxWeight = this->maxWeight();
        double scaledWeight = ((weight - minWeight) / (maxWeight - minWeight));
        wos << L" [weight=" << weight << L", " << scaledWeight << L"]";
    }

    return wos;
}


void
AcceptableWeight::select(
    csp::Domain& domain,
    csp::Domain& selected,
    csp::Variable& variable)
{
    CSP_LOG(L"Random::AcceptableWeight", Debug1,
            L"Selecting a value for variable " << variable.id() <<
            L" [" << domain << L"]");

    Problem& problem =
        static_cast<Random::Problem&>(m_solver.problem());

    if (m_ignored || !problem.weightSearch())
    {
        selected.splice(selected.end(), domain);
        assert(domain.empty());
        assert(!selected.empty());
        CSP_LOG(L"Random::AcceptableWeight", Debug1,
                L"    Selected all values: " << selected);
        return;
    }

    // Compute the ideal weight.
    static_cast<Random::Problem&>(m_solver.problem()).
        computeConstraintAcceptableWeightRange();

    vector<proximity_type> proximities;
    const Variable& v = static_cast<Variable&>(variable);

    Domain::iterator i = domain.begin();
    Domain::iterator e = domain.end();
    for (; i != e; ++i)
    {
        const Value& x = static_cast<Value&>(**i);
        double totalWeight = x.weight();
        double idealTotalWeight = problem.idealWeight();

        /** Compute the sum of the weights of all the instantiated
            variables plus the sum of all the constraints in which the
            current variable is involved.  Consider both active and
            inactive constraints.  */
        // FIXME: This code only works for binary constraints.
        csp::Variable::constraint_iterator ci = v.beginConstraints();
        csp::Variable::constraint_iterator cie = v.endConstraints();
        for (; ci != cie; ++ci)
        {
            const Constraint& c = static_cast<const Constraint&>(**ci);
            const Variable& p = static_cast<const Variable&>(c.pair(v));
            assert(c.isBinary());

            if (p.isInstantiated())
            {
                totalWeight += c.weight(v, x);
                idealTotalWeight += problem.idealWeight();
            }
        }

        ci = v.beginInactiveConstraints();
        cie = v.endInactiveConstraints();
        for (; ci != cie; ++ci)
        {
            const Constraint& c = static_cast<const Constraint&>(**ci);
            const Variable& p = static_cast<const Variable&>(c.pair(v));
            assert(c.isBinary());

            if (p.isInstantiated())
            {
                totalWeight += c.weight(v, x);
                idealTotalWeight += problem.idealWeight();
            }
        }

        proximity_type distance = { *i, fabs(totalWeight - idealTotalWeight) };
        proximities.push_back(distance);
    }

    /* Sort the values by the proximity of the `totalWeight' they
       induce to the `idealTotalWeight'.  */
    std::sort(proximities.begin(), proximities.end(),
              proximity_less<proximity_type>());

    domain.clear();

    // Select the best values.
    double first = proximities[0].m_proximity;
    for (size_t i = 0; i < proximities.size(); i++)
        if (proximities[i].m_proximity - first < 0.00000001)
            selected.push_back(proximities[i].m_value);
        else
            domain.push_back(proximities[i].m_value);

    assert(!selected.empty());

    CSP_LOG(L"Random::AcceptableWeight", Debug1,
            L"    Selected value(s): " << selected);
}


CSP_NAMESPACE_END(Random);
