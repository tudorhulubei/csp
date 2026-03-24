// LeastSquaresFitting.cc -- Compute the correlation coefficient
// (defining the quality of the fit) as well as the straight line best
// fitting a set of data points.  Useful for studying heavy tails.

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

// $Id: LeastSquaresFitting.cc,v 1.9 2009/04/28 00:08:21 tudor Exp $

// The theory behind this can be found at:
// http://mathworld.wolfram.com/LeastSquaresFitting.html


#include <cstdlib>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <cmath>
#include <cfloat>
#include <cerrno>
#include <cassert>
#include "getopt.h"


using namespace std;


struct option long_options[] =
{
    { "logscale", 0, 0, 'l' },
    { "logscale-x", 0, 0, 'x' },
    { "logscale-y", 0, 0, 'y' },
    { "begin", 1, 0, 'b' },
    { "end", 1, 0, 'e' },
    { "help", 0, 0, 'h' },
    { 0, 0, 0, '\0' },
};


long double
average(const vector<long double>& x)
{
    size_t n = x.size();
    long double sum = 0;
    for (size_t i = 0; i < n; i++)
        sum += x[i];
    return sum / n;
}


long double
sumOfProducts(
    const vector<long double>& x,
    const vector<long double>& y)
{
    size_t n = x.size();
    long double total = 0;
    for (size_t i = 0; i < n; i++)
        total += x[i] * y[i];
    return total;
}


long double
sumOfSquares(const vector<long double>& x)
{
    size_t n = x.size();
    long double xsum = average(x);
    return sumOfProducts(x, x) - n * xsum * xsum;
}


long double
sumOfSquares(const vector<long double>& x, const vector<long double>& y)
{
    size_t n = x.size();
    long double xSum = average(x);
    long double ySum = average(y);
    return sumOfProducts(x, y) - n * xSum * ySum;
}


long double
bCoefficient(const vector<long double>& x, const vector<long double>& y)
{
    return sumOfSquares(x, y) / sumOfSquares(x);
}


long double
aCoefficient(
    const vector<long double>& x,
    const vector<long double>& y,
    long double precomputedB)
{
    return average(y) - precomputedB * average(x);
}


long double
curveFitQuality(const vector<long double>& x, const vector<long double>& y)
{
    long double ss = sumOfSquares(x, y);
    return (ss * ss) / (sumOfSquares(x) * sumOfSquares(y));
}


void
usage()
{
    wcerr << L"csp_least_squares_fitting: "
          << L"usage: csp_least_squares_fitting [-l -x -y -b BEGIN -e END]"
          << endl
          << L"    -b BEGIN   the beginning of the range" << endl
          << L"    -e END     the end of the range" << endl
          << L"    -l         logscale for both axes" << endl
          << L"    -x         logscale for the X axis" << endl
          << L"    -y         logscale for the Y axis" << endl
          << L"    -h         this help message" << endl
          << L"  Input comes from stdin only" << endl;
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
    double begin = 0;
    double end = DBL_MAX;
    bool logScaleX = false;
    bool logScaleY = false;
    long double x;
    long double y;
    vector<long double> vx;
    vector<long double> vy;

    while ((c = getopt_long(argc, argv, "lxyb:e:h", long_options, 0)) != -1)
        switch (c)
        {
            case 'l':
                logScaleX = true;
                logScaleY = true;
                break;

            case 'x':
                logScaleX = true;
                break;

            case 'y':
                logScaleY = true;
                break;

            case 'b':
                begin = arg2d(L"Invalid beginning of range");
                break;

            case 'e':
                end = arg2d(L"Invalid end of range");
                break;

            case '?':
                usage();
                return 13;

            case 'h':
                usage();
                return 0;

            default:
                printUnknownCharacterError(c);
                return 13;
        }

    if (begin > end)
    {
        wcerr << L"csp_least_squares_fitting: invalid range: "
              << begin << L"-" << end << endl;
        return 13;
    }

    while (wcin >> x >> y)
    {
        if (x < begin || end < x)
            continue;

        if (logScaleX)
            x = log(x) / log(double(10));

        if (logScaleY)
            y = log(y) / log(double(10));

        vx.push_back(x);
        vy.push_back(y);
    }

    long double b = bCoefficient(vx, vy);
    long double a = aCoefficient(vx, vy, b);
    wcout << L"a=" << fixed << setprecision(16) << a << endl;
    wcout << L"b=" << fixed << setprecision(16) << b << endl;
    wcout << L"r2=" << fixed << setprecision(16)
          << curveFitQuality(vx, vy) << endl;

    return 0;
}
