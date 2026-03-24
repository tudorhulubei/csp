# $Id: Makefile.am,v 1.41 2006/09/25 23:06:45 tudor Exp $

@SMP_MAKE@

EXTRA_DIST =\
	LSM LSM.in BUGS configure.ac.in package.conf autogen.sh\
	smp.mk CPUs.sh .cvsignore autoheader-fix.sh\
	patch-missing.sh Makefile.cvs\
	csp.kdevelop\
	csp.sln\
	csp.vcproj\
	csp_spheres.vcproj\
	csp_global_constraints.vcproj\
	csp_queens.vcproj\
	csp_puzzle.vcproj\
	csp_quasi_group.vcproj\
	csp_random.vcproj\
	csp_rlfap.vcproj\
	csp_pdf.vcproj\
	csp_cdf.vcproj\
	csp_average.vcproj\
	csp_count.vcproj\
	csp_time_converter.vcproj\
	csp_hill_estimator.vcproj\
	csp_least_squares_fitting.vcproj\
	csp_median.vcproj\
	csp_merge.vcproj\
	csp_split.vcproj\
	csp_bezier.vcproj\
	csp_heatmap.vcproj\
	csp_sum.vcproj\
	csp_arrangements.vcproj\
	csp_compilation_test.vcproj

SUBDIRS = src doc examples

MAINTAINERCLEANFILES =\
	aclocal.m4 config.guess config.sub\
	mkinstalldirs missing install-sh\
	Makefile.in depcomp libtool ltmain.sh\
	config.cache stamp-h.in stamp-h autom4te.cache/*\
	configure.ac csp_config.h.in csp_config.h\
	csp_config_top.h csp_config_bottom.h

# We don't really want the @PACKAGE@_* stuff in the distribution,
# but we need a way to generate them in Windows.
library_includedir = $(includedir)/@PACKAGE@-@VERSION@/@PACKAGE@
library_include_HEADERS =\
	@PACKAGE@_config.h\
	@PACKAGE@_config_top.h\
	@PACKAGE@_config_bottom.h

# Include the templates subdirectory in the distribution.  Remove the TODO.
# Don't include the CVS directories.
dist-hook:
	cp -r $(srcdir)/templates $(distdir);
	rm -rf `find $(distdir)/templates -name CVS -print`;
	rm -f $(distdir)/TODO;


uninstall-local:
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/"
	-rmdir "$(prefix)/include/csp-@VERSION@/"
	-rmdir "$(prefix)/include"

pch:
	cd src && make $@;
	cd examples && make $@;

info:
	cd doc && make $@;

dvi:
	cd doc && make $@;

ps:
	cd doc && make $@;

pdf:
	cd doc && make $@;

doc:
	cd doc && make $@;

html:
	cd doc && make $@;

latex:
	cd doc && make $@;

tests:
	cd examples && make tests;

.PHONY: pch info dvi ps pdf doc tests
