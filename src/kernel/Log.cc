// Log.cc -- Implementation of a level/pattern based logging mechanism.

/*
 * Copyright (C) 2003 Tudor Hulubei <tudor@hulubei.net>.
 *
 * This library is free software; you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as
 * published by the Free Software Foundation; either version 2, or (at
 * your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA,
 * 02111-1307, USA.
 */

// $Id: Log.cc,v 1.16 2010/04/17 21:44:00 tudor Exp $

#include <csp.h>

#ifdef _WIN32
#include <windows.h>
#endif

#ifndef _MSC_VER
#ifdef CSP_HAVE_UNISTD_H
#include <unistd.h>
#endif
#endif // !_MSC_VER

#include <iostream>
#include <stdexcept>
#include <sstream>
#include "Log.h"


CSP_NAMESPACE_BEGIN(csp);


// Our log is implemented as a singleton (the g_cspLog object below),
// so the static global data for the mutex is quite in order.
static Mutex::GlobalData* s_globalData;

// The global Log object that logs lines of at most 256 characters.
GlobalLog* g_cspLog;

// The list of terminals with support for ANSI color sequences.
static const char* s_colorTerminals[] =
{
    "xterm",
    "xterm-color",
    "xterm-debian",
    "rxvt",
    "xterms",
    "aixterm",
    "iris-ansi",
    "iris-ansi-net",
    "dtterm",
    "linux",
    "cygwin",
    0
};


static const wchar_t* s_green = L"\x1b[32m\x1b[1m";
static const wchar_t* s_red = L"\x1b[31m\x1b[1m";
static const wchar_t* s_yellow = L"\x1b[33m\x1b[1m";
static const wchar_t* s_cyan = L"\x1b[36m\x1b[1m";
static const wchar_t* s_blue = L"\x1b[34m\x1b[1m";
static const wchar_t* s_magenta = L"\x1b[35m\x1b[1m";
static const wchar_t* s_gray = L"\x1b[30m\x1b[1m";
static const wchar_t* s_default = L"\x1b[0m";


#define ILOG(level, message) CSP_LOG(L"csp::Log", level, message)


Log::Log(const wstring& programName)
{
    assert(s_globalData == 0);
    assert(g_cspLog == 0);
    s_globalData = new Mutex::GlobalData();

    int columns;
    char* env = getenv("COLUMNS");

    if (env)
        sscanf(env, "%d", &columns);
    else
    {
#ifdef _WIN32
        columns = 80;
#else
        columns = 255;
#endif
    }

    if (!outputToTTY())
        columns = 32767;

#ifdef _WIN32
    int reserve = 2;
#else
    int reserve = 1;
#endif

    g_cspLog = new GlobalLog(programName, *s_globalData, columns - reserve);
}


Log::~Log()
{
    assert(g_cspLog);
    assert(s_globalData);
    delete g_cspLog;
    g_cspLog = 0;
    delete s_globalData;
    s_globalData = 0;
}


GlobalLog::GlobalLog(
    const wstring& programName,
    Mutex::GlobalData& globalData,
    size_t maxLineLength) :
    m_level(Info),
    m_threshold(Notice),
    m_preambleFlags(LogAll),
    m_maxLineLength(maxLineLength),
    m_useIndentation(false),
    m_spaces(4),
    m_useColors(false),
    m_globalData(globalData),
    m_mutex(&m_globalData)
{
    // Take the basename of the given path.
    wstring::size_type i = programName.rfind(L'/');
    if (i == wstring::npos)
        i = programName.rfind(L'\\');
    m_programName = (i == wstring::npos) ?
        programName :
        programName.substr(i + 1, wstring::npos);

    // Get rid of the ".exe" extension, if any.
    size_t l = m_programName.size();
    if ((l > 4) && (m_programName.rfind(L".exe") == l - 4))
        m_programName = m_programName.substr(0, l - 4);

    // Register all the logging levels.
    m_levelInfo.push_back(pair<wstring, wstring>(L"info", s_green));
    m_levelInfo.push_back(pair<wstring, wstring>(L"error", s_red));
    m_levelInfo.push_back(pair<wstring, wstring>(L"warning", s_yellow));
    m_levelInfo.push_back(pair<wstring, wstring>(L"notice", s_cyan));
    m_levelInfo.push_back(pair<wstring, wstring>(L"debug0", s_blue));
    m_levelInfo.push_back(pair<wstring, wstring>(L"debug1", s_magenta));
    m_levelInfo.push_back(pair<wstring, wstring>(L"debug2", s_gray));
    m_levelInfo.push_back(pair<wstring, wstring>(L"debug", L""));

    m_maxLogLevelNameLength = 0;
    for (size_t j = 0, n = m_levelInfo.size(); j < n; j++)
    {
        size_t size = m_levelInfo[j].first.size();
        if (m_maxLogLevelNameLength < size)
            m_maxLogLevelNameLength = size;
    }

    // Pattern for logging inside the log system.
    m_patterns.push_back(L"csp::log");

#ifndef _MSC_VER
    // Check if `LOG_STREAM' is a terminal.  Enable the use of colors
    // if that's the case.
    if (outputToTTY())
        if (char* env = getenv("TERM"))
            for (size_t i = 0; s_colorTerminals[i]; i++)
                if (strcmp(env, s_colorTerminals[i]) == 0)
                {
                    m_useColors = true;
                    break;
                }
#endif // !_MSC_VER
}


void
GlobalLog::setLevel(const LogLevel level)
{
    lock();

    if (level >= Info &&
        level <= static_cast<int>(m_levelInfo.size()))
        m_level = level;

    unlock();
}


void
GlobalLog::setThreshold(const LogLevel threshold)
{
    lock();

    if (threshold >= Info &&
        threshold <= static_cast<int>(m_levelInfo.size()))
        m_threshold = threshold;

    unlock();
}


const wstring
GlobalLog::levelName(const LogLevel level) const
{
    return (level >= Info &&
            level < static_cast<int>(m_levelInfo.size())) ?
        m_levelInfo[level].first : L"?";
}


const wstring
GlobalLog::levelColor(const LogLevel level) const
{
    return (level >= Info &&
            level < static_cast<int>(m_levelInfo.size())) ?
        m_levelInfo[level].second : L"";
}


void
GlobalLog::registerPattern(const wstring& pattern)
{
    lock();

    if (find(m_patterns.begin(), m_patterns.end(), pattern) ==
        m_patterns.end())
        m_patterns.push_back(pattern);
    else
        ILOG(Warning, L"Pattern '" << pattern << L"' already registered");

    unlock();
}


void
GlobalLog::unregisterPattern(const wstring& pattern)
{
    lock();

    vector<wstring>::iterator position =
        find(m_patterns.begin(), m_patterns.end(), pattern);

    if (position == m_patterns.end())
    {
        ILOG(Warning, L"Attempt to unregister non-registered pattern '" <<
             pattern << L"'");
    }
    else
    {
        if (position + 1 != m_patterns.end())
            *position = m_patterns.back();

        m_patterns.pop_back();
    }

    unlock();
}


bool
GlobalLog::isEnabled(const wstring& category)
{
    lock();

    size_t n = m_patterns.size();

    for (size_t i = 0; i < n; i++)
    {
        wstring::size_type l = m_patterns[i].size();
        if (m_patterns[i] == category.substr(0, l))
        {
            unlock();
            return true;
        }
    }

    unlock();
    return false;
}


void
GlobalLog::splitLine(
    const wstring& line,
    vector<wstring>& lines,
    wstring::size_type reserved)
{
    lines.clear();

    if (line.empty())
        return;

    wstring::size_type size = line.size();
    wstring::size_type maxLineLength = m_maxLineLength - reserved;
    for (wstring::size_type i = 0; i < size; i += maxLineLength)
        lines.push_back(line.substr(i, maxLineLength) + L'\\');

    // Remove the continuation character from the last line.
    wstring& last = lines[lines.size() - 1];
    last.erase(last.size() - 1);
}


void
GlobalLog::splitMultiLine(
    const wstring& line,
    vector<wstring>& lines)
{
    if (line.empty())
        return;

    wstring::size_type b = 0;

    for (wstring::size_type e;
         (e = line.find(L'\n', b)) != wstring::npos;
         b = e + 1)
        lines.push_back(line.substr(b, e - b));

    lines.push_back(line.substr(b));
}


void
GlobalLog::write(
    const wstring& category,
    const LogLevel level,
    wostringstream& wos)
{
    // We want this message to show up in the log in one contiguous
    // piece, hence the locking.
    lock();

    if (m_useColors)
        LOG_STREAM << levelColor(level);

    vector<wstring> lines;
    vector<wstring> parts;

    const wstring& p = preamble(category, level);
    wstring::size_type reserved = p.size();

    splitMultiLine(wos.str(), lines);

    for (size_t ls = lines.size(), i = 0; i < ls; i++)
    {
        if (reserved + lines[i].size() <= m_maxLineLength)
        {
            LOG_STREAM << p << lines[i] << endl;
        }
        else
        {
            splitLine(lines[i], parts, reserved);
            for (size_t ps = parts.size(), j = 0; j < ps; j++)
                LOG_STREAM << p << parts[j] << endl;
        }
    }

    if (m_useColors)
        LOG_STREAM << s_default;

    unlock();
}


const wstring
GlobalLog::indent(long threadId) const
{
    // We're not doing any locking here, but we assume that this
    // method is only called in the critical region.
    int il = indentationLevel(threadId);
    return (il >= 0) ? wstring(m_spaces * il, L' ') : L"";
}


void
GlobalLog::setIndentationAmount(size_t spaces)
{
    lock();
    m_spaces = spaces;
    unlock();
}


int
GlobalLog::indentationLevel(long threadId) const
{
    if (m_indentationLevels.empty())
        return -1;

    // We're not doing any locking here, but we assume that this
    // method is only called in the critical region.
    hash_map<long, int*>::const_iterator i =
        m_indentationLevels.find(threadId);
    if (i == m_indentationLevels.end())
        return -1;

    return *i->second;
}


void
GlobalLog::registerIndentationLevelPlaceholder(int& indentationLevel)
{
#ifdef _WIN32
    long threadId = reinterpret_cast<long>(GetCurrentThreadId());
#else
    long threadId = reinterpret_cast<long>(pthread_self());
#endif

    assert(m_indentationLevels.find(threadId) == m_indentationLevels.end());
    if (&indentationLevel != 0)
        m_indentationLevels.insert(
            pair<long, int*>(threadId, &indentationLevel));
}


void
GlobalLog::unregisterIndentationLevelPlaceholder()
{
#ifdef _WIN32
    long threadId = reinterpret_cast<long>(GetCurrentThreadId());
#else
    long threadId = reinterpret_cast<long>(pthread_self());
#endif

    assert(m_indentationLevels.find(threadId) != m_indentationLevels.end());
    assert(m_indentationLevels.find(threadId)->second != 0);
    m_indentationLevels.erase(threadId);
}


const int&
GlobalLog::indentationLevelPlaceholder() const
{
#ifdef _WIN32
    long threadId = reinterpret_cast<long>(GetCurrentThreadId());
#else
    long threadId = reinterpret_cast<long>(pthread_self());
#endif

    hash_map<long, int*>::const_iterator i = m_indentationLevels.find(threadId);
    if (i == m_indentationLevels.end())
        return *static_cast<int*>(0);

    return *i->second;
}


const wstring
GlobalLog::fit(const wstring& text, const size_t limit)
{
    wstring::size_type size = text.size();

    if (size == limit)
        return text;

    // Pad with spaces in front.
    if (size < limit)
        return wstring(limit - size, L' ') + text;

    // No point in printing the "...".
    if (limit <= 3)
        return wstring(text, size - limit);

    // Cut the excess + 3 characters, and replace the first
    // 3 characters with "...".
    return L"..." + wstring(text, size - limit + 3);
}


const wstring
GlobalLog::preamble(const wstring& category, const LogLevel level)
{
    /* Note: I suppose this initial part can be optimized so that the
       time conversion and id calls would get called only when really
       needed, but we won't bother.  */
    wchar_t dateString[32];
    wchar_t timeString[32];
    time_t t = time(0);

#ifdef _WIN32
    // localtime() is not thread safe!
    Mutex::GlobalData gd;
    Mutex mutex(&gd);
    mutex.acquire();
    struct tm* btp = localtime(&t);
    mutex.release();
#else
    struct tm bt;
    struct tm* btp = &bt;
    localtime_r(&t, &bt);
#endif // !_WIN32

    wcsftime(dateString, 32, L"%d/%m/%Y", btp);
    wcsftime(timeString, 32, L"%H:%M:%S", btp);

#ifdef _WIN32
    int processId = int(GetCurrentProcessId());
    long threadId = GetCurrentThreadId();
#else
    int processId = int(getpid());
    long threadId = long(pthread_self());
#endif
    
    // Avoid using wide characters (i.e. L'[') in the output, just in
    // case the Microsoft Visual C++ compiler is configured _NOT_ to
    // use wchar_t as a built-in type.
    wostringstream wos;

    if (m_preambleFlags & LogProgram)
        wos << m_programName << L": ";

    if (m_preambleFlags & LogDate)
    {
        wos << L"[" << dateString;
        if (m_preambleFlags & LogTime)
            wos << L" " << timeString;
        wos << L"]";
    }
    else
    {
        if (m_preambleFlags & LogTime)
            wos << L"[" << timeString << L"]";
    }

    if (m_preambleFlags & LogProcessId)
    {
        wos << L"[" << processId;
        if (m_preambleFlags & LogThreadId)
        {
            wos << L":";
            if (m_useIndentation)
                wos << setw(10);
            wos << threadId;
        }
        wos << L"]";
    }
    else
    {
        if (m_preambleFlags & LogThreadId)
        {
            wos << L"[";
            if (m_useIndentation)
                wos << setw(10);
            wos << threadId << L"]";
        }
    }

    if (m_preambleFlags & LogLevelName)
        wos << L"["
            << (m_useIndentation ?
                fit(levelName(level), m_maxLogLevelNameLength) :
                levelName(level))
            << L"]";

    // I suppose we could set this "20" with a function...
    if (m_preambleFlags & LogCategory)
        wos << L"["
            << (m_useIndentation ? fit(category, 20) : category)
            << L"]";

    if (m_preambleFlags & LogIndentationLevel)
    {
        wos << L"[";
        // If you can follow more than 999 indentation levels you must
        // be smart enough to find this place and turn the 3 into a 4.
        // ;-)
        if (m_useIndentation)
            wos << setw(3);
        wos << indentationLevel(threadId) << L"]";
    }

    // Only if at least one item was turned on.
    if (m_preambleFlags &
        (LogProgram |
         LogProcessId |
         LogThreadId |
         LogDate |
         LogTime |
         LogLevelName |
         LogCategory |
         LogIndentationLevel))
        wos << L": ";

    if (m_useIndentation)
        wos << indent(threadId);

    return wos.str();
}


CSP_NAMESPACE_END(csp);
