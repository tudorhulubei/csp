// Domain.cc -- The implementation of domains for CSP variables.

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

// $Id: Domain.cc,v 1.23 2006/04/25 00:34:03 tudor Exp $

#include <csp.h>


CSP_NAMESPACE_BEGIN(csp);


#define ILOG(level, message) CSP_LOG(L"csp::Domain", level, message)


Value&
Domain::value(id_t id)
{
    iterator i = begin();
    iterator e = end();
    for (; i != e; ++i)
        if ((**i).id() == id)
            return **i;

    // FIXME: We should throw an exception here.
    assert(0);
    abort();
    return *static_cast<Value*>(0);
}


const Value&
Domain::value(id_t id) const
{
    const_iterator i = begin();
    const_iterator e = end();
    for (; i != e; ++i)
        if ((**i).id() == id)
            return **i;

    // FIXME: We should throw an exception here.
    assert(0);
    abort();
    return *static_cast<const Value*>(0);
}


bool
Domain::operator==(const Domain& other) const
{
    if (size() != other.size())
        return false;

    /* We have to actually search each value, as the order of the
       values in the domain might not be the same.  */
    const_iterator i = other.begin();
    const_iterator e = other.end();
    for (; i != e; ++i)
        if (find(begin(), end(), *i) == end())
            return false;

    return true;
}


wostream&
Domain::print(wostream& wos) const
{
    list<Value*>::const_iterator i = begin();
    list<Value*>::const_iterator e = end();

    for (; i != e; ++i)
    {
        wos << **i;
        if (i != --end())
            wos << L" ";
    }

    return wos;
}


CSP_NAMESPACE_END(csp);
