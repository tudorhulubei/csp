// Random.h -- A random generator of CSPs.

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

// $Id: Random.h,v 1.91 2006/10/19 06:55:29 tudor Exp $

#ifndef _CSP_EXAMPLES_Random_H
#define _CSP_EXAMPLES_Random_H


#include <string>
#include <stdexcept>

#include "values/Int.h"
#include "variables/Int.h"


CSP_NAMESPACE_BEGIN(Random);


using namespace std;

#ifdef __GNUG__
using namespace __gnu_cxx;
#endif

#if defined(_MSC_VER) && (_MSC_VER >= 1310)
using namespace stdext;
#endif


class Variable;
class Value;


class Problem :
    public csp::Problem
{
  public:
    Problem(
        csp::RandomSequence& randomSequence,
        const wstring& model,
        bool flawed,
        bool weightSearch,
        size_t nVariables,
        size_t domainSize,
        double density,
        double tightness,
        bool nonStandardDensity = true,
        size_t weakSpots = 0,
        size_t weakSpotConstraints = 5);

    Problem(const Problem& problem);
    Problem(csp::RandomSequence& randomSequence, wifstream& wifs);

    virtual wstring name() const { return L"Random"; }

    bool weightSearch() const { return m_weightSearch; }

    double weight() const;
    double minWeight() const;
    double maxWeight() const;

    double currentWeight() const;

    double minAcceptableWeight() const { return m_minAcceptableWeight; }
    double maxAcceptableWeight() const { return m_maxAcceptableWeight; }

    void setMinAcceptableWeight(double minAcceptableWeight)
    {
        assert(minWeight() <= minAcceptableWeight);
        assert(minAcceptableWeight <= maxWeight());
        m_minAcceptableWeight = minAcceptableWeight;
    }

    void setMaxAcceptableWeight(double maxAcceptableWeight)
    {
        assert(minWeight() <= maxAcceptableWeight);
        assert(maxAcceptableWeight <= maxWeight());
        m_maxAcceptableWeight = maxAcceptableWeight;
    }

    /** Return the sum of the minimum weights of all the active
        constraints.  */
    double minFutureWeight() const;

    /** Return the sum of the maximum weights of all the active
        constraints.  */
    double maxFutureWeight() const;

    double idealWeight() const { return m_idealWeight; }

    void computeConstraintAcceptableWeightRange();

    /**
     * Dump the problem in text format at the given stream.
     *
     * @param wofs the stream to dump the problem to
     */
    virtual void save(wofstream& wofs) const;

    /// Load solutions from a given file.
    void loadSolutions(wifstream& wifs);

    /// Save the current solution to the given output stream.
    void saveSolution(wofstream& wofs) const;

    virtual wostream& printSolution(wostream& wos) const;
    virtual wostream& print(wostream& wos) const;

  private:
    class Pair
    {
      public:
        Variable* variable0;
        Variable* variable1;
    };

    void constructor(
        const wstring& model,
        bool flawed,
        bool weightSearch,
        size_t nVariables,
        size_t domainSize,
        double density,
        double tightness,
        bool nonStandardDensity,
        size_t weakSpots,
        size_t weakSpotConstraints);

    /**
     * Create the n-1 constraints (n is the number of variables) required
     * to make sure the graph is connected.  This is only called when using
     * the non-standard definition of constraint density.
     */
    void createConnectingConstraints(size_t nPairs);

    /**
     * Put in a vector all possible constraints.
     */
    void createCompleteConstraintSet(vector<Pair>& all);

    /**
     * Create a number of constraints matching the problem specification.
     * This is for "model B" and "model D" random problem generators.
     */
    void createConstraints(size_t nConstraints, size_t nPairs);

    /**
     * Create a number of constraints matching the problem specification.
     * This is for "model A" and "model C" random problem generators.
     */
    void createConstraints(double probability, size_t nPairs);

    /**
     * The type of random number generator to use (see 'Random
     * Constraint Satisfaction: Flaws and Structure' by Ian P. Gent,
     * Ewan MacIntyre, Patrick Prosser, Barbara Smith and Toby Walsh;
     * note that these formulas use the standard definition of
     * constraint density, rather than the one defined for connected
     * graphs):
     *
     * n: the number of variables in the problem
     * m: the domain size
     * d: the constraint density
     * t: the constraint tightness
     *
     * Model A: independently select each one of the n*(n-1)/2
     * possible constraints with probability d, and for each selected
     * constraint pick each one of the m^2 possible pairs of values,
     * independently with probability t, as being incompatible.
     *
     * Model B: randomly select exactly d*n*(n-1)/2 constraints, and
     * for each constraint randomly pick exactly t*m^2 pairs of values
     * as incompatible.
     *
     * Model C: select each one of the n*(n-1)/2 possible constraints
     * independently with probability d, and for each selected
     * constraint randomly pick exactly t*m^2 pairs of values as
     * incompatible.
     *
     * Model D: randomly select exactly d*n*(n-1)/2 constraints, and
     * for each constraint pick each one of the m^2 possible pairs of
     * values, independently with probability t, as being
     * incompatible.
     */
    wstring m_model;

    /**
     * Generate flawed random problems, that is problems that have
     * flawed variables.  A flawed variable is a variable for which
     * each value in its domain is flawed.  A value is flawed if, when
     * the value is assigned to the variable, there exists an adjacent
     * variable in the constraint graph that cannot be assigned a
     * value without violating the constraint between the two
     * variables.
     */
    bool m_flawed;

    bool m_weightSearch;
    double m_idealWeight;
    double m_minAcceptableWeight;
    double m_maxAcceptableWeight;

    /* These are here mainly because we want to be able to report the
       configuration when we load the problem from a file/stream.  */
    size_t m_nVariables;
    size_t m_domainSize;
    double m_density;
    double m_tightness;

    /**
     * The density has to change by at least this amount for the
     * number of constraints to change.
     */
    double m_densityGranularity;

    /**
     * The tightness has to change by at least this amount for the
     * number of pairs allowed by a constraint to change.
     */
    double m_tightnessGranularity;

    bool m_nonStandardDensity;

    size_t m_weakSpots;
    size_t m_weakSpotConstraints;

    wstring m_checksum;
};


class Value :
    public csp::values::Int
{
  public:
    Value(const int v, const double weight) :
        csp::values::Int(v), m_weight(weight) {}
    Value(const Value& v) :
        csp::values::Int(v) { m_weight = v.m_weight; }

    double weight() const { return m_weight; }

    // Assignment operator.
    Value& operator=(const Value& v)
    {
        Int::operator=(v);
        m_weight = v.m_weight;
        return *this;
    }

  private:
    double m_weight;
};


typedef csp::Domain Domain;


class Variable :
    public csp::variables::Int
{
  public:
    Variable(
        const Problem& problem,
        const int min,
        const int max);

    double weight() const { return value().weight(); }

    double minWeight() const { return m_minWeight; }
    double maxWeight() const { return m_maxWeight; }

    Value& value() const { return static_cast<Value&>(Int::value()); }

    virtual wostream& print(wostream& wos) const
    {
        csp::variables::Int::print(wos);
        //wos << L" w=" << weight();
        return wos;
    }

    virtual wstring color() const
    {
        // It's important that the isBackdoor test comes last, as both
        // branching variables (those involved in branching
        // assignments) and backdoor keys are in the backdoor.
        if (m_isBranching)
            return L"pink";
        if (m_isBackdoorKey)
            return L"orange";
        if (m_isBackdoor)
            return L"red";
        return csp::Variable::color();
    }

    virtual wstring textColor() const { return csp::Variable::textColor(); }

    virtual wstring shape() const
    {
        if (m_isBackdoor || m_isBackdoorKey || m_isBranching)
            return L"rectangle";
        return csp::Variable::shape();
    }

    virtual void setBackdoorStatus(bool status)
    {
        m_isBackdoor = status;
    }
    
    virtual void setBackdoorKeyStatus(bool status)
    {
        m_isBackdoorKey = status;
    }
    
    virtual void setBranchingStatus(bool status)
    {
        m_isBranching = status;
    }

  private:
    /// Copy constructor.  Not supported.
    Variable(const Variable&);

    /// Assignment operator.  Not supported.
    Variable& operator=(const Variable&);

    double m_minWeight;
    double m_maxWeight;

    bool m_isBackdoor;
    bool m_isBackdoorKey;
    bool m_isBranching;
};


class Constraint :
    public csp::Constraint
{
  public:
    Constraint(Problem& problem);
    Constraint(Problem& problem, const Constraint& constraint);
    virtual ~Constraint() { delete m_weights; }

    double weight() const;
    double weight(const Variable& variable, const Value& value) const;

    double minWeight() const { return m_minWeight; }
    double maxWeight() const { return m_maxWeight; }

    void buildWrapper(
        const wstring& model,
        size_t nPairs,
        double probability,
        bool flawed);

    /// Prepare an empty constraint (i.e. no allowed values).
    void buildEmpty();

    /// Add a pair of allowed values to a constraint.
    void addPair(int value0, int value1);

    /**
     * Return `true' if every value in the variables involved in this
     * constraint has a support in the other variable.
     */
    bool isFlawless() const;

    /// Return the number of tuples allowed by the constraint.
    ulonglong allowedTuples() const;

    virtual wostream& print(wostream& wos) const
    {
        csp::Constraint::print(wos);
        //wos << L" w=" << weight();
        return wos;
    }

  private:
    class Pair
    {
      public:
        Value* value0;
        Value* value1;
    };

    /**
     * Return `true' if the constraint is satisfied by the current
     * assignment.
     */
    virtual bool check() const;

    void buildWeights(int value0, int value1, size_t domainSize);

    size_t buildPairsUnconditionally(
        vector<Pair>& source, size_t n, size_t domainSize);

    size_t buildFixedNumberOfPairs(
        vector<Pair>& source, size_t n, size_t domainSize);

    /// Build the complete list of pairs allowed by this constraint.
    void buildAllPairs(vector<Pair>& all);

    /**
     * Build the complete list of pairs allowed by this constraint.
     * This is to be used when in flawless mode - the goods are placed
     * in `goods' and the remaining pairs in `rest'.
     */
    void buildAllPairs(vector<Pair>& goods, vector<Pair>& rest);

    /**
     * Build the list of pairs allowed by this constraint.
     * This is for "model A" and "model D" random problem generators.
     */
    void build(double probability, size_t nPairs, bool flawed);

    /**
     * Build the list of pairs allowed by this constraint.
     * This is for "model B" and "model C" random problem generators.
     */
    void build(size_t nPairs, bool flawed);

    Problem& m_problem;

    double m_minWeight;
    double m_maxWeight;

    csp::BitArray m_pairs;
    hash_map<int, double>* m_weights;
};


class AcceptableWeight :
    public csp::ValueOrderingHeuristic
{
  public:
    AcceptableWeight(
        csp::Solver& solver,
        const vector<pair<double, double> >& intervals,
        double quality = 1,
        double equivalence = 0) :
        csp::ValueOrderingHeuristic(
            L"Acceptable Weight", solver, intervals, quality, equivalence),
        m_ignored(false)
    {
        if (m_quality < 1 || m_equivalence > 0)
            CSP_LOG(L"Random::AcceptableWeight", Warning,
                    L"Quality/equivalence settings ignored");
    }

    void setIgnoredFlag(bool ignored) { m_ignored = ignored; }

    void select(
        csp::Domain& domain,
        csp::Domain& selected,
        csp::Variable& variable);

    virtual long double score(
        csp::Variable& /*variable*/,
        const csp::Value& /*value*/)
    {
        CSP_LOG(L"Random::AcceptableWeight", Debug, L"Not implemented!");
        assert(0);
        abort();
        return -1;
    }

  private:
    // `true' if the heuristic is to be (temporary) ignored.
    bool m_ignored;

    typedef struct
    {
        csp::Value* m_value;
        double m_proximity;
    } proximity_type;

    template<class T>
    struct proximity_less :
        public binary_function<T, T, bool>
    {
      public:
        bool operator()(const T& x, const T& y) const
        {
            return fabs(x.m_proximity) < fabs(y.m_proximity);
        }
    };
};


CSP_NAMESPACE_END(Random);


#endif // _CSP_EXAMPLES_Random_H

// Local Variables:
// mode: C++
// End:
