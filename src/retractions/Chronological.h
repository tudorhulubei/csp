// Chronological.h -- The chronological back jumping interface.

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

// $Id: Chronological.h,v 1.4 2006/05/06 01:13:10 tudor Exp $

#ifndef _CSP_RETRACTIONS_Chronological_H
#define _CSP_RETRACTIONS_Chronological_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(retractions);


/**
 * The most common retraction, used when implementing chronological
 * backtracking.  This retraction always returns to the previous depth.
 */
/// Chronological retraction.
class CSP_API Chronological :
    public Retraction
{
  public:
    /**
     * Constructor.
     *
     * @param problem the problem the retraction is being applied to.
     */
    Chronological(Problem& problem) :
        Retraction(L"Chronological", problem) {}

    /// Destructor.
    virtual ~Chronological() {}

    /// This retraction does not need to monitor domain changes.
    virtual void recordDomainChange(Variable&, Constraint&) {}

    /// This retraction does not need to record failures.
    virtual void recordFailure(Variable&, Constraint&) {}

    /// Return the depth corresponding to a chronological back jump.
    virtual int computeJump(bool) const;
};


CSP_NAMESPACE_END(retractions);
CSP_NAMESPACE_END(csp);


#endif // _CSP_RETRACTIONS_Chronological_H

// Local Variables:
// mode: C++
// End:
