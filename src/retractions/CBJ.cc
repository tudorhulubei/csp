// CBJ.cc -- The `conflict-directed back jumping' retraction implementation.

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

// $Id: CBJ.cc,v 1.5 2006/04/25 00:34:04 tudor Exp $

#include <csp.h>
#include "CBJ.h"


CSP_NAMESPACE_BEGIN(csp);
CSP_NAMESPACE_BEGIN(retractions);


#define ILOG(level, message) CSP_LOG(L"csp::retractions::CBJ", level, message)


void
CBJ::start()
{
    /* Initialize the local hash table of conflict sets from the
       global one.  */
    assert(m_lcs.size() == 0);
    m_lcs = m_gcs;
    m_success = true;
}

void
CBJ::stop()
{
    /* Discard the local (temporary) modifications to the conflict
       sets of the future variables.  By the time this is called, we
       should make sure that whatever we need from it has been saved
       somewhere else.  */
    if (m_success)
        m_gcs.swap(m_lcs);
    m_lcs.clear();
}


void
CBJ::updateStatistics(int currentDepth, int jumpDepth) const
{
    assert(currentDepth > jumpDepth);
    size_t distance = currentDepth - jumpDepth;

    if (distance >= m_jumps.size())
        m_jumps.resize(distance + 1);

    m_jumps[distance]++;
}


void
CBJ::recordDomainChange(Variable& variable, Constraint& constraint)
{
    assert(m_ucs.empty());

    /*
     * For now, this only works for binary constraints.  Haven't
     * looked at CBJ in the context of n-ary constraints, so we better
     * block this early!
     */
    if (!constraint.isBinary())
    {
        ILOG(Error, L"N-ary constraints not supported in CBJ yet!");
        abort();
    }

    Variable& other = constraint.pair(variable);
    const id_t vid = variable.id();
    const id_t aid = other.id();

    if (vid == aid)
        return;

    assert(&variable != &other);

    /* We add to the conflict set of `variable' the conflict set of
       the variable that caused the domain change (`other').  */
    cs_type& vcs = m_lcs[vid];
    cs_type& acs = m_lcs[aid];

    // FIXME: Is this efficient?
    set_union(vcs.begin(), vcs.end(), acs.begin(), acs.end(),
              inserter(m_ucs, m_ucs.begin()), id_less<const Variable*>());
    vcs.swap(m_ucs);
    vcs.insert(&other);
    m_ucs.clear();
}


void
CBJ::unify(const Variable& src, const Variable& dest)
{
    assert(m_ucs.empty());
    assert(&src != &dest && src.id() != dest.id());
    cs_type& scs = m_gcs[src.id()];
    cs_type& dcs = m_gcs[dest.id()];

    set_union(scs.begin(), scs.end(), dcs.begin(), dcs.end(),
              inserter(m_ucs, m_ucs.begin()), id_less<const Variable*>());
    dcs.swap(m_ucs);
    dcs.erase(&dest); // Remove `dest' from its conflict set.
    m_ucs.clear();
}


void
CBJ::recordFailure(Variable& variable, Constraint& constraint)
{
    m_success = false;
    recordDomainChange(variable, constraint);
    cs_type& vcs = m_lcs[variable.id()];

    if (vcs.empty())
        return;

    /* FIXME: Before merging the conflict sets, we need to remove from
       the conflict set of `variable' all the future variables.  No jump
       to those will be possible.  FIXME: how about those that were
       modified at several levels?  */

    /* The filter failed because the domain of `variable' has been
       wiped out.  We need to add the conflict set of `variable' to
       the conflict sets of all the variables that have been modified
       at the current depth of the search (making sure those variables
       are not part of their own set; FIXME: what if they are, maybe
       it is more efficient not to search/delete them here and just
       skip them when we attempt to use them).  */

    // Obtain the list of variables modified at the current depth.
    vector<Variable*> modified;
    m_solver->getModifiedVariables(m_solver->depth(), modified);

    for (size_t i = 0; i < modified.size(); ++i)
    {
        assert(m_ucs.empty());
        Variable& x = *modified[i];
        cs_type& xcs = m_gcs[x.id()];

        set_union(vcs.begin(), vcs.end(), xcs.begin(), xcs.end(),
                  inserter(m_ucs, m_ucs.begin()), id_less<const Variable*>());
        xcs.swap(m_ucs);
        assert(xcs.size() != 0);
        xcs.erase(&x); // Remove `x' from its conflict set.
        m_ucs.clear();
    }
}


void
CBJ::unifyConflictSets(int jumpDepth)
{
    if (jumpDepth == -1)
        return;

    const int currentDepth = m_solver->depth();

    vector<Variable*> cModified;
    m_solver->getModifiedVariables(currentDepth, cModified);
    size_t cSize = cModified.size();

    vector<Variable*> jModified;
    m_solver->getModifiedVariables(jumpDepth, jModified);
    size_t jSize = jModified.size();

    for (size_t i = 0; i < cSize; ++i)
        for (size_t j = 0; j < jSize; ++j)
            if (cModified[i] != jModified[j])
                unify(*cModified[i], *jModified[j]);
}


void
CBJ::eraseConflictSets(int jumpDepth)
{
    vector<Variable*> modified;
    const int depth = m_solver->depth();
    m_solver->getModifiedVariables(depth, modified);

    for (int d = depth; d > jumpDepth; --d)
    {
        modified.clear();
        m_solver->getModifiedVariables(d, modified);
        size_t size = modified.size();

        for (size_t i = 0; i < size; ++i)
            m_gcs.erase(modified[i]->id());
    }
}


int
CBJ::computeJump(bool chronological) const
{
    int jumpDepth, currentDepth = m_solver->depth();

    if (chronological)
    {
        jumpDepth = currentDepth - 1;
        updateStatistics(currentDepth, jumpDepth);
        return jumpDepth;
    }

    hash_set<id_t> wanted;
    vector<Variable*> modified;
    m_solver->getModifiedVariables(currentDepth, modified);

    /* Go through the variables in the conflict sets of all the
       variables modified at the current depth of the search and
       compute the depth of the one with the deepest modification
       depth that does not exceed the current solver depth.  */
    for (size_t i = 0; i < modified.size(); ++i)
    {
        hash_map<id_t, cs_type>::const_iterator hi;
        hi = m_gcs.find(modified[i]->id());

        if (hi != m_gcs.end())
        {
            const cs_type& cs = hi->second;

            cs_type::const_iterator j = cs.begin();
            cs_type::const_iterator e = cs.end();
            for (; j != e; ++j)
            {
                const Variable& variable = **j;
                if (variable.isPast())
                    wanted.insert(variable.id());
            }
        }
    }

    jumpDepth = m_solver->depthOfDeepestModifiedVariable(wanted);
    assert(jumpDepth != -1 || currentDepth == 0 || wanted.empty());

    /* When we backjump and remove the conflict sets of all the
       variables in (jumpDepth, depth] we can remove past values that
       are still meaningful wrt that conflict set.  As a result, an
       empty conflict set doesn't necessary mean "no conflicts", but
       rather "no known conflicts", so, to be on the safe side, we
       have to do a chronological backtrack.  */
    if (jumpDepth == -1)
        jumpDepth = currentDepth - 1;

    updateStatistics(currentDepth, jumpDepth);
    return jumpDepth;
}


wostream&
CBJ::print(wostream& wos) const
{
    Retraction::print(wos);
    wos << L"Jumps (distance:count): ";
    size_t size = m_jumps.size();
    for (size_t i = 1; i < size; i++)
        wos << i << L":" << m_jumps[i] << L" ";
    return wos << endl;
}


CSP_NAMESPACE_END(retractions);
CSP_NAMESPACE_END(csp);
