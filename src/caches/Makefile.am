# $Id: Makefile.am,v 1.6 2006/04/25 03:32:20 tudor Exp $

@SMP_MAKE@

EXTRA_DIST = .cvsignore

DEFS += -DCSP_INTERNALS

noinst_LTLIBRARIES = libcaches.la

library_includedir = $(includedir)/@PACKAGE@-@VERSION@/@PACKAGE@/caches
library_include_HEADERS =\
	BranchingFactors.h\
	ConflictCounts.h\
	Degrees.h\
	DomainSizes.h\
	DomainDegreeRatios.h\
	DomainWeightedDegreeRatios.h\
	MinDomainSizes.h\
	RandomIndexes.h\
	WeightedDegrees.h

libcaches_la_SOURCES =\
	BranchingFactors.cc\
	ConflictCounts.cc\
	Degrees.cc\
	DomainSizes.cc\
	DomainDegreeRatios.cc\
	DomainWeightedDegreeRatios.cc\
	MinDomainSizes.cc\
	RandomIndexes.cc\
	WeightedDegrees.cc

ETAGS_ARGS = --c++ --members *.cc *.h

# Default: -I. -I$(srcdir) -I$(top_builddir).  Add as needed.
# The order is important: build directories should come first.
INCLUDES = -I.. -I../..\
	   -I$(srcdir)/..\
	   -I$(srcdir)/../..\
	   @INCLUDES@

uninstall-local:
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/caches"
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/"
	-rmdir "$(prefix)/include/csp-@VERSION@/"
	-rmdir "$(prefix)/include"
