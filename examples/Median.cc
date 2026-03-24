// Median.cc -- Compute the median of the Y values in a data file
// containing lines in the "X Y" format.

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

// $Id: Median.cc,v 1.6 2009/04/28 00:08:21 tudor Exp $

#include <climits>
#include <cstring>
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <sstream>
#include <vector>
#include <algorithm>


using namespace std;


static vector<double> s_data;


void
median1()
{
    double x;

    while (wcin >> x)
        s_data.push_back(x);

    sort(s_data.begin(), s_data.end());
    wcout << s_data[s_data.size() / 2] << endl;
}


void
median2()
{
    bool first = true;
    double x, y;
    double oldx = INT_MIN;

    while (wcin >> x >> y)
    {
        if (x == oldx)
        {
            s_data.push_back(y);
        }
        else
        {
            if (!first)
            {
                sort(s_data.begin(), s_data.end());
                wcout << oldx << L" " << s_data[s_data.size() / 2] << endl;
            }

            first = false;
            s_data.clear();
            s_data.push_back(y);
            oldx = x;
        }
    }

    if (!first)
    {
        sort(s_data.begin(), s_data.end());
        wcout << x << L" " << s_data[s_data.size() / 2] << endl;
    }
}


void
median3()
{
    bool first = true;
    double x, y, z;
    double oldx = INT_MIN;
    double oldy = INT_MIN;

    while (wcin >> x >> y >> z)
    {
        if (x == oldx && y == oldy)
        {
            s_data.push_back(z);
        }
        else
        {
            if (!first)
            {
                sort(s_data.begin(), s_data.end());
                wcout << oldx << L" "
                      << oldy << L" "
                      << s_data[s_data.size() / 2] << endl;
            }

            first = false;
            s_data.clear();
            s_data.push_back(z);
            oldx = x;
            oldy = y;
        }
    }

    if (!first)
    {
        sort(s_data.begin(), s_data.end());
        wcout << x << L" " << y << L" " << s_data[s_data.size() / 2] << endl;
    }
}


void
usage()
{
    wcerr << L"csp_median: usage: csp_median options" << endl
          << L"  options:" << endl
          << L"    -1 compute the median of the 1st column "
          << L"in a 1-column input" << endl
          << L"    -2 compute the median of the 2nd column "
          << L"in a 2-columns input" << endl
          << L"    -3 compute the median of the 3rd column "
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
        median1();
    else if (strcmp(argv[1], "-2") == 0)
        median2();
    else if (strcmp(argv[1], "-3") == 0)
        median3();
    else
    {
        usage();
        exit(13);
    }

    return 0;
}
