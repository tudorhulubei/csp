// Puzzle.cc -- The Puzzle problem represented as a CSP.

/*
 * Copyright (C) 2003-2004 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Puzzle.cc,v 1.13 2006/05/04 18:45:38 tudor Exp $

// Always first header, it may be precompiled.
#include <mycsp.h>

#include <stdexcept>
#include "Puzzle.h"


#define ILOG(level, message) CSP_LOG(L"Puzzle", level, message)


CSP_NAMESPACE_BEGIN(Puzzle);


bool
NonConsecutiveConstraint::check() const
{
    variable_iterator vi = beginVariables();
    const Variable& var0 = static_cast<const Variable&>(**vi++);
    const Variable& var1 = static_cast<const Variable&>(**vi);

    const Value& val0 = var0.value();
    const Value& val1 = var1.value();

//    ILOG(Debug, L"NonConsecutiveConstraint(" <<
//         var0.index() << L"(" << int(val0) << L"), " <<
//         var1.index() << L"(" << int(val1) << L"))");
    return (abs(val1 - val0) != 1);
}


bool
DifferentConstraint::check() const
{
    variable_iterator vi = beginVariables();
    const Variable& var0 = static_cast<const Variable&>(**vi++);
    const Variable& var1 = static_cast<const Variable&>(**vi);

    const Value& val0 = var0.value();
    const Value& val1 = var1.value();

//    ILOG(Debug, L"DifferentConstraint(" <<
//         var0.index() << L"(" << int(val0) << L"), " <<
//         var1.index() << L"(" << int(val1) << L"))");
    return (val0 != val1);
}


void
Problem::addNonConsecutiveConstraint(int index0, int index1)
{
//    ILOG(Debug, L"addNCC(" << index0 << L", " << index1 << L")");
    NonConsecutiveConstraint& c = *new NonConsecutiveConstraint();
    csp::Variable& variable0 = *m_nodes[index0];
    csp::Variable& variable1 = *m_nodes[index1];
    add(c);
    c.add(variable0);
    c.add(variable1);
    variable0.add(c);
    variable1.add(c);
    c.close();
}


void
Problem::addDifferentConstraint(int index0, int index1)
{
//    ILOG(Debug, L"addDC(" << index0 << L", " << index1 << L")");
    DifferentConstraint& c = *new DifferentConstraint();
    csp::Variable& variable0 = *m_nodes[index0];
    csp::Variable& variable1 = *m_nodes[index1];
    add(c);
    c.add(variable0);
    c.add(variable1);
    variable0.add(c);
    variable1.add(c);
    c.close();
}


void
Problem::constructor(/*int puzzle*/)
{
#if 0
    if (puzzle <= 0)
        throw invalid_argument(
            string(__FUNCTION__) +
            "(): invalid number of variables");
#endif

    // This is indeed hard-coded.
    int nodes = 8;

    // Create variables for the puzzle.
    for (int i = 0; i < nodes; i++)
    {
        Variable& variable = *new Variable(*this, 0, nodes - 1, i);
        add(variable);
        m_nodes.push_back(&variable);
    }

    // Create the constraints enforcing non-consecutive values.
    addNonConsecutiveConstraint(0, 1);
    addNonConsecutiveConstraint(0, 2);
    addNonConsecutiveConstraint(0, 3);
    addNonConsecutiveConstraint(0, 4);
    addNonConsecutiveConstraint(1, 3);
    addNonConsecutiveConstraint(1, 4);
    addNonConsecutiveConstraint(1, 5);
    addNonConsecutiveConstraint(2, 3);
    addNonConsecutiveConstraint(2, 6);
    addNonConsecutiveConstraint(3, 4);
    addNonConsecutiveConstraint(3, 6);
    addNonConsecutiveConstraint(3, 7);
    addNonConsecutiveConstraint(4, 5);
    addNonConsecutiveConstraint(4, 6);
    addNonConsecutiveConstraint(4, 7);
    addNonConsecutiveConstraint(5, 7);
    addNonConsecutiveConstraint(6, 7);

    // Create the constraints enforcing all-diff.
    for (int i = 0; i < nodes; i++)
        for (int j = i + 1; j < nodes; j++)
            addDifferentConstraint(i, j);
}


Problem::Problem(csp::RandomSequence& randomSequence/*int puzzle*/) :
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

    wos << endl
        << L"     "
        << L"[" << int(m_nodes[0]->value()) << L"]"
        << L"--"
        << L"[" << int(m_nodes[1]->value()) << L"]"
        << endl
        << L"     /|\\  /|\\   " << endl
        << L"    / | \\/ | \\  " << endl
        << L"   /  | /\\ |  \\ " << endl
        << L"  /   |/  \\|   \\" << endl
        << L"[" << int(m_nodes[2]->value()) << L"]"
        << L"--"
        << L"[" << int(m_nodes[3]->value()) << L"]"
        << L"--"
        << L"[" << int(m_nodes[4]->value()) << L"]"
        << L"--"
        << L"[" << int(m_nodes[5]->value()) << L"]"
        << endl
        << L"  \\   |\\  /|   /" << endl
        << L"   \\  | \\/ |  / " << endl
        << L"    \\ | /\\ | /  " << endl
        << L"     \\|/  \\|/   " << endl
        << L"     "
        << L"[" << int(m_nodes[6]->value()) << L"]"
        << L"--"
        << L"[" << int(m_nodes[7]->value()) << L"]";

    return wos;
}


CSP_NAMESPACE_END(Puzzle);
