// PDF.cc -- Compute the probability distribution function of a data
// set.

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

// $Id: PDF.cc,v 1.6 2006/10/19 16:33:41 tudor Exp $

#ifdef _MSC_VER
// Avoid deprecation messages for functions with new, "secure" equivalents.
#define _CRT_SECURE_NO_DEPRECATE
#endif

#include <iostream>
#include <cassert>
#include <list>
#include <algorithm>

#ifdef __GNUG__
#include <ext/hash_map>
#endif  // __GNUG__

#ifdef _MSC_VER
#include <hash_map>
#endif

// Avoid the std:: madness!
using namespace std;

// GNU C++ defines the hash_* classes in the __gnu_cxx namespace.
#ifdef __GNUG__
using namespace __gnu_cxx;
#endif

// Visual C++ .Net 2003 defines the hash_* classes in the stdext namespace.
#if defined(_MSC_VER) && (_MSC_VER >= 1310)
using namespace stdext;
#endif


int
main()
{
    double n;
    unsigned total = 0;
    list<unsigned> numbers;
    hash_map<unsigned, unsigned> count;

    while (wcin >> n)
    {
        count[unsigned(n)]++;
        total++;
        if (find(numbers.begin(), numbers.end(), unsigned(n)) == numbers.end())
            numbers.push_back(unsigned(n));
    }

    numbers.sort();

    list<unsigned>::const_iterator i = numbers.begin();
    list<unsigned>::const_iterator e = numbers.end();
    for (; i != e; ++i)
    {
        assert(count.find(*i) != count.end());
        wcout << *i << L" " << (double(count[*i]) / total) << endl;
    }

    return 0;
}
