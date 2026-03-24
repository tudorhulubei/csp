# $Id: Makefile.am,v 1.25 2006/04/25 03:32:21 tudor Exp $

@SMP_MAKE@

EXTRA_DIST = .cvsignore

DEFS += -DCSP_INTERNALS

noinst_LTLIBRARIES = libfilters.la

library_includedir = $(includedir)/@PACKAGE@-@VERSION@/@PACKAGE@/filters
library_include_HEADERS =\
	Dummy.h\
	AC1.h\
	AC3.h\
	AC3d.h\
	AC3x.h\
	AC8.h\
	AC2000.h\
	AC2001.h\
	BC.h\
	FP.h\
	Propagate.h

libfilters_la_SOURCES =\
	Dummy.cc\
	AC1.cc\
	AC3.cc\
	AC3d.cc\
	AC3x.cc\
	AC8.cc\
	AC2000.cc\
	AC2001.cc\
	BC.cc\
	FP.cc\
	Propagate.cc

ETAGS_ARGS = --c++ --members *.cc *.h

# Default: -I. -I$(srcdir) -I$(top_builddir).  Add as needed.
# The order is important: build directories should come first.
INCLUDES = -I.. -I../..\
	   -I$(srcdir)/..\
	   -I$(srcdir)/../..\
	   @INCLUDES@

uninstall-local:
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/filters"
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/"
	-rmdir "$(prefix)/include/csp-@VERSION@/"
	-rmdir "$(prefix)/include"
