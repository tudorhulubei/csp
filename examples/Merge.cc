// Merge.cc -- Merge columns.

/*
 * Copyright (C) 1998 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Merge.cc,v 1.11 2006/09/27 10:50:10 tudor Exp $

#include "csp_config.h"

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

#include "Conversions.h"


using namespace std;


int
main(int argc, char* argv[])
{
    wstring s;

    if (argc < 2)
    {
        wcerr << string2wstring(argv[0]) << L": usage: "
              << string2wstring(argv[0]) << L" file1 ... fileN" << endl;
        return 0;
    }

    vector<wifstream*> files;

    for (int i = 1; i < argc; i++)
    {
        files.push_back(new wifstream());
        files[i - 1]->open(argv[i], ios::in | ios::binary);
        if (!files[i - 1])
        {
            wcout << string2wstring(argv[0])
                  << L": Can't open file "
                  << string2wstring(argv[i]) << endl;
            return 13;
        }
    }

    // Note: this stops when the first file stops!
    while (*files[0] >> s)
    {
        wcout << s;
        for (int i = 1; i < argc - 1; i++)
        {
            *files[i] >> s;
            wcout << L" " << s;
        }
        wcout << endl;
    }

    for (int i = 0; i < argc - 1; i++)
        files[i]->close();

    return 0;
}
