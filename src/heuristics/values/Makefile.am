# $Id: Makefile.am,v 1.10 2006/04/25 03:32:21 tudor Exp $

@SMP_MAKE@

EXTRA_DIST = .cvsignore

DEFS += -DCSP_INTERNALS

noinst_LTLIBRARIES = libheuristics-values.la

library_includedir = $(includedir)/@PACKAGE@-@VERSION@/@PACKAGE@/heuristics/values
library_include_HEADERS =\
	Branching.h\
	Conflicts.h\
	Failures.h\
	Lexical.h\
	MinDomain.h\
	Predefined.h\
	Random.h\
	SolutionProbability.h

libheuristics_values_la_SOURCES =\
	Branching.cc\
	Conflicts.cc\
	Failures.cc\
	Lexical.cc\
	MinDomain.cc\
	Predefined.cc\
	Random.cc\
	SolutionProbability.cc

ETAGS_ARGS = --c++ --members *.cc *.h

# Default: -I. -I$(srcdir) -I$(top_builddir).  Add as needed.
# The order is important: build directories should come first.
INCLUDES = -I.. -I../.. -I../../..\
	   -I$(srcdir)/..\
	   -I$(srcdir)/../..\
	   -I$(srcdir)/../../..\
	   @INCLUDES@

uninstall-local:
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/heuristics/values"
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/heuristics"
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/"
	-rmdir "$(prefix)/include/csp-@VERSION@/"
	-rmdir "$(prefix)/include"
