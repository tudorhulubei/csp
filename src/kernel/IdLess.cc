// IdLess.cc -- Implementation of the id-based comparison templates
// for Value, Variables & Constraints.

/*
 * Copyright (C) 1998 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: IdLess.cc,v 1.3 2004/02/25 14:12:21 tudor Exp $

#include <csp.h>


CSP_NAMESPACE_BEGIN(csp);


// Values.
bool
id_less<const Value*>::operator()(
    const Value* x,
    const Value* y) const
{
    return x->id() < y->id();
}


bool
id_less<Value>::operator()(
    const Value* x,
    const Value* y) const
{
    return x->id() < y->id();
}


// Variables.
bool
id_less<const Variable*>::operator()(
    const Variable* x,
    const Variable* y) const
{
    return x->id() < y->id();
}


bool
id_less<Variable*>::operator()(
    const Variable* x,
    const Variable* y) const
{
    return x->id() < y->id();
}


bool
id_less<Variable>::operator()(
    const Variable* x,
    const Variable* y) const
{
    return x->id() < y->id();
}


// Constraints.
bool
id_less<const Constraint*>::operator()(
    const Constraint* x,
    const Constraint* y) const
{
    return x->id() < y->id();
}


bool
id_less<Constraint*>::operator()(
    const Constraint* x,
    const Constraint* y) const
{
    return x->id() < y->id();
}


bool
id_less<Constraint>::operator()(
    const Constraint* x,
    const Constraint* y) const
{
    return x->id() < y->id();
}


CSP_NAMESPACE_END(csp);
