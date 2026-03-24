# $Id: Makefile.am,v 1.6 2006/05/06 20:57:22 tudor Exp $

@SMP_MAKE@

EXTRA_DIST = .cvsignore

DEFS += -DCSP_INTERNALS

noinst_LTLIBRARIES = libbranchings.la

library_includedir = $(includedir)/@PACKAGE@-@VERSION@/@PACKAGE@/branchings
library_include_HEADERS =\
	KWay.h\
	LC.h\
        LCMC.h\
	Binary.h\
	NC.h\
	RefutationAnalysis.h\
	Test.h

libbranchings_la_SOURCES =\
	KWay.cc\
	LC.cc\
        LCMC.cc\
	Binary.cc\
	NC.cc\
	RefutationAnalysis.cc\
	Test.cc

ETAGS_ARGS = --c++ --members *.cc *.h

# Default: -I. -I$(srcdir) -I$(top_builddir).  Add as needed.
# The order is important: build directories should come first.
INCLUDES = -I.. -I../..\
	   -I$(srcdir)/..\
	   -I$(srcdir)/../..\
	   @INCLUDES@

uninstall-local:
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/branchings"
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/"
	-rmdir "$(prefix)/include/csp-@VERSION@/"
	-rmdir "$(prefix)/include"
