// Average.cc -- Compute the average of the values in a column in a
// data file containing lines in the "X Y" format.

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

// $Id: Average.cc,v 1.7 2009/04/28 00:08:21 tudor Exp $

#include <climits>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <sstream>


using namespace std;


void
average1()
{
    int count = 0;
    double x;
    double average = 0;

    while (wcin >> x)
    {
        average += x;
        count++;
    }

    wcout << (average / count) << endl;
}


void
average2()
{
    bool first = true;
    int count = 0;
    double x, y;
    double average = 0;
    double oldx = INT_MIN;

    while (wcin >> x >> y)
    {
        if (x == oldx)
        {
            average += y;
            count++;
        }
        else
        {
            if (!first)
                wcout << oldx << L" " << (average / count) << endl;
            first = false;
            average = y;
            count = 1;
            oldx = x;
        }
    }

    if (!first)
        wcout << x << L" " << (average / count) << endl;
}


void
average3()
{
    bool first = true;
    int count = 0;
    double x, y, z;
    double average = 0;
    double oldx = INT_MIN;
    double oldy = INT_MIN;

    while (wcin >> x >> y >> z)
    {
        if (x == oldx && y == oldy)
        {
            average += z;
            count++;
        }
        else
        {
            if (!first)
                wcout << oldx << L" "
                      << oldy << L" "
                      << (average / count) << endl;
            first = false;
            average = z;
            count = 1;
            oldx = x;
            oldy = y;
        }
    }

    if (!first)
        wcout << x << L" " << y << L" " << (average / count) << endl;
}


void
usage()
{
    wcerr << L"csp_average: usage: csp_average options" << endl
          << L"  options:" << endl
          << L"    -1 compute the average of the 1st column "
          << L"in a 1-column input" << endl
          << L"    -2 compute the average of the 2nd column "
          << L"in a 2-columns input" << endl
          << L"    -3 compute the average of the 3rd column "
          << L"in a 3-columns input" << endl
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
        average1();
    else if (strcmp(argv[1], "-2") == 0)
        average2();
    else if (strcmp(argv[1], "-3") == 0)
        average3();
    else
    {
        usage();
        exit(13);
    }

    return 0;
}
