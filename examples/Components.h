// Components.h -- Create and register components of search algorithms.

/*
 * Copyright (C) 2004-2005 Tudor Hulubei <tudor@hulubei.net>.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as
 * published by the Free Software Foundation; either version 2, or (at
 * your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA,
 * 02111-1307, USA.
 */

// $Id: Components.h,v 1.7 2006/05/04 18:45:38 tudor Exp $

#ifndef _CSP_EXAMPLES_Components_H
#define _CSP_EXAMPLES_Components_H


void registerHeuristics(CommonOptions& options, csp::Solver& solver);
void unregisterHeuristics(csp::Solver& solver);

bool registerProblemSpecificHeuristics(
    csp::Solver& solver,
    const std::wstring& name,
    const std::vector<std::pair<double, double> >& intervals,
    double quality,
    double equivalence);

csp::Retraction* createRetraction(
    csp::Problem& problem,
    CommonOptions& options);

csp::Filter* createFilter(
    csp::Problem& problem,
    csp::Retraction& retraction,
    CommonOptions& options);

csp::Branching* createBranching(
    csp::Problem& problem,
    CommonOptions& options);


#endif // _CSP_EXAMPLES_Components_H

// Local Variables:
// mode: C++
// End:
