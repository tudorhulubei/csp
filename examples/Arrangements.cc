// Arrangements.cc -- Arrangements of strings, for running tests with
// all the possible combinations of command line options.

/*
 * Copyright (C) 2003 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Arrangements.cc,v 1.7 2006/09/27 10:50:10 tudor Exp $

#include "csp_config.h"

#include <iostream>
#include <cassert>
#include <list>

#include "Conversions.h"


using namespace std;


typedef list<wstring> container_t;


void
print(const container_t& c)
{
    container_t::const_iterator i = c.begin();
    container_t::const_iterator e = c.end();

    for (; i != e; ++i)
    {
        // `wcout << *i' doesn't work in Microsoft Visual C++ .Net 7.0.
        wcout << (*i).c_str() << L" ";
    }

    wcout << endl;
}


void
subset(container_t c, container_t p, size_t k)
{
    if (p.size() == k)
    {
        print(p);
        return;
    }

    for (container_t::iterator i = c.begin(); i != c.end();)
    {
        wstring v = *i;
        p.push_back(*i);
        container_t::iterator next = i;
        ++next;
        c.erase(i);
        i = next;
        subset(c, p, k);
        c.insert(next, v);
        p.pop_back();
    }
}


int
main(int argc, char* argv[])
{
    container_t l, p;

    if (argc < 2)
    {
        wcerr << L"No arguments given!" << endl;
        return 13;
    }

    for (int i = 1; i < argc; i++)
        l.push_back(string2wstring(argv[i]));

    for (int j = 1; j < argc; j++)
        subset(l, p, j);

    return 0;
}
