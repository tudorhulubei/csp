// Solution.h -- The interface of an object storing a solution.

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

// $Id: Solution.h,v 1.9 2006/09/21 09:14:12 tudor Exp $

#ifndef _CSP_KERNEL_Solution_H
#define _CSP_KERNEL_Solution_H


CSP_NAMESPACE_BEGIN(csp);
class CSP_API Solution;
CSP_NAMESPACE_END(csp);


#if defined(__GNUG__)
namespace __gnu_cxx
{
    template<> struct hash<const csp::Solution*> {
        size_t operator()(const csp::Solution* solution) const {
            return reinterpret_cast<size_t>(solution); }
    };

    template<> struct hash<csp::Solution*> {
        size_t operator()(const csp::Solution* solution) const {
            return reinterpret_cast<size_t>(solution); }
    };
}
#endif // __GNUG__


CSP_NAMESPACE_BEGIN(csp);


/// A id-based hash of solution pointers.
#if defined(__GNUG__)
typedef hash_set<
    csp::Solution*,
    csp::hash_id<csp::Solution*>,
    csp::equal_id<csp::Solution*> > shash_type;
#elif defined(_MSC_VER)
typedef hash_set<
    csp::Solution*,
    hash_compare<
        csp::Solution*,
        csp::less_id<csp::Solution*> > > shash_type;
#endif

/// Non-constant iterator through a hash of Solution pointers.
typedef shash_type::iterator shash_iterator;

/// Constant iterator through a hash of Solution pointers.
typedef shash_type::const_iterator shash_const_iterator;


/**
 * Class representing a solution to a CSP.  Used mainly in evaluating
 * heuristics.
 */
/// Class representing a solution to a CSP.
class CSP_API Solution
{
  public:
    /**
     * Constructor.
     *
     * @param assignments the assignments making up this solution.
     */
    Solution(const vector<pair<const Variable*, const Value*> >& assignments);

    /// Destructor.
    virtual ~Solution() {}

    /// Return the solution's id.
    id_t id() const { return m_id; }

    /// Set the solution's id.
    void setId(id_t id) { m_id = id; }

    /**
     * Look an assignment up.
     *
     * @param variable the variable whose assignment we're checking.
     * @return a pointer to the value assigned to this variable, or
     * NULL if an assignment to `variable' can't be found.
     */
    const Value* lookup(const Variable& variable) const;

    /// Print the solution at the given stream.
    virtual wostream& print(wostream& wos) const;

    /// Print the variable at the given stream.
    friend CSP_API wostream& operator<<(
        wostream& wos, const Solution& solution)
    {
        return solution.print(wos);
    }

    /**
     * Equality operator.
     *
     * @param solution0 the first solution.
     * @param solution1 the second solution.
     * @return `true' if the solutions are equal, `false' otherwise.
     */
    friend CSP_API bool operator==(
        const Solution& solution0,
        const Solution& solution1);

    /**
     * Inequality operator.
     *
     * @param solution0 the first solution.
     * @param solution1 the second solution.
     * @return `true' if the solutions are equal, `false' otherwise.
     */
    friend CSP_API bool operator!=(
        const Solution& solution0,
        const Solution& solution1) { return !(solution0 == solution1); }

  private:
    /**
     * Return `true' if the assignments making up this solution are a
     * subset of the assignments making up another solution.
     */
    bool subsetOf(const Solution& solution) const;

    /// Type used for the data structure storing assignments.
    typedef hash_map<const Variable*, const Value*> vv_type;

    /// The assignment making up this solution.
    vv_type m_assignments;

    /// The solution's id.
    id_t m_id;
};


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_Solution_H

// Local Variables:
// mode: C++
// End:
