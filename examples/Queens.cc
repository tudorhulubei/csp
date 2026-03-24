// Queens.cc -- The Queens problem represented as a CSP.

/*
 * Copyright (C) 1997,1998,2005 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Queens.cc,v 1.74 2007/02/11 18:30:13 tudor Exp $

// Always first header, it may be precompiled.
#include <mycsp.h>

#include <stdexcept>
#include "Queens.h"
#include "constraints/PermutationAllDifferent.h"


#define ILOG(level, message) CSP_LOG(L"Queens", level, message)


CSP_NAMESPACE_BEGIN(Queens);


bool
Constraint::check() const
{
    variable_iterator vi = beginVariables();
    const Variable& variable0 = static_cast<const Variable&>(**vi++);
    const Variable& variable1 = static_cast<const Variable&>(**vi);

    const Value& value0 = variable0.value();
    const Value& value1 = variable1.value();
    const int index0 = variable0.index();
    const int index1 = variable1.index();

    /* Ugly trick: m_queens != 0 implies that we want to break
       symmetries.  */
    if (m_queens)
    {
        // Break vertical symmetries.
        if (index0 == 0 && index1 == (m_queens - 1))
        {
            if (value0 >= value1)
                return false;
        }
        else if (index1 == 0 && index0 == (m_queens - 1))
        {
            if (value1 >= value0)
                return false;
        }
    }

    return
        (value0 != value1) &&
        (abs(index0 - index1) != abs(value0 - value1));
}


bool
VerticalConstraint::check() const
{
    variable_iterator vi = beginVariables();
    const Variable& variable0 = static_cast<const Variable&>(**vi++);
    const Variable& variable1 = static_cast<const Variable&>(**vi);

    const Value& value0 = variable0.value();
    const Value& value1 = variable1.value();

    return (value0 != value1);
}


bool
DiagonalConstraint::check() const
{
    variable_iterator vi = beginVariables();
    const Variable& variable0 = static_cast<const Variable&>(**vi++);
    const Variable& variable1 = static_cast<const Variable&>(**vi);

    const Value& value0 = variable0.value();
    const Value& value1 = variable1.value();
    const int index0 = variable0.index();
    const int index1 = variable1.index();

    return abs(index0 - index1) != abs(value0 - value1);
}


bool
SymmetryConstraint::check() const
{
    assert(m_queens);

    variable_iterator vi = beginVariables();
    const Variable& variable0 = static_cast<const Variable&>(**vi++);
    const Variable& variable1 = static_cast<const Variable&>(**vi);

    const Value& value0 = variable0.value();
    const Value& value1 = variable1.value();
    const int index0 = variable0.index();
    const int index1 = variable1.index();

    assert((index0 == 0 && index1 == (m_queens - 1)) ||
           (index1 == 0 && index0 == (m_queens - 1)));

    // Break vertical symmetries.
    if (index0 == 0)
    {
        if (value0 >= value1)
            return false;
    }
    else if (index1 == 0)
    {
        if (value1 >= value0)
            return false;
    }

    return true;
}


size_t
MinimumValueCache::minimumValue(const csp::Variable& variable)
{
    mv_type::iterator dsi = m_minimumValues.find(&variable);

    if (dsi == m_minimumValues.end())
    {
        size_t minimumValue =
            computeMinimumValue(
                dynamic_cast<const Variable&>(variable));
        m_minimumValues.insert(
            pair<const csp::Variable*, size_t>(&variable, minimumValue));
        return minimumValue;
    }

    assert(dsi->second ==
           computeMinimumValue(
               dynamic_cast<const Variable&>(variable)));
    return dsi->second;
}


size_t
MinimumValueCache::computeMinimumValue(const Variable& variable)
{
    int value = INT_MAX;
    const Domain& d = variable.domain();

    Domain::const_iterator j = d.begin();
    Domain::const_iterator e = d.end();
    for (; j != e; ++j)
    {
        Value& x = static_cast<Value&>(**j);

        if (x < value)
            value = x;
    }

    return value;
}


bool
ValueEQ::operator()(
    csp::Variable* variable0,
    csp::Variable* variable1)
{
    // Save hash lookups if you can.
    size_t minimumValue0 =
        (variable0 == m_previousVariable0) ?
        m_previousMinimumValue0 :
        m_minimumValues.minimumValue(*variable0);

    size_t minimumValue1 =
        (variable1 == m_previousVariable1) ?
        m_previousMinimumValue1 :
        m_minimumValues.minimumValue(*variable1);

    assert(minimumValue0 == m_minimumValues.minimumValue(*variable0));
    assert(minimumValue1 == m_minimumValues.minimumValue(*variable1));

    m_previousVariable0 = dynamic_cast<Queens::Variable*>(variable0);
    m_previousVariable1 = dynamic_cast<Queens::Variable*>(variable1);
    m_previousMinimumValue0 = minimumValue0;
    m_previousMinimumValue1 = minimumValue1;

    return minimumValue0 == minimumValue1;
}


MinimumValue::MinimumValue(
    csp::Solver& solver,
    const vector<pair<double, double> >& intervals,
    double quality,
    double equivalence) :
    csp::VariableOrderingHeuristic(
        L"Minimum Value (mv)",
        solver,
        intervals,
        quality,
        equivalence),
    m_compareLT(m_minimumValues),
    m_compareEQ(m_minimumValues)
{
}


void
MinimumValue::select(csp::vlist_type& selectable, csp::vlist_type& selected)
{
    ILOG(Debug1, L"Selecting a variable from [" <<
         printIds(selectable) << L"]");
    assert(!csp::g_predictable || csp::isSortedById(selectable));

    if (m_quality < 1)
    {
        m_compareEQ.reset();
        advancedSelect(selectable, selected, m_compareLT, m_compareEQ);
        m_minimumValues.clear();
        return;
    }

    int minValue = INT_MAX;

    csp::vlist_iterator next;
    csp::vlist_iterator i = selectable.begin();
    csp::vlist_iterator e = selectable.end();
    for (; i != e; i = next)
    {
        int value = INT_MAX;
        Domain& d = (*i)->domain();

        Domain::iterator j = d.begin();
        Domain::iterator e = d.end();
        for (; j != e; ++j)
        {
            Value& x = static_cast<Value&>(**j);

            if (x < value)
                value = x;
        }

        next = i; ++next;

        if (value < minValue)
        {
            csp::merge<csp::Variable>(selectable, selected);
            minValue = value;
            csp::merge<csp::Variable>(selected, selectable, i);
        }
        else if (value == minValue)
            csp::merge<csp::Variable>(selected, selectable, i);
    }

    assert(minValue != INT_MAX);
    assert(!csp::g_predictable || csp::isSortedById(selectable));
    assert(!csp::g_predictable || csp::isSortedById(selected));
    assert(!selected.empty());
}


void
Problem::addConstraint(
    csp::Variable& variable0,
    csp::Variable& variable1,
    int queens)
{
    Constraint& c = *new Constraint(queens);
    add(c);
    c.add(variable0);
    c.add(variable1);
    variable0.add(c);
    variable1.add(c);
    c.close();
}


void
Problem::addVerticalConstraint(
    csp::Variable& variable0,
    csp::Variable& variable1)
{
    VerticalConstraint& c = *new VerticalConstraint();
    add(c);
    c.add(variable0);
    c.add(variable1);
    variable0.add(c);
    variable1.add(c);
    c.close();
}


void
Problem::addAllDiffConstraint()
{
    // In the current implementation, we clone the original problem,
    // rather than the current copy (when we do refutation analysis).
    // That's why all variables are still present.  However, if we
    // were to clone the current state of the problem (like we do in
    // the QuasiGroup example), then some of the variables may be
    // missing.  However, due to the fact that All-Different
    // constraints establish GAC, that means that the domains of the
    // variables left do not contain any of the values assigned to the
    // variables that have been removed, and it is therefore safe to
    // re-add the All-Different constraint on the variables left.
#if 0
    if (variables() != size_t(m_nVariables))
        ILOG(csp::Warning,
             L"Incomplete All-Different constraint added (" <<
             variables() << L"/" << m_nVariables << L")");
#endif

    csp::constraints::PermutationAllDifferent& c =
        *new csp::constraints::PermutationAllDifferent();
    add(c);
    variable_iterator i, e = endVariables();
    for (i = beginVariables(); i != e; ++i)
    {
        static_cast<csp::Constraint&>(c).add(**i);
        (*i)->add(c);
    }
    c.close();
}


void
Problem::addDiagonalConstraint(
    csp::Variable& variable0,
    csp::Variable& variable1)
{
    DiagonalConstraint& c = *new DiagonalConstraint();
    add(c);
    c.add(variable0);
    c.add(variable1);
    variable0.add(c);
    variable1.add(c);
    c.close();
}


void
Problem::addSymmetryConstraint(
    csp::Variable& variable0,
    csp::Variable& variable1,
    int queens)
{
    SymmetryConstraint& c = *new SymmetryConstraint(queens);
    add(c);
    c.add(variable0);
    c.add(variable1);
    variable0.add(c);
    variable1.add(c);
    c.close();
}


void
Problem::constructor(int nVariables, bool compact, bool nary, bool symmetry)
{
    int first = 0;
    Variable* lastVariable = 0;

    if (nVariables <= 0)
        throw invalid_argument(
            string(__FUNCTION__) +
            "(): invalid number of variables");

    if (compact && nary)
        throw invalid_argument(
            string(__FUNCTION__) +
            "(): compact and nary are mutually exclusive");

    m_nVariables = nVariables;
    m_compact = compact;
    m_nary = nary;
    m_symmetry = symmetry;

    /* We break horizontal symmetry by removing half of the values in
       the domain of the first variable.  */
    if (!symmetry)
        add(*new Variable(*this, 0, (nVariables + 1) / 2 - 1, first++));

    // Create variables for the queens.
    for (int vi = first; vi < nVariables; vi++)
    {
        Variable* v = new Variable(*this, 0, nVariables - 1, vi);
        add(*v);
        if (vi == nVariables - 1)
            lastVariable = v;
    }

    /* Create the constraints.  Add each constraint to the list of
       (active) constraints in the variables involved.  In this
       problem, each variable is constrained by each other
       variable.  */
    variable_iterator i, j, e = endVariables();
    if (compact)
    {
        int n = symmetry ? 0 : nVariables;
        for (i = beginVariables(); i != e; ++i)
            for (j = i, j++; j != e; ++j)
                addConstraint(**i, **j, n);
    }
    else
    {
        for (i = beginVariables(); i != e; ++i)
            for (j = i, j++; j != e; ++j)
                addDiagonalConstraint(**i, **j);

        if (nary)
            addAllDiffConstraint();
        else
        {
            for (i = beginVariables(); i != e; ++i)
                for (j = i, j++; j != e; ++j)
                    addVerticalConstraint(**i, **j);
        }

        if (!symmetry)
        {
            csp::Variable& firstVariable = **beginVariables();
            addSymmetryConstraint(firstVariable, *lastVariable, nVariables);
        }
    }
}


Problem::Problem(
    csp::RandomSequence& randomSequence,
    int nVariables,
    bool compact,
    bool nary,
    bool symmetry) :
    csp::Problem(randomSequence)
{
    constructor(nVariables, compact, nary, symmetry);
}


Problem::Problem(const Problem& problem) :
    csp::Problem(problem)
{
    // Since `constructor()' doesn't use random numbers, calling
    // `constructor()' will achieve the same thing as cloning
    // `problem'.
    constructor(
        problem.m_nVariables,
        problem.m_compact,
        problem.m_nary,
        problem.m_symmetry);
}


wostream&
Problem::printSolution(wostream& wos) const
{
    int row = 0;
    int nVariables = variables();

    csp::Problem::printSolution(wos);

    wos << endl << L"R\\C | ";
    for (int column = 0; column < nVariables; column++)
        wos << setw(2) << column%10;
    wos << endl << L"----+-";
    for (int column = 0; column < nVariables; column++)
        wos << L"--";
    wos << endl;
    variable_iterator vi = beginVariables();
    variable_iterator e = endVariables();
    for (; vi != e; ++vi)
    {
        wos << setw(4) << row++ << L"|  ";
        for (int i = 0; i < nVariables; i++)
        {
            const Variable& variable = static_cast<const Variable&>(**vi);

            if (i == (int)variable.value())
                wos << L"Q ";
            else
                wos << L". ";
        }
        wos << endl;
    }

    return wos;
}


CSP_NAMESPACE_END(Queens);
