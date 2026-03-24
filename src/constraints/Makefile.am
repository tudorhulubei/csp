# $Id: Makefile.am,v 1.13 2006/04/25 03:32:21 tudor Exp $

@SMP_MAKE@

EXTRA_DIST = .cvsignore

DEFS += -DCSP_INTERNALS

noinst_LTLIBRARIES = libconstraints.la

library_includedir = $(includedir)/@PACKAGE@-@VERSION@/@PACKAGE@/constraints
library_include_HEADERS =\
	AllDifferent.h\
	PermutationAllDifferent.h\
	Table.h\
	Tuple.h

libconstraints_la_SOURCES =\
	AllDifferent.cc\
	PermutationAllDifferent.cc\
	Table.cc\
	Tuple.cc

ETAGS_ARGS = --c++ --members *.cc *.h

# Default: -I. -I$(srcdir) -I$(top_builddir).  Add as needed.
# The order is important: build directories should come first.
INCLUDES = -I.. -I../..\
	   -I$(srcdir)/..\
	   -I$(srcdir)/../..\
	   @INCLUDES@

uninstall-local:
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/constraints"
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/"
	-rmdir "$(prefix)/include/csp-@VERSION@/"
	-rmdir "$(prefix)/include"
