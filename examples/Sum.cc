// Sum.cc -- Compute the sum of the values in a column in a data file
// containing lines in the "X Y ..." format.

/*
 * Copyright (C) 2004 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Sum.cc,v 1.9 2009/04/28 00:08:21 tudor Exp $

#include <climits>
#include <cstring>
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <sstream>


using namespace std;


void
sum1()
{
    double x;
    double sum = 0;

    while (wcin >> x)
        sum += x;

    wcout << fixed << sum << endl;
}


void
sum2()
{
    bool first = true;
    double x, y;
    double sum = 0;
    double oldx = INT_MIN;

    while (wcin >> x >> y)
    {
        if (x == oldx)
        {
            sum += y;
        }
        else
        {
            if (!first)
                wcout << scientific
                      << oldx << L" "
                      << fixed
                      << sum
                      << endl;
            first = false;
            sum = y;
            oldx = x;
        }
    }

    if (!first)
        wcout << scientific
              << x << L" "
              << fixed
              << sum
              << endl;
}


void
sum3()
{
    bool first = true;
    double x, y, z;
    double sum = 0;
    double oldx = INT_MIN;
    double oldy = INT_MIN;

    while (wcin >> x >> y >> z)
    {
        if (x == oldx && y == oldy)
        {
            sum += z;
        }
        else
        {
            if (!first)
                wcout << scientific
                      << oldx << L" "
                      << oldy << L" "
                      << fixed
                      << sum
                      << endl;
            first = false;
            sum = z;
            oldx = x;
            oldy = y;
        }
    }

    if (!first)
        wcout << scientific << x << L" " << y << L" " << fixed << sum << endl;
}


void
sum4()
{
    bool first = true;
    double x, y, z, w;
    double sum = 0;
    double oldx = INT_MIN;
    double oldy = INT_MIN;
    double oldz = INT_MIN;

    while (wcin >> x >> y >> z >> w)
    {
        if (x == oldx && y == oldy && z == oldz)
        {
            sum += w;
        }
        else
        {
            if (!first)
                wcout << scientific
                      << oldx << L" "
                      << oldy << L" "
                      << oldz << L" "
                      << fixed
                      << sum
                      << endl;
            first = false;
            sum = w;
            oldx = x;
            oldy = y;
            oldz = z;
        }
    }

    if (!first)
        wcout << scientific
              << x << L" "
              << y << L" "
              << z << L" "
              << fixed
              << sum
              << endl;
}


void
usage()
{
    wcerr << L"csp_sum: usage: csp_sum options" << endl
          << L"  options:" << endl
          << L"    -1 compute the sum of the 1st column "
          << L"in a 1-column input" << endl
          << L"    -2 compute the sum of the 2nd column "
          << L"in a 2-columns input" << endl
          << L"    -3 compute the sum of the 3rd column "
          << L"in a 3-columns input" << endl
          << L"    -4 compute the sum of the 4th column "
          << L"in a 4-columns input" << endl
          << L"  Input comes from stdin only" << endl;
}


int
main(int argc, char* argv[])
{
    if (argc != 2)
    {
        usage();
        exit(13);
    }

    if (strcmp(argv[1], "-1") == 0)
        sum1();
    else if (strcmp(argv[1], "-2") == 0)
        sum2();
    else if (strcmp(argv[1], "-3") == 0)
        sum3();
    else if (strcmp(argv[1], "-4") == 0)
        sum4();
    else
    {
        usage();
        exit(13);
    }

    return 0;
}
