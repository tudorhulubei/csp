// Filter.cc -- Convert time into milliseconds.

/*
 * Copyright (C) 1998,2003 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: TimeConverter.cc,v 1.2 2006/09/27 10:50:10 tudor Exp $

#include "csp_config.h"

#include <iostream>
#include <string>

#include "Conversions.h"


using namespace std;


inline int
value(wstring& s, int index)
{
    return s.at(index) - L'0';
}


int
main(int, char* argv[])
{
    wstring s;

    while (wcin >> s)
    {
        unsigned int seconds = 0;
        unsigned long milliseconds;

        switch (s.length())
        {
            case 13: // XXhXXmXX.XXXs
                seconds = (value(s, 0) * 10 + value(s, 1)) * 3600;
                s = s.substr(3);
            case 10: // XXmXX.XXXs
                seconds += (value(s, 0) * 10 + value(s, 1)) * 60;
                s = s.substr(3);
            case  7: // XX.XXXs
                seconds += (value(s, 0) * 10 + value(s, 1));
                milliseconds =
                    seconds * 1000 +
                    value(s, 3) * 100 +
                    value(s, 4) * 10 +
                    value(s, 5);
                break;
            default: // Unknown format
                if (s.length())
                    wcerr << string2wstring(argv[0])
                          << L": unknown format" << endl;
                return 1;
        }

        wcout << milliseconds << endl;
    }

    return 0;
}
