// CDF.cc -- Compute the cumulative distribution function (CDF) of a
// data set, or 1-CDF (based on a command line flag).  CDF is the
// probability of encountering a value less than or equal to x.

/*
 * Copyright (C) 2005,2006 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: CDF.cc,v 1.13 2007/01/16 05:11:26 tudor Exp $

#ifdef _MSC_VER
// Avoid deprecation messages for functions with new, "secure" equivalents.
#define _CRT_SECURE_NO_DEPRECATE
#endif

#include <iostream>
#include <cassert>
#include <list>
#include <sstream>
#include "getopt.h"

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


struct option long_options[] =
{
    { "le", 0, 0, 'l' },
    { "gt", 0, 0, 'g' },
    { "zero", 0, 0, 'z' },
    { "help", 0, 0, 'h' },
    { 0, 0, 0, '\0' },
};


void
usage()
{
    wcerr << L"csp_cdf: usage: csp_cdf options" << endl
          << L"  options:" << endl
          << L"    --le (-l)   compute CDF, i.e. P(X) <= x" << endl
          << L"    --gt (-g)   compute 1-CDF, i.e. P(X) > x (default)" << endl
          << L"    --zero (-z) allow zeros in output (bad for log plots)"
          << endl
          << L"    --help (-h) this help message" << endl;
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


int
main(int argc, char *argv[])
{
    int c;
    bool zeroOk = false;
    double n, p = -1;
    unsigned total = 0;
    list<double> numbers;
    // To implement support for floating point, we need a hash_map
    // that uses a floating point number as a key.  Not hard, we need
    // to have a hash function that returns the integer part of the
    // floating point key, and a comparison function that compares the
    // integer parts.  Not worth doing it now, as we don't need it.
    hash_map<unsigned, unsigned> count;
    bool lessThanOrEqual = false;

    while ((c = getopt_long(argc, argv, "lgzh", long_options, 0)) != -1)
        switch (c)
        {
            case 'l':
                lessThanOrEqual = true;
                break;

            case 'g':
                lessThanOrEqual = false;
                break;

            case 'z':
                zeroOk = true;
                break;

            case '?':
                usage();
                return 13;

            case 'h':
                usage();
                return 0;

            default:
                printUnknownCharacterError(c);
                return 13;
        }

    // Note that we assume input to be sorted.  This is done so that
    // whenever we read a new number, we know it can't fall in between
    // two other previous numbers, and so we don't have to increment
    // counters for all the integers in-between previous numbers - we
    // only have to increment the counters of the numbers we read
    // before.  This decreases the memory requirement for this tool
    // and the size of the data GNU Plot will have to process (well,
    // that was handled in a more complicated way previously anyway,
    // but with the new data structure (a hash map) we really don't
    // have to do much for that).
    while (wcin >> n)
    {
        if (n < p)
        {
            wcerr << L"csp_cdf: Invalid input (not sorted)!" << endl;
            abort();
        }

        if (n != unsigned(n))
        {
            wcerr << L"csp_cdf: Floating point numbers not supported!" << endl;
            abort();
        }

        // Stop at n, to avoid looping unnecessarily.
        for (list<double>::const_iterator i = numbers.begin();
             (i != numbers.end()) && (*i < unsigned(n)); ++i)
        {
            assert(count.find(unsigned(*i)) != count.end());
            count[unsigned(*i)]++;
        }

        count[unsigned(n)] = 0;
        if (n != p)
            numbers.push_back(n);
        p = n;
        total++;
    }

    assert(!numbers.empty());
    size_t size = numbers.size();

    // Don't print the first, we're looking for the probability of
    // encountering a number being less than that, and since there's
    // nothing before it, that probability is 0.  Also, don't print
    // the last number, it's count is 0.
    list<double>::const_iterator i = numbers.begin();
    list<double>::const_iterator e = numbers.end();

    if (!lessThanOrEqual && !zeroOk)
    {
        // Plotting 1-CDF.  Can't have 0s in the output if we want to
        // be able to plot it on a log scale.
        --e;
    }

    for (; i != e; ++i)
    {
        assert((size == 1) || (count.find(unsigned(*i)) != count.end()));
        wcout << *i << L" ";
        double p = (size == 1) ? 0 : double(count[unsigned(*i)]) / total;
        wcout << (lessThanOrEqual ? 1 - p : p) << endl;
    }

    if (!lessThanOrEqual && !zeroOk && (size > 1))
    {
        // Ok, this is a bit subtle.  We can't just ignore the last
        // point simply because the probability of something greater
        // than it is 0.  The last point may be much further out than
        // the one before it, and so we want the last stretch visible
        // in the plot.  For instance, consider the following data set:
        //
        // 1, 2, 3, 100
        //
        // There is obviously a 0.25 probability of a value greater
        // than 99, and we want to show that.  The following code
        // takes care of it.
        --i;

        if (unsigned(*i) + 1 != unsigned(*e))
        {
            wcout << *e - 1 << L" ";
            double p = 1 / double(total);
            wcout << p << endl;
        }
    }

    return 0;
}
