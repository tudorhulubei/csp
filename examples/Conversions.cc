// Conversions.cc -- Implementation of some useful string conversion functions.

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

// $Id: Conversions.cc,v 1.12 2009/04/28 00:08:21 tudor Exp $

#include "csp_config.h"

#ifdef _MSC_VER
// Avoid deprecation messages for functions with new, "secure" equivalents.
#define _CRT_SECURE_NO_DEPRECATE
#endif

#include <stdexcept>
#include <cstdlib>
#include <cerrno>
#include <cmath>
#include <cassert>
#include <string>
#include <string.h>
#include <sstream>
#include <iostream>
#include <iomanip>

#ifdef _MSC_VER
#include <windows.h>
#endif

#include "Conversions.h"


#ifdef _WIN32
#define sys_snwprintf _snwprintf
#else
#define sys_snwprintf swprintf
#endif


std::wstring
string2wstring(const std::string& s)
{
    if (s.empty())
        return L"";

    mbstate_t state;
    memset(&state, '\0', sizeof(mbstate_t));

    const char* tmp = s.c_str();
    size_t length = s.length();

    std::wstring ws;
    ws.resize(length + 1);
    length = mbsrtowcs(&ws[0], &tmp, length + 1, &state);

    if (length == static_cast<size_t>(-1))
        throw std::invalid_argument("std::string");

    ws.resize(length);
    return ws;
}


std::string
wstring2string(const std::wstring& ws)
{
    if (ws.empty())
        return "";

    mbstate_t state;
    memset(&state, '\0', sizeof(mbstate_t));

    // On Unix, wchar_t is 32 bits, and the UTF-8 representation can
    // take up to 6 characters.  On Windows, wchar_t is 16 bits and
    // the UTF-8 representation can take at most 3 characters.
    size_t length = ((sizeof(wchar_t) / 2) * 3) * ws.size();
    char* tmp = new char[length + 1];
    const wchar_t* src = ws.c_str();
    length = wcsrtombs(tmp, &src, length + 1, &state);

    if (length == static_cast<size_t>(-1))
    {
        delete[] tmp;
        throw std::invalid_argument("std::wstring");
    }

    std::string s(tmp);
    delete[] tmp;
    return s;
}


double
wstring2double(const std::wstring& ws)
{
    char* error;
    std::string s = wstring2string(ws);
    errno = 0;
    double result = strtod(s.c_str(), &error);

    if (errno == ERANGE || (result == 0 && error == s))
        throw std::invalid_argument("wstring2double");

    return result;
}


const std::wstring
int2wstring(int x, int base)
{
    wchar_t buf[64];

    switch (base)
    {
        case 8: sys_snwprintf(buf, 64, L"%o", x); break;
        case 10: sys_snwprintf(buf, 64, L"%d", x); break;
        case 16: sys_snwprintf(buf, 64, L"%x", x); break;
        default: abort();
    }

    return std::wstring(buf);
}


const std::wstring
longlong2wstring(longlong x, int base)
{
    wchar_t buf[64];

    switch (base)
    {
        case 8: sys_snwprintf(buf, 64, L"%llo", x); break;
        case 10: sys_snwprintf(buf, 64, L"%lld", x); break;
        case 16: sys_snwprintf(buf, 64, L"%llx", x); break;
        default: abort();
    }

    return std::wstring(buf);
}


const std::wstring
time2wstring(const struct timeval& time, int decimalPlaces)
{
    assert(0 <= decimalPlaces && decimalPlaces <= 6);

    std::wostringstream message;
    message << time.tv_sec << L"."
            << std::setw(decimalPlaces) << std::setfill(L'0')
            << (time.tv_usec / long(powl(10, 6 - decimalPlaces)));
    return message.str();
}


#undef sys_snwprintf
