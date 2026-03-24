# $Id: Makefile.am,v 1.30 2006/04/25 03:32:20 tudor Exp $

@SMP_MAKE@

DEFS += -DCSP_INTERNALS

SUBDIRS = kernel filters branchings heuristics retractions\
	  values variables constraints caches

EXTRA_DIST =\
	csp.h\
	.cvsignore

ETAGS_ARGS = --c++ --members *.cc *.h

lib_LTLIBRARIES = libcsp-@VERSION@.la

# We don't really want the @PACKAGE@_* stuff in the distribution,
# but we need a way to generate them in Windows.
library_includedir = $(includedir)/@PACKAGE@-@VERSION@/@PACKAGE@
library_include_HEADERS =\
	csp.h\
        @PACKAGE@_package.h

libcsp_@VERSION@_la_SOURCES =

libcsp_@VERSION@_la_LDFLAGS = -release @VERSION@

libcsp_@VERSION@_la_LIBADD =\
	kernel/libkernel.la\
	filters/libfilters.la\
	branchings/libbranchings.la\
	heuristics/values/libheuristics-values.la\
	heuristics/variables/libheuristics-variables.la\
	heuristics/constraints/libheuristics-constraints.la\
	caches/libcaches.la\
	retractions/libretractions.la\
	variables/libvariables.la\
	constraints/libconstraints.la

libcsp_@VERSION@_la_DEPENDENCIES = $(libcsp_@VERSION@_la_LIBADD)

uninstall-local:
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/"
	-rmdir "$(prefix)/include/csp-@VERSION@/"
	-rmdir "$(prefix)/include"
	-rmdir "$(prefix)/lib"

distclean-local:
	rm -f @PACKAGE@_package.h

# Support for GCC 3.4 precompiled headers.
%.h.gch: %.h
	rm -f $@;
	$(CXX) -DCSP_INTERNALS $(CXXFLAGS) -I. -I.. $(INCLUDES) $< -o $@ ||\
		rm -f $@;

pch: csp.h.gch

.PHONY: pch
