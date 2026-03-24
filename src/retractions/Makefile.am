# $Id: Makefile.am,v 1.3 2006/04/25 03:32:21 tudor Exp $

@SMP_MAKE@

EXTRA_DIST = .cvsignore

DEFS += -DCSP_INTERNALS

noinst_LTLIBRARIES = libretractions.la

library_includedir = $(includedir)/@PACKAGE@-@VERSION@/@PACKAGE@/retractions
library_include_HEADERS =\
	CBJ.h\
	Chronological.h

libretractions_la_SOURCES =\
	CBJ.cc\
        Chronological.cc

ETAGS_ARGS = --c++ --members *.cc *.h

# Default: -I. -I$(srcdir) -I$(top_builddir).  Add as needed.
# The order is important: build directories should come first.
INCLUDES = -I.. -I../..\
	   -I$(srcdir)/..\
	   -I$(srcdir)/../..\
	   @INCLUDES@

uninstall-local:
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/retractions"
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/"
	-rmdir "$(prefix)/include/csp-@VERSION@/"
	-rmdir "$(prefix)/include"
