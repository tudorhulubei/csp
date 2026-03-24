// Resources.h -- Interface to a class used to measure resource usage.

/*
 * Copyright (C) 1997, 1998, 2003 Tudor Hulubei <tudor@hulubei.net>.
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

/*
 * NOTE: This is an interal header file.
 * You should not attempt to use it directly.
 */

// $Id: Resources.h,v 1.10 2006/09/21 01:34:39 tudor Exp $

#ifndef _CSP_KERNEL_Resources_H
#define _CSP_KERNEL_Resources_H


#ifndef _WIN32
#ifdef TIME_WITH_SYS_TIME
#include <sys/time.h>
#include <time.h>
#else
#ifdef CSP_HAVE_SYS_TIME_H
#include <sys/time.h>
#else
#include <time.h>
#endif
#endif
#endif // !_WIN32

#ifndef _WIN32
#include <sys/resource.h>
#endif // !_WIN32


#ifdef _MSC_VER
// Visual C++ doesn't provide rusage.  I copied it here from Linux.
struct rusage
{
    struct timeval ru_utime; // User time used.
    struct timeval ru_stime; // System time used.
    long ru_maxrss; // Maximum resident set size.
    long ru_ixrss; // Integral shared memory size.
    long ru_idrss; // Integral unshared data size.
    long ru_isrss; // Integral unshared stack size.
    long ru_minflt; // Page reclaims.
    long ru_majflt; // Page faults.
    long ru_nswap; // Swaps.
    long ru_inblock; // Block input operations.
    long ru_oublock; // Block output operations.
    long ru_msgsnd; // Messages sent.
    long ru_msgrcv; // Messages received.
    long ru_nsignals; // Signals received.
    long ru_nvcsw; // Voluntary context switches.
    long ru_nivcsw; // Involuntary context switches.
};
#endif // _MSC_VER


CSP_NAMESPACE_BEGIN(csp);


/**
 * This class is used to compute the time elapsed & resource usage.
 * The following diagram explains the way this object should be used.
 *
 \verbatim
     +->>>-+             +->>>-+
     |     |             |     |
     |     |             |     |
     |     |             |     |
     start()--<<<--->>>--record()----->>>-----stop()
     |     |                |                 |    |
     |     |                ^                 |    |
     |     |                ^                 |    |
     |     |                ^                 |    |
     |     |                |                 |    |
     |     +-----<<<-----resume()--<<<--->>>--+    |
     |                                             |
     +-----------<<<------------------>>>----------+
 \endverbatim
 *
 * FIXME: The code works per process, not per thread.
 * FIXME: Many attributes are not implemented for Windows.
 *        Even Linux doesn't seem to support all of them.
 */
/// Class for handling resource usage.
class CSP_API Resources
{
  public:
    /**
     * Constructor.
     *
     * @param max if false, the object will be initialized and
     * resource usage recording will start, otherwise all the resource
     * usage fields will be initialized to reflect a maximum resource
     * usage and the object will be left in a stopped state.  This is
     * useful when using the object as an initial upper bound on
     * resources.
     */
    Resources(bool max = false);

    /**
     * Start recording resource usage.  All previously collected
     * resource usages are deleted.
     */
    void start();

    /**
     * Record resource usage at the time of call.  All calls
     * requesting various resource usage numbers will report
     * the numbers at the time of the last call to record()
     * or stop().
     */
    void record();

    /**
     * Stop recording resource usage.  All calls requesting various
     * resource usage numbers will report the numbers at the time of
     * the last call to record() or stop().
     */
    void stop();

    /**
     * Resume recording resource usage.
     *
     * @param countBreakResources if `false' (default), resource usage
     * between calls to stop() and resume() is substracted from the
     * total.  resume() can only be called after stop().
     */
    void resume(bool countBreakResources = false);

    /**
     * Return the user time spent on behalf of this process between
     * the last calls to start() and record().
     */
    const timeval userTime() const;

    /**
     * Return the system time spent on behalf of this process between
     * the last calls to start() and record().
     */
    const timeval systemTime() const;

    /**
     * Return the sum of the system and user time spent on behalf of
     * this process between the last calls to start() and record().
     */
    const timeval totalTime() const;

    /**
     * Return the wall time elapsed between the last calls to start()
     * and record().
     */
    const timeval realTime() const;

    /// Return the amount of memory use.
    long memory() const;

    /// Return the size of text segment used.
    long text() const;

    /// Return the size of the data segment used.
    long data() const;

    /// Return the amount of stack used.
    long stack() const;

    /// Return the number of minor page faults.
    long minorPageFaults() const;

    /// Return the number of major page faults.
    long majorPageFaults() const;

    /// Return the number of page swaps.
    long swaps() const;

    /// Return the number of blocks read.
    long inputBlocks() const;

    /// Return the number of blocks written.
    long outputBlocks() const;

    /// Return the number of IPC messages sent.
    long messagesSent() const;

    /// Return the number of IPC messages received.
    long messagesReceived() const;

    /// Return the number of signals received.
    long signalsReceived() const;

    /// Return the number of voluntary context switches.
    long voluntaryContextSwitches() const;

    /// Return the number of involuntary context switches.
    long involuntaryContextSwitches() const;

    /// Add two timeval structures.
    static void add(
        const timeval& time1,
        const timeval& time2,
        timeval& result);

    /// Substract two timeval structures.
    static void substract(
        const timeval& final,
        const timeval& initial,
        timeval& result);

    /// Compare two timeval structures.  t1<t2:-1, t1==t2:0, t1>t2:1.
    static int compare(
        const timeval& t1,
        const timeval& t2);

    /**
     * Print resource gathering results at the given stream.
     *
     * @param wos the output stream to print to.
     * @return the given stream.
     */
    wostream& print(wostream& wos) const;

    /**
     * Output operator.
     *
     * @param wos the stream to output to.
     * @param resources the Resources object to be printed.
     * @return wos.
     */
    friend CSP_API wostream& operator<<(
        wostream& wos, const Resources& resources)
    {
        return resources.print(wos);
    }

  protected:
    /// The type of state this object might be in.
    enum state_t { Started, Stopped };

    /// Get the time and resource usage from the operating system.
    void read(timeval& timeStamp, rusage& resourceUsage, bool initialReading);

    /// Translate [initial-final] to [newInitial-newFinal].
    static void move(
        timeval& initial,
        timeval& final,
        timeval& newFinal);

    /**
     * Print a timeval structure.
     *
     * @param wos the stream to print the timeval structure to.
     * @param tv the timeval structure to be printed.
     * @return wos.
     */
    static wostream& printTime(wostream& wos, const timeval& tv);

  private:
    /// Initial resource usage.
    rusage m_initialResourceUsage;

    /// Final resource usage.
    rusage m_finalResourceUsage;

    /// The time when start() got last called.
    timeval m_initialTimeStamp;

    /// The time when record() got last called.
    timeval m_finalTimeStamp;

    /// The current state.
    state_t m_state;
};


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_Resources_H

// Local Variables:
// mode: C++
// End:
