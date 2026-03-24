// Heatmap.cc -- Compute heatmaps. Input is assumed sorted
// numerically.

/*
 * Copyright (C) 2005 Tudor Hulubei <tudor@hulubei.net>.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as
 * published by the Free Software Foundation; either version 2, or (at
 * your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA,
 * 02111-1307, USA.
 */

// $Id: Heatmap.cc,v 1.16 2009/04/28 00:08:21 tudor Exp $

#ifdef _MSC_VER
// Avoid deprecation messages for functions with new, "secure" equivalents.
#define _CRT_SECURE_NO_DEPRECATE
#endif

#include <climits>
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <sstream>
#include <cmath>
#include <cfloat>
#include <cerrno>
#include <cassert>
#include "getopt.h"


#ifdef __GNUG__
#include <ext/hash_map>
#endif  // __GNUG__

#ifdef _MSC_VER
#include <hash_map>
#endif

// Avoid the std:: madness!
using namespace std;

// GNU C++ defines the hash_* classes in the __gnu_cxx namespace.
#ifdef __GNUG__
using namespace __gnu_cxx;
#endif

// Visual C++ .Net 2003 defines the hash_* classes in the stdext namespace.
#if defined(_MSC_VER) && (_MSC_VER >= 1310)
using namespace stdext;
#endif

#ifdef _WIN32

#ifndef ulonglong
#define ulonglong unsigned __int64
#endif // ulonglong

#else // !_WIN32

#ifndef ulonglong
#define ulonglong unsigned long long
#endif // ulonglong

#endif // !_WIN32


static struct option long_options[] =
{
    { "help", 0, 0, 'h' },
    { "count-heat", 0, 0, 'c' },
    { "effort-heat", 0, 0, 'e' },
    { "linear-scale-y", 1, 0, 'l' },
    { "factor", 1, 0, 'f' },
    { 0, 0, 0, '\0' },
};


static vector<hash_map<size_t, double> > s_data;


void
buildColumn(size_t x, bool linearScale, size_t scaleLimit = 0)
{
    if (x >= s_data.size())
        s_data.resize(x + 1);

    if (!s_data[x].empty())
        return;

    if (linearScale)
    {
        for (size_t i = 0; i < scaleLimit; i++)
            s_data[x].insert(pair<size_t, double>(i, 0));
    }
    else
    {
        for (size_t order = 1; order < 10; order++)
            for (size_t i = 1; i < 10; i++)
                s_data[x].insert(
                    pair<size_t, double>(
                        size_t(i * pow(10, double(order - 1))), 0));
    }
}


void
heatmap(
    bool /*countHeat*/,
    bool effortHeat,
    bool linearScale,
    size_t scaleLimit)
{
    double x, y;
    double oldX = -DBL_MAX;
    double oldY = -DBL_MAX;
    double yIntervalSize = 1;
    double oldYIntervalSize = 0;
    ulonglong yBeginRange = 0;
    ulonglong yEndRange = 0;
    ulonglong oldYBeginRange = 0;
    ulonglong oldYEndRange = 0;
    ulonglong count = 0;
    double effort = 0;
    int yInteger;

    while (wcin >> x >> y)
    {
        if (linearScale)
            yIntervalSize = 1;
        else
        {
            double yLog = log(y) / log(double(10));
            yIntervalSize = pow(10, double(int(yLog + 0.00000001)));
        }

        yInteger = int(y / yIntervalSize);
        yBeginRange = static_cast<ulonglong>(yInteger * yIntervalSize);
        yEndRange = static_cast<ulonglong>((yInteger + 1) * yIntervalSize - 1);

        if (x == oldX &&
            ((yBeginRange <= y && y <= yEndRange) &&
             (yBeginRange <= oldY && oldY <= yEndRange)))
        {
            count++;
            effort += y;
        }
        else
        {
            buildColumn(size_t(x), linearScale, scaleLimit);

            if (count != 0)
            {
                double heat = effortHeat ?
                    (effort / oldYIntervalSize) :
                    (count / oldYIntervalSize);
                // [oldYBeginRange-oldYEndRange]=heat.
                s_data[size_t(oldX)][size_t(oldYBeginRange)] = heat;
            }

            oldX = x;
            oldY = y;
            oldYIntervalSize = yIntervalSize;
            oldYBeginRange = yBeginRange;
            oldYEndRange = yEndRange;
            count = 1;
            effort = y;
        }
    }

    if (oldX != -DBL_MAX && oldY != -DBL_MAX)
    {
        buildColumn(size_t(x), linearScale, scaleLimit);

        double heat = effortHeat ?
            (effort / oldYIntervalSize) :
            (count / oldYIntervalSize);
        // [oldYBeginRange-oldYEndRange]=heat.
        s_data[size_t(oldX)][size_t(oldYBeginRange)] = heat;
    }
}


void
printHeatmap(double factor, bool linearScale, size_t scaleLimit = 0)
{
    // Add another column to get around the fact that GNU Plot doesn't
    // print the last column!
    buildColumn(s_data.size(), linearScale, scaleLimit);

    for (size_t x = 0; x < s_data.size(); x++)
    {
        if (s_data[x].empty())
            continue;

        if (linearScale)
        {
            for (size_t i = 0; i < scaleLimit; i++)
            {
                double heat = s_data[x][i];
                wcout << x << L" " << i << L" " << (heat / factor) << endl;
            }
        }
        else
        {
            for (int order = 1; order < 10; order++)
                for (size_t i = 1; i < 10; i++)
                {
                    size_t range = size_t(i * pow(10, double(order - 1)));
                    double heat = s_data[x][range];
                    wcout << x << L" " << range
                          << L" " << (heat / factor) << endl;
                }
        }

        wcout << endl;
    }
}


void
usage()
{
    wcerr << L"csp_heatmap: usage: csp_heatmap [options]" << endl
          << L"  options:" << endl
          << L"    --count-heat (-c)" << endl
          << L"                  heat given by the overall number" << endl
          << L"                  of mistakes at that depth" << endl
          << L"    --effort-heat (-e)" << endl
          << L"                  heat given by the overall effort" << endl
          << L"                  at that depth" << endl
          << L"    --linear-scale-y (-l) M" << endl
          << L"                  use a linear scale for y, " << endl
          << L"                  limited at M" << endl
          << L"    --factor (-f) F" << endl
          << L"                  factor used to normalize output" << endl
          << L"                  (used in conjunction with -c" << endl
          << L"                  can compute probabilities)" << endl
          << L"    --help (-h)" << endl
          << L"                  this help message" << endl
          << endl
          << L"  Input is in 2-column format & comes only from stdin" << endl
          << L"  Data must be sorted first by column 1, then by column 2"
          << endl;
}


void
printUnknownCharacterError(int c)
{
    std::wostringstream message;
    message << L"Bad character encountered in command line: " << (unsigned)c;
    std::wstring cString = L"X";
    cString[0] = c;

    if (isprint(c))
        message << L" ('" << cString << L"')";

    wcerr << message.str() << endl;
}


/*
 * Convert `optarg' into an unsigned long integer.  `optarg' is
 * assumed to contain a positive number in base 10.  On failure, this
 * function will abort().
 */
unsigned long
arg2ul(const wchar_t* message)
{
    assert(message);
    assert(optarg);

    errno = 0;
    char* error;
    unsigned long result = strtoul(optarg, &error, 10);

    if (((errno == ERANGE) && (result == ULONG_MAX)) || (error == optarg))
    {
        wcerr << message << endl;
        abort();
    }

    return result;
}


/*
 * Convert `optarg' into a double.  `optarg' is assumed to contain a
 * double.  On failure, this function will abort().
 */
double
arg2d(const wchar_t* message)
{
    assert(message);
    assert(optarg);

    errno = 0;
    char* error;
    double result = strtod(optarg, &error);

    if (errno == ERANGE || (result == 0 && error == optarg))
    {
        wcerr << message << endl;
        abort();
    }

    return result;
}


int
main(int argc, char* argv[])
{
    int c;
    double factor = 1;
    size_t scaleLimit = 100;
    bool linearScale = false;
    bool countHeat = false;
    bool effortHeat = false;

    while ((c = getopt_long(argc, argv, "cel:f:h", long_options, 0)) != -1)
        switch (c)
        {
            case 'c':
                if (effortHeat)
                {
                    usage();
                    return 13;
                }
                countHeat = true;
                break;

            case 'e':
                if (countHeat)
                {
                    usage();
                    return 13;
                }
                effortHeat = true;
                break;

            case 'l':
                linearScale = true;
                scaleLimit = arg2ul(L"Invalid linear scale limit");
                break;

            case 'f':
                factor = arg2d(L"Invalid normalization factor");
                break;

            case 'h':
                usage();
                return 0;

            case '?':
                usage();
                return 13;

            default:
                printUnknownCharacterError(c);
                usage();
                return 13;
        }

    if (!countHeat && !effortHeat)
    {
        usage();
        return 13;
    }

    heatmap(countHeat, effortHeat, linearScale, scaleLimit);
    printHeatmap(factor, linearScale, scaleLimit);
    return 0;
}
