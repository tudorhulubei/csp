// CompilationTest.cc -- Include all known filters, branchings,
// retractions and heuristics, just to make sure they compile, because
// not all of them are used in examples.

/*
 * Copyright (C) 2003-2005 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: CompilationTest.cc,v 1.38 2006/05/07 00:50:51 tudor Exp $

// Always first header, it may be precompiled.
#include <mycsp.h>


// Predefined CSP value types.
#include "values/Int.h"
#include "values/Long.h"
#include "values/Float.h"
#include "values/Double.h"
#include "values/String.h"

// Predefined CSP variable types.
#include "variables/Int.h"
#include "variables/Long.h"
#include "variables/Float.h"
#include "variables/Double.h"
#include "variables/String.h"

// Predefined CSP constraint types.
#include "constraints/Table.h"
#include "constraints/AllDifferent.h"

// The constraint ordering heuristics.
#include "heuristics/constraints/Lexical.h"
#include "heuristics/constraints/Random.h"

// The variable ordering heuristics.
#include "heuristics/variables/Lexical.h"
#include "heuristics/variables/Random.h"
#include "heuristics/variables/Domain.h"
#include "heuristics/variables/Degree.h"
#include "heuristics/variables/Impact.h"
#include "heuristics/variables/Branching.h"
#include "heuristics/variables/Predefined.h"
#include "heuristics/variables/DomainDegreeRatio.h"
#include "heuristics/variables/DomainWeightedDegreeRatio.h"
#include "heuristics/variables/DomainWipeouts.h"
#include "heuristics/variables/SolutionProbability.h"
#include "heuristics/variables/WeightedDegree.h"

// The value ordering heuristics.
#include "heuristics/values/Lexical.h"
#include "heuristics/values/Random.h"
#include "heuristics/values/Branching.h"
#include "heuristics/values/Failures.h"
#include "heuristics/values/MinDomain.h"
#include "heuristics/values/Predefined.h"
#include "heuristics/values/Conflicts.h"
#include "heuristics/values/SolutionProbability.h"

// The filters.
#include "filters/Dummy.h"
#include "filters/BC.h"
#include "filters/FP.h"
#include "filters/AC1.h"
#include "filters/AC3.h"
#include "filters/AC3d.h"
#include "filters/AC3x.h"
#include "filters/AC8.h"
#include "filters/AC2000.h"
#include "filters/AC2001.h"
#include "filters/Propagate.h"

// The branching algorithms.
#include "branchings/Test.h"
#include "branchings/KWay.h"
#include "branchings/LC.h"
#include "branchings/LCMC.h"
#include "branchings/Binary.h"
#include "branchings/NC.h"
#include "branchings/RefutationAnalysis.h"

// The retraction algorithms.
#include "retractions/Chronological.h"
#include "retractions/CBJ.h"


int
main()
{
    return 0;
}
