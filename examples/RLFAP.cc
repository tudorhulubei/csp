// RLFAP.cc: Implementation of the Radio Link Frequency Assignment Problem.

/*
 * Copyright (C) 2004-2005 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: RLFAP.cc,v 1.34 2010/04/17 21:44:00 tudor Exp $

// Always first header, it may be precompiled.
#include <mycsp.h>

#include <stdexcept>
#include "Conversions.h"
#include "RLFAP.h"


#define ILOG(level, message) CSP_LOG(L"RLFAP", level, message)


CSP_NAMESPACE_BEGIN(RLFAP);


bool
DistanceConstraint::check() const
{
    variable_iterator vi = beginVariables();
    const Variable& var0 = static_cast<const Variable&>(**vi++);
    const Variable& var1 = static_cast<const Variable&>(**vi);

    const Value& val0 = var0.value();
    const Value& val1 = var1.value();

//    ILOG(Debug, L"DistanceConstraint(" <<
//         var0.index() << L"(" << int(val0) << L"), " <<
//         var1.index() << L"(" << int(val1) << L"))");
    return (abs(val1 - val0) > m_distance);
}


bool
EqualityConstraint::check() const
{
    variable_iterator vi = beginVariables();
    const Variable& var0 = static_cast<const Variable&>(**vi++);
    const Variable& var1 = static_cast<const Variable&>(**vi);

    const Value& val0 = var0.value();
    const Value& val1 = var1.value();

//    ILOG(Debug, L"EqualityConstraint(" <<
//         var0.index() << L"(" << int(val0) << L"), " <<
//         var1.index() << L"(" << int(val1) << L"))");
    return (abs(val1 - val0) == m_distance);
}


Variable::Variable(
    const Problem& problem,
    const vector<csp::values::Int>& array,
    const wstring& name) :
    Int(problem, array),
    m_name(name),
    m_isBackdoor(false),
    m_isBackdoorKey(false),
    m_isBranching(false)
{
    // Make a copy of the domain.
}


int
Objective::minimumLargestValue() const
{
    int maxValue = INT_MIN;

    assert(m_problem);
    csp::Problem::variable_iterator vi = m_problem->beginVariables();
    csp::Problem::variable_iterator vie = m_problem->endVariables();
    for (; vi != vie; ++vi)
    {
        // Find the minimum value in the domain of the current variable.
        int minValue = INT_MAX;
        const Domain& domain = (*vi)->domain();
        Domain::const_iterator di = domain.begin();
        Domain::const_iterator die = domain.end();
        for (; di != die; ++di)
        {
            Value& value = static_cast<Value&>(**di);
            if (value < minValue)
                minValue = value;
        }

        if (minValue > maxValue)
            maxValue = minValue;
    }

    ILOG(Debug, L"minimumLargestValue()=" << maxValue);
    return maxValue;
}


bool
Objective::isSatisfied() const
{
    m_calls++;
    int value = minimumLargestValue();
    bool success = value > m_threshold;

    if (!success)
    {
        m_failures++;
        // NOTE: Without the use of the wstring, the ILOG simply won't
        // print anything.  GLIBC problem?
#ifndef NDEBUG
        wostringstream wos;
        wos << L"Objective function " << this << " failed: "
            << setprecision(32) << value
            << L" <= " << m_threshold;
        wstring message = wos.str();
        ILOG(Debug0, message);
#endif
    }

    return success;
}


void*
Objective::getState() const
{
    return static_cast<void*>(new int(m_threshold));
}


void
Objective::restoreState(void* state)
{
    m_threshold = *static_cast<int*>(state);
}


void
Objective::clearState(void* state) const
{
    delete static_cast<int*>(state);
}


void
Problem::addDistanceConstraint(int index0, int index1, int distance)
{
    DistanceConstraint& c = *new DistanceConstraint(distance);
    csp::Variable& variable0 = *m_nodes[m_position[index0]];
    csp::Variable& variable1 = *m_nodes[m_position[index1]];
    add(c);
    c.add(variable0);
    c.add(variable1);
    variable0.add(c);
    variable1.add(c);
    c.close();
}


void
Problem::addEqualityConstraint(int index0, int index1, int distance)
{
    EqualityConstraint& c = *new EqualityConstraint(distance);
    csp::Variable& variable0 = *m_nodes[m_position[index0]];
    csp::Variable& variable1 = *m_nodes[m_position[index1]];
    add(c);
    c.add(variable0);
    c.add(variable1);
    variable0.add(c);
    variable1.add(c);
    c.close();
}


void
Problem::assignBackdoorVariable(csp::id_t variableId, csp::id_t valueId)
{
    csp::Variable& variable = Problem::variable(variableId);
    csp::Domain& domain = variable.domain();
    csp::Value& value = variable.value(valueId);
    Domain::iterator i = find(domain.begin(), domain.end(), &value);
    assert(i != domain.end());
    domain.erase(i);
    Domain copy;
    copy.swap(domain);
    variable.saveDiffs();
    variable.addDiffs(copy);
    domain.push_back(&value);
}


void
Problem::unassignBackdoor()
{
    // FIXME: Unfinished code.  The idea was to make --backdoor take
    // an optional parameter in the exact same form used by
    // printBackdoor(): "variable0=value0,variable1=value1,...".
    // Should such a parameter be given, the backdoor would be
    // assigned and search performed on the modified problem, to
    // verify that indeed the search is backtrack free.  Not sure it
    // is really useful, which is why it remained unfinished.
    Problem::variable(139).restoreDiffs();
    Problem::variable(141).restoreDiffs();
    Problem::variable(62).restoreDiffs();
}


void
Problem::assignBackdoor()
{
    assignBackdoorVariable(139, 19);
    assignBackdoorVariable(141, 33);
    assignBackdoorVariable(62, 22);
}


void
Problem::constructor(const wstring& dataDirectory)
{
    // Crappy way of doing things.
    const int MaxLine = 16384;
    wchar_t line[16384];// = new wchar_t(MaxLine);
    //assert(line);

    m_dataDirectory = dataDirectory;
    wstring domainsFileName = dataDirectory + L"/dom.txt";
    wstring variablesFileName = dataDirectory + L"/var.txt";
    wstring constraintsFileName = dataDirectory + L"/ctr.txt";

    // Read in the domains.  Each variable will have to make its own copy.
    wifstream domainsFile(wstring2string(domainsFileName).c_str());
    if (!domainsFile)
    {
        ILOG(Error,
             L"Domains description file " <<
             domainsFileName << " not found");
        exit(13);
    }

    int domainIndex;
    vector<vector<csp::values::Int> > arrays;

    if (domainsFile.getline(line, MaxLine - 1))
    {
        wistringstream is(line);
        is >> domainIndex;
        if (domainIndex != 0)
        {
            ILOG(Error, L"Invalid first line in domain file `" <<
                 domainsFileName << L"'");
            exit(13);
        }
    }
    else
    {
        ILOG(Error, L"Can't locate first line in domain file `" <<
             domainsFileName << L"'");
        exit(13);
    }

    for (domainIndex = 1;
         domainsFile.getline(line, MaxLine - 1);
         domainIndex++)
    {
        wistringstream is(line);

        int tmp;
        is >> tmp;
        if (domainIndex != tmp)
        {
            ILOG(Error, L"Line " << domainIndex <<
                 L" is invalid in domain file `" << domainsFileName << L"'");
            exit(13);
        }

        arrays.resize(domainIndex + 1);
        int value;
        while (is >> value)
            arrays[domainIndex].push_back(value);
    }
    domainsFile.close();

    // Create an array of colors to be assigned to variables.
    vector<wstring> colors;
    colors.push_back(L"black");
    colors.push_back(L"blue"); // In use by: SCEN11.
    colors.push_back(L"magenta");
    colors.push_back(L"orange"); // In use by: SCEN11.
    colors.push_back(L"yellow"); // In use by: SCEN11.
    colors.push_back(L"green"); // In use by: SCEN11.
    colors.push_back(L"brown");
    colors.push_back(L"cyan"); // In use by: SCEN11.
    colors.push_back(L"purple");
    colors.push_back(L"darkgray");
    colors.push_back(L"lightgray");

    // Read in the variable, assign them domains.
    wifstream variablesFile(wstring2string(variablesFileName).c_str());
    if (!variablesFile)
    {
        ILOG(Error,
             L"Variables description file " <<
             variablesFileName << L" not found");
        exit(13);
    }
    while (variablesFile.getline(line, MaxLine - 1))
    {
        wistringstream is(line);

        int variableIndex;
        is >> variableIndex >> domainIndex;

        assert(0 < domainIndex &&
               static_cast<size_t>(domainIndex) < arrays.size());
        Variable& variable = *new Variable(
            *this, arrays[domainIndex], int2wstring(variableIndex));
        add(variable);
        variable.setColor(colors[domainIndex % colors.size()]);
        m_position.insert(pair<int, int>(variableIndex, m_nodes.size()));
        m_nodes.push_back(&variable);
    }
    variablesFile.close();

    wifstream constraintsFile(wstring2string(constraintsFileName).c_str());
    if (!constraintsFile)
    {
        ILOG(Error, L"Constraints description file " <<
             constraintsFileName << L" not found");
        exit(13);
    }
    while (constraintsFile.getline(line, MaxLine - 1))
    {
        wistringstream is(line);

        int firstVariableIndex;
        int secondVariableIndex;
        wchar_t constraintType;
        wchar_t operatorType;
        int deviation;

        is >> firstVariableIndex
           >> secondVariableIndex
           >> constraintType
           >> operatorType
           >> deviation;

        assert(constraintType == L'D' ||
               constraintType == L'C' ||
               constraintType == L'F' ||
               constraintType == L'P' ||
               constraintType == L'L');

        if (operatorType == L'>')
        {
            if ((m_position.find(firstVariableIndex) != m_position.end()) &&
                (m_position.find(secondVariableIndex) != m_position.end()))
                addDistanceConstraint(
                    firstVariableIndex,
                    secondVariableIndex,
                    deviation);
            else
                ILOG(Debug, L"Distance constraint `" <<
                     firstVariableIndex << L" " <<
                     secondVariableIndex << L" " <<
                     constraintType << L" " <<
                     operatorType << L" " <<
                     deviation << L"' ignored!");
        }
        else if (operatorType == L'=')
        {
            if ((m_position.find(firstVariableIndex) != m_position.end()) &&
                (m_position.find(secondVariableIndex) != m_position.end()))
                addEqualityConstraint(
                    firstVariableIndex,
                    secondVariableIndex,
                    deviation);
            else
                ILOG(Debug, L"Equality constraint `" <<
                     firstVariableIndex << L" " <<
                     secondVariableIndex << L" " <<
                     constraintType << L" " <<
                     operatorType << L" " <<
                     deviation << L"' ignored!");
        }
        else
        {
            wstring ots;
            ots.push_back(operatorType);
            ILOG(Error, L"Invalid operator type `" << ots << L"'");
            exit(13);
        }
    }
    constraintsFile.close();

    //delete line;

    //assignBackdoor();
}


Problem::Problem(
    csp::RandomSequence& randomSequence,
    const wstring& dataDirectory) :
    csp::Problem(randomSequence)
{
    constructor(dataDirectory);
}


Problem::Problem(const Problem& problem) :
    csp::Problem(problem)
{
    // Since `constructor()' doesn't use random numbers, calling
    // `constructor()' will achieve the same thing as cloning
    // `problem'.
    constructor(problem.m_dataDirectory);
}


Problem::~Problem()
{
    //unassignBackdoor();
}


wostream&
Problem::print(wostream& wos) const
{
    wos << L"Problem: RLFAP" << endl;
    csp::Problem::print(wos);
    return wos;
}


wostream&
Problem::printSolution(wostream& wos) const
{
    wos << endl;
    variable_iterator vi = beginVariables();
    variable_iterator vie = endVariables();
    variable_iterator next;
    for (; vi != vie; vi = next)
    {
        next = vi;
        ++next;
        wos << L"  variable " << (*vi)->name()
            << L"(id=" << (*vi)->id() << L") = "
            << int(*dynamic_cast<csp::values::Int*>(&(*vi)->value()));
        if (next != vie)
            wos << endl;
    }

    return wos;
}


CSP_NAMESPACE_END(Puzzle);
