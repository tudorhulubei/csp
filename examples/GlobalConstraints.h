// GlobalConstraints.h -- An example of a problem using global constraints.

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

// $Id: GlobalConstraints.h,v 1.6 2010/04/17 21:44:00 tudor Exp $

#ifndef _CSP_EXAMPLES_GlobalConstraints_H
#define _CSP_EXAMPLES_GlobalConstraints_H


#include <cstdarg>
#include "values/Int.h"
#include "variables/Int.h"
#include "constraints/Tuple.h"
#include "constraints/Table.h"


CSP_NAMESPACE_BEGIN(GlobalConstraints);


using namespace std;


typedef csp::values::Int Value;
typedef csp::Domain Domain;
class Variable;


class Problem :
    public csp::Problem
{
  public:
    Problem(csp::RandomSequence& randomSequence);
    Problem(const Problem& problem);

    virtual wstring name() const { return L"GlobalConstraints"; }

    void fillConstraint(csp::Constraint& constraint, ...);
    void fillConstraint(csp::Constraint& constraint, vector<int>& indexes);

    virtual wostream& printSolution(wostream& wos) const;

    virtual wostream& print(wostream& wos) const
    {
        wos << L"Problem: GlobalConstraints" << endl;
        return csp::Problem::print(wos);
    }

  private:
    void constructor();

    // We keep the nodes in this vector just to be able to find them
    // quickly based on their index.
    vector<Variable*> m_nodes;
};


class Variable :
    public csp::variables::Int
{
  public:
    Variable(const Problem& problem, int min, int max, int index) :
        csp::variables::Int(problem, min, max), m_index(index) {}

    int index() const { return m_index; }

  private:
    int m_index;
};


CSP_NAMESPACE_END(GlobalConstraints);


#endif // _CSP_EXAMPLES_GlobalConstraints_H

// Local Variables:
// mode: C++
// End:
