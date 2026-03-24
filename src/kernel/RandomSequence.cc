// RandomSequence.cc -- The implementation of the random number sequence.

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

// $Id: RandomSequence.cc,v 1.4 2007/02/14 15:47:49 tudor Exp $

#include <csp.h>


CSP_NAMESPACE_BEGIN(csp);


#define ILOG(level, message) CSP_LOG(L"csp::RandomSequence", level, message)


RandomSequence::RandomSequence(Randomizer& randomizer) :
    m_randomizer(randomizer),
    m_predefined(false),
    m_recording(true),
    m_index(0)
{
}


void
RandomSequence::setMode(bool predefined)
{
    if (!predefined)
        m_sequence.clear();

    m_index = 0;
    m_predefined = predefined;
}


int
RandomSequence::next(int limit)
{
    if (m_predefined)
    {
        assert(m_index < m_sequence.size());
        pair<int, int> nl = m_sequence[m_index++];
        assert(limit == nl.second);
        return nl.first;
    }

    int next = m_randomizer.next(limit);

    if (m_recording)
        m_sequence.push_back(pair<int, int>(next, limit));

    return next;
}


CSP_NAMESPACE_END(csp);
