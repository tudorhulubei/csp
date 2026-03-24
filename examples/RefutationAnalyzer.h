// RefutationAnalyzer.h -- Code handling the refutation analysis.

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

// $Id: RefutationAnalyzer.h,v 1.13 2006/10/10 19:00:57 tudor Exp $

#ifndef _CSP_EXAMPLES_RefutationAnalyzer_H
#define _CSP_EXAMPLES_RefutationAnalyzer_H


#include <vector>
#include <string>
#include <iostream>

#include "branchings/RefutationAnalysis.h"
#include "Types.h"


struct RefutationAnalysisResult
{
    csp::branchings::RefutationAnalysis::Refutation m_shortestRefutation;
    ulonglong m_initialRefutationLowerBound;
    bool m_timeLimitExceeded;
};


struct OverallRefutationAnalysisResult
{
    OverallRefutationAnalysisResult() :
        m_totalActualRefutationNodes(0),
        m_totalShortestRefutationNodes(0),
        m_totalRefutationLowerBound(0),
        m_totalHeightRatio(0),
        m_isOptimalOverall(true) {}

    void init()
    {
        m_totalActualRefutationNodes = 0;
        m_totalShortestRefutationNodes = 0;
        m_totalRefutationLowerBound = 0;
        m_totalHeightRatio = 0;
        m_isOptimalOverall = true;
    }

    void add(OverallRefutationAnalysisResult& raResult)
    {
        m_totalActualRefutationNodes +=
            raResult.m_totalActualRefutationNodes;
        m_totalShortestRefutationNodes +=
            raResult.m_totalShortestRefutationNodes;
        m_totalRefutationLowerBound +=
            raResult.m_totalRefutationLowerBound;
        m_totalHeightRatio +=
            raResult.m_totalHeightRatio;
        m_isOptimalOverall =
            m_isOptimalOverall && raResult.m_isOptimalOverall;
    }

    ulonglong m_totalActualRefutationNodes;
    ulonglong m_totalShortestRefutationNodes;
    ulonglong m_totalRefutationLowerBound;
    long double m_totalHeightRatio;
    bool m_isOptimalOverall;
    
};


csp::Problem* clone(const csp::Problem& problem);

void refutationAnalyzerDeallocateStatics();

void printSolubleProblemRefutationAnalysisStatistics(csp::Solver& solver);

void getMistakeRefutationVariableIds(
    bool soluble,
    const vrv_type& mprvd,
    int mistake,
    std::vector<csp::id_t>& refutationVariableIds);

void getLeftoverRefutationVariableIds(
    const csp::vhash_type& mprvd,
    std::vector<csp::id_t>& refutationVariableIds);

void printOverallRefutationAnalysisResults(
    const std::wstring& type,
    ulonglong n);

void currentSolutionAnalyzer(csp::Solver& solver);
void insolubleProblemAnalyzer(csp::Solver& solver);
ulonglong leftoversAnalyzer(
    csp::Solver& solver,
    int minimumDepth,
    ulonglong startingNumber);


#endif // _CSP_EXAMPLES_RefutationAnalyzer_H

// Local Variables:
// mode: C++
// End:
