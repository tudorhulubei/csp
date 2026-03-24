# $Id: Makefile.am,v 1.12 2006/08/15 12:55:14 tudor Exp $

@SMP_MAKE@

EXTRA_DIST = .cvsignore

DEFS += -DCSP_INTERNALS

noinst_LTLIBRARIES = libvalues.la

library_includedir = $(includedir)/@PACKAGE@-@VERSION@/@PACKAGE@/values
library_include_HEADERS =\
	Int.h\
	Long.h\
	Float.h\
	Double.h\
	String.h

libvalues_la_SOURCES = Dummy.cc

ETAGS_ARGS = --c++ --members *.cc *.h

# Default: -I. -I$(srcdir) -I$(top_builddir).  Add as needed.
# The order is important: build directories should come first.
INCLUDES = -I.. -I../..\
	   -I$(srcdir)/..\
	   -I$(srcdir)/../..\
	   @INCLUDES@

uninstall-local:
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/values"
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/"
	-rmdir "$(prefix)/include/csp-@VERSION@/"
	-rmdir "$(prefix)/include"
