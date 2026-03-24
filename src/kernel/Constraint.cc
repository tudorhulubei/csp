// Constraint.cc -- The implementation of the abstract base class of
// all CSP constraints.

/*
 * Copyright (C) 1998-2006 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Constraint.cc,v 1.62 2007/01/23 06:24:14 tudor Exp $

#include <csp.h>


CSP_NAMESPACE_BEGIN(csp);


#define ILOG(level, message) CSP_LOG(L"csp::Constraint", level, message)


const ulonglong Constraint::UnknownTuples = ULONGLONG_MAX;


Constraint::Constraint() :
    m_checks(0),
    m_checkFailures(0),
    m_propagations(0),
    m_propagationFailures(0),
    m_id(NoId),
    m_active(true),
    m_instantiatedVariables(0),
    m_open(true),
    m_weight(0)
{
}


Constraint::~Constraint()
{
    assert(m_active == true);
    assert(m_instantiatedVariables == 0);
}


wstring
Constraint::name() const
{
#ifdef _WIN32
#define sys_snwprintf _snwprintf
#else
#define sys_snwprintf swprintf
#endif

    wchar_t buf[64];
    sys_snwprintf(buf, 64, L"%d", m_id);
    return wstring(buf);
}


void
Constraint::remove(Variable& variable, bool recursive)
{
    // FIXME: Throw exception.
    if (!m_open)
        abort();

    FastVector<Variable*>::iterator i;
    i = find(m_variables.begin(), m_variables.end(), &variable);
    assert(i != m_variables.end());
    assert(*i == &variable);
    m_variables.erase(i);

    if (recursive)
        variable.remove(*this);
}


void
Constraint::adjustWeight(double c)
{
    m_weight = static_cast<ulonglong>(m_weight / c);
}


wostream&
Constraint::print(wostream& wos) const
{
    assert(variables());
    wos << L"id=" << m_id << L" [";

    variable_iterator i = m_variables.begin();
    variable_iterator e = m_variables.end();
    for (; i != e; ++i)
    {
        wos << (**i).id();
        if ((**i).isInstantiated())
            wos << L"*";
        if (i != e - 1)
            wos << L" ";
    }

    wos << L"]/" << m_instantiatedVariables << L" {";
    ulonglong ct = consistentTuples();
    if (ct == UnknownTuples)
        wos << L"?";
    else
        wos << ct;
    wos << L"/" << maxTuples() << L"}";

    if (isActive())
        wos << L" *";

    return wos;
}


Variable&
Constraint::findVariable(bool instantiated) const
{
    return instantiated ?
        **find_if(beginVariables(), endVariables(),
                  mem_fun(&Variable::isInstantiated)) :
        **find_if(beginVariables(), endVariables(),
                  not1(mem_fun(&Variable::isInstantiated)));
}


ulonglong
Constraint::consistentTuples() const
{
    if (isEmpty())
        return 0;

    if (isUnary())
    {
        ulonglong tuples = 0;
        Variable& variable = **beginVariables();
        Domain& domain = variable.domain();

        Domain::const_iterator di = domain.begin();
        Domain::const_iterator die = domain.end();
        for (; di != die; ++di)
            tuples += tryOut(variable, **di) ? 1 : 0;
        return tuples;
    }

    if (isBinary())
    {
        ulonglong tuples = 0;
        Constraint::variable_iterator vi = beginVariables();
        Variable& variable0 = **vi++;
        Variable& variable1 = **vi;
        Domain& domain0 = variable0.domain();
        Domain& domain1 = variable1.domain();

        Domain::const_iterator di0 = domain0.begin();
        Domain::const_iterator di0e = domain0.end();
        for (; di0 != di0e; ++di0)
        {
            Domain::const_iterator di1 = domain1.begin();
            Domain::const_iterator di1e = domain1.end();
            for (; di1 != di1e; ++di1)
                tuples += tryOut(variable0, **di0, variable1, **di1) ? 1 : 0;
        }

        return tuples;
    }

    ILOG(Warning,
         L"No default implementation of Constraint::consistentTuples() " <<
         L"for global constraints!");
    return UnknownTuples;
}


void
Constraint::saveState() const
{
    for_each(beginVariables(), endVariables(),
             mem_fun(&Variable::saveDiffs));
}


void
Constraint::restoreState() const
{
    for_each(beginVariables(), endVariables(),
             mem_fun(&Variable::restoreDiffs));
}


bool
Constraint::isGAC()
{
    if (isEmpty())
        return true;

    if (isUnary())
    {
        Variable& variable = **beginVariables();
        Domain& domain = variable.domain();

        Domain::const_iterator di = domain.begin();
        Domain::const_iterator die = domain.end();
        for (; di != die; ++di)
            if (!tryOut(variable, **di))
                return false;

        return true;
    }

    if (isBinary())
    {
        Constraint::variable_iterator vi = beginVariables();
        Variable& variable0 = **vi++;
        Variable& variable1 = **vi;
        Domain& domain0 = variable0.domain();
        Domain& domain1 = variable1.domain();
        Domain::const_iterator di0, di1, di0e, di1e;

        for (di0 = domain0.begin(), di0e = domain0.end(); di0 != di0e; ++di0)
        {
            di1 = domain1.begin();
            di1e = domain1.end();
            for (; di1 != di1e; ++di1)
                if (tryOut(variable0, **di0, variable1, **di1))
                    break;
            if (di1 == di1e)
            {
                // No support for `**di0'.
                return false;
            }
        }

        for (di1 = domain1.begin(), di1e = domain1.end(); di1 != di1e; ++di1)
        {
            di0 = domain0.begin();
            di0e = domain0.end();
            for (; di0 != di0e; ++di0)
                if (tryOut(variable0, **di0, variable1, **di1))
                    break;
            if (di0 == di0e)
            {
                // No support for `**di1'.
                return false;
            }
        }

        return true;
    }

    ILOG(Warning,
         L"No default implementation of Constraint::isGAC() " <<
         L"for global constraints!");
    return false;
}


bool
Constraint::restoresGAC() const
{
    if (size_le(m_variables, 2))
        return true;

    ILOG(Warning,
         L"No default implementation of Constraint::restoresGAC() " <<
         L"for global constraints!");
    return false;
}


ulonglong
Constraint::maxTuples() const
{
    ulonglong x = ULLN(1);

    variable_iterator i = beginVariables();
    variable_iterator e = endVariables();
    for (; i != e; ++i)
        x *= (*i)->values();

    return x;
}


bool
Constraint::isLoose() const
{
    if (isEmpty())
        return true;

    if (isUnary())
    {
        Variable& variable = **beginVariables();
        Domain& domain = variable.domain();

        Domain::iterator di = domain.begin();
        Domain::iterator die = domain.end();
        for (; di != die; ++di)
            if (!tryOut(variable, **di))
                return false;

        return true;
    }

    if (isBinary())
    {
        Constraint::variable_iterator vi = beginVariables();
        Variable& variable0 = **vi++;
        Variable& variable1 = **vi;
        Domain& domain0 = variable0.domain();
        Domain& domain1 = variable1.domain();

        Domain::iterator di0 = domain0.begin();
        Domain::iterator di0e = domain0.end();
        for (; di0 != di0e; ++di0)
        {
            Domain::iterator di1 = domain1.begin();
            Domain::iterator di1e = domain1.end();
            for (; di1 != di1e; ++di1)
                if (!tryOut(variable0, **di0, variable1, **di1))
                    return false;
        }

        return true;
    }

    ILOG(Warning,
         L"No default implementation of Constraint::isLoose() "
         L"for n-ary constraints!");
    return false;
}


bool
Constraint::tryOut(Variable& variable, Value& value) const
{
    assert(isUnary());
    assert(involves(variable));
    Domain& domain = variable.domain();
    Domain tmp(value);
    tmp.swap(domain);
    bool success = isSatisfied();
    domain.swap(tmp);
    return success;
}


bool
Constraint::tryOut(
    Variable& variable0, Value& value0,
    Variable& variable1, Value& value1) const
{
    assert(isBinary());
    assert(involves(variable0));
    assert(involves(variable1));

    Domain& domain0 = variable0.domain();
    Domain& domain1 = variable1.domain();

    Domain tmp0(value0); tmp0.swap(domain0);
    Domain tmp1(value1); tmp1.swap(domain1);

    bool success = isSatisfied();

    domain0.swap(tmp0);
    domain1.swap(tmp1);

    return success;
}


bool
Constraint::propagateUnary(
    csp::Filter& filter,
    const Changes& /*changes*/,
    Changes& effects)
{
    // Restore GAC for unary constraints.  FIXME: We should be using
    // the information in `changes'!
    Constraint::variable_iterator vi = beginVariables();
    Variable& variable = **vi;
    Domain& domain = variable.domain();
    hash_set<Value*> goodValues;

    Domain::const_iterator i = domain.begin();
    Domain::const_iterator ie = domain.end();
    for (; i != ie; ++i)
        if (tryOut(variable, **i))
            goodValues.insert(*i);

    if (goodValues.empty())
    {
        if (&filter)
            filter.recordFailure(variable, *this);
        m_propagationFailures++;
        return false;
    }

    Domain diffs;

    Domain::iterator j = domain.begin();
    Domain::iterator je = domain.end();
    for (Domain::iterator next; j != je; j = next)
    {
        next = j; ++next;
        if (goodValues.find(*j) == goodValues.end())
            diffs.splice(diffs.end(), domain, j);
    }

    if (!diffs.empty())
    {
        if (&filter)
            filter.recordDomainChange(variable, *this);
        recordRemovalInPropagate(variable, diffs, effects);
        variable.addDiffs(diffs);
    }

    return true;
}


bool
Constraint::propagateBinary(
    csp::Filter& filter,
    const Changes& /*changes*/,
    Changes& effects)
{
    // Restore GAC for binary constraints.  FIXME: We should be using
    // the information in `changes'!
    Constraint::variable_iterator vi = beginVariables();
    Variable& variable0 = **vi++;
    Variable& variable1 = **vi;
    Domain& domain0 = variable0.domain();
    Domain& domain1 = variable1.domain();
    hash_set<Value*> goodValues0;
    hash_set<Value*> goodValues1;

    Domain::const_iterator di0 = domain0.begin();
    Domain::const_iterator di0e = domain0.end();
    for (; di0 != di0e; ++di0)
    {
        Domain::const_iterator di1 = domain1.begin();
        Domain::const_iterator di1e = domain1.end();
        for (; di1 != di1e; ++di1)
            if (tryOut(variable0, **di0, variable1, **di1))
            {
                goodValues0.insert(*di0);
                goodValues1.insert(*di1);
            }
    }

    if (goodValues0.empty())
    {
        if (&filter)
            filter.recordFailure(variable0, *this);
        m_propagationFailures++;
        return false;
    }

    if (goodValues1.empty())
    {
        if (&filter)
            filter.recordFailure(variable1, *this);
        m_propagationFailures++;
        return false;
    }

    Domain diffs0;
    Domain diffs1;

    Domain::iterator di = domain0.begin();
    Domain::iterator die = domain0.end();
    for (Domain::iterator next; di != die; di = next)
    {
        next = di; ++next;
        if (goodValues0.find(*di) == goodValues0.end())
            diffs0.splice(diffs0.end(), domain0, di);
    }

    di = domain1.begin();
    die = domain1.end();
    for (Domain::iterator next; di != die; di = next)
    {
        next = di; ++next;
        if (goodValues1.find(*di) == goodValues1.end())
            diffs1.splice(diffs1.end(), domain1, di);
    }

    if (!diffs0.empty())
    {
        if (&filter)
            filter.recordDomainChange(variable0, *this);
        recordRemovalInPropagate(variable0, diffs0, effects);
        variable0.addDiffs(diffs0);
    }

    if (!diffs1.empty())
    {
        if (&filter)
            filter.recordDomainChange(variable1, *this);
        recordRemovalInPropagate(variable1, diffs1, effects);
        variable1.addDiffs(diffs1);
    }

    return true;
}


bool
Constraint::propagate(
    csp::Filter& filter,
    const Changes& changes,
    Changes& effects)
{
    m_propagations++;

    if (isEmpty())
        return true;

    if (isUnary())
        return propagateUnary(filter, changes, effects);

    if (isBinary())
        return propagateBinary(filter, changes, effects);

    ILOG(Error, L"Intensional constraint with arity > 2 detected.");
    ILOG(Error, L"Please implement propagate().");
    abort();
    return false;
}


bool
Constraint::establishConsistency(Filter& filter, Changes& effects)
{
    return propagate(filter, Changes(), effects);
}


void
Constraint::recordRemovalInPropagate(
    Variable& variable,
    Domain& diffs,
    Changes& effects)
{
    // This is particularly important considering that
    // `Variable::addDiffs(diffs)' empties `diff'!
    assert(!diffs.empty());
    assert(&effects);

    Changes::iterator ai = effects.find(&variable);
    if (ai == effects.end())
        effects.insert(
            std::pair<Variable*, Domain*>(&variable, new Domain(diffs)));
    else
    {
        Domain*& removed = (*ai).second;
        assert(removed);
        removed->insert(removed->end(), diffs.begin(), diffs.end());
    }
}


CSP_NAMESPACE_END(csp);
