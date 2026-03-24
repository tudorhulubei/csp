// AllDifferent.h -- The `all-different' n-ary constraint interface.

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

// $Id: AllDifferent.h,v 1.11 2006/09/01 13:21:56 tudor Exp $

#ifndef _CSP_CONSTRAINTS_AllDifferent_H
#define _CSP_CONSTRAINTS_AllDifferent_H


#include "Table.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(constraints);


/**
 * Global AllDifferent constraint enforcing different values for all
 * variables involved.  The implementation is very lame because it
 * uses the Table constraint, and thus explicitly stores all the
 * allowed tuples.  Given the large number of tuples involved in
 * All-Different, this implementations will not work for more than 7-8
 * variables, and it is only here as a testing tool.
 */
/// Global all-different global constraint (very inefficient!).
class CSP_API AllDifferent :
    public Table
{
  public:
    /// Constructor.
    AllDifferent() : Table() {}

    /// Destructor.
    virtual ~AllDifferent() {}

    /// Open the constraint to allow changes.
    virtual void open();

    /// Close the constraint.  No further changes allowed.
    virtual void close();

    /**
     * Propagate a given set of changes on the constraint.
     *
     * @param filter the filter used.
     * @param changes the set of variables involved in
     * this constraint that have been modified before the call.
     * @param effects placeholder for the effects of the propagation.
     * @return `true' if the propagation was successful, `false'
     * otherwise.
     */
    virtual bool propagate(
        Filter& filter,
        const Changes& changes,
        Changes& effects);

  private:
    /**
     * Generate a tuple for each one of the permutations of values
     * allowed by an all-different constraint.
     *
     * @param values the set of values selected so far.
     * @param index the index of the next variable to be changed.
     */
    void fillTuples(vector<Value*>& values, size_t index);
};


CSP_NAMESPACE_END(constraints);
CSP_NAMESPACE_END(csp);


#endif // _CSP_CONSTRAINTS_AllDifferent_H

// Local Variables:
// mode: C++
// End:
