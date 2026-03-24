// Log.h -- Interface to a level/pattern based logging mechanism.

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

// $Id: Log.h,v 1.17 2010/04/17 21:44:01 tudor Exp $

#ifndef _CSP_KERNEL_Log_H
#define _CSP_KERNEL_Log_H


#include <vector>
#include <fstream>


CSP_NAMESPACE_BEGIN(csp);


/// Logging levels.
enum LogLevel
{
    Info = 0, // Informational messages, versions, copyrights, etc.
    Error,    // Errors in the code's logic.
    Warning,  // Warnings about unusual conditions.
    Notice,   // Useful notices.
    Debug0,   // Debugging messages (level 0, relatively quiet).
    Debug1,   // Debugging messages (level 1, a bit more verbose).
    Debug2,   // Debugging messages (level 2, verbose).
    Debug,    // Debugging messages (everything).
    MaxLevel
};

/// Logging preamble flags.
enum LogPreambleFlags
{
    LogProgram = 1,
    LogProcessId = 2,
    LogThreadId = 4,
    LogDate = 8,
    LogTime = 16,
    LogLevelName = 32,
    LogCategory = 64,
    LogIndentationLevel = 128,
    LogAll = 0xFFFFFFFF
};


/**
 * This class implements the logging mechanism.  Only one instance of
 * an object of this type should exist (the wrapper class "Log" uses a
 * global pointer called g_cspLog).  This class logs a message if its
 * level is <= to the current logging level an its pattern matches at
 * least one pattern registered with this object.  This class
 * shouldn't be used directly - use the "Log" class instead.
 */
/// Implementation of the logging mechanism.
class CSP_API GlobalLog
{
  public:
    /// Data structure describing the preamble.
    typedef unsigned int PreambleFlags;

    /**
     * Create a log object that can be shared among threads.  When the
     * log object is first created, it won't have any logging levels
     * defined or patterns enabled and until that happens, no
     * logging will be possible (outside of the Log object itself).
     *
     * @param programName the name of the program to be reported
     * in the preamble of each log line.
     * @param globalData global data for synchronization among
     * threads.
     * @param maxLineLength the maximum length a logged message can
     * have without being split; if a message (together with the
     * preamble) exceeds this length, it will be split into pieces
     * of at most maxLineLength characters.
     */
    GlobalLog(
        const wstring& programName,
        Mutex::GlobalData& globalData,
        size_t maxLineLength);

    /**
     * Destroy the log object, releasing its mutex if held in the
     * current thread.
     */
    ~GlobalLog() { while (m_mutex.iHoldIt()) m_mutex.release();  }

    /**
     * Turn on logging for categories matching a certain pattern.
     *
     * @param pattern a new pattern for categories to be checked against.
     */
    void registerPattern(const wstring& pattern);

    /**
     * Turn off logging for categories matching a certain pattern.
     *
     * @param pattern the pattern to be removed.
     */
    void unregisterPattern(const wstring& pattern);

    /**
     * Clear the pattern list.  Note that the pattern matching the
     * category used by the log object itself is re-added.
     */
    void clearPatterns()
    {
        m_patterns.clear();
        registerPattern(L"csp::Log");
    }

    /**
     * Return a vector containing all registered patterns.
     *
     * @return a vector containing all registered patterns.
     */
    const vector<wstring>& patterns() const { return m_patterns; }

    /**
     * Return the current logging level.  Logging happens only if the
     * logging level is less than or equal to the value returned by
     * this function.
     *
     * @return the current logging level.
     */
    LogLevel level() const { return m_level; }

    /**
     * Set the logging level.  Logging happens only if the logging
     * level is less than or equal to the value set with this
     * function.
     *
     * @param level the new logging level.
     */
    void setLevel(const LogLevel level);

    /**
     * Return the threshold below which log messages are allowed
     * unconditionally.
     *
     * @return the threshold below which log messages are allowed
     * unconditionally.
     */
    LogLevel threshold() const { return m_threshold; }

    /**
     * Set the threshold below which log messages are printed even if
     * the category itself is disabled.
     *
     * @param threshold the threshold below which log messages are
     * allowed unconditionally.
     */
    void setThreshold(const LogLevel threshold);

    /**
     * Set the preamble flags, determining how to make up the
     * preamble.
     *
     * @param preambleFlags a bitmask made up of values in the
     * LogPreambleFlags enum or-ed together.
     */
    void setPreambleFlags(const PreambleFlags preambleFlags) {
        m_preambleFlags = preambleFlags; }

    /**
     * Lock the log, guaranteeing the current thread exclusive
     * access.  This call can block if the log is already locked.
     */
    void lock() { m_mutex.acquire(); }

    /**
     * Unlock the log so that other threads can log messages.  This
     * should only be called if the current thread is the one who
     * locked the log.
     */
    void unlock() { m_mutex.release(); }

    /**
     * Check that logging is allowed on a given level.
     *
     * @param level the level to check.
     * @return true if logging is allowed, false otherwise.
     */
    bool isEnabled(const LogLevel level) {
        // Test first the condition most likely to fail.
        return level <= m_level && level >= 0; }

    /**
     * Check whether a certain category is allowed to log messages, by
     * matching it against registered patterns.
     *
     * @param category the name of the category.
     * @return `true' if allowed, `false' otherwise.
     */
    bool isEnabled(const wstring& category);

    /// Return the name of the specified log level.
    const wstring levelName(const LogLevel level) const;

    /// Return the color string for the specified log level.
    const wstring levelColor(const LogLevel level) const;

    /**
     * Log the content of a string stream.
     *
     * @param category the category of the message to be logged.
     * @param level the level of the message to be logged.
     * @param wos the output stream containing the message.
     */
    void write(
        const wstring& category,
        const LogLevel level,
        wostringstream& wos);

    /// Enable or disable the indentation mechanism.
    void setIndentationState(const bool useIndentation)
    {
        m_useIndentation = useIndentation;
    }

    /**
     * Set the number of spaces per indentation level.  This applies
     * to all threads for now.
     *
     * @param spaces the number of spaces per indentation level.
     */
    void setIndentationAmount(const size_t spaces);

    /**
     * Establish a placeholder for the thread's current indentation
     * level.  The log object will use the value of the integer at
     * that location to properly indent the messages logged.  It is
     * the thread's responsability to properly update it.
     *
     * @param indentationLevel the placeholder.
     */
    void registerIndentationLevelPlaceholder(int& indentationLevel);

    /**
     * Unregister the curent thread's indentation level placeholder.
     */
    void unregisterIndentationLevelPlaceholder();

    /**
     * Get the indentation level placeholder or 0 if not set.
     *
     * @return the indentation level placeholder or 0 if not set.
     */
    const int& indentationLevelPlaceholder() const;

    /**
     * Check whether or not output goes to a terminal.
     *
     * @return `true' if the log outputs to a terminal, `false' otherwise.
     */
    bool outputToTTY() const
    {
#ifdef _WIN32
        return false;
#else
        return isatty(2);
#endif
    }

  protected:
    /**
     * Prepare a string to be inserted at the beginning of every line
     * in the log.  The string can be customized via the
     * `setPreambleFlags()' method.
     *
     * @param category the category of the current message.
     * @param level the level on which the current message is to be logged.
     * @return the string to be logged at the beginning of each log line.
     */
    const wstring preamble(
        const wstring& category,
        const LogLevel level);

    /**
     * Split a long line into multiple lines, at most MaxLogLine
     * characters long.
     *
     * @param line the long line to be split.
     * @param lines a vector of lines to store the result.
     * @param reserved the number of characters reserved at the
     * beginning of the line (usually for the preamble).
     */
    void splitLine(
        const wstring& line,
        vector<wstring>& lines,
        wstring::size_type reserved);

    /**
     * Split a multi-line message into multiple lines, using L'\n' as
     * the separator.
     *
     * @param line the multi-line to be split.
     * @param lines a vector of lines to store the result.
     */
    void splitMultiLine(const wstring& line, vector<wstring>& lines);

    /**
     * Return a string containing a number of spaces reflecting the
     * indentation level in the given thread.
     *
     * @param threadId the thread for which the indentation is to be
     * calculated.
     * @return a string made out of spaces.
     */
    const wstring indent(long threadId) const;

    /**
     * Return the indentation level of the given thread, or -1 if a
     * placeholder hasn't been set for it.
     *
     * @return the current thread's indentation level.
     */
    int indentationLevel(long threadId) const;

    /**
     * Make a string fit into a certain number of characters.  If the
     * string is too short, pad it with spaces (in front).  If it's
     * too long, cut the excess + 3 characters, and replace the first
     * 3 characters with "...".
     *
     * @param text the text to be processed.
     * @param limit the number of characters allowed.
     * @return a string with the result.
     */
    const wstring fit(const wstring& text, const size_t limit);

    /// argv[0].
    wstring m_programName;

    /// The current log level.
    LogLevel m_level;

    /// The threshold below which messages are allowed unconditionally.
    LogLevel m_threshold;

    /**
     * A vector of strings containing patterns.  A log message's
     * category must match at least one of these patterns in order to
     * be logged.  For now, matching means that the pattern must be
     * the leading substring of the category.
     */
    vector<wstring> m_patterns;

    /// A vector of strings containing the names of all the levels.
    vector<pair<wstring, wstring> > m_levelInfo;

    /**
     * A bit mask containing flags to turn on/off certain parts of
     * the preamble.  See PreambleFlags for details.
     */
    PreambleFlags m_preambleFlags;

    /**
     * The maximum length that a log line can have.  Lines longer than
     * this will be split.
     */
    size_t m_maxLineLength;

    /// `true' if the indentation mechanism is enabled.
    bool m_useIndentation;

    /// The number of spaces per indentation level.
    size_t m_spaces;

    /// The length of the longest level name.
    size_t m_maxLogLevelNameLength;

    /**
     * A hash table storing one integer pointer per thread.  That
     * integer pointer is provided by the logging thread and it is the
     * address/location where the thread updates its current
     * indentation level.  The updating is done without locking
     * because that address/location is assumed thread specific.
     */
    hash_map<long, int*> m_indentationLevels;

    /// `true' if the logging should use colors on ANSI terminals.
    bool m_useColors;

    /**
     * Reference to the global data used for synchronization among
     * threads.
     */
    Mutex::GlobalData& m_globalData;

    /**
     * Mutex used to gain exclusive access to the output stream from
     * within a thread.
     */
    Mutex m_mutex;
};


/// FIXME: This singleton should be implemented using templates!
extern CSP_API GlobalLog* g_cspLog;


/**
 * This is the frontend to the logging system.  It's pretty much a
 * 1-to-1 mapping of the methods in the GlobalLog object, and uses
 * internally a global instance of a GlobalLog object.  It should be
 * used for all logging needs (i.e. don't use GlobalLog).
 */
/// Frontend to the logging system.
class CSP_API Log
{
  public:
    /**
     * Constructor.
     *
     * @param programName the name of the program using the logging
     * mechanism.
     */
    Log(const wstring& programName);

    /// Destructor.
    ~Log();

    /// Frontend to GlobalLog::registerPattern().
    static void registerPattern(const wstring& pattern) {
        g_cspLog->registerPattern(pattern); }
    /// Frontend to GlobalLog::unregisterPattern().
    static void unregisterPattern(const wstring& pattern) {
        g_cspLog->unregisterPattern(pattern); }
    /// Frontend to GlobalLog::clearPatterns().
    static void clearPatterns() {
        g_cspLog->clearPatterns(); }
    /// Frontend to GlobalLog::patterns().
    static const vector<wstring>& patterns() {
        return g_cspLog->patterns(); }
    /// Frontend to GlobalLog::level().
    static LogLevel level() {
        return g_cspLog->level(); }
    /// Frontend to GlobalLog::setLevel().
    static void setLevel(LogLevel level) {
        g_cspLog->setLevel(level); }
    /// Frontend to GlobalLog::threshold().
    static LogLevel threshold() {
        return g_cspLog->threshold(); }
    /// Frontend to GlobalLog::setThreshold().
    static void setThreshold(LogLevel threshold) {
        g_cspLog->setThreshold(threshold); }
    /// Frontend to GlobalLog::setPreambleFlags().
    static void setPreambleFlags(const GlobalLog::PreambleFlags flags) {
        g_cspLog->setPreambleFlags(flags); }
    /// Frontend to GlobalLog::isEnabled().
    static bool isEnabled(const LogLevel level) {
        return g_cspLog->isEnabled(level); }
    /// Frontend to GlobalLog::isEnabled().
    static bool isEnabled(const wstring& category) {
        return g_cspLog->isEnabled(category); }
    /// Frontend to GlobalLog::levelName().
    static const wstring levelName(const LogLevel level) {
        return g_cspLog->levelName(level); }
    /// Frontend to GlobalLog::levelColor().
    static const wstring levelColor(const LogLevel level) {
        return g_cspLog->levelColor(level); }
    /// Frontend to GlobalLog::write().
    static void write(
        const wstring& category,
        const LogLevel level,
        wostringstream& wos) {
        return g_cspLog->write(category, level, wos); }
    /// Frontend to GlobalLog::setIndentationState().
    static void setIndentationState(const bool indentation) {
        g_cspLog->setIndentationState(indentation); }
    /// Frontend to GlobalLog::setIndentationAmount().
    static void setIndentationAmount(const size_t spaces) {
        g_cspLog->setIndentationAmount(spaces); }
    /// Frontend to GlobalLog::registerIndentationLevelPlaceholder().
    static void registerIndentationLevelPlaceholder(int& indentationLevel) {
        g_cspLog->registerIndentationLevelPlaceholder(indentationLevel); }
    /// Frontend to GlobalLog::unregisterIndentationLevelPlaceholder().
    static void unregisterIndentationLevelPlaceholder() {
        g_cspLog->unregisterIndentationLevelPlaceholder(); }
    /// Frontend to GlobalLog::outputToTTY().
    static bool outputToTTY() {
        return g_cspLog->outputToTTY(); }
};


// This macro is used even when optimizations are turned on.  We want
// to avoid acquiring/releasing the lock for high logging levels, and
// by checking the log level _outside_ of the critical region we're
// trading a bit of correctness for a significant speed improvement
// The worst thing that can happen is that we may end up logging when
// not allowed or failing to log a few messages, if the logging level
// is changed dynamically in a different thread.  Checking the logging
// category is much slower and, more importantly, involves checking
// data (m_patterns) whose structure can be changed in another thread,
// making it unsafe to check outside the critical region.
// `isEnabled(level)' checks the "level <= m_level" condition first,
// making it very likely that in optimization mode, the overhead of
// the CSP_LOG() macro is a simple integer comparison (well, if you're
// willing to ignore the increased register pressure caused by
// populating the code with these relatively large macros).
#define CSP_LOG(category, level, message)\
{\
    using namespace csp;\
    assert(g_cspLog);\
    if (g_cspLog->isEnabled(level))\
    {\
        g_cspLog->lock();\
        if (((level) <= g_cspLog->threshold()) ||\
            g_cspLog->isEnabled(category))       \
        {\
            std::wostringstream wos;\
            wos << message;\
            g_cspLog->write((category), (level), wos);\
        }\
        g_cspLog->unlock();\
    }\
}

#define LOG_STREAM wcerr


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_Log_H

// Local Variables:
// mode: C++
// End:
