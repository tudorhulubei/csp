// Double.h -- Double precision floating point CSP variables
// interface.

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

// $Id: Double.h,v 1.11 2006/09/23 23:57:34 tudor Exp $

#ifndef _CSP_VARIABLES_Double_H
#define _CSP_VARIABLES_Double_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(variables);


/**
 * This class should be used to represent double-precision floating
 * point variables in CSPs.  It is a wrapper for a `double' type
 * variable.
 */
/// Double-precision floating point variable.
class CSP_API Double :
    public Variable
{
  public:
    /**
     * Constructor.
     *
     * @param problem the problem to which the variable belongs.
     */
    Double(const Problem& problem) :
        Variable(problem) {}

    /**
     * Constructor.  Values are added to the domain of the variable
     * starting with `min' in `step' increments, until `max' is
     * exceeded.
     *
     * @param problem the problem to which the variable belongs.
     * @param min the smallest value in the domain.
     * @param max the maximum value in the domain cannot exceed this value.
     * @param step the interval between values.
     */
    Double(
        const Problem& problem,
        const values::Double min,
        const values::Double max,
        const double step = 1) :
        Variable(problem)
    {
        assert(min <= max);
        assert(step > 0);

        for (double i = min; i <= max; i += step)
            add(*new values::Double(i));
    }

    /**
     * Constructor.
     *
     * @param problem the problem to which the variable belongs.
     * @param array the set of values to be inserted in the domain
     * of this variable.
     */
    Double(
        const Problem& problem,
        const vector<values::Double>& array) :
        Variable(problem)
    {
        assert(&array);
        assert(!array.empty());

        for (size_t i = 0; i < array.size(); i++)
            add(*new values::Double(array[i]));
    }

    /// Destructor.
    virtual ~Double()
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
    values::Double& value() const {
        return static_cast<values::Double&>(Variable::value()); }

  private:
    /// Copy constructor.  Not supported.
    Double(const Double&);

    /// Assignment operator.  Not supported.
    Double& operator=(const Double&);
};


CSP_NAMESPACE_END(variables);
CSP_NAMESPACE_END(csp);


#endif // _CSP_VARIABLES_Double_H

// Local Variables:
// mode: C++
// End:
