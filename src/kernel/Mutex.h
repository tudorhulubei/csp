// Mutex.h -- Interface to a mutual exclusion object.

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

/*
 * NOTE: This is an interal header file.
 * You should not attempt to use it directly.
 */

// $Id: Mutex.h,v 1.5 2010/04/17 21:44:01 tudor Exp $

#ifndef _CSP_KERNEL_Mutex_H
#define _CSP_KERNEL_Mutex_H


#ifdef _WIN32
#include <windows.h>
#else
#include <pthread.h>
#endif


CSP_NAMESPACE_BEGIN(csp);


/**
 * The Mutex class implements a mutex object that allows threads to
 * acquire the mutex several times (sometimes called a recursive
 * mutex).
 */
/// A mutex that can be acquired several times.
class CSP_API Mutex
{
  public:
    /**
     * Sub-class of the Mutex class, implementing a wrapper around
     * the system-level synchronization primitives.
     */
    class GlobalData;

    /**
     * Mutex constructor.
     *
     * @param globalData a pointer to the synchronization object;
     * best if globalData really is a pointer to a global object.
     */
    Mutex(GlobalData* globalData) :
        m_globalData(globalData)
    {
        m_depth = 0;
        m_thread = 0;
    }

    /**
     * Destroy the mutex, releasing it if still held.
     */
    virtual ~Mutex() { while (m_depth) release(); }

    /**
     * Return `true' if the current thread acquired the mutex.
     */
    bool iHoldIt() const
    {
        return ((m_thread == currentThread()) && (m_depth > 0));
    }

    /**
     * Acquire the mutex for the current thread, or just increment its
     * internal counter if the current thread already holds the mutex.
     * If some other thread currently holds the mutex, the current
     * thread will block until the mutex is fully released by its
     * current holder.
     */
    void acquire()
    {
        if (m_thread != currentThread())
        {
            m_globalData->lock();
            m_thread = currentThread();

            assert(m_depth == 0);
        }
        m_depth++;
    }

    /**
     * Release the mutex.  This should only be called by the thread
     * that actually holds the mutex.  Attempts to do otherwise will
     * most likely fuck up your synchronization logic.  To be fully
     * released, a mutex must be released a number of times equal to
     * the number of times it has been acquired.  All in the same
     * thread, of course.
     */
    void release()
    {
        assert(iHoldIt());
        m_depth--;

        if (m_depth == 0)
        {
            m_thread = 0;
            m_globalData->unlock();
        }
    }

    /**
     * This class is a simple wrapper arount the system-level
     * synchronization primitives and encapsulates a global object
     * that a Mutex object can lock/unlock.  In order for several
     * threads to be able to use it, this object has to be global,
     * i.e. either a global variable, or one on the heap.  I suppose
     * it would be possible to use a local instance, making sure that
     * all threads have access to it for as long as they need to, but
     * that would be very bad programming practice and thus it is in
     * some way discouraged by the mere name of the class.
     */
    /// Wrapper around the system-level synchronization primitives.
    class CSP_API GlobalData
    {
      private:
#ifndef _WIN32
        pthread_mutex_t m_mutex;
#else
        HANDLE m_mutex;
#endif

      public:
        friend class Mutex;

        /// Create the synchronization object.
        GlobalData()
        {
#ifdef _WIN32
            m_mutex = CreateMutex(0, FALSE, 0);
#else
            pthread_mutex_init(&m_mutex, 0);
#endif
        }

        /// Destroy the synchronization object.
        ~GlobalData()
        {
#ifdef _WIN32
            CloseHandle(m_mutex);
#else
            pthread_mutex_destroy(&m_mutex);
#endif
        }

        /// Lock the system-level mutex.
        void lock()
        {
#ifdef _WIN32
            WaitForSingleObject(m_mutex, INFINITE);
#else
            pthread_mutex_lock(&m_mutex);
#endif
        }

        /// Unlock the system level mutex.
        void unlock()
        {
#ifdef _WIN32
            ReleaseMutex(m_mutex);
#else
            pthread_mutex_unlock(&m_mutex);
#endif
        }

      private:
        // Copy constructor, disallowed.
        GlobalData(const GlobalData&);
    };

  private:
    /// Return the current thread ID converted to an integer.
    static const long currentThread()
    {
#ifdef _WIN32
        return GetCurrentThreadId();
#else
        return long(pthread_self());
#endif
    }

    /// The global object used for synchronization.
    Mutex::GlobalData* m_globalData;

    /// The thread currently holding the mutex that uses this
    /// object for synchronization.
    long m_thread;

    /// The number of times the mutex that uses this object for
    /// synchronization has been aquired by the thread holding it.
    int m_depth;
};


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_Mutex_H

// Local Variables:
// mode: C++
// End:
