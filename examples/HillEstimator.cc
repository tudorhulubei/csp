// HillEstimator.cc -- Compute the index of stability (alpha) of a
// data set using the adaptation of the Hill Estimator described in
// "Heavy-Tailed Phenomena in Satisfiability and Constraint
// Satisfaction Problems" by Carla P. Gomes and Bart Selman.

/*
 * Copyright (C) 2006 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: HillEstimator.cc,v 1.4 2006/05/04 03:12:48 tudor Exp $


#include <iostream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <cmath>
#include <cfloat>
#include <cerrno>
#include <cassert>
#include <algorithm>
#include "getopt.h"


using namespace std;


struct option long_options[] =
{
    { "lower-bound", 1, 0, 'l' },
    { "upper-bound", 1, 0, 'u' },
    { "help", 0, 0, 'h' },
    { 0, 0, 0, '\0' },
};


void
usage()
{
    wcerr << L"csp_hill_estimator: "
          << L"usage: csp_hill_estimator options" << endl
          << L"    -l   lower bound" << endl
          << L"    -u   upper bound" << endl
          << L"    -h   this help message" << endl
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
    double lowerBound = 0;
    double upperBound = DBL_MAX;
    long double x;
    vector<long double> data;

    while ((c = getopt_long(argc, argv, "l:u:h", long_options, 0)) != -1)
        switch (c)
        {
            case 'l':
                lowerBound = arg2d(L"Invalid lower bound");
                break;

            case 'u':
                upperBound = arg2d(L"Invalid upper bound");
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

    if (lowerBound > upperBound)
    {
        wcerr << L"csp_hill_estimator: invalid range: "
              << lowerBound << L"-" << upperBound << endl;
        return 13;
    }

    while (wcin >> x)
        data.push_back(x);

    sort(data.begin(), data.end());

    // k is the size of the sample.
    size_t k = data.size();

    // u = min i s.t. data[i] < upperBound, i.e. the number of
    // elements to discard at the end of the sorted data set.
    size_t u = 0;
    for (size_t i = 0; i < k; i++)
        if (data[i] > upperBound)
        {
            u = k - i - 1;
            break;
        }

    // r = the number of elements to consider in the estimator,
    // i.e. those between (max i s.t. data[i] >= lowerBound) and u.
    size_t r = 0;
    for (size_t i = 0; i < k; i++)
        if (data[i] >= lowerBound)
        {
            r = k - u - i;
            break;
        }

    size_t n = k - u;

#ifndef NDEBUG
    wcout << L"k=" << k << endl
          << L"r=" << r << L" for (lowerBound=" << lowerBound << L")" << endl
          << L"u=" << u << L" for (upperBound=" << upperBound << L")" << endl
          << L"n=" << n << endl;
#endif

    double alpha = 0;
    for (size_t j = 1; j <= r - 1; j++)
        alpha += log(data[n - r + j - 1]);
    alpha *= 1 / double(r);

    alpha += ((u + 1) / double(r)) * log(data[n - 1]);
    alpha -= ((u + r) / double(r)) * log(data[n - r - 1]);
    alpha = 1 / alpha;

    wcout << L"alpha=" << alpha << endl;
    return 0;
}
