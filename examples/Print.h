// Print.h -- Various ugly global functions for printing things.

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

// $Id: Print.h,v 1.8 2006/09/28 02:44:48 tudor Exp $

#ifndef _CSP_EXAMPLES_Print_H
#define _CSP_EXAMPLES_Print_H


#include <vector>
#include <string>


void printUnitPerSecond(
    std::wostream& wos,
    const std::wstring& unit,
    ulonglong n,
    const timeval& tv);
void printMemoryUsage(
    std::wostream& wos);
void printLeftovers(
    std::wostream& wos,
    const csp::Solver& solver);
void printLastPathSelections(
    std::wostream& wos,
    const csp::Solver& solver);
void printBackdoor(
    std::wostream& wos,
    const csp::Solver& solver);
void printBranchingAssignments(
    std::wostream& wos,
    const csp::Solver& solver);
void printSolutionHeuristicMistakes(
    std::wostream& wos,
    const csp::Solver& solver);
void printNodes(
    std::wostream& wos,
    const csp::Solver& solver);
void printLeaves(
    std::wostream& wos,
    const csp::Solver& solver);
void printRefutationVariablesSorted(
    std::wostream& wos,
    csp::vhash_type unique);
void printRefutationVariables(
    std::wostream& wos,
    const csp::Solver& solver);
void printBacktracks(
    std::wostream& wos,
    const csp::Solver& solver);
void printAverageUninstantiatedVariables(
    std::wostream& wos,
    const csp::Solver& solver);
void printAverageModifiedVariables(
    std::wostream& wos,
    const csp::Solver& solver);
void printAverageDomainSize(
    std::wostream& wos,
    const csp::Solver& solver);
void printAverageActiveConstraints(
    std::wostream& wos,
    const csp::Solver& solver);
void printAverageVariableDegree(
    std::wostream& wos,
    const csp::Solver& solver);
void printAverageConstrainedness(
    std::wostream& wos,
    const csp::Solver& solver);
void printAverageConstraintDensity(
    std::wostream& wos,
    const csp::Solver& solver);
void printAverageConstraintTightness(
    std::wostream& wos,
    const csp::Solver& solver);
void printAverageLooseConstraints(
    std::wostream& wos,
    const csp::Solver& solver);
void printExtraPropagationStatistics(
    std::wostream& wos,
    const csp::Solver& solver);
void printVariableSelectionCounters(
    std::wostream& wos,
    const csp::Solver& solver);
void printStatistics(
    std::wostream& wos,
    const csp::Solver& solver);
void printHeuristic(
    std::wostream& wos,
    const csp::OrderingHeuristic& heuristic);
void printHeuristic(
    std::wostream& wos,
    const Heuristic& heuristic);
void printSolver(
    std::wostream& wos,
    const csp::Solver& solver,
    const csp::Resources& resources);
void printBranching(
    std::wostream& wos,
    const csp::Branching& branching);
void printAlgorithm(
    std::wostream& wos,
    const csp::Branching& branching,
    const csp::Filter& filter);
void printRefutationAnalysis(
    std::wostream& wos,
    const CommonOptions& options);


#endif // _CSP_EXAMPLES_Print_H

// Local Variables:
// mode: C++
// End:
