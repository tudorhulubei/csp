// GlobalConstraints.cc -- An example of a problem using global constraints.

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

// $Id: GlobalConstraints.cc,v 1.5 2006/10/19 06:55:29 tudor Exp $

// Always first header, it may be precompiled.
#include <mycsp.h>

#include <stdexcept>
#include "GlobalConstraints.h"


#define ILOG(level, message) CSP_LOG(L"GlobalConstraints", level, message)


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


CSP_NAMESPACE_BEGIN(GlobalConstraints);


void
Problem::fillConstraint(csp::Constraint& constraint, vector<int>& indexes)
{
    add(constraint);

    for (size_t i = 0; i < indexes.size(); i++)
        constraint.add(*m_nodes[i]);
    for (size_t i = 0; i < indexes.size(); i++)
        m_nodes[i]->add(constraint);
}


void
Problem::fillConstraint(csp::Constraint& constraint, ...)
{
    add(constraint);

    vector<int> indexes;
    va_list valist;
    int arg;
    va_start(valist, constraint);
    while ((arg = va_arg(valist, int)) != -1)
        indexes.push_back(arg);
    va_end(valist);

    for (size_t i = 0; i < indexes.size(); i++)
        constraint.add(*m_nodes[i]);
    for (size_t i = 0; i < indexes.size(); i++)
        m_nodes[i]->add(constraint);
}


void
Problem::constructor()
{
    // This is indeed hard-coded.
    int nodes = 3;

    // Create some variables.
    for (int i = 0; i < nodes; i++)
    {
        Variable& variable = *new Variable(*this, 0, nodes - 1, i);
        add(variable);
        m_nodes.push_back(&variable);
    }

    using namespace csp::constraints;
    Table& table0 = *new Table();
    fillConstraint(table0, 0, 1, 2, -1);
    table0.add(*new Tuple(
        &static_cast<csp::Variable*>(m_nodes[0])->value(2),
        &static_cast<csp::Variable*>(m_nodes[1])->value(1),
        &static_cast<csp::Variable*>(m_nodes[2])->value(0),
        0));
    table0.add(*new Tuple(
        &static_cast<csp::Variable*>(m_nodes[0])->value(2),
        &static_cast<csp::Variable*>(m_nodes[1])->value(2),
        &static_cast<csp::Variable*>(m_nodes[2])->value(2),
        0));
    table0.add(*new Tuple(
        &static_cast<csp::Variable*>(m_nodes[0])->value(1),
        &static_cast<csp::Variable*>(m_nodes[1])->value(1),
        &static_cast<csp::Variable*>(m_nodes[2])->value(1),
        0));
    table0.close();
    ILOG(Debug, L"Table:" << endl << table0);

    Table& table1 = *new Table();
    fillConstraint(table1, 0, 1, 2, -1);
    table1.add(*new Tuple(
        &static_cast<csp::Variable*>(m_nodes[0])->value(2),
        &static_cast<csp::Variable*>(m_nodes[1])->value(1),
        &static_cast<csp::Variable*>(m_nodes[2])->value(1),
        0));
    table1.close();
    ILOG(Debug, L"Table:" << endl << table1);
}


Problem::Problem(csp::RandomSequence& randomSequence) :
    csp::Problem(randomSequence)
{
    constructor();
}


Problem::Problem(const Problem& problem) :
    csp::Problem(problem)
{
    // Since `constructor()' doesn't use random numbers, calling
    // `constructor()' will achieve the same thing as cloning
    // `problem'.
    constructor();
}


wostream&
Problem::printSolution(wostream& wos) const
{
    csp::Problem::printSolution(wos);

    for (size_t i = 0; i < m_nodes.size(); i++)
        wos << i << L"=" << int(m_nodes[i]->value()) << endl;

    return wos;
}


CSP_NAMESPACE_END(GlobalConstraints);
