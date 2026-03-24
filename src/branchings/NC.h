// NC.h -- The Network Consistency branching algorithm interface.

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

// $Id: NC.h,v 1.3 2006/05/07 23:01:31 tudor Exp $

#ifndef _CSP_BRANCHINGS_NC_H
#define _CSP_BRANCHINGS_NC_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(branchings);


/**
 * The Network Consistency branching method.  I don't remember where
 * exactly I first saw this algorithm, so I can't include a pointer to
 * it, but the basic idea is that at every step the domain is split in
 * two (roughly equal) parts.
 *
 * Note that this won't work with CBJ because it splits the domains in
 * subdomains that can be of size greater than 1.
 */
/// Network consistency branching method.
class CSP_API NC :
    public Branching
{
  public:
    /**
     * Constructor.
     *
     * @param problem the problem to be solved.
     */
    NC(Problem& problem) :
        Branching(
            L"Network Consistency",
            L"NC",
            problem) {}

  private:
    /// Copy constructor.  Not supported.
    NC(const NC&);

    /// Assignment operator.  Not supported.
    NC& operator=(const NC&);

    virtual void branch();
};


CSP_NAMESPACE_END(branchings);
CSP_NAMESPACE_END(csp);


#endif // _CSP_BRANCHINGS_NC_H

// Local Variables:
// mode: C++
// End:
