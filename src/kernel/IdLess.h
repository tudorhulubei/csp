// IdLess.h -- Interface to the id-based comparison templates for
// Value, Variable & Constraint objects.

/*
 * Copyright (C) 1997, 1998 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: IdLess.h,v 1.8 2006/05/06 01:13:10 tudor Exp $

#ifndef _CSP_KERNEL_IdLess_H
#define _CSP_KERNEL_IdLess_H


CSP_NAMESPACE_BEGIN(csp);


/**
 * Binary predicate used to compare the relative order of
 * Value/Variable/Constraint objects based on the id rather
 * than the address.
 */
/// Predicate for ordering values, variables, and constraint objects.
template<class T>
class CSP_API id_less :
    public binary_function<T, T, bool>
{
  public:
    /// Compare two generic objects given by reference.
    bool operator()(const T& x, const T& y) const;
    /// Compare two generic objects given by pointer.
    bool operator()(const T* x, const T* y) const;
};


class Value;
class Variable;
class Constraint;


/// Compare the ids of two const Value pointers.
template<>
class CSP_API id_less<const Value*> :
    public binary_function<const Value*, const Value*, bool>
{
  public:
    /// Compare two Value objects given by pointer.
    bool operator()(const Value* x, const Value* y) const;
};


/// Compare the ids of two Value objects.
template<>
class CSP_API id_less<Value> :
    public binary_function<const Value*, const Value*, bool>
{
  public:
    /// Compare two Value objects given by pointer.
    bool operator()(const Value* x, const Value* y) const;
};


/// Compare the ids of two const Variable pointers.
template<>
class CSP_API id_less<const Variable*> :
    public binary_function<const Variable*, const Variable*, bool>
{
  public:
    /// Compare two Variable objects given by pointer.
    bool operator()(const Variable* x, const Variable* y) const;
};


/// Compare the ids of two Variable pointers.
template<>
class CSP_API id_less<Variable*> :
    public binary_function<const Variable*, const Variable*, bool>
{
  public:
    /// Compare two Variable objects given by pointer.
    bool operator()(const Variable* x, const Variable* y) const;
};


/// Compare the ids of two Variable objects.
template<>
class CSP_API id_less<Variable> :
    public binary_function<const Variable*, const Variable*, bool>
{
  public:
    /// Compare two Variable objects given by pointer.
    bool operator()(const Variable* x, const Variable* y) const;
};


/// Compare the ids of two const Constraint pointers.
template<>
class CSP_API id_less<const Constraint*> :
    public binary_function<const Constraint*, const Constraint*, bool>
{
  public:
    /// Compare two Constraint objects given by pointer.
    bool operator()(const Constraint* x, const Constraint* y) const;
};


/// Compare the ids of two Constraint pointers.
template<>
class CSP_API id_less<Constraint*> :
    public binary_function<const Constraint*, const Constraint*, bool>
{
  public:
    /// Compare two Constraint objects given by pointer.
    bool operator()(const Constraint* x, const Constraint* y) const;
};


/// Compare the ids of two Constraint objects.
template<>
class CSP_API id_less<Constraint> :
    public binary_function<const Constraint*, const Constraint*, bool>
{
  public:
    /// Compare two Constraint objects given by pointer.
    bool operator()(const Constraint* x, const Constraint* y) const;
};


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_IdLess_H

// Local Variables:
// mode: C++
// End:
