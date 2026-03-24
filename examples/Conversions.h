// Conversions.h -- Interface to some useful string conversion functions.

/*
 * Copyright (C) 2003 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Conversions.h,v 1.11 2006/09/27 10:50:10 tudor Exp $

#ifndef _CSP_EXAMPLES_Conversions_H
#define _CSP_EXAMPLES_Conversions_H


/**
 * Convert a UTF-8 string into a wide string.
 *
 * @param s the string to be converted.
 * @return the wide string containting the converted s.
 */
std::wstring string2wstring(const std::string& s);

/**
 * Convert a wide string into an UTF-8 string.
 *
 * @param ws the wide string to be converted.
 * @return the string containting the conversion.
 */
std::string wstring2string(const std::wstring& ws);


/**
 * Convert a string into a double-precision floating point
 * number.
 *
 * @param s the string to be converted.
 * @return a double containing the result of the conversion.
 */
double wstring2double(const std::wstring& s);


/**
 * Convert an integer into a string.
 *
 * @param x the integer to be converted.
 * @param base the base to use in the conversion.
 * @return a string containing the integer.
 */
const std::wstring int2wstring(int x, int base = 10);


/**
 * Convert a longlong into a string.
 *
 * @param x the longlong to be converted.
 * @param base the base to use in the conversion.
 * @return a string containing the longlong.
 */
const std::wstring longlong2wstring(longlong x, int base = 10);


/**
 * Split a string into substrings and insert the substrings in a
 * container.  The container is not cleared before inserting the
 * new elements.  Typical usage:
 *
 * wstring2container(L"x,y,z", inserter(container, container.end()), L",");
 *
 * @param source the string to be split.
 * @param iterator an iterator to the container where the
 * strings are to be inserted.
 * @param separator a string containing the separator.
 */
template<class Iterator>
void wstring2container(
    const std::wstring& source,
    Iterator iterator,
    const std::wstring& separator = std::wstring(L","))
{
    if (source.empty())
        return;

    std::wstring::size_type b = 0;

    for (std::wstring::size_type e = 0;
         (e = source.find(separator, b)) != std::wstring::npos;
         b = e + separator.size())
        *iterator = source.substr(b, e - b);

    *iterator = source.substr(b);
}


/**
 * Convert a timeval structure into a string.
 */
const std::wstring time2wstring(
    const struct timeval& time,
    int decimalPlaces = 3);


#endif // _CSP_EXAMPLES_Conversions_H

// Local Variables:
// mode: C++
// End:
