// Spheres.cc -- The Spheres problem represented as a CSP.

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

// $Id: Spheres.cc,v 1.19 2010/04/17 21:44:00 tudor Exp $

// Always first header, it may be precompiled.
#include <mycsp.h>

#include <stdexcept>

#ifdef __GNUG__
#include <ext/hash_map>
#endif  // __GNUG__

#ifdef _MSC_VER
#include <hash_map>
#endif

// Avoid the std:: madness!
using namespace std;

// GNU C++ defines the hash_* classes in the __gnu_cxx namespace.
#ifdef __GNUG__
using namespace __gnu_cxx;
#endif

// Visual C++ .Net 2003 defines the hash_* classes in the stdext namespace.
#if defined(_MSC_VER) && (_MSC_VER >= 1310)
using namespace stdext;
#endif

#include <xml/xml.h>
#include "constraints/Table.h"
#include "Conversions.h"
#include "Spheres.h"


#if defined(__GNUG__)
namespace __gnu_cxx
{
    template<> struct hash<std::wstring>
    {
        size_t operator()(std::wstring s) const
        {
            const char* first = reinterpret_cast<const char*>(s.data());
            size_t length = s.length() * sizeof(wchar_t);
            std::size_t result = 0;
            for (; length > 0; --length)
                result = (result * 131) + *first++;
            return result;
        }
    };
}
#endif // __GNUG__


#define ILOG(level, message) CSP_LOG(L"Spheres", level, message)


CSP_NAMESPACE_BEGIN(Spheres);


bool
ScoreEQ::operator()(
    csp::Variable* variable0,
    csp::Variable* variable1)
{
    Variable& spheresVariable0 = *dynamic_cast<Variable*>(variable0);
    Variable& spheresVariable1 = *dynamic_cast<Variable*>(variable1);

    // Save hash lookups if you can.
    double score0 =
        (variable0 == m_previousVariable0) ?
        m_previousScore0 :
        m_scores.score(spheresVariable0);

    double score1 =
        (variable1 == m_previousVariable1) ?
        m_previousScore1 :
        m_scores.score(spheresVariable1);

    assert(score0 == m_scores.score(spheresVariable0));
    assert(score1 == m_scores.score(spheresVariable1));

    m_previousVariable0 = &spheresVariable0;
    m_previousVariable1 = &spheresVariable1;
    m_previousScore0 = score0;
    m_previousScore1 = score1;

    return score0 == score1;
}


#if 0
static double
averageProbabilityOfTuples(Constraint& constraint)
{
    double probability = 0;
    ulonglong nTuples = constraint.tuples();
    ulonglong nConsistentTuples = 0;
    for (size_t i = 0; i < nTuples; i++)
        if (constraint.isConsistent(i))
        {
            Tuple& tuple = static_cast<Tuple&>(constraint.tuple(i));
            probability += tuple.probability();
            nConsistentTuples++;
        }

    // Compute the average probability of the tuples still valid.
//    ILOG(Error, L"Constraint " << constraint.id());
//    ILOG(Error, L"sum(probability)=" << probability);
//    ILOG(Error, L"nConsistentTuples=" << nConsistentTuples);
//    ILOG(Error, L"averageProbability=" << probability / nConsistentTuples);
    return probability / nConsistentTuples;
}


static double
valueProbability(Variable& variable)
{
    double probability = 1;
    csp::Variable::constraint_iterator ci = variable.beginConstraints();
    csp::Variable::constraint_iterator cie = variable.endConstraints();

    // Given the current assignment to `variable', compute the product
    // of the probabilities of the active constraints involved!
    assert(size_eq(variable.domain(), 1));
    for (; ci != cie; ++ci)
        probability *= averageProbabilityOfTuples(static_cast<Constraint&>(**ci));

//    ILOG(Error, L"Value " << variable.value() << L" valueProbability=" << probability);
    return probability;
}


static double
currentScore(Variable& variable)
{
    double score = 0;
    csp::Domain& domain = variable.domain();
    assert(!domain.empty());
    assert(!csp::g_predictable || isSortedById(domain));

    // Mark the current variable as "modified", so that the filter
    // takes it into consideration when propagating.
    //branchOnVariable(variable);

    csp::Domain copy;
    copy.swap(domain);
    csp::Domain::const_iterator di = copy.begin();
    csp::Domain::const_iterator die = copy.end();
    for (; di != die; ++di)
    {
        csp::Value& value = **di;
        domain.push_back(&value);
        score += valueProbability(variable);
        domain.erase(domain.begin());
    }

    //unbranchOnVariable(variable);
    //assert(!csp::g_predictable || isSortedById(m_uninstantiatedVariables));
    assert(domain.empty());
    domain.swap(copy);

    //ILOG(Error, L"Variable " << variable << L" currentScore=" << score);
    return score;
}
#endif


static double
currentScore2(Problem& problem, Variable& variable)
{
    double score = 0;
    csp::Domain& domain = variable.domain();
    assert(!domain.empty());
    assert(!csp::g_predictable || isSortedById(domain));

    // Mark the current variable as "modified", so that the filter
    // takes it into consideration when propagating.
    //branchOnVariable(variable);

    csp::Domain copy;
    copy.swap(domain);
    csp::Domain::const_iterator di = copy.begin();
    csp::Domain::const_iterator die = copy.end();
    for (; di != die; ++di)
    {
        csp::Value& value = **di;
        domain.push_back(&value);
        score += problem.maxProbability();
        domain.erase(domain.begin());
    }

    //unbranchOnVariable(variable);
    //assert(!csp::g_predictable || isSortedById(m_uninstantiatedVariables));
    assert(domain.empty());
    domain.swap(copy);

//    ILOG(Error, L"Variable " << variable << L" currentScore2=" << score);
    return score;
}


double
Scores::score(Variable& variable)
{
    ss_type::iterator si = m_scores.find(&variable);

    if (si == m_scores.end())
    {
        double s = currentScore2(m_problem, variable);
        m_scores.insert(pair<const Variable*, double>(&variable, s));
        return s;
    }

    assert(si->second == score(variable));
    return si->second;
}


void
Scores::updateScore(Variable& variable)
{
    double s = currentScore2(m_problem, variable);
    ss_type::iterator si = m_scores.find(&variable);

    if (si == m_scores.end())
        m_scores.insert(pair<const Variable*, double>(&variable, s));
    else
        si->second = s;
}


static wstring
getAttributeValue(const xml::Node& node, const wstring& name)
{
    return node.findAttribute(xml::QName(name), false, true)->value();
}


static csp::Value*
getValue(const csp::Variable& variable, const wstring& name)
{
    Domain::const_iterator di = variable.beginValues();
    Domain::const_iterator die = variable.endValues();
    csp::values::String value(name);
    for (; di != die; ++di)
        if ((**di).equal(value))
            return *di;

    // Value `name' has been removed from the domain already when the
    // domain has been restricted to match the scenario file.
    return 0;
}


bool
Objective::isSatisfied() const
{
    m_calls++;
    double maxProbability = static_cast<Problem*>(m_problem)->maxProbability();

    bool success = maxProbability > m_threshold;

    if (!success)
    {
        m_failures++;
#ifndef NDEBUG
        // NOTE: Without the use of the wstring, the ILOG simply won't
        // print anything.  GLIBC problem?
        wostringstream wos;
        wos << L"Objective function " << this << " failed: "
            << setprecision(32) << maxProbability
            << L" <= " << m_threshold;
        wstring message = wos.str();
        ILOG(Debug, message);
#endif
    }
    return success;
}


void*
Objective::getState() const
{
    return static_cast<void*>(new double(m_threshold));
}


void
Objective::restoreState(void* state)
{
    m_threshold = *static_cast<double*>(state);
}


void
Objective::clearState(void* state) const
{
    delete static_cast<double*>(state);
}


void
Problem::constructor(bool quiet)
{
    hash_map<wstring, wstring> presets;

    if (m_xmlScenarioFile != L"")
    {
        try
        {
            using namespace xml;
            Document document(m_xmlScenarioFile);
            document.check();
            Node* node = document.node(L"SCSP");

            // Mode variables and commands.
            vector<Node*> variables;
            node->query(variables, L"variables", L"variable", 0);
            if (!quiet)
                ILOG(csp::Info,
                     L"Spheres Modes/Commands Variables: " << variables.size());
            for (size_t i = 0; i < variables.size(); i++)
            {
                wstring name = getAttributeValue(*variables[i], L"NAME");
                wstring value = getAttributeValue(*variables[i], L"VALUE");
                // An empty value means the domain contains all the
                // initial values, so we just ignore the variable.
                if (value != L"")
                {
                    ILOG(csp::Debug0,
                         L"Variable " << name <<
                         L" has been pre-assigned to: " << value);
                    presets.insert(pair<wstring, wstring>(name, value));
                }
            }
        }
        catch (xml::GenericError& e)
        {
            ILOG(Error,
                 m_xmlScenarioFile << L":" << e.stopLine() << L": " <<
                 e.name() << L": " << e.function() << L"(" <<
                 e.parameters() << L"): " << e.message());
            abort();
        }
        catch (xml::GenericException& e)
        {
            ILOG(Error, m_xmlScenarioFile << L": " << e.logMessage());
            abort();
        }
        catch (exception& e)
        {
            ILOG(Error,
                 m_xmlScenarioFile << L": " << L"exception(" <<
                 xml::ustring2wstring(e.what()) << L")");
            abort();
        }
        catch (...)
        {
            ILOG(Error, m_xmlScenarioFile << L": " << L"unknown exception");
            abort();
        }
    }
    else
    {
        ILOG(Warning, L"No scenario file given!");
    }

    try
    {
        using namespace xml;
        Document document(m_xmlModelFile);
        document.check();
        Node* node = document.node(L"SCSP");

        // Domains.
        vector<Node*> domains;
        node->query(domains, L"domains", L"domain", 0);
        if (!quiet)
            ILOG(csp::Info, L"Spheres Domains: " << domains.size());

        // Variables.
        vector<Node*> variables;
        node->query(variables, L"variables", L"variable", 0);
        if (!quiet)
            ILOG(csp::Info, L"Spheres Variables: " << variables.size());
        for (size_t i = 0; i < variables.size(); i++)
        {
            Variable& variable = *new Variable(
                *this, getAttributeValue(*variables[i], L"NAME"));
            const wstring domainAttributeValue =
                getAttributeValue(*variables[i], L"DOMAIN");

            // Check if the variable is preset.
            hash_map<wstring, wstring>::const_iterator hi =
                presets.find(variable.name());
            if (hi != presets.end())
            {
                wstring value = (*hi).second;
                variable.add(value);
                ILOG(csp::Debug0,
                     L"Variable " << variable.name() <<
                     L" found in presets with value " << value);
            }
            else
            {
                // Not particularly efficient... :-(
                for (size_t d = 0; d < domains.size(); d++)
                {
                    wstring domainName =
                        getAttributeValue(*domains[d], L"NAME");
                    if (domainName == domainAttributeValue)
                    {
                        vector<Node*> values;
                        domains[d]->query(values, L"value", 0);
                        for (size_t j = 0; j < values.size(); j++)
                            variable.add(
                                getAttributeValue(*values[j], L"NAME"));
                        break;
                    }
                }

                ILOG(csp::Debug0,
                     L"Variable " << variable.name() <<
                     L" has been initialized to its full domain: " <<
                     variable.domain());
            }

            add(variable);
            ILOG(csp::Debug0,
                 L"Variable " << variable.name() <<
                 L"(" << variable.id() << L")" <<
                 L" has the following domain: " << variable.domain());
        }

        // Constraints.
        vector<Node*> constraints;
        node->query(constraints, L"constraints", L"constraint", 0);
        if (!quiet)
            ILOG(csp::Info, L"Spheres Constraints: " << constraints.size());
        for (size_t i = 0; i < constraints.size(); i++)
        {
            Constraint& table =
                *new Constraint(getAttributeValue(*constraints[i], L"NAME"));
            add(table);
            ILOG(csp::Debug0,
                 L"Table Constraint " << table.name() <<
                 L"(" << table.id() << L"):");

            // Add the variables.
            vector<Node*> arguments;
            constraints[i]->query(arguments, L"arguments", L"argument", 0);
            vector<csp::Variable*> variables(arguments.size());
            for (size_t j = 0; j < arguments.size(); j++)
            {
                wstring name = getAttributeValue(*arguments[j], L"NAME");
                Problem::variable_iterator vi = this->beginVariables();
                Problem::variable_iterator vie = this->endVariables();
                for (; vi != vie; ++vi)
                {
                    if (name == (*vi)->name())
                    {
                        static_cast<csp::Constraint*>(&table)->add(**vi);
                        (**vi).add(table);
                        variables[j] = *vi;
                        break;
                    }
                }
            }

            // Add the allowed tuples.
            vector<Node*> tuples;
            constraints[i]->query(tuples, L"tuples", L"tuple", 0);
            for (size_t t = 0; t < tuples.size(); t++)
            {
                vector<Node*> assignments;
                tuples[t]->query(assignments, L"assignment", 0);

                vector<csp::Value*> values(assignments.size());
                size_t a;
                for (a = 0; a < assignments.size(); a++)
                {
                    values[a] = getValue(
                        *variables[a],
                        getAttributeValue(*assignments[a], L"VALUE"));
                    if (values[a] == 0)
                        break;
                    
                }
                if (a < assignments.size())
                {
                    // Tuple is incomplete and will not be allowed
                    // given the way the domains of the variables
                    // involved have been restricted by the scenario.
                    continue;
                }

                double probability =
                    wstring2double(getAttributeValue(*tuples[t], L"VALUE"));
                assert(0 <= probability && probability <= 1);

                Tuple& tuple = *new Tuple(values, probability);
                tuple.sort(variables);
                ILOG(csp::Debug0,
                     L"Tuple " << tuple <<
                     L" (" << values.size() <<
                     L" values), probability=" << probability);
                table.add(tuple);
            }
            table.close();
            ILOG(csp::Debug,
                 L"Table constraint " << table.name() <<
                 L"(" << table.id() << L")" <<
                 L" (" << table.consistentTuples() << L" tuples):" << endl <<
                 table);
        }
    }
    catch (xml::GenericError& e)
    {
        ILOG(Error,
             m_xmlModelFile << L":" << e.stopLine() << L": " <<
             e.name() << L": " << e.function() << L"(" <<
             e.parameters() << L"): " << e.message());
        abort();
    }
    catch (xml::GenericException& e)
    {
        ILOG(Error, m_xmlModelFile << L": " << e.logMessage());
        abort();
    }
    catch (exception& e)
    {
        ILOG(Error,
             m_xmlModelFile << L": " << L"exception(" <<
             xml::ustring2wstring(e.what()) << L")");
        abort();
    }
    catch (...)
    {
        ILOG(Error, m_xmlModelFile << L": " << L"unknown exception");
        abort();
    }
}


Problem::Problem(
    csp::RandomSequence& randomSequence,
    const wstring& xmlModelFile,
    const wstring& xmlScenarioFile) :
    csp::Problem(randomSequence),
    m_xmlModelFile(xmlModelFile),
    m_xmlScenarioFile(xmlScenarioFile)
{
    constructor(false);
}


Problem::Problem(const Problem& problem) :
    csp::Problem(problem),
    m_xmlModelFile(problem.m_xmlModelFile),
    m_xmlScenarioFile(problem.m_xmlScenarioFile)
{
    // Since `constructor()' doesn't use random numbers, calling
    // `constructor()' will achieve the same thing as cloning
    // `problem'.
    constructor(true);
}


double
Problem::probability(
    bool
#ifndef NDEBUG
    assertInstantiated
#endif
        ) const
{
    double probability = 1;
    constraint_iterator ci = beginConstraints();
    constraint_iterator cie = endConstraints();
    for (; ci != cie; ++ci)
    {
        const Constraint* constraint = dynamic_cast<const Constraint*>(*ci);
        if (constraint)
        {
            // Only consider the probability of the table-based
            // constraints, i.e. avoid the constraints included for
            // the purpose of enforcing a probability greater than a
            // certain number.
            assert(!assertInstantiated || constraint->consistentTuples() == 1);
            probability *= constraint->probability();
        }
    }

    return probability;
}


double
Problem::minProbability() const
{
    double minProbability = 1;
    constraint_iterator ci = beginConstraints();
    constraint_iterator cie = endConstraints();
    for (; ci != cie; ++ci)
    {
        const Constraint* constraint = dynamic_cast<const Constraint*>(*ci);
        if (constraint)
        {
            // Only consider the probability of the table-based
            // constraints, i.e. avoid the constraints included for
            // the purpose of enforcing a probability greater than a
            // certain number.
            minProbability *= constraint->minProbability();
        }
    }

    return minProbability;
}


double
Problem::maxProbability() const
{
    double maxProbability = 1;
    constraint_iterator ci = beginConstraints();
    constraint_iterator cie = endConstraints();
    for (; ci != cie; ++ci)
    {
        const Constraint* constraint = dynamic_cast<const Constraint*>(*ci);
        if (constraint)
        {
            // Only consider the probability of the table-based
            // constraints, i.e. avoid the constraints included for
            // the purpose of enforcing a probability greater than a
            // certain number.
            maxProbability *= constraint->maxProbability();
        }
    }

    return maxProbability;
}


wostream&
Problem::printSolution(wostream& wos) const
{
    bool tty = csp::Log::outputToTTY();

    if (tty)
        wos << endl;

    variable_iterator vi = beginVariables();
    variable_iterator vie = endVariables();
    variable_iterator next;
    for (; vi != vie; ++vi)
    {
        next = vi;
        ++next;

        if (tty)
            wos << L"    ";

        wos << (*vi)->name() << L"(" << (*vi)->id();

        if (tty)
            wos << L") = ";
        else
            wos << L")=";

        wos << (*vi)->value();

        if (next != vie)
            if (tty)
                wos << endl;
            else
                wos << L" ";
    }

    if (tty)
        wos << endl << L"    Probability = ";
    else
        wos << L" [";

    wos << scientific << setprecision(32) << probability(true);

    if (!tty)
        wos << L"]";

    return wos;
}


double
Constraint::probability() const
{
    double probability = 1;

    for (size_t n = tuples(), i = 0; i < n; i++)
        if (isConsistent(i))
        {
            const Tuple& tuple =
                static_cast<const Tuple&>(Constraint::tuple(i));
            double tupleProbability = tuple.probability();
            assert (0 <= tupleProbability && tupleProbability <= 1);
            probability *= tupleProbability;
        }

    return probability;
}


double
Constraint::probability(csp::Variable& variable, csp::Value& value) const
{
    csp::Domain& domain = variable.domain();
    csp::Domain tmp(static_cast<csp::Value&>(value));
    domain.swap(tmp);
    double probability = Constraint::probability();
    domain.swap(tmp);
    return probability;
}


double
Constraint::minProbability() const
{
    double minProbability = 0;

    for (size_t n = tuples(), i = 0; i < n; i++)
        if (isConsistent(i))
        {
            const Tuple& tuple =
                static_cast<const Tuple&>(Constraint::tuple(i));
            double tupleProbability = tuple.probability();
            assert (0 <= tupleProbability && tupleProbability <= 1);
            if (tupleProbability < minProbability)
                minProbability = tupleProbability;
        }

    return minProbability;
}


double
Constraint::minProbability(csp::Variable& variable, csp::Value& value) const
{
    csp::Domain& domain = variable.domain();
    csp::Domain tmp(static_cast<csp::Value&>(value));
    domain.swap(tmp);
    double probability = Constraint::minProbability();
    domain.swap(tmp);
    return probability;
}


double
Constraint::maxProbability() const
{
    double maxProbability = 0;

    for (size_t n = tuples(), i = 0; i < n; i++)
        if (isConsistent(i))
        {
            const Tuple& tuple =
                static_cast<const Tuple&>(Constraint::tuple(i));
            double tupleProbability = tuple.probability();
            assert (0 <= tupleProbability && tupleProbability <= 1);
            if (tupleProbability > maxProbability)
                maxProbability = tupleProbability;
        }

    return maxProbability;
}


double
Constraint::maxProbability(csp::Variable& variable, csp::Value& value) const
{
    csp::Domain& domain = variable.domain();
    csp::Domain tmp(static_cast<csp::Value&>(value));
    domain.swap(tmp);
    double probability = Constraint::maxProbability();
    domain.swap(tmp);
    return probability;
}


Score::Score(
    csp::Solver& solver,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence,
    Preference preference) :
    VariableOrderingHeuristic(
        wstring((preference == Minimum) ? L"Minimum" : L"Maximum") +
        L" Score (" +
        wstring((preference == Minimum) ? L"m" : L"M") + L"s)",
        solver,
        intervals,
        quality,
        equivalence),
    m_preference(preference),
    m_scores(static_cast<Problem&>(solver.problem())),
    m_compareLT(m_scores),
    m_compareGT(m_scores),
    m_compareEQ(m_scores)
{
}


void
Score::select(csp::vlist_type& selectable, csp::vlist_type& selected)
{
    ILOG(Debug1, L"Selecting a variable from [" <<
         printIds(selectable) << L"]");
    assert(!csp::g_predictable || isSortedById(selectable));

    if (m_quality < 1 || m_equivalence > 0)
    {
        m_compareEQ.reset();

        if (m_preference == Minimum)
            advancedSelect(selectable, selected, m_compareLT, m_compareEQ);
        else
            advancedSelect(selectable, selected, m_compareGT, m_compareEQ);

        clearCache();
        return;
    }

    size_t nSelected = 0;
    double worstScore = (m_preference == Minimum) ? DBL_MAX : 0;
    double bestScore = worstScore;

    csp::vlist_iterator i = selectable.begin();
    csp::vlist_iterator e = selectable.end();
    for (csp::vlist_iterator next; i != e; i = next)
    {
        next = i; ++next;
        double score = currentScore2(
            static_cast<Problem&>(m_solver.problem()),
            *dynamic_cast<Variable*>(*i));

        bool better = (m_preference == Minimum) ?
            (score < bestScore) :
            (score > bestScore);

        if (better)
        {
            csp::merge<csp::Variable>(selectable, selected);
            bestScore = score;
            csp::merge<csp::Variable>(selected, selectable, i);
            nSelected = 1;
        }
        else if (score == bestScore)
        {
            csp::merge<csp::Variable>(selected, selectable, i);
            nSelected++;
        }
    }

    m_selectionSizes[nSelected]++;

    // Neither 0 nor DBL_MAX are possible.
    assert(bestScore != worstScore);

    assert(!csp::g_predictable || isSortedById(selectable));
    assert(!csp::g_predictable || isSortedById(selected));
    assert(!selected.empty());
//    ILOG(Error, L"-----> Selected variables [" <<
//         printIds(selected) << L"] bestScore=" << bestScore);
}


CSP_NAMESPACE_END(Spheres);
