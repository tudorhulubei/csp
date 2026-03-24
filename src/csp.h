// csp.h -- Interface to all CSP Library objects.

/*
 * Copyright (C) 1997-1998, 2003-2004 Tudor Hulubei <tudor@hulubei.net>.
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

// $Id: csp.h,v 1.88 2006/10/19 16:33:42 tudor Exp $

#ifndef _CSP_csp_H
#define _CSP_csp_H


#ifndef __cplusplus
#error Must use C++ for csp.
#endif

#include "csp_config.h"

// Get the package name and version.
#include "csp_package.h"

// We're using namespaces (and nested namespaces) quite a lot, but we
// don't want the extra levels of indentation... :-)
#define CSP_NAMESPACE_BEGIN(ns) namespace ns {
#define CSP_NAMESPACE_END(ns) }

#ifdef _MSC_VER
// Avoid deprecation messages for functions with new, "secure" equivalents.
#define _CRT_SECURE_NO_DEPRECATE
#endif

// UNIX header files.
#include <sys/types.h>

#ifdef CSP_HAVE_CSTDDEF
#include <cstddef>
#endif

#include <stdexcept>
#include <ctime>
#include <cassert>
#include <climits>
#include <cmath>
#include <cfloat>
#include <cstring>

#ifndef _MSC_VER
#ifdef CSP_HAVE_UNISTD_H
#include <unistd.h>
#endif
#endif // !_MSC_VER

// C++ header files.
#include <iterator>
#include <numeric>
#include <string>
#include <set>
#include <list>
#include <vector>
#include <deque>

// GCC >= 3.2.
#ifdef __GNUG__
#ifdef CSP_HAVE_EXT_HASH_SET
#include <ext/hash_set>
#endif

#ifdef CSP_HAVE_EXT_HASH_MAP
#include <ext/hash_map>
#endif

#ifdef CSP_HAVE_EXT_FUNCTIONAL
#include <ext/functional>
#endif
#endif  // __GNUG__

#ifdef _MSC_VER
#include <hash_set>
#include <hash_map>
#include <functional>
#endif

#include <algorithm>
#include <iostream>
#include <iomanip>
#include <sstream>

// Libraries for distributed computing.
#ifdef CSP_HAVE_MPI
#include <mpi.h>
#endif


// Activate std inside csp, for convenience.
CSP_NAMESPACE_BEGIN(csp);

// Avoid the std:: madness!
using namespace std;

// GNU C++ defines the hash_* classes in the __gnu_cxx namespace.
#ifdef __GNUG__
using namespace __gnu_cxx;
#endif

// Visual C++ .Net 2003 defines the hash_* classes in the stdext namespace.
#if defined(_MSC_VER) && (_MSC_VER >= 1310)
using namespace stdext;
#endif

// If `true', elements of this vector will be kept ordered based
// on their id.  Otherwise, they will be inserted and removed
// from the vector in the fastest way possible.
extern CSP_API bool g_predictable;

CSP_NAMESPACE_END(csp);


// The objects required for statistics, CSP streams, bit arrays, etc.
#include "kernel/MD5.h"
#include "kernel/Types.h"
#include "kernel/IdLess.h"
#include "kernel/FastVector.h"
#include "kernel/Globals.h"
#include "kernel/BitArray.h"
#include "kernel/BitFlags.h"
#include "kernel/Mutex.h"
#include "kernel/Log.h"
#include "kernel/PropagationStatistics.h"
#include "kernel/Randomizer.h"
#include "kernel/RandomSequence.h"
#include "kernel/Resources.h"

// The classes used to represent CSPs.
#include "kernel/Value.h"
#include "kernel/Domain.h"
#include "kernel/Variable.h"
#include "kernel/Constraint.h"
#include "kernel/Solution.h"
#include "kernel/Objective.h"
#include "kernel/Problem.h"

// The ordering heuristics.
#include "kernel/OrderingHeuristic.h"
#include "kernel/ConstraintOrderingHeuristic.h"
#include "kernel/VariableOrderingHeuristic.h"
#include "kernel/ValueOrderingHeuristic.h"

// The classes on which the search is based.
#include "kernel/Filter.h"
#include "kernel/Solver.h"
#include "kernel/Branching.h"
#include "kernel/Retraction.h"

// Graph generation.
#include "kernel/Graph.h"

#endif // _CSP_csp_H

// Local Variables:
// mode: C++
// End:
