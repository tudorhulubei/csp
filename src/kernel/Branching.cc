// Branching.cc -- The implementation of the base class of all
// branching methods.

/*
 * Copyright (C) 2005 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Branching.cc,v 1.6 2006/05/06 20:57:23 tudor Exp $

#include <csp.h>


CSP_NAMESPACE_BEGIN(csp);


#define ILOG(level, message) CSP_LOG(L"csp::Branching", level, message)


bool
Branching::init()
{
    return true;
}


void
Branching::done()
{
}


Variable*
Branching::selectVariable(
    const bool reselectOk,
    const vlist_type& undesirables)
{
    return m_solver->selectVariable(reselectOk, undesirables);
}


Variable&
Branching::selectVariable(Variable& variable)
{
    return m_solver->selectVariable(variable);
}


void
Branching::unselectVariable(Variable& variable)
{
    m_solver->unselectVariable(variable);
}


Value*
Branching::selectValue(Variable& variable, Domain& domain)
{
    return m_solver->selectValue(variable, domain);
}


void
Branching::unselectValue(Domain& domain, Value* value)
{
    m_solver->unselectValue(domain, value);
}


bool
Branching::propagate(
    const bool keepChanges,
    const vlist_type& instantiables)
{
    return m_solver->propagate(keepChanges, instantiables);
}


bool
Branching::propagateAndSearch(const vlist_type& instantiable)
{
    return m_solver->propagateAndSearch(instantiable);
}


bool
Branching::hideBadValues(Variable& variable) const
{
    return m_solver->hideBadValues(variable);
}


double
Branching::dynamicOptimismPercentage() const
{
    return m_solver->dynamicOptimismPercentage();
}


bool
Branching::moreWork()
{
    return m_solver->moreWork();
}


bool
Branching::discardableSubtree()
{
    return m_solver->discardableSubtree();
}


bool
Branching::atJumpDepth() const
{
    return m_solver->atJumpDepth();
}


void
Branching::restrict(const vlist_type& variables)
{
    return m_solver->restrict(variables);
}


void
Branching::unrestrict()
{
    return m_solver->unrestrict();
}


void
Branching::sortDomains(const vlist_type& variables)
{
    return m_solver->sortDomains(variables);
}


void
Branching::assertDomainsAreSorted() const
{
    return m_solver->assertDomainsAreSorted();
}


CSP_NAMESPACE_END(csp);
