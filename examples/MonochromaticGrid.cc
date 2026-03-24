// MonochromaticGrid.cc -- The MonochromaticGrid problem represented as a CSP.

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

// $Id: MonochromaticGrid.cc,v 1.1 2010/04/17 21:44:00 tudor Exp $

// Always first header, it may be precompiled.
#include <mycsp.h>

#include <stdexcept>
#include "MonochromaticGrid.h"


#define ILOG(level, message) CSP_LOG(L"MonochromaticGrid", level, message)


CSP_NAMESPACE_BEGIN(MonochromaticGrid);


void
Problem::addDistinctRectangleCornersConstraint(int x0, int y0, int x1, int y1)
{
    ILOG(Debug, L"addDRC(" << x0 << L", " << y0 << L"," << x1 << L", " << y1 << L")");
    Constraint& table = *new Constraint();
    csp::Variable& var_x0y0 = *m_grid[x0][y0];
    csp::Variable& var_x0y1 = *m_grid[x0][y1];
    csp::Variable& var_x1y0 = *m_grid[x1][y0];
    csp::Variable& var_x1y1 = *m_grid[x1][y1];
    add(table);
    ILOG(csp::Debug0,
         L"Table Constraint " << table.name() <<
         L"(" << table.id() << L"):");

    static_cast<csp::Constraint*>(&table)->add(var_x0y0);
    static_cast<csp::Constraint*>(&table)->add(var_x0y1);
    static_cast<csp::Constraint*>(&table)->add(var_x1y0);
    static_cast<csp::Constraint*>(&table)->add(var_x1y1);
    var_x0y0.add(table);
    var_x0y1.add(table);
    var_x1y0.add(table);
    var_x1y1.add(table);

    vector<csp::Variable*> variables(4);
    variables[0] = &var_x0y0;
    variables[1] = &var_x0y1;
    variables[2] = &var_x1y0;
    variables[3] = &var_x1y1;

    vector<csp::Value*> values(4);
    for (csp::id_t c00 = 0; c00 < m_colors; ++c00) {
        for (csp::id_t c01 = 0; c01 < m_colors; ++c01) {
            for (csp::id_t c10 = 0; c10 < m_colors; ++c10) {
                for (csp::id_t c11 = 0; c11 < m_colors; ++c11) {
                    if (!(c00 == c01 && c01 == c10 && c10 == c11)) {
                        values[0] = &variables[0]->value(c00);
                        values[1] = &variables[1]->value(c01);
                        values[2] = &variables[2]->value(c10);
                        values[3] = &variables[3]->value(c11);

                        Tuple& tuple = *new Tuple(values);
                        tuple.sort(variables);
                        ILOG(csp::Debug0,
                             L"Tuple " << tuple <<
                             L" (" << values.size() << L" values)");
                        table.add(tuple);
                    }
                }
            }
        }
    }

    assert(table.tuples() ==
           m_colors * m_colors * m_colors * m_colors - m_colors);
    table.close();
}


Problem::Problem(
    csp::RandomSequence& randomSequence,
    int x_size,
    int y_size,
    int colors) :
    csp::Problem(randomSequence),
    m_x_size(x_size),
    m_y_size(y_size),
    m_colors(colors)    
{
    constructor(x_size, y_size, colors);
}


Problem::Problem(const Problem& problem) :
    csp::Problem(problem)
{
    // Since `constructor()' doesn't use random numbers, calling
    // `constructor()' will achieve the same thing as cloning
    // `problem'.
    constructor(
        problem.m_x_size,
        problem.m_y_size,
        problem.m_colors);
}


void
Problem::constructor(int x_size, int y_size, int colors)
{
    if (x_size <= 0 || y_size <= 0 || colors <= 0)
        throw invalid_argument(
            string(__FUNCTION__) +
            "(): invalid configuration");

    // Create variables for the puzzle.
    m_grid.resize(x_size);
    for (int x = 0; x < x_size; ++x)
    {
        m_grid[x].resize(y_size);
        for (int y = 0; y < y_size; ++y)
        {
            Variable& variable = *new Variable(*this, 0, colors - 1, x, y);
            add(variable);
            //resetIds(variable);
            m_grid[x][y] = &variable;
        }
    }

    // Create the constraints enforcing the distinct rectangle corners
    // conditions.
    for (int x0 = 0; x0 < x_size; ++x0)
        for (int y0 = 0; y0 < y_size; ++y0)
            for (int x1 = x0 + 1; x1 < x_size; ++x1)
                for (int y1 = y0 + 1; y1 < y_size; ++y1)
                    addDistinctRectangleCornersConstraint(x0, y0, x1, y1);
}


void
Problem::resetIds(csp::Variable& variable)
{
    // For the signatures to match, we have to set the IDs to
    // whatever they were before.  Given the simplicity of the
    // problem, we know that they're gonna be the exact same thing
    // as the value.  It's ugly, but it works.
    Domain::const_iterator di = variable.beginValues();
    Domain::const_iterator die = variable.endValues();
    for (; di != die; ++di)
        (**di).setId(*static_cast<csp::values::Int*>(*di));
}


wostream&
Problem::printSolution(wostream& wos) const
{
    csp::Problem::printSolution(wos);

    wos << endl << endl;
    for (int x = 0; x < m_x_size; ++x)
    {
        for (int y = 0; y < m_y_size; ++y)
        {
            wos << setw(2) << int(m_grid[x][y]->value()) << L" ";
        }
        wos << endl;
    }

    return wos;
}


CSP_NAMESPACE_END(MonochromaticGrid);
