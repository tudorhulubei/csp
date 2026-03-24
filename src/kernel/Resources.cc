// Resources.cc -- Implementation of a class used to measure resource
// usage.

/*
 * Copyright (C) 1998 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Resources.cc,v 1.10 2010/04/17 21:44:01 tudor Exp $

#include <csp.h>

#ifdef _MSC_VER
#include <windows.h>
#endif


CSP_NAMESPACE_BEGIN(csp);


#define ILOG(level, message) CSP_LOG(L"csp::Resources", level, message)


Resources::Resources(bool max)
{
    if (!max)
    {
        start();
        return;
    }

    memset(&m_initialTimeStamp, 0, sizeof(m_initialTimeStamp));
    memset(&m_initialResourceUsage, 0, sizeof(m_initialResourceUsage));

    // We use LONG_MAX/2 to avoid overflow in realTime().
    m_finalTimeStamp.tv_sec = LONG_MAX / 2;
    m_finalTimeStamp.tv_usec = INT_MAX / 2;

    m_finalResourceUsage.ru_utime.tv_sec = LONG_MAX / 2;
    m_finalResourceUsage.ru_utime.tv_usec = INT_MAX / 2;
    m_finalResourceUsage.ru_stime.tv_sec = LONG_MAX / 2;
    m_finalResourceUsage.ru_stime.tv_usec = INT_MAX / 2;
    m_finalResourceUsage.ru_maxrss = LONG_MAX;
    m_finalResourceUsage.ru_ixrss = LONG_MAX;
    m_finalResourceUsage.ru_idrss = LONG_MAX;
    m_finalResourceUsage.ru_isrss = LONG_MAX;
    m_finalResourceUsage.ru_minflt = LONG_MAX;
    m_finalResourceUsage.ru_majflt = LONG_MAX;
    m_finalResourceUsage.ru_nswap = LONG_MAX;
    m_finalResourceUsage.ru_inblock = LONG_MAX;
    m_finalResourceUsage.ru_oublock = LONG_MAX;
    m_finalResourceUsage.ru_msgsnd = LONG_MAX;
    m_finalResourceUsage.ru_msgrcv = LONG_MAX;
    m_finalResourceUsage.ru_nsignals = LONG_MAX;
    m_finalResourceUsage.ru_nvcsw = LONG_MAX;
    m_finalResourceUsage.ru_nivcsw = LONG_MAX;

    m_state = Stopped;
}


void
Resources::add(
    const timeval& time1,
    const timeval& time2,
    timeval& result)
{
    result.tv_usec = (time1.tv_usec + time2.tv_usec);
    result.tv_sec = (time1.tv_sec + time2.tv_sec);

    if (result.tv_usec >= 1000000)
    {
        result.tv_usec -= 1000000;
        result.tv_sec++;
    }
}


void
Resources::substract(
    const timeval& final,
    const timeval& initial,
    timeval& result)
{
    result.tv_sec = final.tv_sec - initial.tv_sec;
    if (final.tv_usec >= initial.tv_usec)
        result.tv_usec = final.tv_usec - initial.tv_usec;
    else
    {
        result.tv_usec = 1000000 - (initial.tv_usec - final.tv_usec);
        result.tv_sec--;
    }
}


void
Resources::move(
    timeval& initial,
    timeval& final,
    timeval& newFinal)
{
    timeval tsDiff;
    substract(final, initial, tsDiff);
    substract(newFinal, tsDiff, initial);
    final = newFinal;
}


int
Resources::compare(
    const timeval& t1,
    const timeval& t2)
{
    if (t1.tv_sec < t2.tv_sec)
        return -1;
    else if (t1.tv_sec == t2.tv_sec)
        if (t1.tv_usec < t2.tv_usec)
            return -1;
        else
            return (t1.tv_usec == t2.tv_usec) ? 0 : 1;
    else
        return 1;
}


const timeval
Resources::userTime() const
{
    timeval result;

    substract(m_finalResourceUsage.ru_utime,
              m_initialResourceUsage.ru_utime, result);

    return result;
}


const timeval
Resources::systemTime() const
{
    timeval result;

    substract(m_finalResourceUsage.ru_stime,
              m_initialResourceUsage.ru_stime, result);

    return result;
}


const timeval
Resources::totalTime() const
{
    timeval result;

    add(userTime(), systemTime(), result);

    return result;
}


const timeval
Resources::realTime() const
{
    timeval result;

    substract(m_finalTimeStamp, m_initialTimeStamp, result);

    return result;
}


long
Resources::memory() const
{
    return
        m_finalResourceUsage.ru_maxrss -
        m_initialResourceUsage.ru_maxrss;
}


long
Resources::text() const
{
    return
        m_finalResourceUsage.ru_ixrss -
        m_initialResourceUsage.ru_ixrss;
}


long
Resources::data() const
{
    return
        m_finalResourceUsage.ru_idrss -
        m_initialResourceUsage.ru_idrss;
}


long
Resources::stack() const
{
    return
        m_finalResourceUsage.ru_isrss -
        m_initialResourceUsage.ru_isrss;
}


long
Resources::minorPageFaults() const
{
    return
        m_finalResourceUsage.ru_minflt -
        m_initialResourceUsage.ru_minflt;
}


long
Resources::majorPageFaults() const
{
    return
        m_finalResourceUsage.ru_majflt -
        m_initialResourceUsage.ru_majflt;
}


long
Resources::swaps() const
{
    return
        m_finalResourceUsage.ru_nswap -
        m_initialResourceUsage.ru_nswap;
}


long
Resources::inputBlocks() const
{
    return
        m_finalResourceUsage.ru_inblock -
        m_initialResourceUsage.ru_inblock;
}


long
Resources::outputBlocks() const
{
    return
        m_finalResourceUsage.ru_oublock -
        m_initialResourceUsage.ru_oublock;
}


long
Resources::messagesSent() const
{
    return
        m_finalResourceUsage.ru_msgsnd -
        m_initialResourceUsage.ru_msgsnd;
}


long
Resources::messagesReceived() const
{
    return
        m_finalResourceUsage.ru_msgrcv -
        m_initialResourceUsage.ru_msgrcv;
}


long
Resources::signalsReceived() const
{
    return
        m_finalResourceUsage.ru_nsignals -
        m_initialResourceUsage.ru_nsignals;
}


long
Resources::voluntaryContextSwitches() const
{
    return
        m_finalResourceUsage.ru_nvcsw -
        m_initialResourceUsage.ru_nvcsw;
}


long
Resources::involuntaryContextSwitches() const
{
    return
        m_finalResourceUsage.ru_nivcsw -
        m_initialResourceUsage.ru_nivcsw;
}


wostream&
Resources::printTime(wostream& wos, const timeval& tv)
{
    int milliseconds = tv.tv_usec / 1000;
    int seconds = tv.tv_sec;
    int minutes = seconds / 60;
    int hours = minutes / 60;
    int days = hours / 24;

    if (days)
        wos << days << L"d";

    if (hours)
        wos << setw(2) << setfill(L'0') << hours % 24 << L"h";

    if (minutes)
        wos << setw(2) << setfill(L'0') << minutes % 60 << L"m";

    return wos << setw(2) << setfill(L'0') << seconds % 60 << L"."
               << setw(3) << setfill(L'0') << milliseconds << L"s";
}


#ifdef _MSC_VER
static void
FILETIME2timeval(FILETIME& ft, timeval& tv)
{
    ulonglong highDateTime = ft.dwHighDateTime;
    ulonglong n100NanoSeconds = (highDateTime << 32) + ft.dwLowDateTime;
    ulonglong nMicroSeconds = n100NanoSeconds / 10;
    tv.tv_sec = static_cast<long>((nMicroSeconds / 1000000) & 0xFFFFFFFF);
    tv.tv_usec = static_cast<long>(nMicroSeconds % 1000000);
}
#endif


#ifdef _MSC_VER
#ifndef RUSAGE_SELF
#define RUSAGE_SELF 0
#endif
#endif // _MSC_VER


#ifdef _MSC_VER
static void
gettimeofday(struct timeval* tv, struct timezone*)
{
    SYSTEMTIME st;
    FILETIME ft;

    GetLocalTime(&st);
    SystemTimeToFileTime(&st, &ft);

    FILETIME2timeval(ft, *tv);
}


static void
getrusage(int, struct rusage* resources)
{
    FILETIME lpCreationTime;
    FILETIME lpExitTime;
    FILETIME lpKernelTime;
    FILETIME lpUserTime;
    GetProcessTimes(
        GetCurrentProcess(),
        &lpCreationTime,
        &lpExitTime,
        &lpKernelTime,
        &lpUserTime);
    FILETIME2timeval(lpKernelTime, resources->ru_stime);
    FILETIME2timeval(lpUserTime, resources->ru_utime);
    // FIXME: Implement the other parameters!
}
#endif // _MSC_VER


void
Resources::read(timeval& timeStamp, rusage& resourceUsage, bool initialReading)
{
#if defined(__GNUG__) || defined(_MSC_VER)
    // The order is important.  Try to make sure that "Real time" is
    // always greater than "Total time" by getting the time first in
    // the initial reading and last in the final reading.  Note that
    // Linux 2.4 fucks this up anyway, only 2.6 works fine.
    if (initialReading)
    {
        gettimeofday(&timeStamp, 0);
        getrusage(RUSAGE_SELF, &resourceUsage);
    }
    else
    {
        getrusage(RUSAGE_SELF, &resourceUsage);
        gettimeofday(&timeStamp, 0);
    }
#else
    memset(&timeStamp, 0, sizeof(timeStamp));
    memset(&resourceUsage, 0, sizeof(resourceUsage));
#endif
}


void
Resources::start()
{
    read(m_initialTimeStamp, m_initialResourceUsage, true);
    m_finalTimeStamp = m_initialTimeStamp;
    m_finalResourceUsage = m_initialResourceUsage;
    m_state = Started;
}


void
Resources::record()
{
    assert(m_state != Stopped);
    read(m_finalTimeStamp, m_finalResourceUsage, false);
}


void
Resources::stop()
{
    record();
    m_state = Stopped;
}


void
Resources::resume(bool countBreakResources)
{
    assert(m_state == Stopped);

    m_state = Started;

    if (countBreakResources)
        return;

    rusage currentResourceUsage;
    timeval currentTimeStamp;
    read(currentTimeStamp, currentResourceUsage, false);

    move(m_initialTimeStamp, m_finalTimeStamp, currentTimeStamp);

    move(m_initialResourceUsage.ru_utime,
         m_finalResourceUsage.ru_utime,
         currentResourceUsage.ru_utime);
    move(m_initialResourceUsage.ru_stime,
         m_finalResourceUsage.ru_stime,
         currentResourceUsage.ru_stime);

    m_initialResourceUsage.ru_maxrss =
        currentResourceUsage.ru_maxrss - memory();
    m_initialResourceUsage.ru_ixrss =
        currentResourceUsage.ru_ixrss - text();
    m_initialResourceUsage.ru_idrss =
        currentResourceUsage.ru_idrss - data();
    m_initialResourceUsage.ru_isrss =
        currentResourceUsage.ru_isrss - stack();
    m_initialResourceUsage.ru_minflt =
        currentResourceUsage.ru_minflt - minorPageFaults();
    m_initialResourceUsage.ru_majflt =
        currentResourceUsage.ru_majflt - majorPageFaults();
    m_initialResourceUsage.ru_nswap =
        currentResourceUsage.ru_nswap - swaps();
    m_initialResourceUsage.ru_inblock =
        currentResourceUsage.ru_inblock - inputBlocks();
    m_initialResourceUsage.ru_oublock =
        currentResourceUsage.ru_oublock - outputBlocks();
    m_initialResourceUsage.ru_msgsnd =
        currentResourceUsage.ru_msgsnd - messagesSent();
    m_initialResourceUsage.ru_msgrcv =
        currentResourceUsage.ru_msgrcv - messagesReceived();
    m_initialResourceUsage.ru_nsignals =
        currentResourceUsage.ru_nsignals - signalsReceived();
    m_initialResourceUsage.ru_nvcsw =
        currentResourceUsage.ru_nvcsw - voluntaryContextSwitches();
    m_initialResourceUsage.ru_nivcsw =
        currentResourceUsage.ru_nivcsw - involuntaryContextSwitches();

    m_finalResourceUsage = currentResourceUsage;
}


wostream&
Resources::print(wostream& wos) const
{
    // These fields are commented out because even though we might be
    // interested in looking at them, Linux, up to and including 2.6.6
    // fails to report them.

#if 0
    wos << L"Max resident memory (Kb): " << memory() << endl;
    wos << L"Text memory (Kb): " << text() << endl;
    wos << L"Data memory (Kb): " << data() << endl;
    wos << L"Stack memory (Kb): " << stack() << endl;
#endif
    wos << L"Voluntary context switches: "
        << voluntaryContextSwitches() << endl;
    wos << L"Involuntary context switches: "
        << involuntaryContextSwitches() << endl;


    // FIXME: These are not implemented for Visual C++!
#ifndef _MSC_VER
    wos << L"Major/Minor page faults: "
        << majorPageFaults() << L"/"
        << minorPageFaults() << endl;
#endif // _MSC_VER

    wos << L"User/System/Total/Real time: ";
    Resources::printTime(wos, userTime()) << L"/";
    Resources::printTime(wos, systemTime()) << L"/";
    Resources::printTime(wos, totalTime()) << L"/";
    Resources::printTime(wos, realTime());

    return wos;
}


CSP_NAMESPACE_END(csp);
