// FastVector.h -- Interface to fast-erasing vectors.

/*
 * Copyright (C) 1997, 1998, 2003 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: FastVector.h,v 1.5 2006/05/06 20:57:23 tudor Exp $

#ifndef _CSP_KERNEL_FastVector_H
#define _CSP_KERNEL_FastVector_H


CSP_NAMESPACE_BEGIN(csp);


/**
 * This class is similar to vector, except that it can be used to
 * erase elements very quickly by exchanging them with the last
 * element and erasing that one instead (@see fast_erase).
 *
 * If csp::g_predictable is true, insert() and erase() attempt to
 * preserve the vector elements sorted (@see id_less).  fast_erase()
 * never does that.
 */
/// A vector that implements a fast erase by switching elements.
template<class T>
class FastVector :
    public vector<T>
{
  public:
    /// An iterator through the FastVector<> object.
    typedef typename vector<T>::iterator iterator;

    /// A const iterator through the FastVector<> object.
    typedef typename vector<T>::const_iterator const_iterator;

    /**
     * Erase an element from the vector.  This is the same as erase(),
     * except that the order of the elements is not preserved.  It
     * should be used whenever the order of the elements is not
     * important.
     */
    iterator fast_erase(const iterator position)
    {
        assert(position < vector<T>::end());

        if (position + 1 != vector<T>::end())
            *position = vector<T>::back();

        vector<T>::pop_back();
        return position;
    }

    /// Erase the element at `position' from the vector.
    iterator erase(const iterator position)
    {
        return g_predictable ?
            vector<T>::erase(position) :
            fast_erase(position);
    }

    /**
     * Insert an element into the vector.
     *
     * @param x the element to be inserted.
     * @return the position selected for the element.
     */
    iterator insert(const T& x)
    {
        if (g_predictable)
            return vector<T>::insert(
                lower_bound(vector<T>::begin(),
                            vector<T>::end(),
                            x, id_less<T>()),
                x);
        else
        {
            vector<T>::push_back(x);
            return vector<T>::begin() + vector<T>::size() - 1;
        }
    }
};


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_FastVector_H

// Local Variables:
// mode: C++
// End:
