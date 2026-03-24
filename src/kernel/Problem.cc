// Problem.cc -- The implementation of the base class of all the
// Constraint Satisfaction Problems.

/*
 * Copyright (C) 1997,1998 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Problem.cc,v 1.71 2006/08/10 17:51:04 tudor Exp $

#include <csp.h>


CSP_NAMESPACE_BEGIN(csp);


#define ILOG(level, message) CSP_LOG(L"csp::Problem", level, message)


Problem::Problem(RandomSequence& randomSequence) :
    m_nextVariableId(0),
    m_nextConstraintId(0),
    m_nextSolutionId(0),
    m_randomSequence(randomSequence)
{
    m_randomSequence.setMode(false);
}


Problem::Problem(const Problem& problem) :
    m_nextVariableId(0),
    m_nextConstraintId(0),
    m_nextSolutionId(0),
    m_randomSequence(problem.m_randomSequence)
{
    m_randomSequence.setMode(true);
}


Problem::~Problem()
{
    delete_hash(m_constraints);
    delete_hash(m_variables);
    delete_hash(m_solutions);
}


wstring
Problem::signature() const
{
    wostringstream wos;

    variable_iterator vi = beginVariables();
    variable_iterator vie = endVariables();
    for (; vi != vie; ++vi)
        wos << static_cast<Variable&>(**vi) << endl;

    constraint_iterator ci = beginConstraints();
    constraint_iterator cie = endConstraints();
    for (; ci != cie; ++ci)
        wos << static_cast<Constraint&>(**ci) << endl;

    return wos.str();
}


void
Problem::init()
{
    for_each(m_constraints.begin(), m_constraints.end(),
             mem_fun(&Constraint::init));

    for_each(m_variables.begin(), m_variables.end(),
             mem_fun(&Variable::init));
}


void
Problem::done()
{
    for_each(m_constraints.begin(), m_constraints.end(),
             mem_fun(&Constraint::done));

    for_each(m_variables.begin(), m_variables.end(),
             mem_fun(&Variable::done));
}


Variable&
Problem::variable(id_t id)
{
    vhash_type::iterator i = m_variables.begin();
    vhash_type::iterator e = m_variables.end();
    for (; i != e; ++i)
        if ((**i).id() == id)
            return **i;

    // FIXME: We should throw an exception here.
    return *static_cast<Variable*>(0);
}


const Variable&
Problem::variable(id_t id) const
{
    vhash_type::const_iterator i = m_variables.begin();
    vhash_type::const_iterator e = m_variables.end();
    for (; i != e; ++i)
        if ((**i).id() == id)
            return **i;

    // FIXME: We should throw an exception here.
    return *static_cast<const Variable*>(0);
}


Constraint&
Problem::constraint(id_t id)
{
    chash_type::iterator i = m_constraints.begin();
    chash_type::iterator e = m_constraints.end();
    for (; i != e; ++i)
        if ((**i).id() == id)
            return **i;

    // FIXME: We should throw an exception here.
    return *static_cast<Constraint*>(0);
}


const Constraint&
Problem::constraint(id_t id) const
{
    chash_type::const_iterator i = m_constraints.begin();
    chash_type::const_iterator e = m_constraints.end();
    for (; i != e; ++i)
        if ((**i).id() == id)
            return **i;

    // FIXME: We should throw an exception here.
    return *static_cast<const Constraint*>(0);
}


size_t
Problem::instantiatedVariables() const
{
    size_t n = 0;
    variable_iterator vi = beginVariables();
    variable_iterator vie = endVariables();

    for (; vi != vie; ++vi)
    {
        Variable& variable = **vi;
        if (variable.isInstantiated())
            n++;
    }

    return n;
}


size_t
Problem::uninstantiatedVariables() const
{
    return variables() - instantiatedVariables();
}


size_t
Problem::maxDomainSize() const
{
    size_t maxSize = 0;
    variable_iterator vi = beginVariables();
    variable_iterator vie = endVariables();

    for (; vi != vie; ++vi)
    {
        size_t size = (*vi)->values();
        if (size > maxSize)
            maxSize = size;
    }

    return maxSize;
}


bool
Problem::isInternallyConsistent() const
{
    variable_iterator vi = beginVariables();
    variable_iterator vie = endVariables();

    for (; vi != vie; ++vi)
        if (!(**vi).isInternallyConsistent())
            return false;

    return true;
}


bool
Problem::isGAC() const
{
    constraint_iterator ci = beginConstraints();
    constraint_iterator cie = endConstraints();
    for (; ci != cie; ++ci)
        if (!(**ci).isGAC())
            return false;

    return true;
}


bool
Problem::isSolution() const
{
    if (find_if(beginVariables(), endVariables(),
                not1(mem_fun(&Variable::isInstantiated))) != endVariables())
        return false;

    if (find_if(beginConstraints(), endConstraints(),
                not1(mem_fun(&Constraint::isSatisfied))) != endConstraints())
        return false;

    return true;
}


void
Problem::save(wofstream& wofs) const
{
    ILOG(Info, L"Saving problem...");

    // Save the problem's parameters.
    size_t nVariables = variables();
    size_t nConstraints = constraints();
    wofs << nVariables << L" "
         << nConstraints << L" "
         << endl;

#if 0
    // Save the problem's variables.
    Problem::variable_iterator vi = beginVariables();
    Problem::variable_iterator vie = endVariables();
    for (; vi != vie; ++vi)
    {
        Variable& variable = **vi;
        wofs << variable.id() << L" " << variable.values();
        Domain::const_iterator di = variable.beginValues();
        Domain::const_iterator die = variable.endValues();
        for (; di != die; ++di)
            wofs << L" " << **di;
        wofs << endl;
    }
#endif

    // Save the problem's constraints.
    Problem::constraint_iterator ci = beginConstraints();
    Problem::constraint_iterator cie = endConstraints();
    for (; ci != cie; ++ci)
    {
        Constraint& constraint = **ci;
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
        Variable& variable0 = **vi++;
        Variable& variable1 = **vi;

        Domain::const_iterator di0 = variable0.beginValues();
        Domain::const_iterator di0e = variable0.endValues();
        for (; di0 != di0e; ++di0)
        {
            Domain::const_iterator di1 = variable1.beginValues();
            Domain::const_iterator di1e = variable1.endValues();
            for (; di1 != di1e; ++di1)
                if (constraint.tryOut(variable0, **di0, variable1, **di1))
                    wofs << L"(" << **di0 << L", " << **di1 << L") ";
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
        csp::Value& value = (*vi)->value();
        wofs << value;
        if (next != vie)
            wofs << L" ";
    }

    wofs << endl;
}


Problem::variable_iterator
Problem::add(Variable& variable)
{
    if (variable.id() == NoId)
        variable.setId(m_nextVariableId++);

    pair<variable_iterator, bool> p = m_variables.insert(&variable);
    assert(p.second);
    return p.first;
}


void
Problem::remove(Variable& variable)
{
    vhash_iterator i = m_variables.find(&variable);
    assert(i != m_variables.end());
    assert(*i == &variable);

    Variable::constraint_iterator ci = variable.beginConstraints();
    Variable::constraint_iterator e = variable.endConstraints();
    for (; ci != e; ++ci)
    {
        Constraint& constraint = **ci;
        constraint.remove(variable);
        remove(constraint);
    }

    m_variables.erase(i);
    variable.setId(NoId);
}


Problem::constraint_iterator
Problem::add(Constraint& constraint)
{
    if (constraint.id() == NoId)
        constraint.setId(m_nextConstraintId++);

    pair<constraint_iterator, bool> p = m_constraints.insert(&constraint);
    assert(p.second);
    return p.first;
}


void
Problem::remove(Constraint& constraint)
{
    chash_iterator i = m_constraints.find(&constraint);
    assert(i != m_constraints.end());
    assert(*i == &constraint);

    Constraint::variable_iterator vi = constraint.beginVariables();
    Constraint::variable_iterator e = constraint.endVariables();
    for (; vi != e; ++vi)
        (*vi)->remove(constraint);

    m_constraints.erase(i);
    constraint.setId(NoId);
}


void
Problem::add(Solution& solution)
{
    if (solution.id() == NoId)
        solution.setId(m_nextSolutionId++);

    m_solutions.insert(&solution);
}


void
Problem::openConstraints()
{
    csp::Problem::constraint_iterator ci;
    for (ci = beginConstraints(); ci != endConstraints(); ++ci)
        (**ci).open();
}


void
Problem::closeConstraints()
{
    csp::Problem::constraint_iterator ci;
    for (ci = beginConstraints(); ci != endConstraints(); ++ci)
        (**ci).close();
}


static ulonglong
addTotalCCKS(ulonglong value, const Constraint* constraint)
{
    return value + constraint->checks();
}


ulonglong
Problem::totalCCKS() const
{
    return accumulate(
        beginConstraints(),
        endConstraints(),
        ULLN(0), csp::addTotalCCKS);
}


static ulonglong
addFailedCCKS(ulonglong value, const Constraint* constraint)
{
    return value + constraint->failures();
}


ulonglong
Problem::failedCCKS() const
{
    return accumulate(
        beginConstraints(),
        endConstraints(),
        ULLN(0), csp::addFailedCCKS);
}


ulonglong
Problem::totalPropagations(
    hash_map<size_t, ulonglong>& propagations) const
{
    ulonglong total = 0;
    propagations.clear();

    constraint_iterator i = beginConstraints();
    constraint_iterator e = endConstraints();
    for (; i != e; ++i)
    {
        Constraint& constraint = **i;
        ulonglong n = constraint.propagations();
        propagations[constraint.order()] += n;
        total += n;
    }

    return total;
}


ulonglong
Problem::failedPropagations(
    hash_map<size_t, ulonglong>& failedPropagations) const
{
    ulonglong total = 0;
    failedPropagations.clear();

    constraint_iterator i = beginConstraints();
    constraint_iterator e = endConstraints();
    for (; i != e; ++i)
    {
        Constraint& constraint = **i;
        ulonglong n = constraint.propagationFailures();
        failedPropagations[constraint.order()] += n;
        total += n;
    }

    return total;
}


wostream&
Problem::printSolution(wostream& wos) const
{
    variable_iterator vi = beginVariables();
    variable_iterator vie = endVariables();
    variable_iterator next;
    for (; vi != vie; ++vi)
    {
        next = vi;
        ++next;
        wos << (*vi)->value();

        if (next != vie)
            wos << L" ";
    }

    return wos;
}


wostream&
Problem::print(wostream& wos) const
{
    wos << L"Variables/Constraints: "
        << variables() << L"/" << constraints() << endl;

    return wos;
}


void
Problem::generateGraph(wostream& wos) const
{
    Graph<Problem::variable_iterator, Problem::constraint_iterator>
        graph(
            name(), wos,
            beginVariables(), endVariables(),
            beginConstraints(), endConstraints());
}


CSP_NAMESPACE_END(csp);
