// Tuple.h -- Interface for a tuple object used in table constraints.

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

// $Id: Tuple.h,v 1.7 2006/05/06 18:15:39 tudor Exp $

#ifndef _CSP_CONSTRAINTS_Tuple_H
#define _CSP_CONSTRAINTS_Tuple_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(constraints);


/**
 * Tuple objects store a list of Value pointers, one for each Variable
 * involved in the constraint.  Values are sorted in ascending order
 * of the ids of their corresponding Variables.
 */
/// Tuple objects used in global constraints.
class CSP_API Tuple :
    public vector<Value*>
{
  public:
    /// Build an empty Tuple, to be populated later.
    Tuple() {}

    /**
     * Build a tuple from a variable length list of values.
     *
     * @param value0 the first and only fixed argument.
     * @param ... a variable, NULL terminated list of value pointers.
     */
    Tuple(Value* value0, ...);

    /**
     * Build a tuple from a vector of values.
     *
     * @param values a vector of values.
     */
    Tuple(vector<Value*> values);

    /// Destructor.
    virtual ~Tuple() {}

    /**
     * Rearrange the order of the values in the tuple in increasing
     * order of the ids of their corresponding variables, as per the
     * given vector.
     *
     * @param variables the variables matching the current order of
     * values in the tuple.
     */
    void sort(vector<Variable*> variables);

    /**
     * Print the tuple at the given stream.
     *
     * @param wos the output stream to print to.
     * @return the given stream.
     */
    virtual wostream& print(wostream& wos) const;

    /**
     * The tuple's output operator.
     *
     * @param wos the stream to output to.
     * @param tuple the tuple to print.
     * return wos.
     */
    friend CSP_API wostream& operator<<(wostream& wos, const Tuple& tuple)
    {
        return tuple.print(wos);
    }
};


CSP_NAMESPACE_END(constraints);
CSP_NAMESPACE_END(csp);


#if defined(__GNUG__)
namespace __gnu_cxx
{
    template<> struct hash<const csp::constraints::Tuple*> {
        size_t operator()(const csp::constraints::Tuple* tuple) const {
            return reinterpret_cast<size_t>(tuple); }
    };

    template<> struct hash<csp::constraints::Tuple*> {
        size_t operator()(const csp::constraints::Tuple* tuple) const {
            return reinterpret_cast<size_t>(tuple); }
    };
}
#endif // __GNUG__


#endif // _CSP_CONSTRAINTS_Tuple_H

// Local Variables:
// mode: C++
// End:
