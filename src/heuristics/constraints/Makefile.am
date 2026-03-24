# $Id: Makefile.am,v 1.5 2006/04/25 03:32:21 tudor Exp $

@SMP_MAKE@

EXTRA_DIST = .cvsignore

DEFS += -DCSP_INTERNALS

noinst_LTLIBRARIES = libheuristics-constraints.la

library_includedir = $(includedir)/@PACKAGE@-@VERSION@/@PACKAGE@/heuristics/constraints
library_include_HEADERS =\
	Lexical.h\
	Random.h

libheuristics_constraints_la_SOURCES =\
	Lexical.cc\
	Random.cc

ETAGS_ARGS = --c++ --members *.cc *.h

# Default: -I. -I$(srcdir) -I$(top_builddir).  Add as needed.
# The order is important: build directories should come first.
INCLUDES = -I.. -I../.. -I../../..\
	   -I$(srcdir)/..\
	   -I$(srcdir)/../..\
	   -I$(srcdir)/../../..\
	   @INCLUDES@

uninstall-local:
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/heuristics/constraints"
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/heuristics"
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/"
	-rmdir "$(prefix)/include/csp-@VERSION@/"
	-rmdir "$(prefix)/include"
