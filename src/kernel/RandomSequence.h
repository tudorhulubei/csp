// RandomSequence.h -- The interface to a random number sequence.

/*
 * Copyright (C) 2005 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: RandomSequence.h,v 1.5 2007/02/14 15:47:49 tudor Exp $

#ifndef _CSP_KERNEL_RandomSequence_H
#define _CSP_KERNEL_RandomSequence_H


CSP_NAMESPACE_BEGIN(csp);


/**
 * Class implementing a random number sequence that can be
 * re-generated.  Useful when attempting to create an exact copy of an
 * object whose creation involved random numbers.  The way it works is
 * this: the first time, it generates random numbers using the given
 * csp::Randomizer object.  It stores the numbers returned, and after
 * setMode(true) is called it will start returning those numbers
 * through the next() method as if they were new numbers.  After the
 * last predefined random number is returned, the object will expect
 * setMode() to be called again to establish the new mode of
 * operation.  See setMode()'s documentation for more details.
 */
/// Random number sequence that can be re-generated.
class CSP_API RandomSequence
{
  public:
    /// Create a random sequence object ready to generate new random
    /// numbers.
    RandomSequence(Randomizer& randomizer);

    /**
     * Set the operating mode.  If a transition from `new_numbers' to
     * `predefined_numbers' is requested, the object will start
     * returning random numbers from the list of random numbers it
     * returned so far since it was last placed in `new' mode.  A
     * transition from `predefined_numbers' to `new_numbers' will
     * clear the previous sequence.  A non-transition call will simply
     * clear the queue for `new_numbers' and start from the beginning
     * for `predefined_numbers'.
     *
     * @param predefined the mode of operation.
     */
    void setMode(bool predefined = false);

    /// The random number generator's seed set before creating this
    /// random sequence object.
    unsigned int seed() const { return m_seed; }

    /// Set the random number generator's seed (the one to be set
    /// before creating this random sequence object).
    void setSeed(unsigned int seed) { m_seed = seed; }

    /// Generate a new random number, according to the current mode.
    int next(int limit);

    /**
     * This controls whether new numbers generated with next() get
     * added to the sequence.  Sometimes it is convenient not to.
     *
     * @param mode if `true', new numbers should be added to the
     * sequence.
     */
    void setRecordingMode(bool mode) { m_recording = mode; }

  private:
    /// Copy constructor.  Not supported.
    RandomSequence(const RandomSequence&);

    /// Assignment operator.  Not supported.
    RandomSequence& operator=(const RandomSequence&);

    /// The object used to generate random numbers.
    Randomizer& m_randomizer;

    /// The random number generator's seed was set to this number
    /// before creating this problem.
    unsigned int m_seed;

    /// `true' if the predefined random number sequence is to be used.
    bool m_predefined;

    /// This stores the random numbers generated since the last
    /// transition to new numbers (if any).  The second integer is the
    /// `limit' parameter to csp::Randomizer::next(), and is only
    /// stored for verification purposes.  Constructors must use
    /// `RandomSequence::next()' to generate random numbers that will
    /// be appended to this sequence.  The reason behind this is to be
    /// able to use the same constructor in generating an absolutely
    /// identical instance.
    vector<pair<int, int> > m_sequence;

    /// If `true', random numbers generated with next() are added to
    /// the sequence.
    bool m_recording;

    /// The index of the next element to be returned in the predefined
    /// random number sequence.
    size_t m_index;
};


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_RandomSequence_H

// Local Variables:
// mode: C++
// End:
