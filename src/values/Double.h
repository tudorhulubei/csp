// Double.h -- Interface to `double' values in CSP variables.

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

// $Id: Double.h,v 1.20 2006/05/06 18:15:40 tudor Exp $

#ifndef _CSP_VALUES_Double_H
#define _CSP_VALUES_Double_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(values);


/**
 * This class should be used to represent double-precision floating point
 * values in CSPs.  It is a wrapper for a `double' type number.
 */
/// Double-precision floating point number.
class CSP_API Double :
    public Value
{
  public:
    /// Constructor.  The value is set to 0.
    Double() : m_value(0) {}

    /**
     * Constructor.
     *
     * @param value the value to be assigned to this object.
     */
    Double(const double value) : m_value(value) {}

    /**
     * Copy constructor.
     *
     * @param value the object to be copied into this object.
     */
    Double(const Double& value) : Value() { m_value = value.m_value; }

    /// Destructor.
    virtual ~Double() {}

    /**
     * Assignment operator.
     *
     * @param value the value object to be assigned to this object.
     * @return a reference to this object.
     */
    Double& operator=(const Double& value)
    {
        Value::operator=(value);
        m_value = value.m_value;
        return *this;
    }

    /// Cast to the C++ type `double'.
    operator double() const { return m_value; }

    /**
     * Compare with another object.
     *
     * @param value the object to compare against.
     * @return `true' if the objects have the same value, `false' otherwise.
     */
    virtual bool equal(const Value& value) const
    {
        return m_value == static_cast<const Double&>(value).m_value;
    }

    /**
     * Print the object to a given stream.
     *
     * @param wos the stream to print to.
     * @return wos.
     */
    virtual wostream& print(wostream& wos) const
    {
        return wos << m_value << L"(" << id() << L")";
    }

  private:
    double m_value;
};


CSP_NAMESPACE_END(values);
CSP_NAMESPACE_END(csp);


#endif // _CSP_VALUES_Double_H

// Local Variables:
// mode: C++
// End:
