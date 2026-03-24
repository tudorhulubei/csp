// SAT.cc -- The SAT problem represented as a CSP.

/*
 * Copyright (C) 2007 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: SAT.cc,v 1.2 2007/03/07 18:53:23 tudor Exp $

// Always first header, it may be precompiled.
#include <mycsp.h>

#include <stdexcept>
#include "SAT.h"


#define ILOG(level, message) CSP_LOG(L"SAT", level, message)


CSP_NAMESPACE_BEGIN(SAT);


bool
TrivialConstraint::check() const
{
    variable_iterator vi = beginVariables();
    const Variable& variable = static_cast<const Variable&>(**vi);
    const Value& value = variable.value();
    const id_t id = variable.id();
    return (value != int(id % 2));

    // This would allow pretty much any value.  Useful for testing, as
    // it's a bit faster when testing stack limits and other nonsense.
    //return true;
}


void
Problem::addTrivialConstraint(csp::Variable& variable)
{
    //ILOG(Debug, L"addTrivialConstraint(" << variable.id() << L")");
    TrivialConstraint& c = *new TrivialConstraint();
    add(c);
    c.add(variable);
    variable.add(c);
    c.close();
}


void
Problem::constructor(int nVariables)
{
    if (nVariables <= 0)
        throw invalid_argument(
            string(__FUNCTION__) +
            "(): invalid number of variables");

    // Create SAT variables.
    for (int i = 0; i < nVariables; i++)
    {
        Variable& variable = *new Variable(*this, 0, 1);
        add(variable);
    }

    // Create the trivial constraints.
    Problem::variable_iterator i;
    Problem::variable_iterator b = beginVariables();
    Problem::variable_iterator e = endVariables();
    for (i = b; i != e; ++i)
        addTrivialConstraint(**i);
}


Problem::Problem(csp::RandomSequence& randomSequence, int nVariables) :
    csp::Problem(randomSequence)
{
    constructor(nVariables);
}


Problem::Problem(const Problem& problem) :
    csp::Problem(problem)
{
    // Since `constructor()' doesn't use random numbers, calling
    // `constructor()' will achieve the same thing as cloning
    // `problem'.
    constructor(problem.variables());
}


wostream&
Problem::printSolution(wostream& wos) const
{
    csp::Problem::printSolution(wos);
    return wos;
}


CSP_NAMESPACE_END(SAT);
