// MonochromaticGrid.h -- The Monochromatic Grid problem represented as a CSP.

/*
 * Copyright (C) 2010 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: MonochromaticGrid.h,v 1.1 2010/04/17 21:44:00 tudor Exp $

#ifndef _CSP_EXAMPLES_MonochromaticGrid_H
#define _CSP_EXAMPLES_MonochromaticGrid_H


#include "values/Int.h"
#include "variables/Int.h"
#include "constraints/Tuple.h"
#include "constraints/Table.h"


CSP_NAMESPACE_BEGIN(MonochromaticGrid);


using namespace std;


typedef csp::values::Int Value;
typedef csp::Domain Domain;
class Variable;


class Problem :
    public csp::Problem
{
  public:
    Problem(
        csp::RandomSequence& randomSequence,
        int x_size,
        int y_size,
        int colors);
    Problem(const Problem& problem);

    virtual wstring name() const { return L"MonochromaticGrid"; }

    void addDistinctRectangleCornersConstraint(int x0, int y0, int x1, int y1);

    virtual wostream& printSolution(wostream& wos) const;

    virtual wostream& print(wostream& wos) const
    {
        wos << L"Problem: MonochromaticGrid" << endl;
        return csp::Problem::print(wos);
    }

  private:
    void constructor(int x_size, int y_size, int colors);
    void resetIds(csp::Variable& variable);

    int m_x_size;
    int m_y_size;
    int m_colors;

    // We keep the variables/cells in this vector just to be able to
    // find them quickly based on their x/y position in the grid.
    vector<vector<Variable*> > m_grid;
};


class Variable :
    public csp::variables::Int
{
  public:
    Variable(
        const Problem& problem, int min, int max, int x, int y) :
      csp::variables::Int(problem, min, max), m_x(x), m_y(y) {}

    int x() const { return m_x; }
    int y() const { return m_y; }

  private:
    int m_x;
    int m_y;
};


class Tuple :
    public csp::constraints::Tuple
{
  public:
    Tuple(vector<csp::Value*> values) :
        csp::constraints::Tuple(values) {}
};


class Constraint :
    public csp::constraints::Table
{
  public:
    Constraint() :
      csp::constraints::Table() {}
};


CSP_NAMESPACE_END(MonochromaticGrid);


#endif // _CSP_EXAMPLES_MonochromaticGrid_H

// Local Variables:
// mode: C++
// End:
