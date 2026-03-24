// Bezier.cc -- Compute the Bezier curve for a set of data points.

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

// $Id$

#include <cstdlib>
#include <climits>
#include <iostream>
#include <sstream>
#include <vector>
#include <cmath>
#include <cfloat>
#include <cerrno>
#include <cassert>
#include "getopt.h"


using namespace std;


class Point
{
  public:
    Point() : m_x(0), m_y(0), m_z(0) {}
    Point(double x, double y, double z) : m_x(x), m_y(y), m_z(z) {}

    long double m_x;
    long double m_y;
    long double m_z;
};


struct option long_options[] =
{
    { "points", 0, 0, 'p' },
    { "equidistant", 0, 0, 'e' },
    { "statistics", 0, 0, 's' },
    { 0, 0, 0, '\0' },
};


// Compute and cache factorials.
long double
factorial(int n)
{
    static vector<long double> s_factorialCache;
    size_t size = s_factorialCache.size();

    if (size_t(n) < size)
        return s_factorialCache[n];

    if (size == 0)
    {
        s_factorialCache.push_back(1);
        size++;
    }

    long double f = s_factorialCache[size - 1];
    for (int i = size; i <= n; i++)
    {
        f *= i;
        s_factorialCache.push_back(f);
    }

    return f;
}

// Compute the factorial function for Bernstein basis, i.e.
// (n!/(i!*(n-i)!)).
long double
ni(int n, int i)
{
    long double ni = 1;

    for (int x = n - i + 1; x <= n; x++)
        ni *= x;

    ni /= factorial(i);

    return ni;
}


// Compute the Bernstein basis.
long double
bernstein(int n, int i, long double t)
{
    long double ti;
    long double tni;

    // Handle special cases to avoid domain problems with pow().
    if (t == 0 && i == 0)
        ti = 1;
    else
        ti = powl(t, i);

    if (n == i && t == 1)
        tni = 1;
    else
        tni = powl(1 - t, n - i);

    return ni(n, i) * ti * tni;
}


// Compute the Bezier curve.
void
bezier(vector<Point>& inputPoints, vector<Point>& curvePoints)
{
    size_t nInputPoints = inputPoints.size();
    size_t nCurvePoints = curvePoints.size();

    long double t = 0;
    long double step = 1 / static_cast<long double>(nCurvePoints - 1);

    for (size_t cp = 0; cp < nCurvePoints; cp++)
    {
        if (1 - t < 5e-6)
            t = 1;

        // Generate a point on the curve.
        curvePoints[cp].m_x = 0;
        curvePoints[cp].m_y = 0;
        curvePoints[cp].m_z = 0;
        for (size_t ip = 0; ip < nInputPoints; ip++)
        {
            long double b = bernstein(nInputPoints - 1, ip, t);
            curvePoints[cp].m_x += b * inputPoints[ip].m_x;
            curvePoints[cp].m_y += b * inputPoints[ip].m_y;
            curvePoints[cp].m_z += b * inputPoints[ip].m_z;
        }

        t += step;
    }
}


void
usage()
{
    wcerr << L"csp_bezier: usage: csp_bezier -p points [-e]" << endl
          << L"  options:" << endl
          << L"  --points (-p) n       generate a curve with n points" << endl
          << L"                        (default=1000)" << endl
          << L"  --equidistant (-e) d  output only a subset of the" << endl
          << L"                        curve points, computed to be" << endl
          << L"                        roughly equidistant at distance" << endl
          << L"                        d on the X axis; d will not be" << endl
          << L"                        allowed to be lower than the" << endl
          << L"                        maximum delta-x in the data" << endl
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
    size_t n = 1000;
    double distance = 1;
    bool statistics = false;
    bool equidistant = false;

    while ((c = getopt_long(argc, argv, "p:e:s", long_options, 0)) != -1)
        switch (c)
        {
            case 'p':
                n = arg2ul(L"Invalid number of points");
                break;

            case 'e':
                equidistant = true;
                distance = arg2d(L"Invalid distance");
                break;

            case 's':
                statistics = true;
                break;

          case 'h':
                usage();
                return 0;

            case '?':
                usage();
                return 13;

            default:
                printUnknownCharacterError(c);
                return 13;
        }

    vector<Point> inputPoints;
    vector<Point> curvePoints(n);

    long double x, y;
    while (wcin >> x >> y)
        inputPoints.push_back(Point(x, y, 1));

    // This can actually handle 3D data.
    bezier(inputPoints, curvePoints);

    size_t nCurvePoints = curvePoints.size();

    long double minDeltaX = LDBL_MAX;
    for (size_t i = 1; i < nCurvePoints; i++)
    {
        long double deltaX =
            fabsl(curvePoints[i].m_x - curvePoints[i - 1].m_x);
        if (deltaX < minDeltaX)
            minDeltaX = deltaX;
    }

    long double maxDeltaX = 0;
    for (size_t i = 1; i < nCurvePoints; i++)
    {
        long double deltaX =
            fabsl(curvePoints[i].m_x - curvePoints[i - 1].m_x);
        if (deltaX > minDeltaX)
            maxDeltaX = deltaX;
    }

    if (statistics)
    {
        wcerr << L"Minimum delta-x: " << minDeltaX << endl;
        wcerr << L"Maximum delta-x: " << maxDeltaX << endl;
    }
    else if (equidistant)
    {
        // Do not allow distance to be smaller than what's possible.
        if (distance < maxDeltaX)
            distance = maxDeltaX;

        for (double d = curvePoints[0].m_x;
             d < curvePoints[nCurvePoints - 1].m_x;
             d += distance)
        {
            size_t bestI = 0;
            // Find the closest x coordinate to d.
            for (size_t i = 0; i < nCurvePoints; i++)
                if (fabsl(curvePoints[i].m_x - d) <
                    fabsl(curvePoints[bestI].m_x - d))
                    bestI = i;

            wcout << curvePoints[bestI].m_x << L" "
                  << curvePoints[bestI].m_y << endl;
        }
    }
    else
        for (size_t i = 0; i < nCurvePoints; i++)
            wcout << curvePoints[i].m_x << L" "
                  << curvePoints[i].m_y << endl;

    return 0;
}
