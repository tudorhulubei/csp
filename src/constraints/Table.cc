// Table.cc -- Table-based global constraint implementation.

/*
 * Copyright (C) 2006 Tudor Hulubei <tudor@hulubei.net>.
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

/*
 * NOTE: This is an interal header file.
 * You should not attempt to use it directly.
 */

// $Id: Table.cc,v 1.30 2010/04/17 21:44:00 tudor Exp $

#include <csp.h>
#include "values/Int.h"
#include "variables/Int.h"
#include "Table.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(constraints);


#define ILOG(level, message)\
    CSP_LOG(L"csp::constraints::Table", level, message)


const size_t Table::NoTuple = size_t(-1);


#if 0
static void
printChanges(wstring prefix, const Constraint::Changes& changes)
{
    Constraint::Changes::const_iterator i = changes.begin();
    Constraint::Changes::const_iterator e = changes.end();
    for (; i != e; ++i)
    {
        ILOG(Error, prefix << L" variable: " << *(*i).first);
        ILOG(Error, prefix << L" diffs: " << *(*i).second);
    }
}
#endif


Table::~Table()
{
    // It would be "cleaner" if we also called "remove()" here, but it
    // is not necessary and certainly not efficient.
    for (size_t i = 0, n = m_tuples.size(); i < n; i++)
        delete m_tuples[i];
}


bool
Table::isConsistent(const Tuple& tuple) const
{
    for (size_t n = variables(), i = 0; i < n; i++)
    {
        csp::Domain& domain = m_sortedVariables[i]->domain();
        if (std::find(domain.begin(), domain.end(), tuple[i]) == domain.end())
            return false;
    }

    return true;
}


bool
Table::isConsistent(const size_t index) const
{
    assert(index < m_tuples.size());
    return isConsistent(*m_tuples[index]);
}


size_t
Table::next(
    const size_t index,
    const size_t limit,
    const size_t position,
    const Value& value) const
{
    size_t n = min(limit, m_tuples.size());

    for (size_t i = index; i < n; i++)
        if ((*m_tuples[i])[position] == &value)
            return i;

    return NoTuple;
}


bool
Table::find(const Tuple& tuple, size_t& index) const
{
    for (size_t n = m_tuples.size(), i = 0; i < n; i++)
        if (tuple == *m_tuples[i])
        {
            index = i;
            return true;
        }

    return false;
}


size_t
Table::seekInferableConsistentSupport(const Value& value)
{
    std::pair<ValueToSupports::iterator, ValueToSupports::iterator> i =
        m_value2supports.equal_range(&value);

    for (ValueToSupports::iterator next; i.first != i.second; i.first = next)
    {
        next = i.first; ++next;
        const Tuple& tuple = *(*(i.first)).second;

        if (isConsistent(tuple))
        {
            // Here we know tuple is an internal tuple, and if we were
            // to store tuples by value, rather than as pointers, we
            // could simply use "&tuple - &m_tuples[0]" to obtain the
            // index.  However, storing tuples as values would prevent
            // us from deriving from csp::constraints::Tuple.
            size_t index = static_cast<size_t>(-1);
            find(tuple, index);
            return index;
        }

        m_value2supports.erase(i.first);
    }

    return NoTuple;
}


void
Table::computeMaxIds(vector<id_t>& maxIds) const
{
    size_t m = variables();

    // For every variable, compute the maximum id of any value
    // currently in its domain and store it in maxIds.
    maxIds.clear();
    maxIds.resize(m);

    vector<Variable*>::const_iterator vi = m_sortedVariables.begin();
    vector<Variable*>::const_iterator vie = m_sortedVariables.end();
    for (size_t i = 0; i < m; i++)
    {
        id_t maxId = 0;
        const Domain& domain = m_sortedVariables[i]->domain();
        Domain::const_iterator di = domain.begin();
        Domain::const_iterator die = domain.end();
        for (; di != die; ++di)
        {
            id_t id = (**di).id();
            if (id > maxId)
                maxId = id;
        }
        maxIds[i] = maxId;
    }
}


size_t
Table::computeUpperBound(const size_t position, const Value& value)
{
    size_t m = variables();
    assert(m > 0);

    computeMaxIds(m_maxIds);

    size_t n = m_tuples.size();
    assert(n > 0);

    for (size_t i = n; i > 0; i--)
    {
        size_t index = i - 1;
        Tuple& tuple = *m_tuples[index];

        if (tuple[position] != &value)
            continue;

        size_t j;
        for (j = 0; j < m; j++)
            if (tuple[j]->id() > m_maxIds[j])
                break;

        if (j == m)
        {
            // Couldn't find any value in this tuple that exceed the
            // current maximum id for its corresponding variable.
            return index;
        }
    }

    return n - 1;
}


size_t
Table::seekConsistentSupport(const size_t position, const Value& value)
{
    hash_map<const Value*, size_t>::iterator i = m_last.find(&value);
    size_t upperBound = computeUpperBound(position, value);
    size_t index = (i == m_last.end()) ?
        next(0, upperBound + 1, position, value) : (*i).second;

    if (index == NoTuple)
        return NoTuple;

    while (!isConsistent(index))
    {
        index = next(index + 1, upperBound + 1, position, value);
        if (index == NoTuple)
            return NoTuple;
    }

    m_last.insert(std::pair<const Value*, size_t>(&value, index));
    return index;
}


void
Table::addUnique(Tuple& tuple, bool knownToBeUnique)
{
    size_t index;
    assert(tuple.size() == csp::Constraint::variables());

    if (!knownToBeUnique && find(tuple, index))
        return;

    m_tuples.push_back(&tuple);
}


void
Table::remove(const Tuple& tuple)
{
    size_t index;
    if (!find(tuple, index))
        return;

    // Inefficient, but keeps the tuples sorted if they were sorted before.
    vector<Tuple*>::iterator i = m_tuples.begin() + index;
    m_tuples.erase(i);
}


void
Table::buildSortedVariables()
{
    // Sort the variables.
    m_sortedVariables.clear();
    m_sortedVariables.resize(csp::Constraint::variables());
    copy(beginVariables(), endVariables(), m_sortedVariables.begin());
    std::sort(m_sortedVariables.begin(),
              m_sortedVariables.end(),
              id_less<const Variable*>());
}


void
Table::open()
{
    csp::Constraint::open();
    m_tuples.clear();
    m_sortedVariables.clear();
}


void
Table::close()
{
    if (csp::Constraint::isEmpty())
        return;

    buildSortedVariables();

    // Sort the tuples in `m_tuples'.  The leftmost variable in
    // the tuples changes last.
    sort(m_tuples.begin(), m_tuples.end(), TupleLT());
    csp::Constraint::close();

#ifndef NDEBUG
    // Verify that values in tuples can be found in the domains of the
    // corresponding variables.  Verify by *address*, not by id.
    for (size_t i = 0, nTuples = m_tuples.size(); i < nTuples; i++)
        for (size_t j = 0; j < variables(); j++)
        {
            csp::Domain& domain = m_sortedVariables[j]->domain();
            assert(
                std::find(domain.begin(), domain.end(), (*m_tuples[i])[j]) !=
                domain.end());
        }
#endif
}


bool
Table::TupleLT::operator()(
    const Tuple* tuple1,
    const Tuple* tuple2)
{
    for (size_t n = tuple1->size(), i = 0; i < n; i++)
    {
        id_t id1 = (*tuple1)[i]->id();
        id_t id2 = (*tuple2)[i]->id();
        if (id1 == id2)
            continue;
        return (id1 < id2);
    }

    return false;
}


static int
intLength(int x)
{
    int length = 1;
    for (; x >= 10; length++)
        x /= 10;
    return length;
}


wostream&
Table::print(wostream& wos) const
{
    // Compute, for each column, the amount of space required by
    // taking max(length(variable.id()), length(max(value.id()))).
    size_t m = variables();
    size_t n = m_tuples.size();
    vector<id_t> maxIds;
    computeMaxIds(maxIds);

    vector<int> lengths(m);
    for (size_t i = 0; i < m; i++)
        lengths[i] = max(
            intLength(maxIds[i]),
            intLength(m_sortedVariables[i]->id()));
    int nTupleLength = intLength(n);

    ulonglong t = tuples();
    ulonglong ct = consistentTuples();
    wos << L"Table constraint " << name()
        << L"(" << id() << L")"
        << L" (" << tuples() << L" tuple";
    if (t != 1)
        wos << L"s";
    wos << L", " << ct << L" consistent):" << endl;

    wos << wstring(nTupleLength - 1, L' ') << L"# | ";
    for (size_t i = 0; i < m; i++)
        wos << setw(lengths[i]) << m_sortedVariables[i]->id() << L" ";
    wos << endl;

    wos << wstring(nTupleLength, L'-') << L"-+-";
    for (size_t i = 0; i < m; i++)
    {
        wos << wstring(lengths[i], L'-');
        if (i < m - 1)
            wos << L"-";
    }
    wos << endl;

    for (size_t i = 0; i < n; i++)
    {
        wos << setw(nTupleLength) << i << L" | ";
        for (size_t m = variables(), j = 0; j < m; j++)
            wos << setw(lengths[j]) << (*m_tuples[i])[j]->id() << L" ";
        if (isConsistent(*m_tuples[i]))
            wos << L"*";
        if (i < n - 1)
            wos << endl;
    }

    return wos;
}


ulonglong
Table::consistentTuples() const
{
    ulonglong total = 0;

    for (size_t n = m_tuples.size(), i = 0; i < n; i++)
        if (isConsistent(i))
            total++;

    return total;
}


bool
Table::check() const
{
    Tuple tuple;
    assert(!isOpen());

    // Build a tuple corresponding to the current assignments.
    vector<Variable*>::const_iterator vi = m_sortedVariables.begin();
    vector<Variable*>::const_iterator vie = m_sortedVariables.end();
    for (; vi != vie; ++vi)
        tuple.push_back(&(**vi).value());

    // Search for the tuple.
    size_t index;
    if (!find(tuple, index))
        return false;

    // Ok, we found a matching tuple.  Check if it's currently consistent.
    return isConsistent(index);
}


void
Table::removeSupport(
    Variable&
#ifndef NDEBUG
    variable
#endif
    ,
    Value& value,
    const Tuple& tuple)
{
    // Make sure `tuple' is no longer a support for a (variable,value)
    // pair represented here by `value' (remember that a value's
    // address is unique, so the variable is implicitly represented).
    std::pair<ValueToSupports::iterator, ValueToSupports::iterator> i =
        m_value2supports.equal_range(&value);

    for (ValueToSupports::iterator next; i.first != i.second; i.first = next)
    {
        next = i.first; ++next;

        if ((*(i.first)).second == &tuple)
        {
            m_value2supports.erase(i.first);

#ifndef NDEBUG
            size_t index;
            find(tuple, index);
            ILOG(Debug, L"  Removing tuple " << index <<
                 L" from (" << variable.id() <<
                 L", " << value.id() << L")");
            for (i.first = next; i.first != i.second; ++i.first)
                assert((*(i.first)).second != &tuple);
#endif

            return;
        }
    }
}


void
Table::insertSupport(const Tuple& tuple, const VariableValue& data)
{
    SupportToValues::value_type x =
        std::pair<const Tuple*, VariableValue>(&tuple, data);

#ifndef NDEBUG
    std::pair<SupportToValues::iterator, SupportToValues::iterator> i =
        m_support2values.equal_range(&tuple);

    for (; i.first != i.second; ++i.first)
        if ((*(i.first)).second.second == data.second)
            assert(0);
#endif

    m_support2values.insert(x);
}


bool
Table::findSupport(
    Filter& filter,
    size_t position,
    Value& value,
    Changes& effects)
{
    Variable& variable = *m_sortedVariables[position];
    Domain& domain = variable.domain();

    ILOG(Debug, L"  findSupport(" << variable << L", " << value << L")");
    assert(member(domain, value));

    size_t m = variables();
    size_t index = seekInferableConsistentSupport(value);
    if (index != NoTuple)
    {
        // We succeeded in easily finding a new support (a tuple) for
        // (variable,value).  Add (variable,value) to the list of
        // (variable,value) pairs this new tuple supports.
        const Tuple& tuple = *m_tuples[index];
        const VariableValue data = VariableValue(position, &value);
        insertSupport(tuple, data);
    }
    else
    {
        index = seekConsistentSupport(position, value);
        if (index != NoTuple)
        {
            // It took a bit more effort, but we found a new support
            // (a tuple) for (variable,value).  Add (variable,value)
            // to the list of (variable,value) pairs that this new
            // tuple supports.
            const Tuple& tuple = *m_tuples[index];
            const VariableValue data = VariableValue(position, &value);
            insertSupport(tuple, data);

            // Add this new tuple as a support to the list of supports
            // for every (variable,value) pair it is made of (unless
            // it is already there!).
            for (size_t k = 0; k < m; k++)
            {
                std::pair<ValueToSupports::const_iterator,
                          ValueToSupports::const_iterator> x =
                    m_value2supports.equal_range(tuple[k]);
                for (; x.first != x.second; ++x.first)
                    if ((*(x.first)).second == &tuple)
                        break;
                if (x.first == x.second)
                    m_value2supports.insert(
                        std::pair<const Value*, const Tuple*>(
                            tuple[k], &tuple));
            }
        }
        else
        {
            if (size_eq(domain, 1))
            {
                if (&filter)
                    filter.recordFailure(variable, *this);
                return false;
            }

            ILOG(Debug, L"  Removing value " << value <<
                 L" from " << variable);
            domain.remove(&value);
            if (&filter)
                filter.recordDomainChange(variable, *this);
            Domain diffs(value);
            assert(!diffs.empty());
            recordRemovalInPropagate(variable, diffs, effects);
            variable.addDiffs(diffs);
        }
    }

    return true;
}


bool
Table::removeOneValue(
    Filter& filter,
    const Variable&
#ifndef NDEBUG
    variable
#endif
    ,
    const Value& value,
    Changes& effects)
{
    size_t m = variables();

    // Iterate through all the tuples supporting the given
    // (variable,value) pair.
    while (true)
    {
        ValueToSupports::iterator i = m_value2supports.find(&value);
        if (i == m_value2supports.end())
            break;

        const Tuple& tuple = *(*i).second;

#ifndef NDEBUG
        {
            size_t index;
            find(tuple, index);
            vector<Variable*>::const_iterator vi =
                std::find(m_sortedVariables.begin(),
                          m_sortedVariables.end(),
                          &variable);
            assert(vi != m_sortedVariables.end());
            if (tuple[vi - m_sortedVariables.begin()] != &value)
            {
                ILOG(Error, L"VARS: " << csp::print(m_sortedVariables));
                ILOG(Error, L"THIS: " << *this);
                ILOG(Error, L"VARIABLE: " << variable);
                ILOG(Error, L"VALUE: " << value);
                ILOG(Error, L"&VALUE: " << &value);
                ILOG(Error, L"INDEX: " << index);
                ILOG(Error,
                     L"T-VALUE: " << *tuple[vi - m_sortedVariables.begin()]);
                ILOG(Error,
                     L"&T-VALUE: " << tuple[vi - m_sortedVariables.begin()]);
                ILOG(Error,
                     L"vi-begin(): " << (vi - m_sortedVariables.begin()));
            }
            assert(tuple[vi - m_sortedVariables.begin()] == &value);
        }
#endif

        // If `tuple' is a current support for some (variable,value)
        // pairs (including the one given as an argument), remove it
        // from `m_value2supports'.
        for (size_t position = 0; position < m; position++)
        {
            Variable& variable = *m_sortedVariables[position];
            Value& value = *tuple[position];
            removeSupport(variable, value, tuple);
        }

        // Iterate through all the (variable,value) pairs for which
        // `tuple' is the current support.
        while (true)
        {
            SupportToValues::iterator j;
            j = m_support2values.find(&tuple);
            if (j == m_support2values.end())
                break;

            size_t position = (*j).second.first;
            Value& value = *(*j).second.second;
            Variable& variable = *m_sortedVariables[position];

            // `tuple' is no longer a support for (variable,value).
#ifndef NDEBUG
            size_t index;
            find(tuple, index);
            ILOG(Debug, L"  " << index <<
                 L" is no longer a support for (" <<
                 variable.id() << L", " << value.id() << L")");
#endif
            m_support2values.erase(j);

            if (member(variable.domain(), value))
                if (!findSupport(filter, position, value, effects))
                    return false;
        }
    }

    return true;
}


bool
Table::establishConsistency(
    Filter& filter,
    Changes& effects)
{
    ILOG(Debug, "Establishing consistency on:" << endl << *this);
    assert(!isOpen());
    m_propagations++;

    m_last.clear();
    m_value2supports.clear();
    m_support2values.clear();

    // Seek a support for each value of each variable.  Values found
    // without support are to be removed.  FIXME: I think this could
    // be optimized to take into account the order of the variables
    // and values in the sorted table, but I'll look at it later.
    size_t position = 0;
    vector<Variable*>::iterator vi = m_sortedVariables.begin();
    vector<Variable*>::iterator vie = m_sortedVariables.end();
    for (; vi != vie; ++vi, ++position)
    {
        Variable& variable = **vi;
        Domain& domain = variable.domain();
        Domain::iterator di = domain.begin();
        Domain::iterator die = domain.end();
        for (Domain::iterator next; di != die; di = next)
        {
            next = di; ++next;
            Value& value = **di;
            if (!findSupport(filter, position, value, effects))
            {
                if (size_eq(domain, 1))
                {
                    if (&filter)
                        filter.recordFailure(variable, *this);
                    return false;
                }

                ILOG(Debug, L"  Removing value " << value.id() <<
                     L" from " << variable);
                if (&filter)
                    filter.recordDomainChange(variable, *this);
                Domain diffs(value);
                recordRemovalInPropagate(variable, diffs, effects);
                variable.addDiffs(diffs);
                domain.erase(di);
            }

#ifndef NDEBUG
            ValueToSupports::iterator i = m_value2supports.find(&value);
            if (i == m_value2supports.end())
            {
                ILOG(Debug, L"  No support for " << value);
            }
            else
            {
                const Tuple& tuple = *(*i).second;
                size_t index;
                find(tuple, index);
                ILOG(Debug, L"  Support for " << value <<
                     L" at position " << index);
            }
#endif
        }
    }

    assert(isGAC());
    return true;
}


bool
Table::isGAC()
{
    assert(!isOpen());

    if (isEmpty())
        return true;

    // FIXME: Since table explicitly lists tuples, try them all out.
    // This is not the most efficient way to do it, but since we're
    // only using this for debugging, it doesn't matter much.
    for (size_t i = 0, nVariables = variables(); i < nVariables; i++)
    {
        Variable& variable = *m_sortedVariables[i];
        Domain& domain = variable.domain();
        Domain::iterator di = domain.begin();
        Domain::iterator die = domain.end();
        for (; di != die; ++di)
        {
            Value& value = **di;
            size_t t = 0, n = m_tuples.size();
            for (; t < n; t++)
            {
                Tuple& tuple = *m_tuples[t];
                if ((tuple[i] == &value) && isConsistent(tuple))
                    break;
            }

            if (t == n)
            {
                // No tuple supports `value'.
                ILOG(Error,
                     L"No support for " << value <<
                     L" in " << variable << L" on " << *this);
                return false;
            }
        }
    }

    return true;
}


bool
Table::propagateVariable(
    Filter& filter,
    const Variable& variable,
    const Domain& removed,
    Changes& effects)
{
    Domain::const_iterator di = removed.begin();
    Domain::const_iterator die = removed.end();
    for (; di != die; ++di)
    {
        ILOG(Debug,
             L"  Removing value " << **di << L" (" << *di << L")" <<
             L" from variable " << variable);
        assert(!member(variable.domain(), **di));
        if (!removeOneValue(filter, variable, **di, effects))
        {
            m_propagationFailures++;
            assert(consistentTuples() == 0);
            return false;
        }

#ifndef NDEBUG
        ValueToSupports::iterator i = m_value2supports.find(*di);
        if (i != m_value2supports.end())
        {
            const Tuple& tuple = *(*i).second;
            size_t index;
            find(tuple, index);
            ILOG(Error, L"  Invalid support for " << **di <<
                 L" at position " << index);
            assert(0);
        }
#endif
    }

    return true;
}


void
Table::accumulateEffects(Changes& destination, Changes& source)
{
    Changes::iterator i = source.begin();
    Changes::iterator e = source.end();
    Changes::iterator next;
    for (; i != e; i = next)
    {
        next = i; ++next;
        Changes::iterator xi = destination.find((*i).first);
        if (xi == destination.end())
            destination.insert(*i);
        else
        {
            Domain*& oldRemoved = (*xi).second;
            Domain& newRemoved = *(*i).second;
            assert(oldRemoved);
            oldRemoved->splice(oldRemoved->end(), newRemoved);
        }
        source.erase(i);
    }

    assert(source.empty());
}


bool
Table::propagate(
    Filter& filter,
    const Changes& changes,
    Changes& effects)
{
    ILOG(Debug, L"Table::propagate(" << name() << L")");

    assert(!isOpen());
    m_propagations++;

    assert(!changes.empty());

    Changes::const_iterator xi = changes.begin();
    Changes::const_iterator xie = changes.end();
    for (; xi != xie; ++xi)
    {
        // Find the list of values that have been removed.
        const Variable& variable = *(*xi).first;
        const Domain& removed = *(*xi).second;
        assert(&removed);
        if (!propagateVariable(filter, variable, removed, effects))
            return false;
    }

    Changes cumulativeLocalEffects;
    while (true)
    {
        Changes localEffects;

        // Move every <variable,removed> pair in `effects' for which
        // `variable' is involved in this constraint into localEffects.
        variable_iterator vi = beginVariables();
        variable_iterator vie = endVariables();
        for (; vi != vie; ++vi)
        {
            Changes::iterator xi = effects.find(*vi);
            if (xi != effects.end())
            {
                localEffects.insert(*xi);
                effects.erase(xi);
            }
        }

        if (localEffects.empty())
            break;

        Changes::const_iterator xi = localEffects.begin();
        Changes::const_iterator xie = localEffects.end();
        for (; xi != xie; ++xi)
        {
            // Find the list of values that have been removed.
            const Variable& variable = *(*xi).first;
            const Domain& removed = *(*xi).second;
            assert(&removed);
            if (!propagateVariable(filter, variable, removed, effects))
                return false;
        }

        accumulateEffects(cumulativeLocalEffects, localEffects);
    }

    // Put everything back in `effects', as other constraints might
    // have to look at the variable/removed pairs and propagate.
    accumulateEffects(effects, cumulativeLocalEffects);

    assert(consistentTuples() > 0);
    assert(isGAC());
    return true;
}


CSP_NAMESPACE_END(constraints);
CSP_NAMESPACE_END(csp);
