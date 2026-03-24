// CBJ.h -- The `conflict-directed back jumping' retraction interface.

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

// $Id: CBJ.h,v 1.5 2006/05/06 18:15:40 tudor Exp $

#ifndef _CSP_RETRACTIONS_CBJ_H
#define _CSP_RETRACTIONS_CBJ_H


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(retractions);


/**
 * A retraction implementing the conflict-directed back jumping strategy.
 */
/// Conflict-directed back jumping retraction.
class CSP_API CBJ :
    public Retraction
{
  public:
    /**
     * Constructor.
     *
     * @param problem the problem being searched.
     */
    CBJ(Problem& problem) :
        Retraction(L"Conflict Directed Backjumping", problem),
        m_success(true) {}

    /// Destructor.
    virtual ~CBJ() {}

    /// Prepare the retraction for a new search.
    virtual void init() { m_gcs.clear(); m_jumps.clear(); }

    /// Clean up the retraction after a search.
    virtual void done() { m_gcs.clear(); }

    /** This function should be called before the constraint
        propagation.  */
    virtual void start();

    /** This function should be called after the constraint
        propagation.  */
    virtual void stop();

    /**
     * Notify the monitor that values have been removed from the
     * domain of `variable' (but no dwo).  This function adds to the
     * conflict set of `variable' all the variables modified at the
     * current depth of the search.
     *
     * @param variable the variable whose domain has changed.
     * @param constraint the constraint that caused the domain change.
     */
    virtual void recordDomainChange(
        Variable& variable,
        Constraint& constraint);

    /**
     * Notify the monitor that the filter has failed.
     *
     * @param variable the variable whose domain has been wiped out.
     * @param constraint the constraint causing the failure.
     */
    virtual void recordFailure(
        Variable& variable,
        Constraint& constraint);

    /**
     * Return the back jumping depth based on the conflict set of the
     * variables modified at the current depth.  We have to parse all
     * of them and select the deepest variable that could have caused
     * a conflict.
     */
    virtual int computeJump(bool chronological = true) const;

    /**
     * Merge the conflict sets of all the variables modified at
     * the current depth in all the variables modified at the
     * depth we want to jump to.
     *
     * @param jumpDepth the depth we want to jump to.
     */
    virtual void unifyConflictSets(int jumpDepth);

    /**
     * Erase the conflict sets of all the variables whose modification
     * depth is greater than the depth we want to jump to and less
     * than or equal to the current depth.
     *
     * @param jumpDepth the depth we want to jump to.
     */
    virtual void eraseConflictSets(int jumpDepth);

    /**
     * Print information about the monitor at the given stream.
     *
     * @param wos the output stream to print to.
     * @return the given stream.
     */
    virtual wostream& print(wostream& wos) const;

  private:
    // This is how we represent a conflict set.
    typedef set<const Variable*, id_less<const Variable*> > cs_type;

    /* This is set to `false' if recordDomainFailure() gets called
       (i.e. the filter failed).  Otherwise it is `true'.  */
    bool m_success;

    // The global conflict sets (each variable has one).
    hash_map<id_t, cs_type> m_gcs;

    // The local conflict sets (each variable has one).
    hash_map<id_t, cs_type> m_lcs;

    // Used as a temp object for unions, for optimization.
    cs_type m_ucs;

    /* Keep track of the number of x-levels jumps, for reporting
       purposes.  */
    mutable vector<int> m_jumps;

    /**
     * Merge the conflict set of `src' into the conflict set of `dest'.
     *
     * @param src the first variable.
     * @param dest the second variable (the one into which the domain
     * of the first should be merged).
     */
    void unify(const Variable& src, const Variable& dest);

    /**
     * Keep track of the number of `distance' jumps.
     *
     * @param currentDepth the current depth of the solver.
     * @param jumpDepth the depth to jump to.
     */
    void updateStatistics(int currentDepth, int jumpDepth) const;
};


CSP_NAMESPACE_END(retractions);
CSP_NAMESPACE_END(csp);


#endif // _CSP_RETRACTIONS_CBJ_H

// Local Variables:
// mode: C++
// End:
