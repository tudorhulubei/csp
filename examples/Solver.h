// Solver.h -- Ugly global functions used to solve problems with
// various algorithms.

/*
 * Copyright (C) 1998,2004-2005 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: Solver.h,v 1.12 2007/02/24 13:40:40 tudor Exp $

#ifndef _CSP_EXAMPLES_Solver_H
#define _CSP_EXAMPLES_Solver_H


#include <vector>
#include <string>


struct SolverResult
{
    SolverResult() :
        m_ccks(0),
        m_nodes(0),
        m_height(0),
        m_timeLimitExceeded(false),
        m_nodeLimitExceeded(false),
        m_heightLimitExceeded(false) {}
    ulonglong m_ccks;
    ulonglong m_nodes;
    csp::Resources m_resources;
    int m_height;
    bool m_timeLimitExceeded;
    bool m_nodeLimitExceeded;
    bool m_heightLimitExceeded;
    std::vector<csp::id_t> m_refutationVariableIds;
};


bool problemIsGoodForRefutationAnalysis(bool hasSolutions);
void initializeObjectiveState();
void saveObjectiveState(csp::Objective* objective);
void restoreObjectiveState(csp::Objective* objective);

typedef bool (*callback_type)(
    csp::Solver& solver,
    bool& countResources);

bool genericSolutionCallback(
    csp::Solver& solver,
    bool& countResources);

bool genericCompletionCallback(
    csp::Solver& solver,
    bool& countResources);

void rapidRandomizedRestarts(
    CommonOptions& options,
    csp::Problem& problem,
    csp::Objective* objective,
    ulonglong& smallestRefutationNodes,
    int& smallestRefutationDepth,
    std::vector<csp::id_t>& smallestRefutationVariableIds);

ulonglong solver(
    CommonOptions& options,
    bool verbose,
    csp::Problem& problem,
    callback_type solutionCallback,
    callback_type evaluationCallback,
    callback_type completionCallback/*,*/
    /*callback_type weightDecayCallback*/,
    csp::Objective* objective,
    SolverResult& result);


#endif // _CSP_EXAMPLES_Solver_H

// Local Variables:
// mode: C++
// End:
