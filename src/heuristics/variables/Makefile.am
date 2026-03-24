# $Id: Makefile.am,v 1.12 2006/04/25 03:32:21 tudor Exp $

@SMP_MAKE@

EXTRA_DIST = .cvsignore

DEFS += -DCSP_INTERNALS

noinst_LTLIBRARIES = libheuristics-variables.la

library_includedir = $(includedir)/@PACKAGE@-@VERSION@/@PACKAGE@/heuristics/variables
library_include_HEADERS =\
	Branching.h\
	Degree.h\
	Domain.h\
	DomainDegreeRatio.h\
	DomainWeightedDegreeRatio.h\
	DomainWipeouts.h\
	Impact.h\
	Lexical.h\
	Predefined.h\
	Random.h\
	SolutionProbability.h\
	WeightedDegree.h

libheuristics_variables_la_SOURCES =\
	Branching.cc\
	Degree.cc\
	Domain.cc\
	DomainDegreeRatio.cc\
	DomainWeightedDegreeRatio.cc\
	DomainWipeouts.cc\
	Impact.cc\
	Lexical.cc\
	Predefined.cc\
	Random.cc\
	SolutionProbability.cc\
	WeightedDegree.cc

ETAGS_ARGS = --c++ --members *.cc *.h

# Default: -I. -I$(srcdir) -I$(top_builddir).  Add as needed.
# The order is important: build directories should come first.
INCLUDES = -I.. -I../.. -I../../..\
	   -I$(srcdir)/..\
	   -I$(srcdir)/../..\
	   -I$(srcdir)/../../..\
	   @INCLUDES@

uninstall-local:
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/heuristics/variables"
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/heuristics"
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/"
	-rmdir "$(prefix)/include/csp-@VERSION@/"
	-rmdir "$(prefix)/include"
