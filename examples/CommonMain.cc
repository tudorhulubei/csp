// CommonMain.cc -- Stuff common to al main()s.

/*
 * Copyright (C) 1999-2005 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: CommonMain.cc,v 1.101 2006/04/25 00:34:01 tudor Exp $

// Always first header, it may be precompiled.
#include <mycsp.h>

#include <stdexcept>
#include <cassert>
#include <cstdlib>

#ifndef _MSC_VER
#ifdef CSP_HAVE_UNISTD_H
#include <unistd.h>
#endif
#endif // !_MSC_VER

#include <climits>
#include <cerrno>
#include <iostream>
#include "getopt.h"

#include "CommonMain.h"


#define ILOG(level, message) CSP_LOG(L"main", level, message)


#ifdef _WIN32
bool isTeleType(int) { return false; }
int getProcessId() { return static_cast<int>(GetCurrentProcessId()); }
#else
bool isTeleType(int fd) { return isatty(fd); }
int getProcessId() { return static_cast<int>(getpid()); }
#endif


std::wstring g_program;
csp::Randomizer* g_randomizer;
unsigned int g_seed;
CommonOptions g_options;


/*
 * Convert `optarg' into an unsigned long integer.  `optarg' is
 * assumed to contain a positive number in base 10.  On failure, this
 * function will abort().
 */
unsigned long
arg2ul(const wchar_t* message)
{
    assert(message);
    assert(optarg);

    errno = 0;
    char* error;
    unsigned long result = strtoul(optarg, &error, 10);

    if (((errno == ERANGE) && (result == ULONG_MAX)) || (error == optarg))
    {
        ILOG(Error, message);
        abort();
    }

    return result;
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
        ILOG(Error, message);
        abort();
    }

    return result;
}


void
usage()
{
    extern const wchar_t* g_help;

    std::wcout << L"usage: " << g_program << L" options"
               << std::endl << std::endl << g_help;
}


void
configureLogging()
{
    using namespace csp;
    Log::setLevel(Notice);
    Log::setPreambleFlags(LogAll & ~(LogThreadId | LogProcessId));
    Log::registerPattern(L"main");
}


int
sanityChecks(int argc, char* argv[])
{
    if (argc == 1)
    {
        // No arguments given.
        usage();
        return -1;
    }

    if (optind < argc)
    {
        std::wostringstream message;
        message << L"unknown extra arguments:";
        while (optind < argc)
            message << L" " << argv[optind++];
        ILOG(Error, message.str());
        usage();
        return 1;
    }

    return 0;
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

    ILOG(Error, message.str());
}


void
parseHeuristicSpecification(
    std::wstring& name,
    double& quality,
    double& equivalence,
    std::vector<std::pair<double, double> >& intervals,
    bool& analysis)
{
    // The 1st component is the name of the heuristic.
    std::vector<std::wstring> v;
    wstring2container(string2wstring(optarg), inserter(v, v.end()), L":");
    assert(v.size());
    name = v[0];
    quality = 1;
    equivalence = 0;
    analysis = false;

    if (v.size() == 1)
        return;

    size_t l;
    char* error;
    std::string tmp;
    double result;

    // The 2nd component should be the heuristic's quality, a number
    // between 0 and 1.
    l = v[1].size();
    char* q = new char[l + 1];
    tmp = wstring2string(v[1]);
    strncpy(q, tmp.c_str(), l);
    q[l] = '\0';
    errno = 0;
    result = strtod(q, &error);

    if (errno == ERANGE || (result == 0 && error == q))
    {
        ILOG(Warning, L"Invalid heuristic quality for `" <<
             name << L"'; ignored");
    }
    else if (result < 0 || result > 1)
    {
        ILOG(Warning, L"Heuristic quality " << result <<
             L" not in 0-1 range for `" << name << L"'; ignored");
    }
    else
        quality = result;
    delete[] q;

    if (v.size() == 2)
        return;

    // The 3rd component should be a comma-separated list of depth
    // percentage intervals, e.g. "10-20,15.2-17.3".
    std::vector<std::wstring> pairs;
    wstring2container(v[2], inserter(pairs, pairs.end()), L",");
    for (size_t i = 0; i < pairs.size(); i++)
    {
        std::vector<std::wstring> endpoints;
        wstring2container(
            pairs[i], inserter(endpoints, endpoints.end()), L"-");

        if (endpoints.size() < 2)
        {
            ILOG(Warning, L"Interval " << i << L" defined as `" <<
                 pairs[i] << L"' is incompletely specified for `" <<
                 name << L"'; ignored");
            continue;
        }

        if (endpoints.size() > 2)
        {
            ILOG(Warning, L"Junk at the end of interval " << i <<
                 L" defined as `" << pairs[i] << L"' ignored for `" <<
                 name << L"'");
        }

        // Convert the endpoint to doubles.
        try
        {
            double b = wstring2double(endpoints[0]);
            double e = wstring2double(endpoints[1]);

            if (b > e)
                throw std::invalid_argument("beginning > end");

            intervals.push_back(std::pair<double, double>(b, e));
        }
        catch (std::invalid_argument&)
        {
            ILOG(Warning, L"Interval " << i << L" defined as `" <<
                 pairs[i] << L"' is invalid for `" <<
                 name << L"'; ignored");
            continue;
        }
    }

    if (v.size() == 3)
        return;

    // The 4th component should be a flag turning the heuristic
    // analysis on and off.  By default it is off.
    if (v[3] == L"on")
        analysis = true;
    else if (v[3] != L"off")
    {
        ILOG(Warning, L"Invalid analysis flag for `" <<
             name << L"'; turned off");
    }

    if (v.size() == 4)
        return;

    // The 5th component should be the heuristic's equivalence, a
    // number between 0 and 1.
    l = v[4].size();
    char* e = new char[l + 1];
    tmp = wstring2string(v[4]);
    strncpy(e, tmp.c_str(), l);
    e[l] = '\0';
    errno = 0;
    result = strtod(e, &error);

    if (errno == ERANGE || (result == 0 && error == e))
    {
        ILOG(Warning, L"Invalid heuristic equivalence for `" <<
             name << L"'; ignored");
    }
    else if (result < 0 || result > 1)
    {
        ILOG(Warning, L"Heuristic equivalence " << result <<
             L" not in 0-1 range for `" << name << L"'; ignored");
    }
    else
        equivalence = result;
    delete[] e;

    if (v.size() > 5)
        ILOG(Warning, L"Additional parameters `" << v[3] <<
             L"',... ignored in heuristic specification for `" <<
             name << L"'");
}
