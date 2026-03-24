// Int.h -- Integer CSP variables interface.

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

// $Id: Int.h,v 1.10 2006/09/23 23:57:35 tudor Exp $

#ifndef _CSP_VARIABLES_Int_H
#define _CSP_VARIABLES_Int_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(variables);


/**
 * This class should be used to represent integer variables in CSPs.
 * It is a wrapper for a `int' type variable.
 */
/// Integer variable.
class CSP_API Int :
    public Variable
{
  public:
    /**
     * Constructor.
     *
     * @param problem the problem to which the variable belongs.
     */
    Int(const Problem& problem) :
        Variable(problem) {}

    /**
     * Constructor.  Note that the library only handles discrete
     * values and so values are stored explicitly!  Careful with space
     * usage!
     *
     * @param problem the problem to which the variable belongs.
     * @param min the smallest value in the domain.
     * @param max the largest value in the domain.
     */
    Int(const Problem& problem,
        const values::Int min,
        const values::Int max) :
        Variable(problem)
    {
        assert(min <= max);

        for (int i = min; i <= max; i++)
            add(*new values::Int(i));
    }

    /**
     * Constructor.
     *
     * @param problem the problem to which the variable belongs.
     * @param array the set of values to be inserted in the domain
     * of this variable.
     */
    Int(const Problem& problem,
        const vector<values::Int>& array) :
        Variable(problem)
    {
        assert(&array);
        assert(!array.empty());

        for (size_t i = 0; i < array.size(); i++)
            add(*new values::Int(array[i]));
    }

    /// Destructor.
    virtual ~Int()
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
    values::Int& value() const {
        return static_cast<values::Int&>(Variable::value()); }

  private:
    /// Copy constructor.  Not supported.
    Int(const Int&);

    /// Assignment operator.  Not supported.
    Int& operator=(const Int&);
};


CSP_NAMESPACE_END(variables);
CSP_NAMESPACE_END(csp);


#endif // _CSP_VARIABLES_Int_H

// Local Variables:
// mode: C++
// End:
