// Value.h -- The interface to the base class of all CSP values.

/*
 * Copyright (C) 1997, 1998, 2003-2006 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Value.h,v 1.19 2006/05/06 20:57:24 tudor Exp $

#ifndef _CSP_KERNEL_Value_H
#define _CSP_KERNEL_Value_H


CSP_NAMESPACE_BEGIN(csp);
class CSP_API Value;
CSP_NAMESPACE_END(csp);


#if defined(__GNUG__)
namespace __gnu_cxx
{
    template<> struct hash<const csp::Value*> {
        size_t operator()(const csp::Value* value) const {
            return reinterpret_cast<size_t>(value); }
    };

    template<> struct hash<csp::Value*> {
        size_t operator()(const csp::Value* value) const {
            return reinterpret_cast<size_t>(value); }
    };
}
#endif // __GNUG__


CSP_NAMESPACE_BEGIN(csp);


/**
 * The base class of all the CSP values.
 */
/// Base class for CSP values.
class CSP_API Value
{
  public:
    /// Constructor.
    Value() : m_id(NoId), m_failures(0) {}

    /// Destructor.
    virtual ~Value() {}

    /// Copy constructor.
    Value(const Value&) { m_id = NoId; m_failures = 0; }

    /// Assignment operator.
    Value& operator=(const Value&) { m_id = NoId; return *this; }

    /// Set the value's id.
    void setId(id_t id) { m_id = id; }

    /// Return the value's id.
    id_t id() const { return m_id; }

    /// Return the number of consistency failures this value was
    /// involved in.
    ulonglong failures() const { return m_failures; }

    /// Increment the value's number of failures.
    void incrementFailures() { m_failures++; }

    /// Compare two values.  The default behavior is to return `true'
    /// if value is the same object as `this', but this can (and
    /// should) be overwritten.
    virtual bool equal(const Value& value) const { return this == &value; }

    /// Print the value at the given stream.
    virtual wostream& print(wostream& wos) const { return wos; }

    /// Output operator.
    friend CSP_API wostream& operator<<(wostream& wos, const Value& value)
    {
        return value.print(wos);
    }

  private:
    // The value's id.
    id_t m_id;

    // The number of consistency failures this value was involved in.
    // See the Filter object.
    ulonglong m_failures;
};


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_Value_H

// Local Variables:
// mode: C++
// End:
