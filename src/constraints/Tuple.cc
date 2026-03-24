// Tuple.cc -- Implementation of a tuple object used in table constraints.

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

// $Id: Tuple.cc,v 1.8 2006/05/10 15:26:36 tudor Exp $

#include <csp.h>
#include <cstdarg>
#include "Tuple.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(constraints);


#define ILOG(level, message)\
    CSP_LOG(L"csp::constraints::Tuple", level, message)


Tuple::Tuple(Value* value0, ...)
{
    va_list valist;
    Value* arg;
    va_start(valist, value0);
    push_back(value0);
    while ((arg = va_arg(valist, Value*)) != 0)
        push_back(arg);
    va_end(valist);
}


Tuple::Tuple(vector<Value*> values)
{
    for (size_t i = 0, n = values.size(); i < n; i++)
        push_back(values[i]);
}


/**
 * Implement an id-based ordering between two values.
 */
/// Check Id(Value0) < Id(Value1).
class CSP_API ValueLT
{
  public:
    /**
     * Constructor.
     *
     * @param mapping a mapping from values to variables.
     */
    ValueLT(hash_map<const Value*, const Variable*>& mapping) :
        m_mapping(mapping) {}

    /**
     * The actual comparison operator.
     *
     * @param value0 the first value.
     * @param value1 the second value.
     * @return `true' if the id corresponding to value0's variable is
     * less than the id corresponding to value1's variable.
     */
    bool operator()(const Value* value0, const Value* value1)
    {
        return m_mapping[value0]->id() < m_mapping[value1]->id();
    }

  private:
    hash_map<const Value*, const Variable*>& m_mapping;
};


void
Tuple::sort(vector<Variable*> variables)
{
    hash_map<const Value*, const Variable*> mapping;
    for (size_t i = 0; i < size(); i++)
        mapping.insert(
            pair<const Value*, const Variable*>((*this)[i], variables[i]));
    std::sort(begin(), end(), ValueLT(mapping));
}


wostream&
Tuple::print(wostream& wos) const
{
    for (size_t i = 0, n = size(); i < n; i++)
    {
        wos << *(*this)[i];
        if (i < n - 1)
            wos << L" ";
    }

    return wos;
}


CSP_NAMESPACE_END(constraints);
CSP_NAMESPACE_END(csp);
