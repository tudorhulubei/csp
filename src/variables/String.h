// String.h -- String CSP variables interface.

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

// $Id: String.h,v 1.4 2006/09/23 23:31:38 tudor Exp $

#ifndef _CSP_VARIABLES_String_H
#define _CSP_VARIABLES_String_H


#include "values/String.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(variables);


/**
 * This class should be used to represent string variables in CSPs.
 * It is a wrapper for a `wstring' type variable.
 */
/// Wide-character string variable.
class CSP_API String :
    public Variable
{
  public:
    /**
     * Constructor.
     *
     * @param problem the problem to which the variable belongs.
     */
    String(const Problem& problem) :
        Variable(problem) {}

    /**
     * Constructor.
     *
     * @param problem the problem to which the variable belongs.
     * @param array the array of strings to be inserted in the domain
     * of this variable.
     */
    String(const Problem& problem,
           const vector<values::String>& array) :
        Variable(problem)
    {
        assert(&array);
        assert(!array.empty());

        for (size_t i = 0; i < array.size(); i++)
            add(*new values::String(array[i]));
    }

    /// Destructor.
    virtual ~String()
    {
        Domain::const_iterator i = beginValues();
        Domain::const_iterator e = endValues();
        for (; i != e; ++i)
            delete *i;
    }

    /**
     * The value to which this variable has been instantiated.
     *
     * @return the value of this variable.
     */
    values::String& value() const {
        return static_cast<values::String&>(Variable::value()); }

  private:
    /// Copy constructor.  Not supported.
    String(const String&);

    /// Assignment operator.  Not supported.
    String& operator=(const String&);
};


CSP_NAMESPACE_END(variables);
CSP_NAMESPACE_END(csp);


#endif // _CSP_VARIABLES_String_H

// Local Variables:
// mode: C++
// End:
