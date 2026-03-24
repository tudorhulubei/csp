// Spheres.h -- The Spheres problem represented as a CSP.

/*
 * Copyright (C) 2006 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Spheres.h,v 1.11 2010/04/17 21:44:00 tudor Exp $

#ifndef _CSP_EXAMPLES_Spheres_H
#define _CSP_EXAMPLES_Spheres_H


#include "values/String.h"
#include "variables/String.h"
#include "constraints/Tuple.h"
#include "constraints/Table.h"


CSP_NAMESPACE_BEGIN(Spheres);
class Variable;
CSP_NAMESPACE_END(Spheres);


#if defined(__GNUG__)
namespace __gnu_cxx
{
    template<> struct hash<const Spheres::Variable*> {
        size_t operator()(const Spheres::Variable* variable) const {
            return reinterpret_cast<size_t>(variable); }
    };

    template<> struct hash<Spheres::Variable*> {
        size_t operator()(const Spheres::Variable* variable) const {
            return reinterpret_cast<size_t>(variable); }
    };
}
#endif // __GNUG__


CSP_NAMESPACE_BEGIN(Spheres);


using namespace std;


#ifdef __GNUG__
using namespace __gnu_cxx;
#endif

#if defined(_MSC_VER) && (_MSC_VER >= 1310)
using namespace stdext;
#endif


typedef csp::values::String Value;
typedef csp::Domain Domain;
class Variable;


class Problem :
    public csp::Problem
{
  public:
    Problem(
        csp::RandomSequence& randomSequence,
        const wstring& xmlModelFile,
        const wstring& xmlScenarioFile);
    Problem(const Problem& problem);

    virtual wstring name() const { return L"Spheres"; }

    double probability(bool assertInstantiated = false) const;

    double minProbability() const;
    double maxProbability() const;

    virtual wostream& printSolution(wostream& wos) const;

    virtual wostream& print(wostream& wos) const
    {
        wos << L"Problem: Spheres" << endl;
        return csp::Problem::print(wos);
    }

  private:
    void constructor(bool quiet = false);

    // We keep the nodes in this vector just to be able to find them
    // quickly based on their index.
    vector<Variable*> m_nodes;
    wstring m_xmlModelFile;
    wstring m_xmlScenarioFile;
};


class Variable :
    public csp::variables::String
{
  public:
    Variable(const Problem& problem, const wstring& name) :
        csp::variables::String(problem), m_name(name) {}

    virtual wstring name() const { return m_name; }

    void add(const wstring& name)
    {
        csp::Variable::add(*new csp::values::String(name));
    }

  private:
    wstring m_name;
};


class Tuple :
    public csp::constraints::Tuple
{
  public:
    Tuple(vector<csp::Value*> values, double probability) :
        csp::constraints::Tuple(values), m_probability(probability) {}

    double probability() const { return m_probability; }

  private:
    /// The probability of this tuple.
    double m_probability;
};


class Constraint :
    public csp::constraints::Table
{
  public:
    Constraint(const wstring& name) :
        csp::constraints::Table(), m_name(name) {}

    double probability() const;
    double probability(csp::Variable& variable, csp::Value& value) const;
    double minProbability() const;
    double minProbability(csp::Variable& variable, csp::Value& value) const;
    double maxProbability() const;
    double maxProbability(csp::Variable& variable, csp::Value& value) const;

    virtual wstring name() const { return m_name; }

  private:
    wstring m_name;
};


class Objective :
    public csp::Objective
{
  public:
    Objective(const wstring name, double threshold = 0) :
        csp::Objective(name), m_threshold(threshold) {}
    virtual ~Objective() {}
    virtual Objective* clone() const { return new Objective(name()); }
    virtual bool isSatisfied() const;
    void updateThreshold(double threshold) { m_threshold = threshold; }
    double threshold() const { return m_threshold; }
    virtual void* getState() const;
    virtual void restoreState(void* state);
    virtual void clearState(void* state) const;
    virtual wostream& print(wostream& wos) const
    {
        wos << L"Objective function '" << name()
            << L"': calls=" << calls()
            << L", failures=" << failures()
            << L", threshold=" << setprecision(32) << threshold() << endl;
        return wos;
    }

  private:
    double m_threshold;
};


class CSP_API Scores
{
  public:
    /// Constructor.
    Scores(Spheres::Problem& problem) : m_problem(problem) {}

    /**
     * Return the score of a given variable.  If the variable's score
     * is not yet in the cache, calculate it and insert it there.
     *
     * @param variable the variable whose score is to be calculated.
     * @return the score of the given variable.
     */
    double score(Variable& variable);

    /**
     * Update the score of a given variable.
     *
     * @param variable the variable whose score is to be
     * updated.
     */
    void updateScore(Variable& variable);

    /// Clear the entire cache.
    void clear() { m_scores.clear(); }

    /// Return `true' if the cache is empty, `false' otherwise.
    bool empty() { return m_scores.empty(); }

  private:
    /// Copy constructor.  Not supported.
    Scores(const Scores&);

    /// Assignment operator.  Not supported.
    Scores& operator=(const Scores&);

    /// Type used for the data structure storing variable scores.
    typedef hash_map<const Variable*, double> ss_type;

    /// The problem in which the variables are involved in.
    Problem& m_problem;

    /// Hash table used to store variable scores.
    ss_type m_scores;
};



class ScoreLT :
    public csp::StrictWeakVariableOrdering
{
  public:
    ScoreLT(Scores& scores) : m_scores(scores) {}

    virtual bool operator()(csp::Variable* variable0, csp::Variable* variable1)
    {
        return
            m_scores.score(*dynamic_cast<Spheres::Variable*>(variable0)) <
            m_scores.score(*dynamic_cast<Spheres::Variable*>(variable1));
    }

  private:
    Scores& m_scores;
};


class ScoreGT :
    public csp::StrictWeakVariableOrdering
{
  public:
    ScoreGT(Scores& scores) : m_scores(scores) {}

    virtual bool operator()(csp::Variable* variable0, csp::Variable* variable1)
    {
        return
            m_scores.score(*dynamic_cast<Spheres::Variable*>(variable0)) >
            m_scores.score(*dynamic_cast<Spheres::Variable*>(variable1));
    }

  private:
    Scores& m_scores;
};


class ScoreEQ :
    public csp::StrictWeakVariableOrdering
{
  public:
    /**
     * Constructor.
     *
     * @param scores a cache of scores.
     */
    ScoreEQ(Scores& scores) :
        m_scores(scores),
        m_previousVariable0(0),
        m_previousVariable1(0),
        m_previousScore0(0),
        m_previousScore1(0) {}

    /**
     * The actual comparison operator.
     *
     * @param variable0 pointer to the first variable.
     * @param variable1 pointer to the second variable.
     * @return `true' if variable0 has the same score as variable1.
     */
    virtual bool operator()(
        csp::Variable* variable0,
        csp::Variable* variable1);

    /// Forget the values previously looked up in the cache.
    void reset()
    {
        m_previousVariable0 = 0;
        m_previousVariable1 = 0;
        m_previousScore0 = 0;
        m_previousScore1 = 0;
    }

  private:
    Scores& m_scores;

    Variable* m_previousVariable0;
    Variable* m_previousVariable1;

    double m_previousScore0;
    double m_previousScore1;
};


class Score:
    public csp::VariableOrderingHeuristic
{
  public:
    /// Possible preferences.
    enum Preference
    {
        /// Prefer the smallest domains.
        Minimum,

        /// Prefer the biggest domains.
        Maximum
    };

    /**
     * Constructor.
     *
     * @param solver the solver using this heuristic.
     * @param intervals the depth intervals where the heuristic is active;
     * if no intervals are given, the heuristic is always active.
     * @param quality the heuristic's quality, in the [0-1] range.
     * @param equivalence the heuristic's equivalence, in the [0-1] range.
     * @param preference the variable score preference.
     */
    Score(
        csp::Solver& solver,
        const vector<pair<double, double> >& intervals,
        double quality = 1,
        double equivalence = 0,
        Preference preference = Minimum);

    /**
     * Select the variable for which the sum (over all its values) of
     * the products (over all the active constraints it is involved
     * in) of the average probabilities over the set of valid tuples
     * is the lowest.
     *
     * @param selectable the list of variables to select from.
     * @param selected selected variables should be moved here.
     */
    void select(csp::vlist_type& vlist, csp::vlist_type& selected);

    /// Clear the cache.
    virtual void clearCache() { m_scores.clear(); }

  private:
    /// Copy constructor.  Not supported.
    Score(const Score&);

    /// Assignment operator.  Not supported.
    Score& operator=(const Score&);

    /// The variable score preference.
    Preference m_preference;

    /// The cache of variable scores.
    Scores m_scores;

    /// Binary predicate determining which one of two variables has a
    /// smaller score.
    ScoreLT m_compareLT;

    /// Binary predicate determining which one of two variables has a
    /// greater score.
    ScoreGT m_compareGT;

    /// Binary predicate comparing two variables to see if they have
    /// the same smallest score.
    ScoreEQ m_compareEQ;
};


CSP_NAMESPACE_END(Spheres);


#endif // _CSP_EXAMPLES_Spheres_H

// Local Variables:
// mode: C++
// End:
