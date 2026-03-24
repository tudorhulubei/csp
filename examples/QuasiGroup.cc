// QuasiGroup.cc -- The QuasiGroup existence problem as a CSP.

/*
 * Copyright (C) 1998,2004-2006 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: QuasiGroup.cc,v 1.83 2007/02/24 13:40:39 tudor Exp $

// Always first header, it may be precompiled.
#include <mycsp.h>

#include <stdexcept>
#include "Conversions.h"
#include "QuasiGroup.h"
#include "Checksum.h"

//#define USE_ALL_DIFFERENT 1

#ifdef USE_ALL_DIFFERENT
#include "constraints/AllDifferent.h"
#else
#include "constraints/PermutationAllDifferent.h"
#endif

#define ILOG(level, message) CSP_LOG(L"QuasiGroup", level, message)


CSP_NAMESPACE_BEGIN(QuasiGroup);


bool
Different::check() const
{
    variable_iterator vi = beginVariables();
    const Variable& variable0 = static_cast<const Variable&>(**vi++);
    const Variable& variable1 = static_cast<const Variable&>(**vi);

    return (variable0.value() != variable1.value());
}


ColumnZero::ColumnZero(
    csp::Solver& solver,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence) :
    csp::VariableOrderingHeuristic(
        L"Column Zero (c0)",
        solver,
        intervals,
        quality,
        equivalence)
{
}


void
ColumnZero::select(csp::vlist_type& selectable, csp::vlist_type& selected)
{
    ILOG(Debug1, L"Selecting a variable from [" <<
         printIds(selectable) << L"]");
    assert(!csp::g_predictable || csp::isSortedById(selectable));

    csp::vlist_iterator next;
    csp::vlist_iterator i = selectable.begin();
    csp::vlist_iterator e = selectable.end();
    for (; i != e; i = next)
    {
        next = i; ++next;
        Variable& variable = *dynamic_cast<Variable*>(*i);
        if (variable.column() == 0)
            csp::merge<csp::Variable>(selected, selectable, i);
    }

    // Just in case we couldn't find any variable in the first column.
    if (selected.empty())
        selected.swap(selectable);

    assert(!csp::g_predictable || csp::isSortedById(selectable));
    assert(!csp::g_predictable || csp::isSortedById(selected));
    assert(!selected.empty());
}


void
Problem::newLatinSquare()
{
    m_values.resize(m_order);
    m_fixed.resize(m_order);
    for (int i = 0; i < m_order; i++)
    {
        m_values[i].resize(m_order);
        m_fixed[i].resize(m_order);
        for (int j = 0; j < m_order; j++)
        {
            m_values[i][j] = (i + j) % m_order;
            m_fixed[i][j] = 1;
        }
    }
}


void
Problem::initIncidence()
{
    m_incidence.resize(m_order);
    for (int i = 0; i < m_order; i++)
    {
        m_incidence[i].resize(m_order);
        for (int j = 0; j < m_order; j++)
        {
            m_incidence[i][j].resize(m_order);
            for (int k = 0; k < m_order; k++)
                m_incidence[i][j][k] = -1;
        }
    }

    for (int i = 0; i < m_order; i++)
        for (int j = 0; j < m_order; j++)
        {
            if (m_fixed[i][j] == 1)
            {
                int k = m_values[i][j];
                m_incidence[i][j][k] = 1;
                for (int i1 = 0; i1 < m_order; i1++)
                    if (i1 != i) m_incidence[i1][j][k] = 0;
                for (int j1 = 0; j1 < m_order; j1++)
                    if (j1 != j) m_incidence[i][j1][k] = 0;
                for (int k1 = 0; k1 < m_order; k1++)
                    if (k1 != k) m_incidence[i][j][k1] = 0;
            }
        }
}


int
Problem::findColumn(int row, int value, int column)
{
    int new_col = 0;

    while (new_col < m_order)
    {
        if (new_col != column && m_incidence[row][new_col][value] == 1)
            return new_col;

        new_col++;
    }

    return -1;
}


int
Problem::findRow(int value, int column)
{
    int new_row = 0;

    while (new_row < m_order)
    {
        if (m_incidence[new_row][column][value] == 1)
            return new_row;

        new_row++;
    }

    return -1;
}


int
Problem::findValue(int row, int column)
{
    int new_value = 0;

    while (new_value < m_order)
    {
        if (m_incidence[row][column][new_value] == 1)
            return new_value;

        new_value++;
    }

    return -1;
}


void
Problem::generateRandomHoles(int holes)
{
    if (holes > m_order * m_order)
    {
        ILOG(Warning, L"The number of holes exceeds the quasi-group order");
        abort();
    }

    vector<int> positions;
    positions.resize(m_order * m_order);
    for (int i = 0; i < m_order * m_order; i++)
        positions[i] = i;
    int nPositions = m_order * m_order;

    for (int i = 0; i < m_order; i++)
        for (int j = 0; j < m_order; j++)
            m_fixed[i][j] = 1;

    for (int i = 0; i < holes; i++)
    {
        int where = randomSequence().next(nPositions);
        int selected = positions[where];
        assert(m_fixed[selected % m_order][selected / m_order] == 1);
        m_fixed[selected % m_order][selected / m_order] = 0;
        positions[where] = positions[--nPositions];
    }
}


void
Problem::generateBalancedHoles(int holes)
{
    int numberOfValues, minNumberOfValues;

    if (holes > m_order * m_order)
    {
        ILOG(Error, L"The number of holes exceeds the quasi-group order");
        abort();
    }

    vector<int> positions;
    positions.resize(m_order * m_order);

    vector<int> propagatedValues;
    propagatedValues.resize(m_order * m_order);

    for (int i = 0; i < m_order * m_order; i++)
        positions[i] = 0;

    for (int i = 0; i < m_order; i++)
        for (int j = 0; j < m_order; j++)
        {
            m_fixed[i][j] = 1;
            propagatedValues[i * m_order + j] = 0;
        }

    for (int n = 0; n < holes; n++)
    {
        /* Find out the fewest/most number of propagated value of
           non-empty squares.  */
        minNumberOfValues = 2 * m_order;
        for (int i = 0; i < m_order; i++)
            for (int j = 0; j < m_order; j++)
            {
                if (m_fixed[i][j] == 0)
                    continue;
                numberOfValues = propagatedValues[i * m_order + j];
                if (minNumberOfValues > numberOfValues)
                    minNumberOfValues = numberOfValues;
            }

        /* Find out the non-empty squares with the fewest/most number
           of propagated value.  */
        int nPositions = 0;
        for (int i = 0; i < m_order; i++)
            for (int j = 0; j < m_order; j++)
            {
                if (m_fixed[i][j] == 0)
                    continue;
                numberOfValues = propagatedValues[i * m_order + j];
                if (numberOfValues == minNumberOfValues)
                    positions[nPositions++] = i * m_order + j;
            }

        int where = randomSequence().next(nPositions);
        int selected = positions[where];
        int i0 = selected / m_order;
        int j0 = selected % m_order;
        assert(m_fixed[i0][j0] == 1);
        m_fixed[i0][j0] = 0;

        // Propagate to the squares in the same column.
        for (int i1 = 0; i1 < m_order; i1++)
            propagatedValues[i1 * m_order + j0]++;

        // Propagate to the squares in the same row.
        for (int j1 = 0; j1 < m_order; j1++)
            propagatedValues[i0 * m_order + j1]++;
    }
}


void
Problem::shuffle(int times)
{
    if (m_order <= 2)
        return;

    while (times--)
    {
        int rPrime = randomSequence().next(m_order);
        int r = randomSequence().next(m_order);
        while (r == rPrime)
            r = randomSequence().next(m_order);
        int l = randomSequence().next(m_order);
        while (l <= 1)
            l = randomSequence().next(m_order);
        int s = randomSequence().next(m_order);
        int columnPrime = -1;
        int valuePrime = -1;
        int column = -1;
        int row = -1;
        int value = -1;

        // First subsequence of the second method dealing with row
        // rPrime and r.
        for (int i = 1; i <= l; i++)
        {
            if (i == 1)
            {
                column = findColumn(rPrime, s, -1);
                value = findValue(r, column);
                assert(value != -1);
                m_incidence[rPrime][column][value]++;
                m_incidence[rPrime][column][s]--;
                m_incidence[r][column][value]--;
                m_incidence[r][column][s]++;
            }
            else if (i == l)
            {
                columnPrime = findColumn(rPrime, value, column);
                if (columnPrime != -1)
                {
                    row = findRow(s, columnPrime);
                    assert(row != -1);
                    m_incidence[rPrime][columnPrime][s]++;
                    m_incidence[rPrime][columnPrime][value]--;
                    m_incidence[row][columnPrime][s]--;
                    m_incidence[row][columnPrime][value]++;
                    column = columnPrime;
                    rPrime = row;
                }
            }
            else
            {
                columnPrime = findColumn(rPrime, value, column);
                if (columnPrime != -1)
                {
                    valuePrime = findValue(r, columnPrime);
                    assert(valuePrime != -1);
                    m_incidence[rPrime][columnPrime][valuePrime]++;
                    m_incidence[rPrime][columnPrime][value]--;
                    m_incidence[r][columnPrime][valuePrime]--;
                    m_incidence[r][columnPrime][value]++;
                }
                else
                {
                    // A proper square was found.
                    i = l + 1;
                }
                value = valuePrime;
                column = columnPrime;
            }
        }

        // Swap between r and a third row.
        if (rPrime == row)
        {
            columnPrime = findColumn(row, value, column);
            while (columnPrime != -1)
            {
                valuePrime = findValue(r, columnPrime);
                m_incidence[row][columnPrime][valuePrime]++;
                m_incidence[row][columnPrime][value]--;
                m_incidence[r][columnPrime][valuePrime]--;
                m_incidence[r][columnPrime][value]++;
                value = valuePrime;
                column = columnPrime;
                columnPrime = findColumn(row, value, column);
            }
        }

        // Set the values according to the incidence cube.
        for (int i = 0; i < m_order; i++)
            for (int j = 0; j < m_order; j++)
                for (int k = 0; k < m_order; k++)
                    if (m_incidence[i][j][k] == 1)
                        m_values[i][j] = k;
    }
}


void
Problem::createVariables()
{
    vector<csp::values::Int> values;

    // Create variables for the squares.
    for (int row = 0; row < m_order; row++)
    {
        m_variables[row].resize(m_order);

        for (int column = 0; column < m_order; column++)
        {
            int min, max;

            /* Populate the variable's domain with values.  Take care of
               idempotency and symmetry.  */
            if (m_idempotency && (row == column))
                min = max = row;
            else if (!m_symmetry && (column == m_order - 1) && (row > 0))
                min = row - 1, max = m_order - 1;
            else
                min = 0, max = m_order - 1;

            /* Unless row==column, we remove `row' and `column' from the
               list of values.  This doesn't seem to improve things
               though.  */
            for (int value = min; value <= max; value++)
                if (m_idempotency)
                    if (row != column)
                    {
                        if (value != row && value != column)
                            values.push_back(value);
                    }
                    else
                        values.push_back(value);
                else
                    values.push_back(value);

            Variable& v = *new Variable(*this, values, row, column);
            m_variables[row][column] = &v;
            add(v);
            values.clear();
        }
    }
}


void
Problem::createRowConstraint(int row, bool nary)
{
    // When performing the refutation analysis, we may remove some
    // variables, depending on whether they're instantiated and the
    // type of constraints they're involved in, so proceed with care.

    // FIXME: I don't think we're doing that anymore, we're
    // pre-instantiating variables and keeping all constraints, at
    // least for optimization problems.

    if (nary)
    {
        // Only add the constraint if at least two of the variables
        // involved still exist.
        int nVariables = 0;
        for (int column = 0; column < m_order; column++)
            nVariables += m_variables[row][column] ? 1 : 0;

        if (nVariables < 2)
            return;

#ifdef USE_ALL_DIFFERENT
        csp::constraints::AllDifferent& c =
            *new csp::constraints::AllDifferent();
#else
        csp::constraints::PermutationAllDifferent& c =
            *new csp::constraints::PermutationAllDifferent();
#endif
        add(c);
        for (int column = 0; column < m_order; column++)
        {
            if (Variable* variable = m_variables[row][column])
            {
                c.csp::Constraint::add(*variable);
                variable->add(c);
            }
        }
        c.close();
    }
    else
    {
        // Simulate n-ary constraints with binary constraints.
        for (int column = 0; column < m_order; column++)
        {
            Variable& current = *m_variables[row][column];

            // Just in case we're dealing with an incomplete problem.
            if (&current == 0)
                continue;

            // Add the `Different' constraints for all the columns.
            for (int c = column + 1; c < m_order; c++)
            {
                Variable& other = *m_variables[row][c];

                if (&other == 0)
                    continue;

                Different& constraint = *new Different(*this);
                constraint.add(current);
                constraint.add(other);
                current.add(constraint);
                other.add(constraint);
                add(constraint);
                constraint.close();
            }
        }
    }
}


void
Problem::createColumnConstraint(int column, bool nary)
{
    // When performing the refutation analysis, we may remove some
    // variables, depending on whether they're instantiated and the
    // type of constraints they're involved in, so proceed with care.

    if (nary)
    {
        // Only add the constraint if at least two of the variables
        // involved still exist.
        int nVariables = 0;
        for (int row = 0; row < m_order; row++)
            nVariables += m_variables[row][column] ? 1 : 0;

        if (nVariables < 2)
            return;

#ifdef USE_ALL_DIFFERENT
        csp::constraints::AllDifferent& c =
            *new csp::constraints::AllDifferent();
#else
        csp::constraints::PermutationAllDifferent& c =
            *new csp::constraints::PermutationAllDifferent();
#endif
        add(c);
        for (int row = 0; row < m_order; row++)
        {
            if (Variable* variable = m_variables[row][column])
            {
                c.csp::Constraint::add(*variable);
                variable->add(c);
            }
        }
        c.close();
    }
    else
    {
        // Simulate n-ary constraints with binary constraints.
        for (int row = 0; row < m_order; row++)
        {
            Variable& current = *m_variables[row][column];

            // Just in case we're dealing with an incomplete problem.
            if (&current == 0)
                continue;

            // Add the `Different' constraints for all the rows.
            for (int r = row + 1; r < m_order; r++)
            {
                Variable& other = *m_variables[r][column];

                if (&other == 0)
                    continue;

                Different& constraint = *new Different(*this);
                constraint.add(current);
                constraint.add(other);
                current.add(constraint);
                other.add(constraint);
                add(constraint);
                constraint.close();
            }
        }
    }
}


void
Problem::computeHybridRepresentation(
    vector<bool>& naryRowFlags,
    vector<bool>& naryColumnFlags)
{
    if (m_nary > m_order * 2)
    {
        ILOG(Error, L"Invalid number of n-ary constraints");
        abort();
    }

    if (m_uniform)
    {
        for (int i = 0; i < m_nary; i++)
            if (i < m_order)
                naryRowFlags[i] = true;
            else
                naryColumnFlags[i - m_order] = true;
    }
    else
    {
        for (int i = 0; i < m_nary; i++)
        {
            int r = randomSequence().next(m_order * 2);

            if (r < m_order)
                if (naryRowFlags[r])
                    i--;
                else
                    naryRowFlags[r] = true;
            else
                if (naryColumnFlags[r - m_order])
                    i--;
                else
                    naryColumnFlags[r - m_order] = true;
        }
    }
}


void
Problem::createRowConstraints(int nary)
{
    for (int row = 0; row < nary; row++)
        createRowConstraint(row, true);

    for (int row = nary; row < m_order; row++)
        createRowConstraint(row, false);
}


void
Problem::createColumnConstraints(int nary)
{
    for (int column = 0; column < nary; column++)
        createColumnConstraint(column, true);

    for (int column = nary; column < m_order; column++)
        createColumnConstraint(column, false);
}


void
Problem::createRowConstraints(vector<bool>& naryRowFlags)
{
    for (int row = 0; row < m_order; row++)
        createRowConstraint(row, naryRowFlags[row]);
}


void
Problem::createColumnConstraints(vector<bool>& naryColumnFlags)
{
    for (int column = 0; column < m_order; column++)
        createColumnConstraint(column, naryColumnFlags[column]);
}


// This (the default) activates the representation I used for the CP
// 2006 experiments.  It replaces *in order* sets of row and column
// binary constraints with the n-ary equivalent.  Deactivate it if you
// want to have the sets of row and column binary constraints replaced
// with n-ary constraints *at random*.  This will significantly affect
// the results of some algorithms.
#define CP_2006_REPRESENTATION 1


void
Problem::createConstraints()
{
#ifdef CP_2006_REPRESENTATION
    switch (m_representation)
    {
      case Nary:
          createRowConstraints(m_order);
          createColumnConstraints(m_order);
          break;

      case Hybrid:
          if (m_nary <= m_order)
          {
              createRowConstraints(m_nary);
              createColumnConstraints(0);
          }
          else
          {
              createRowConstraints(m_order);
              createColumnConstraints(m_nary - m_order);
          }
          break;
      
      case Binary:
          createRowConstraints(0);
          createColumnConstraints(0);
          break;

      default:
          ILOG(Error, L"Unknown representation");
          abort();
    }

#else

    switch (m_representation)
    {
        case Nary:
        {
            vector<bool> naryRowFlags(m_order, true);
            vector<bool> naryColumnFlags(m_order, true);
            createRowConstraints(naryRowFlags);
            createColumnConstraints(naryColumnFlags);
            break;
        }

        case Hybrid:
        {
            vector<bool> naryRowFlags(m_order, false);
            vector<bool> naryColumnFlags(m_order, false);
            computeHybridRepresentation(naryRowFlags, naryColumnFlags);
            createRowConstraints(naryRowFlags);
            createColumnConstraints(naryColumnFlags);
            break;
        }

        case Binary:
        {
            vector<bool> naryRowFlags(m_order, false);
            vector<bool> naryColumnFlags(m_order, false);
            createRowConstraints(naryRowFlags);
            createColumnConstraints(naryColumnFlags);
            break;
        }

        default:
          ILOG(Error, L"Unknown representation");
          abort();
    }

#endif // !CP_2006_REPRESENTATION
}


void
Problem::createHoles()
{
    newLatinSquare();
    initIncidence();
    shuffle(randomSequence().next(65535));

    if (m_balanced)
        generateBalancedHoles(m_holes);
    else
        generateRandomHoles(m_holes);

#if 0
    for (int i = 0; i < m_order; i++)
    {
        for (int j = 0; j < m_order; j++)
        {
            if (m_fixed[i][j] == 1)
                wcout << m_values[i][j] << L"  ";
            else
                wcout << -1 << L" ";
        }
        wcout << endl;
    }
#endif

    for (int i = 0; i < m_order; i++)
    {
        for (int j = 0; j < m_order; j++)
        {
            if (m_fixed[i][j] == 1)
            {
                Domain& domain = m_variables[i][j]->domain();
                Domain::iterator di, next;
                for (di = domain.begin(); di != domain.end(); di = next)
                {
                    next = di; ++next;
                    if (static_cast<int>(static_cast<Value&>(**di)) !=
                        m_values[i][j])
                    {
                        delete *di;
                        domain.erase(di);
                    }
                }
            }
        }
    }

#if 0
    for (int i = 0; i < m_order; i++)
        for (int j = 0; j < m_order; j++)
            ILOG(Warning, *m_variables[i][j]);
#endif

    m_values.clear();
    m_incidence.clear();

    // We don't deallocate m_fixed, so that we can later on, in copy
    // constructors, be able to tell where the holes used to be.
    // m_fixed.clear();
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


void
Problem::constructor(
    int order,
    Representation representation,
    int nary,
    bool uniform,
    bool idempotency,
    bool symmetry,
    int holes,
    bool balanced)
{
    if (order < 1)
        throw invalid_argument(
            string(__FUNCTION__) +
            "(): invalid order");

    m_order = order;
    m_representation = representation;
    m_nary = nary;
    m_uniform = uniform;
    m_idempotency = idempotency;
    m_symmetry = symmetry;
    m_holes = holes;
    m_balanced = balanced;
    m_variables.resize(order);

    // All the PhD thesis experiments were performed on
    // representations on code that called createConstraints() before
    // createHoles().  The need to create instances where the domains
    // of the variables are the same for a given seed+engine_seed, and
    // differences only occur if the problem is modelled using
    // different type of constraints made me change the code to first
    // create the holes, then the constraints.  Unfortunately, since
    // it is not necessary that the holes be recreated during cloning
    // (the domains are simply copied), the random number sequence
    // will not match (createConstraints() in the cloning constructor
    // will attempt to use numbers that were used in creating the
    // holes here).  To work around this problem, RandomSequence was
    // improved to have the ability to stop recording new numbers.
    // Use with care!

    createVariables();
    randomSequence().setRecordingMode(false);
    createHoles();
    randomSequence().setRecordingMode(true);
    createConstraints();

    m_checksum = checksum(*this);
}


Problem::Problem(
    csp::RandomSequence& randomSequence,
    int order,
    Representation representation,
    int nary,
    bool uniform,
    bool idempotency,
    bool symmetry,
    int holes,
    bool balanced) :
    csp::Problem(randomSequence)
{
    constructor(
        order,
        representation,
        nary,
        uniform,
        idempotency,
        symmetry,
        holes,
        balanced);
}


Problem::Problem(const Problem& problem) :
    csp::Problem(problem)
{
    m_order = problem.m_order;
    m_representation = problem.m_representation;
    m_nary = problem.m_nary;
    m_uniform = problem.m_uniform;
    m_idempotency = problem.m_idempotency;
    m_symmetry = problem.m_symmetry;
    m_holes = problem.m_holes;
    m_balanced = problem.m_balanced;

    m_variables.resize(m_order);
    for (int row = 0; row < m_order; row++)
        m_variables[row].resize(m_order);

    m_fixed = problem.m_fixed;

    vector<csp::values::Int> values;
    csp::vlist_type sortedVariables;
    copy(problem.beginVariables(),
         problem.endVariables(),
         back_inserter(sortedVariables));
    sortedVariables.sort(csp::id_less<const csp::Variable*>());

    csp::vlist_iterator vi = sortedVariables.begin();
    csp::vlist_iterator vie = sortedVariables.end();
    for (; vi != vie; ++vi)
    {
        Variable& original = dynamic_cast<Variable&>(**vi);

        Domain copy = original.domain();
        copy.sort(csp::id_less<const csp::Value*>());
        Domain::const_iterator di = copy.begin();
        Domain::const_iterator die = copy.end();
        for (; di != die; ++di)
            values.push_back(static_cast<csp::values::Int&>(**di));

        csp::id_t id = original.id();
        int row = id / m_order;
        int column = id % m_order;
        Variable& variable =
            m_fixed[row][column] ?
            *new Variable(*this, values, row, column) :
            *new Variable(*this, 0, m_order - 1, row, column);

        variable.setId(id);
        resetIds(variable);
        m_variables[row][column] = &variable;
        add(variable);
        values.clear();
    }

    createConstraints();

    // Compute the problem's checksum.
    m_checksum = checksum(*this);

    // Verify it.
    if (m_checksum != problem.m_checksum)
    {
        ILOG(Warning, L"Checksums do not match!");
        ILOG(Warning, L"Computed: " << m_checksum);
        ILOG(Warning, L"Expected: " << problem.m_checksum);
        //ILOG(Warning, L"Old problem signature: " << problem.signature());
        //ILOG(Warning, L"New problem signature: " << signature());
        //assert(0);
        //abort();
    }
}


Problem::Problem(csp::RandomSequence& randomSequence, wifstream& wifs) :
    csp::Problem(randomSequence)
{
    // The randomSequence object is not saved and restored, because we
    // don't need it when cloning the problem.

    ILOG(Info, L"Loading problem...");

    // Load the problems's checksum.
    wifs >> m_checksum;

    // Load the problems's parameters.
    size_t nVariables;
    size_t nConstraints;
    int tmp;
    wifs >> nVariables
         >> nConstraints
         >> m_order
         >> tmp
         >> m_nary
         >> m_uniform
         >> m_idempotency
         >> m_symmetry
         >> m_holes
         >> m_balanced;
    m_representation = static_cast<Representation>(tmp);

    m_variables.resize(m_order);
    for (int row = 0; row < m_order; row++)
        m_variables[row].resize(m_order);

    m_fixed.resize(m_order);
    for (int row = 0; row < m_order; row++)
        m_fixed[row].resize(m_order);

    // Read in the variables and their domain.
    vector<csp::values::Int> values;
    for (size_t vi = 0; vi < nVariables; vi++)
    {
        csp::id_t id;
        size_t domainSize;
        wifs >> id >> domainSize;

        for (size_t i = 0; i < domainSize; i++)
        {
            int x;
            wifs >> x;
            wchar_t c;
            wifs >> c;
            assert(c == L'(');
            wifs >> id;
            wifs >> c;
            assert(c == L')');
            csp::values::Int value(x);
            values.push_back(value);
        }

        int row = vi / m_order;
        int column = vi % m_order;
        if (domainSize == 1)
            m_fixed[row][column] = 1;
        Variable& variable = *new Variable(*this, values, row, column);
        resetIds(variable);
        m_variables[row][column] = &variable;
        add(variable);
        values.clear();
    }

    createConstraints();

    // Verify the problem's checksum.
    wstring actualChecksum = checksum(*this);
    if (m_checksum != actualChecksum)
    {
        ILOG(Error, L"Checksums do not match!");
        ILOG(Error, L"Computed: " << actualChecksum);
        ILOG(Error, L"Expected: " << m_checksum);
        assert(0);
        abort();
    }
}


void
Problem::save(wofstream& wofs) const
{
    ILOG(Info, L"Saving problem...");

    // Save the problem's checksum.
    wofs << m_checksum << endl;

    // Save the problem's parameters.
    size_t nVariables = variables();
    size_t nConstraints = constraints();
    wofs << nVariables << L" "
         << nConstraints << L" "
         << m_order << L" "
         << m_representation << L" "
         << m_nary << L" "
         << m_uniform << L" "
         << m_idempotency << L" "
         << m_symmetry << L" "
         << m_holes << L" "
         << m_balanced << L" "
         << endl;

    // Save the problem's variables.
    Problem::variable_iterator vi = beginVariables();
    Problem::variable_iterator vie = endVariables();
    for (; vi != vie; ++vi)
    {
        csp::Variable& variable = **vi;
        wofs << variable.id() << L" " << variable.values();
        Domain::const_iterator di = variable.beginValues();
        Domain::const_iterator die = variable.endValues();
        for (; di != die; ++di)
            wofs << L" " << **di;
        wofs << endl;
    }

    // No need to save the problem's constraints, we know we have a
    // "Different" constraint between each pair of variables.
}


bool
Problem::isSolution() const
{
    for (int row = 0; row < m_order; row++)
        for (int column = 0; column < m_order; column++)
        {
            // Idempotency test.
            if (m_idempotency && (row == column) &&
                variable(row, column).value() != row)
                return false;

            // Symmetry reduction test.
            if (!m_symmetry && (column == m_order - 1) &&
                variable(row, column).value() < row - 1)
                return false;

            // All different test.
            for (int r = row + 1; r < m_order; r++)
                if (variable(row, column).value() ==
                    variable(r, column).value())
                    return false;
            for (int c = column + 1; c < m_order; c++)
                if (variable(row, c).value() ==
                    variable(row, column).value())
                    return false;

#if 0
            // QG5.m test.
            if (variable(
                    variable(
                        variable(row, column).value(),
                        row).value(),
                    row).value() != column)
                return false;
#endif
        }

    return true;
}


wostream&
Problem::printSolution(wostream& wos) const
{
    wos << endl << L"R\\C | ";
    for (int column = 0; column < m_order; column++)
        wos << setw(4) << column;
    wos << endl << L"----+-";
    for (int column = 0; column < m_order; column++)
        wos << L"----";
    wos << endl;
    for (int row = 0; row < m_order; row++)
    {
        wos << setw(4) << row << L"| ";
        // This will work for orders up to 999.  Good enough, I think.
        for (int column = 0; column < m_order; column++)
            wos << setw(4) << int(m_variables[row][column]->value());
        if (row != m_order - 1)
            wos << endl;
    }

    return wos;
}


wostream&
Problem::print(wostream& wos) const
{
    wos << L"Problem: QuasiGroup"
        << (m_holes ? L"WithHoles" : L"")
        << L" " << m_order << endl;

    wos << L"Hybrid: ";
    if (m_representation == Hybrid)
    {
        wos << L"yes (" << m_nary << L" all-different constraint(s)); ";
        if (m_uniform)
            wos << L"uniform" << endl;
        else
            wos << L"random" << endl;
    }
    else
        wos << L"no" << endl;

    wos << L"Idempotency: ";
    if (m_idempotency)
        wos << L"yes" << endl;
    else
        wos << L"no" << endl;

    wos << L"Symmetry reduction: ";
    if (m_symmetry)
        wos << L"no" << endl;
    else
        wos << L"yes" << endl;

    wos << L"Checksum: " << m_checksum << endl;

    return csp::Problem::print(wos);
}



CSP_NAMESPACE_END(QuasiGroup);
