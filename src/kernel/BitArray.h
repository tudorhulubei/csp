// BitArray.h -- The interface to a very primitive array of bits.

/*
 * Copyright (C) 1997,1998 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: BitArray.h,v 1.8 2006/05/06 20:57:23 tudor Exp $

#ifndef _CSP_KERNEL_BitArray_H
#define _CSP_KERNEL_BitArray_H


CSP_NAMESPACE_BEGIN(csp);


/**
 * A bi-dimensional array of bits.  We're not using vector<bool> for
 * efficiency reasons.  The implementation is very primitive, no
 * operator[], etc.
 */
/// Bi-dimensional array of bits.
class CSP_API BitArray
{
  public:
    /// Default constructor.  It creates an empty array of bits.
    BitArray() : m_x(0), m_y(0) {}

    /**
     * Constructor for a x by y array of bits.
     *
     * @param x the number of bits on the x dimension.
     * @param y the number of bits on the y dimension.
     */
    BitArray(size_t x, size_t y) { resize(x, y); }

    /// Copy constructor.  Not supported.
    BitArray(const BitArray& bitArray)
    {
        m_x = bitArray.m_x;
        m_y = bitArray.m_y;
        m_data = bitArray.m_data;
    }

    /// Assignment operator.  Not supported.
    BitArray& operator=(const BitArray& bitArray)
    {
        m_x = bitArray.m_x;
        m_y = bitArray.m_y;
        m_data = bitArray.m_data;
        return *this;
    }

    /// Return the x dimension of the bit array.
    size_t x() const { return m_x; }

    /// Return the y dimension of the bit array.
    size_t y() const { return m_y; }

    /**
     * Resize the array of bits.  Note: resize doesn't copy the old data.
     * As I said, this is very primitive, but well suited for our purpose
     * (representing constraints with less memory).
     *
     * @param x the number of bits on the x dimension.
     * @param y the number of bits on the y dimension.
     * @return the number of bytes in the array.
     */
    size_t resize(size_t x, size_t y)
    {
        m_x = x;
        m_y = y;
        size_t bits = m_x * m_y;
        size_t bytes = (bits / 8) + ((bits % 8) ? 1 : 0);
        m_data.resize(bytes);
        return bytes;
    }

    /**
     * Fill the entire array of bits with a given value.
     *
     * @param value the value to fill the array with.
     */
    void fill(bool value)
    {
        size_t bits = m_x * m_y;
        size_t bytes = (bits / 8) + ((bits % 8) ? 1 : 0);
        memset(&m_data[0], value, bytes);
    }

    /**
     * Set the value of the specified array bit.
     *
     * @param x the x coordinate of the bit.
     * @param y the y coordinate of the bit.
     * @param value the new value of the bit.
     */
    void setBit(size_t x, size_t y, bool value)
    {
        size_t bit = y * m_x + x;

        if (value == true)
            m_data[bit / 8] |= 1 << (bit % 8);
        else
            m_data[bit / 8] &= ~(1 << (bit % 8));
    }

    /**
     * Return the value of a given bit.
     *
     * @param x the x coordinate of the bit.
     * @param y the y coordinate of the bit.
     * @return the value of the bit.
     */
    bool bit(size_t x, size_t y) const
    {
        size_t bit = y * m_x + x;
        return ((m_data[bit / 8] & (1 << (bit % 8))) != 0);
    }

    /**
     * Print the array of bits at a given stream.
     *
     * @param wos the stream to send the array of bits to.
     * @return wos.
     */
    wostream& print(wostream& wos) const
    {
        for (size_t i = 0; i < m_y; i++)
            for (size_t j = 0; j < m_y; j++)
                wos << bit(j, i);

        return wos;
    }

    /**
     * Output the BitArray object to a stream.
     *
     * @param wos the stream to output to.
     * @param bitArray the BitArray object to send.
     * @return wos.
     */
    friend CSP_API wostream& operator<<(
        wostream& wos, const BitArray& bitArray)
    {
        return bitArray.print(wos);
    }

  protected:
    /// The number of bits on the x dimension.
    size_t m_x;

    /// The number of bits on the x dimension.
    size_t m_y;

    /// The actual data.
    vector<unsigned char> m_data;
};


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_BitArray_H

// Local Variables:
// mode: C++
// End:
