// Count.cc -- Count the number of times each number occurs in the
// input, which is assumed sorted numerically.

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

// $Id: Count.cc,v 1.7 2009/04/28 00:08:21 tudor Exp $

#include <cstdlib>
#include <cstring>
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <sstream>
#include <cmath>
#include <cfloat>


using namespace std;


void
count1()
{
    double x, old = -DBL_MAX;
    size_t count = 0;

    while (wcin >> x)
    {
        if (x == old)
            count++;
        else
        {
            if (count != 0)
                wcout << old << L" " << count << endl;
            old = x;
            count = 1;
        }
    }

    if (old != -DBL_MAX)
        wcout << old << L" " << count << endl;
}


void
count2()
{
    double x, y;
    double oldx = -DBL_MAX;
    double oldy = -DBL_MAX;
    size_t count = 0;

    while (wcin >> x >> y)
    {
        if (x == oldx && y == oldy)
            count++;
        else
        {
            if (count != 0)
                wcout << oldx << L" " << oldy << L" " << count << endl;

            oldx = x;
            oldy = y;
            count = 1;
        }
    }

    if (oldx != -DBL_MAX && oldy != -DBL_MAX)
        wcout << oldx << L" " << oldy << L" " << count << endl;
}


void
usage()
{
    wcerr << L"csp_count: usage: csp_count options" << endl
          << L"  options:" << endl
          << L"    -1 compute the counts for the 1st column "
          << L"in a 1-column input" << endl
          << L"    -2 compute the counts for the 2nd column "
          << L"in a 2-columns input" << endl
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
        count1();
    else if (strcmp(argv[1], "-2") == 0)
        count2();
    else
    {
        usage();
        exit(13);
    }

    return 0;
}
