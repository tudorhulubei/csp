# $Id: Makefile.am,v 1.44 2006/05/23 16:36:13 tudor Exp $

@SMP_MAKE@

EXTRA_DIST = .cvsignore

DEFS += -DCSP_INTERNALS

noinst_LTLIBRARIES = libkernel.la

library_includedir = $(includedir)/@PACKAGE@-@VERSION@/@PACKAGE@/kernel
library_include_HEADERS =\
	BitArray.h\
	BitFlags.h\
	Branching.h\
	Constraint.h\
	Domain.h\
	Filter.h\
	Globals.h\
	Graph.h\
	IdLess.h\
	Log.h\
	Objective.h\
	OrderingHeuristic.h\
	MD5.h\
	Mutex.h\
	Problem.h\
	PropagationStatistics.h\
	Randomizer.h\
	RandomSequence.h\
	Resources.h\
	Retraction.h\
	Solution.h\
	Solver.h\
	Types.h\
	Value.h\
	Variable.h\
	VariableOrderingHeuristic.h\
	ConstraintOrderingHeuristic.h\
	ValueOrderingHeuristic.h\
	FastVector.h

libkernel_la_SOURCES =\
	Branching.cc\
	Constraint.cc\
	Domain.cc\
	Filter.cc\
	Globals.cc\
	IdLess.cc\
	Log.cc\
	MD5.cc\
	OrderingHeuristic.cc\
	Problem.cc\
	Randomizer.cc\
	RandomSequence.cc\
	Resources.cc\
	Retraction.cc\
	Solution.cc\
	Solver.cc\
	Variable.cc\
	VariableOrderingHeuristic.cc\
	ConstraintOrderingHeuristic.cc\
	ValueOrderingHeuristic.cc

ETAGS_ARGS = --c++ --members *.cc *.h

# Default: -I. -I$(srcdir) -I$(top_builddir).  Add as needed.
# The order is important: build directories should come first.
INCLUDES = -I.. -I../..\
	   -I$(srcdir)/..\
	   -I$(srcdir)/../..\
	   @INCLUDES@

uninstall-local:
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/kernel"
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/"
	-rmdir "$(prefix)/include/csp-@VERSION@/"
	-rmdir "$(prefix)/include"
