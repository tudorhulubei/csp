// Solution.cc -- The implementation of the class storing CSP solutions.

/*
 * Copyright (C) 2004 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Solution.cc,v 1.6 2006/04/25 00:34:04 tudor Exp $

#include <csp.h>


CSP_NAMESPACE_BEGIN(csp);


#define ILOG(level, message) CSP_LOG(L"csp::Solution", level, message)


Solution::Solution(
    const vector<pair<const Variable*, const Value*> >& assignments) :
    m_id(NoId)
{
    copy(assignments.begin(), assignments.end(),
         inserter(m_assignments, m_assignments.end()));
}


const Value*
Solution::lookup(const Variable& variable) const
{
    vv_type::const_iterator i = m_assignments.begin();
    vv_type::const_iterator e = m_assignments.end();

    for (; i != e; ++i)
        if ((*i).first == &variable)
            return (*i).second;

    return 0;
}


bool
Solution::subsetOf(const Solution& solution) const
{
    vv_type::const_iterator ti = m_assignments.begin();
    vv_type::const_iterator te = m_assignments.end();
    vv_type::const_iterator oe = solution.m_assignments.end();

    for (; ti != te; ++ti)
    {
        const Variable& variable = *(*ti).first;
        const Value& value = *(*ti).second;
        vv_type::const_iterator o = solution.m_assignments.find(&variable);
        if ((o == oe) || (o->second != &value))
            return false;
    }

    return true;
}


bool
operator==(const Solution& solution0, const Solution& solution1)
{
    size_t size0 = solution0.m_assignments.size();
    size_t size1 = solution1.m_assignments.size();

    return (size0 <= size1) ?
        solution0.subsetOf(solution1) :
        solution1.subsetOf(solution0);
}


wostream&
Solution::print(wostream& wos) const
{
    // We want to print the assignments making up the solution ordered
    // by variable ids.
    vector<const Variable*> sorted;

    vv_type::const_iterator i = m_assignments.begin();
    vv_type::const_iterator ie = m_assignments.end();
    for (; i != ie; ++i)
        sorted.push_back((*i).first);

    sort(sorted.begin(), sorted.end(), id_less<const Variable*>());

    vector<const Variable*>::const_iterator j = sorted.begin();
    vector<const Variable*>::const_iterator je = sorted.end();
    vector<const Variable*>::const_iterator next;
    for (; j != je; j = next)
    {
        next = j; ++next;
        wos << (**j).id() << L"={" << lookup(**j)->id() << L"}";
        if (next != je)
            wos << L" ";
    }

    return wos;
}


CSP_NAMESPACE_END(csp);
