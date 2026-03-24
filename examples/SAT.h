// SAT.h -- The SAT problem represented as a CSP.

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

// $Id: SAT.h,v 1.1 2007/03/07 15:05:48 tudor Exp $

#ifndef _CSP_EXAMPLES_SAT_H
#define _CSP_EXAMPLES_SAT_H


#include "values/Int.h"
#include "variables/Int.h"


CSP_NAMESPACE_BEGIN(SAT);


using namespace std;


typedef csp::values::Int Value;
typedef csp::Domain Domain;
typedef csp::variables::Int Variable;


class TrivialConstraint :
    public csp::Constraint
{
  public:
    TrivialConstraint() : csp::Constraint() {}
  private:
    virtual bool check() const;
};


class Problem :
    public csp::Problem
{
  public:
    Problem(csp::RandomSequence& randomSequence, int nVariables);
    Problem(const Problem& problem);

    virtual wstring name() const { return L"SAT"; }

    void addTrivialConstraint(csp::Variable& variable);

    virtual wostream& printSolution(wostream& wos) const;

    virtual wostream& print(wostream& wos) const
    {
        wos << L"Problem: SAT" << endl;
        return csp::Problem::print(wos);
    }

  private:
    void constructor(int nVariables);
};


CSP_NAMESPACE_END(SAT);


#endif // _CSP_EXAMPLES_SAT_H

// Local Variables:
// mode: C++
// End:
