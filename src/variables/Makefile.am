# $Id: Makefile.am,v 1.16 2006/09/23 23:57:35 tudor Exp $

@SMP_MAKE@

EXTRA_DIST = .cvsignore

DEFS += -DCSP_INTERNALS

noinst_LTLIBRARIES = libvariables.la

library_includedir = $(includedir)/@PACKAGE@-@VERSION@/@PACKAGE@/variables
library_include_HEADERS =\
	Int.h\
	Long.h\
	Float.h\
	Double.h\
	String.h

# Don't create any ".cc" files here that include <csp.h> - they will
# not work on case-insensitive file systems.  Specifically, the
# inclusion of <string> in csp.h will attempt to include the String.h
# file in this directory!  Same for <cfloat>.
libvariables_la_SOURCES = Dummy.cc

ETAGS_ARGS = --c++ --members *.cc *.h

# Default: -I. -I$(srcdir) -I$(top_builddir).  Add as needed.
# The order is important: build directories should come first.
INCLUDES = -I.. -I../..\
	   -I$(srcdir)/..\
	   -I$(srcdir)/../..\
	   @INCLUDES@

uninstall-local:
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/variables"
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/"
	-rmdir "$(prefix)/include/csp-@VERSION@/"
	-rmdir "$(prefix)/include"
