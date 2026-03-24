// BitFlags.h -- Interface to an object storing bit flags.

/*
 * Copyright (C) 2004 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: BitFlags.h,v 1.5 2006/05/06 20:57:23 tudor Exp $

#ifndef _CSP_KERNEL_BitFlags_H
#define _CSP_KERNEL_BitFlags_H


CSP_NAMESPACE_BEGIN(csp);


/**
 * Class implementing bit flags for use in the csp::Solver class as
 * placeholders for active features and statistics.
 */
/// Bit flags.
class CSP_API BitFlags
{
  public:
    /// Type of the data structure storing the flags.
    typedef unsigned int Flags;

    /// Constructor.  Turns off all the flags.
    BitFlags() { m_flags = 0; }

    /**
     * Constructor.  Flags are set according to the given parameter.
     *
     * @param flags the flags to initialize the object with.
     */
    BitFlags(const Flags flags) { set(flags); }

    /**
     * Set the flags to a certain set of values.  Best used in
     * conjunction with get().
     *
     * @param flags the new value of the flags.
     */
    inline void set(const Flags flags) { m_flags = flags; }

    /**
     * Get the current value of all the statistics-related flags.
     *
     * @return the current flags.
     */
    inline Flags get() const { return m_flags; }

    /**
     * Check whether all the flags in a set are turned on.
     *
     * @param flags the set of flags to be checked.
     * @return `true' if all the given flags are set, `false' otherwise.
     */
    inline bool all(const Flags flags) const
    {
        return (m_flags & flags) == flags;
    }

    /**
     * Check whether any of the flags in a set are turned on.
     *
     * @param flags the set of flags to be checked.
     * @return `true' if any of the given flags is set, `false' otherwise.
     */
    inline bool any(const Flags flags) const
    {
        return (m_flags & flags) != 0;
    }

  private:
    /// Placeholder for all the flags.
    Flags m_flags;
};


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_BitFlags_H

// Local Variables:
// mode: C++
// End:
