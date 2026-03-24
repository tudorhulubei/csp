// Variable.cc -- The implementation of the base class of all CSP
// variables.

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

// $Id: Variable.cc,v 1.71 2006/09/17 21:02:18 tudor Exp $

#include <csp.h>


CSP_NAMESPACE_BEGIN(csp);


#define ILOG(level, message) CSP_LOG(L"csp::Variable", level, message)


Variable::Variable(const Problem& problem) :
    m_id(NoId),
    m_problem(problem),
    m_depth(0),
    m_instantiationDepth(DepthOfUninstantiated),
    m_nextValueId(0),
    m_past(false),
    m_current(false),
    m_future(true),
    m_domainWipeouts(0)
{
}


Variable::~Variable()
{
    assert(m_depth == 0);
    assert(m_instantiationDepth == DepthOfUninstantiated);
}


wstring
Variable::name() const
{
#ifdef _WIN32
#define sys_snwprintf _snwprintf
#else
#define sys_snwprintf swprintf
#endif

    wchar_t buf[64];
    sys_snwprintf(buf, 64, L"%d", m_id);
    return wstring(buf);
}


Value&
Variable::value(id_t id) const
{
    assert(!m_domain.empty());

    Domain::const_iterator i = m_domain.begin();
    Domain::const_iterator e = m_domain.end();
    for (; i != e; ++i)
        if ((*i)->id() == id)
            break;

    assert(i != e);
    return **i;
}


ulonglong
Variable::weightedDegree() const
{
    ulonglong wd = 0;

    for (FastVector<Constraint*>::const_iterator i =
             m_activeConstraints.begin();
         i != m_activeConstraints.end(); ++i)
    {
        Constraint& constraint = **i;
        wd += constraint.weight() + 1;
    }

    return wd;
}


void
Variable::setBackdoorStatus(bool /*status*/)
{
}


void
Variable::setBackdoorKeyStatus(bool /*status*/)
{
}


void
Variable::setBranchingStatus(bool /*status*/)
{
}


bool
Variable::isInternallyConsistent()
{
#if 0
    constraint_iterator i = m_inactiveConstraints.begin();
    constraint_iterator e = m_inactiveConstraints.end();
    for (; i != e; ++i)
    {
        Constraint& constraint = **i;
        if (constraint.isActive())
        {
            if (constraint.instantiatedVariables() < 2)
                return false;
        }
        else
        {
            if (constraint.instantiatedVariables() != constraint.order() &&
                constraint.instantiatedVariables() != constraint.order() - 1)
                return false;
        }
    }
#endif
    return true;
}


void
Variable::instantiate(int depth)
{
    ILOG(Debug, L"Instantiating variable " << *this <<
         L" to value " << value());
    assert(size_eq(m_domain, 1));
    if (!isInstantiated())
    {
        m_instantiationDepth = depth;
        for_each(m_activeConstraints.begin(),
                 m_activeConstraints.end(),
                 mem_fun(&Constraint::inc));
        for_each(m_inactiveConstraints.begin(),
                 m_inactiveConstraints.end(),
                 mem_fun(&Constraint::inc));
    }
    else
        assert(m_instantiationDepth == depth ||
               m_instantiationDepth == DepthOfPreInstantiated);
}


void
Variable::uninstantiate(int depth)
{
    ILOG(Debug, L"Uninstantiating variable " << *this);
    for_each(m_activeConstraints.begin(),
             m_activeConstraints.end(),
             mem_fun(&Constraint::dec));
    for_each(m_inactiveConstraints.begin(),
             m_inactiveConstraints.end(),
             mem_fun(&Constraint::dec));
    m_instantiationDepth = depth;
}


void
Variable::remove(Constraint& c, bool recursive)
{
    FastVector<Constraint*>::iterator i =
        find(m_activeConstraints.begin(),
             m_activeConstraints.end(), &c);

    if (*i == &c)
    {
        assert(i != m_activeConstraints.end());
        m_activeConstraints.erase(i);
    }
    else
    {
        i = find(m_inactiveConstraints.begin(),
                 m_inactiveConstraints.end(), &c);
        assert(i != m_inactiveConstraints.end());
        assert(*i == &c);
        m_inactiveConstraints.fast_erase(i);
    }

    if (recursive)
        c.remove(*this);
}


void
Variable::activateConstraint(const Constraint& c)
{
    /* Since deactivateConstraint() insert()s at the end, it is better
       to start looking for the constraint from the end of
       m_inactiveConstraints.  */
    FastVector<Constraint*>::iterator i;
    FastVector<Constraint*>::reverse_iterator ri;
    ri = find(m_inactiveConstraints.rbegin(),
              m_inactiveConstraints.rend(), &c);

    assert(ri != m_inactiveConstraints.rend());
    assert(*ri == &c);
    i = ri.base(); --i;

    m_activeConstraints.insert(*ri);
    m_inactiveConstraints.erase(i);
}


void
Variable::deactivateConstraint(const Constraint& constraint)
{
    //ILOG(Debug, L"deactivateConstraint(" << constraint <<
    //     L") for variable " << *this);
    FastVector<Constraint*>::iterator i;
    i = find(m_activeConstraints.begin(),
             m_activeConstraints.end(),
             &constraint);
    assert(i != m_activeConstraints.end());
    assert(*i == &constraint);
    m_inactiveConstraints.insert(*i);
    m_activeConstraints.erase(i);
}


void
Variable::getReachableVariables(vhash_type& reachableVariables) const
{
    for (FastVector<Constraint*>::const_reverse_iterator i =
             m_activeConstraints.rbegin();
         i != m_activeConstraints.rend(); ++i)
    {
        Constraint& constraint = **i;
        Constraint::variable_iterator j = constraint.beginVariables();
        Constraint::variable_iterator e = constraint.endVariables();
        for (; j != e; ++j)
        {
            Variable& variable = **j;
            if (&variable != this)
                reachableVariables.insert(&variable);
        }
    }
}


void
Variable::createHidingDepth()
{
    m_hiddenConstraints.push_back(new vector<Constraint*>());
}


void
Variable::hideConstraint(const Constraint& constraint)
{
    FastVector<Constraint*>::iterator i;
    i = find(m_activeConstraints.begin(),
             m_activeConstraints.end(),
             &constraint);
    assert(i != m_activeConstraints.end());
    assert(*i == &constraint);
    int depth = hidingDepth();
    vector<Constraint*>& hiddenConstraints = *m_hiddenConstraints[depth];
    hiddenConstraints.push_back(*i);
    m_activeConstraints.erase(i);
}


void
Variable::hideConstraints()
{
    ILOG(Debug, L"    hiding variable " << *this);
    int depth = hidingDepth();
    vector<Constraint*>& hiddenConstraints = *m_hiddenConstraints[depth];

    size_t size = m_activeConstraints.size();
    for (FastVector<Constraint*>::reverse_iterator next, i =
             m_activeConstraints.rbegin();
         i != m_activeConstraints.rend(); i = next)
    {
        next = i; ++next;
        Constraint& constraint = **i;
        hiddenConstraints.push_back(&constraint);
        m_activeConstraints.resize(--size);
        Constraint::variable_iterator j = constraint.beginVariables();
        Constraint::variable_iterator e = constraint.endVariables();
        for (; j != e; ++j)
        {
            Variable& variable = **j;
            if (&variable != this)
                variable.hideConstraint(constraint);
        }
        constraint.deactivate();
    }

    assert(m_activeConstraints.empty());
}


void
Variable::unhideConstraint(const Constraint& constraint)
{
    FastVector<Constraint*>::iterator i;
    int depth = hidingDepth();
    vector<Constraint*>& hiddenConstraints = *m_hiddenConstraints[depth];
    i = find(hiddenConstraints.begin(), hiddenConstraints.end(), &constraint);
    assert(i != hiddenConstraints.end());
    assert(*i == &constraint);
    m_activeConstraints.insert(*i);
    hiddenConstraints.erase(i);

    if (hiddenConstraints.empty())
    {
        delete &hiddenConstraints;
        m_hiddenConstraints.resize(depth);
    }
}


void
Variable::unhideConstraints(int depth)
{
    int currentDepth = hidingDepth();
    assert((currentDepth == depth) || (currentDepth == (depth - 1)));

    if (currentDepth < depth)
        return;

    vector<Constraint*>& hiddenConstraints = *m_hiddenConstraints[depth];

    for (vector<Constraint*>::iterator i = hiddenConstraints.begin();
         i != hiddenConstraints.end(); ++i)
    {
        Constraint& constraint = **i;

        Constraint::variable_iterator j = constraint.beginVariables();
        Constraint::variable_iterator e = constraint.endVariables();
        for (; j != e; ++j)
        {
            assert(e == constraint.endVariables());
            Variable& variable = **j;
            if (&variable != this)
                variable.unhideConstraint(constraint);
        }

        m_activeConstraints.insert(&constraint);
        constraint.activate();
    }

    delete &hiddenConstraints;
    m_hiddenConstraints.resize(depth);
}


void
Variable::addDiffs(Domain& diffs)
{
    assert(!isInstantiated());

    if (!m_savedDiffs.empty() && m_depth == m_savedDepths.back())
    {
        Domain& savedDiffs = *m_savedDiffs.back();
        savedDiffs.splice(savedDiffs.end(), diffs);
    }
    else
    {
        Domain& safeDiffs = *new Domain();
        safeDiffs.swap(diffs);
        m_savedDiffs.push_back(&safeDiffs);
        m_savedDepths.push_back(m_depth);
    }
}


void
Variable::restoreDiffs()
{
    assert(m_depth >= 0);

    if (!m_savedDiffs.empty())
    {
        assert(m_depth >= m_savedDepths.back());

        if (m_depth == m_savedDepths.back())
        {
            Domain& savedDomain = *m_savedDiffs.back();
            m_domain.splice(m_domain.end(), savedDomain);
            delete &savedDomain;
            m_savedDiffs.pop_back();
            m_savedDepths.pop_back();
            assert(m_savedDiffs.empty() || m_savedDepths.back() != m_depth);
        }
    }

    m_depth--;
}


void
Variable::postponeDiffs()
{
    assert(m_depth >= 0);

    if (!m_savedDiffs.empty())
    {
        int& savedDepth = m_savedDepths.back();
        assert(savedDepth <= m_depth);

        if (savedDepth == m_depth)
        {
            savedDepth--;

            if (m_savedDiffs.size() >= 2)
            {
                size_t last2Index = m_savedDiffs.size() - 2;

                if (savedDepth == m_savedDepths[last2Index])
                {
                    Domain& last2Domain = *m_savedDiffs[last2Index];
                    Domain& savedDomain = *m_savedDiffs.back();
                    last2Domain.splice(last2Domain.end(), savedDomain);
                    delete &savedDomain;
                    m_savedDiffs.pop_back();
                    m_savedDepths.pop_back();
                }
            }
        }
    }

    m_depth--;
}


Value*
Variable::findSupport(
    Value& value,
    const Constraint& constraint,
    Variable& pair)
{
    assert(&pair == &constraint.pair(*this));
    assert(find(beginConstraints(), endConstraints(), &constraint) !=
           endConstraints());

    Value* support = 0;
    Domain& td = domain();
    Domain& pd = pair.domain();

    Domain ttmp; ttmp.swap(td);
    Domain ptmp; ptmp.swap(pd);

    // Temporarily set the domain of `*this' to `value'.
    td.push_back(&value);

    // FIXME: Pick the value most likely to succeed.
    Domain::const_iterator i = ptmp.begin();
    Domain::const_iterator e = ptmp.end();
    for (; i != e; ++i)
    {
        pd.push_back(*i);
        bool ok = constraint.isSatisfied();
        pd.pop_back();

        if (ok)
        {
            support = *i;
            break;
        }
    }

    // Restore the domains of both variables.
    td.swap(ttmp);
    pd.swap(ptmp);

    return support;
}


// Note: Profiling the CSP Library shows that this is the function
// that accounts for a very significant chunk of the execution time!
size_t
Variable::prune(const Constraint& constraint, Domain& diffs, bool consistent)
{
    size_t removed = 0;
    assert(!m_domain.empty());

    Domain src, dest;
    src.swap(m_domain);

    // Handle unary constraints.
    if (constraint.order() == 1)
    {
        while (!src.empty())
        {
            // Restrict the domain to the current value.
            m_domain.splice(m_domain.begin(), src, src.begin());

            if (constraint.isSatisfied() ^ consistent)
                dest.splice(dest.end(), m_domain, m_domain.begin());
            else
            {
                diffs.splice(diffs.end(), m_domain, m_domain.begin());
                removed++;
            }
        }

        m_domain.swap(dest);
        assert(removed == diffs.size());
        return removed;
    }

    Variable& pair = constraint.pair(*this);
    assert(pair.domain().size());

    if (size_eq(pair.domain(), 1))
    {
        /* This is a very common case (the pair has just one value),
           and we want to make it as fast as possible.  */
        while (!src.empty())
        {
            // Restrict the domain to the current value.
            m_domain.splice(m_domain.begin(), src, src.begin());

            if (constraint.isSatisfied() ^ consistent)
                dest.splice(dest.end(), m_domain, m_domain.begin());
            else
            {
                diffs.splice(diffs.end(), m_domain, m_domain.begin());
                removed++;
            }
        }
    }
    else
    {
        /* The domain of the pair contains more than one value.  We
           want to remove from the domain of this variable all the
           values that are not supported by the pair.  */
        while (!src.empty())
        {
            if ((findSupport(*src.front(), constraint, pair) != 0) ^
                consistent)
                dest.splice(dest.end(), src, src.begin());
            else
            {
                diffs.splice(diffs.end(), src, src.begin());
                removed++;
            }
        }
    }

    m_domain.swap(dest);
    assert(removed == diffs.size());
    return removed;
}


size_t
Variable::hiddenConstraints() const
{
    size_t count = 0;

    for (vector<vector<Constraint*>*>::const_iterator i =
             m_hiddenConstraints.begin();
         i != m_hiddenConstraints.end(); ++i)
        count += (*i)->size();

    return count;
}


wostream&
Variable::print(wostream& wos) const
{
    if ((name() != Variable::name()) && (name().length() > 0))
        wos << L"\"" << name() << L"\" ";

    wos << L"id=" << m_id
        << L" [" << m_domain << L"]"
        << L" ac=" << constraints()
        << L" ic=" << inactiveConstraints()
        << L" hc=" << hiddenConstraints();

    wos << L" [";

    constraint_iterator next;
    constraint_iterator ci = beginConstraints();
    constraint_iterator cie = endConstraints();
    for (; ci != cie; ++ci)
    {
        next = ci; ++next;
        wos << (**ci).id();
        assert((**ci).isActive());
        if (next != cie)
            wos << L" ";
    }

    wos << L" /";

    ci = m_inactiveConstraints.begin();
    cie = m_inactiveConstraints.end();
    for (; ci != cie; ++ci)
    {
        wos << L" " << (**ci).id();
        assert(!(**ci).isActive());
    }

    wos << L" / ";

    for (size_t l = 0, n = m_hiddenConstraints.size(); l < n; l++)
    {
        const vector<Constraint*>& hiddenConstraints = *m_hiddenConstraints[l];
        wos << L"(";
        ci = hiddenConstraints.begin();
        cie = hiddenConstraints.end();
        for (; ci != cie; ++ci)
        {
            next = ci; ++next;
            wos << (**ci).id();
            assert(!(**ci).isActive());
            if (next != cie)
                wos << L" ";
        }
        wos << L")";
    }

    wos << L"] (";

    if (m_past) wos << L"p";
    if (m_current) wos << L"c";
    if (m_future) wos << L"f";

    wos << L")";

    if (isInstantiated())
        wos << L" @" << m_instantiationDepth;

    return wos;
}


CSP_NAMESPACE_END(csp);
