// Domain.h -- The interface to domains of CSP variables.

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

// $Id: Domain.h,v 1.26 2006/09/21 09:07:23 tudor Exp $

#ifndef _CSP_KERNEL_Domain_H
#define _CSP_KERNEL_Domain_H


CSP_NAMESPACE_BEGIN(csp);
class CSP_API Domain;
CSP_NAMESPACE_END(csp);


#if defined(__GNUG__)
namespace __gnu_cxx
{
    template<> struct hash<const csp::Domain*> {
        size_t operator()(const csp::Domain* domain) const {
            return reinterpret_cast<size_t>(domain); }
    };

    template<> struct hash<csp::Domain*> {
        size_t operator()(const csp::Domain* domain) const {
            return reinterpret_cast<size_t>(domain); }
    };
}
#endif // __GNUG__


CSP_NAMESPACE_BEGIN(csp);


/**
 * The Domain class implements the domain of the variables in a CSP.
 * The underlying implementation is a list of Value pointers, but we
 * made it private, in order to be able to monitor domain changes.
 * Whenever the documentation here is ambiguous, look at the
 * corresponding list<> functions in the STL manual.
 *
 * Note: I have tried an alternative, hash_set based, implementation
 * of Domain.  It was 4 times slower.  The main advantage of using a
 * list is that most operations that move elements from one domain to
 * another are performed without creating new objects and without
 * actually parsing the entire set of elements to move.
 */
/// Domain for CSP variables.
class CSP_API Domain :
    public list<Value*>
{
  public:
    /// Constructor.  Create an empty domain.
    Domain() {}

    /// Constructor.  Create a domain with a single value.
    Domain(Value& value) { push_back(&value); }

    /// Copy constructor.
    Domain(const Domain& domain) : list<Value*>(domain) {}

    /// Destructor.
    virtual ~Domain() {}

    /// Return the value with the given id.
    Value& value(id_t id);

    /// Return the value with the given id.
    const Value& value(id_t id) const;

    /// Equality operator.  Note that this compares values by pointer,
    /// not by id, so they must belong to the same variable.
    bool operator==(const Domain& other) const;

    /// Inequality operator.  Note that this compares values by pointer,
    /// not by id, so they must belong to the same variable.
    bool operator!=(const Domain& other) const { return !(*this == other); }

    /**
     * Print the domain at the given stream.
     *
     * @param wos the output stream to print to.
     * @return the given stream.
     */
    virtual wostream& print(wostream& wos) const;

    /// Output operator.
    friend CSP_API wostream& operator<<(wostream& wos, const Domain& domain)
    {
        return domain.print(wos);
    }
};


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_Domain_H

// Local Variables:
// mode: C++
// End:
