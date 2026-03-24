// Types.h -- Definitions of some useful types.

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

// $Id: Types.h,v 1.30 2006/05/06 21:00:20 tudor Exp $

#ifndef _CSP_KERNEL_Types_H
#define _CSP_KERNEL_Types_H


CSP_NAMESPACE_BEGIN(csp);


/// Return an object's id as a hash key.
template<class T> struct hash_id :
    public unary_function<T, size_t>
{
    /**
     * Obtain an object's id.
     *
     * @param key the object.
     * @return key's id.
     */
    size_t operator()(const T& key) const
    {
        return key->id();
    }
};

/// Functor checking that two objects have the same id.
template<class T> struct equal_id :
    public binary_function<T, T, bool>
{
    /**
     * Compare the ids of two objects.
     *
     * @param x the first object.
     * @param y the second object.
     * @return `true' if the two objects have the same id, `false' otherwise.
     */
    bool operator()(const T& x, const T& y) const
    {
        return x->id() == y->id();
    }
};

/// Return the object with the smaller id.
template<class T> struct less_id :
    public binary_function<T, T, bool>
{
    /**
     * Compare the ids of two objects.
     *
     * @param x the first object.
     * @param y the second object.
     * @return `true' if the first object has a smaller id, `false' otherwise.
     */
    bool operator()(const T& x, const T& y) const
    {
        return x->id() < y->id();
    }
};


/*
 * FIXME: These ids should be longlong, but the GNU STDC++ library
 * doesn't support longlong as a hash key yet.  Change this into
 * longlong as soon as that support is added.
 */

/**
 * The id of a variable/value/constraint.  Should be unique per object
 * type in a problem and per value in a variable.
 */
typedef int id_t;

/**
 * This constant is used to specify that an object has not been assigned
 * an id yet.
 */
const id_t NoId = -1;

#define ID_MAX INT_MAX
#define ID_MIN INT_MIN


#if defined(__GNUG__)
    /// Template hash function for pointers.
    template<class T> struct hash_ptr :
        public unary_function<T, size_t> {
        size_t operator()(const T key) const {
            return reinterpret_cast<size_t>(key);
        }
    };

    /// Template equality function for pointers.
    template<class T> struct equal_ptr :
        public binary_function<T, T, bool> {
        bool operator()(const T x, const T y) const {
            return x == y;
        }
    };
#endif // __GNUG__


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_Types_H

// Local Variables:
// mode: C++
// End:
