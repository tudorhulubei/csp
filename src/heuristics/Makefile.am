# $Id: Makefile.am,v 1.7 2006/04/25 03:32:21 tudor Exp $

@SMP_MAKE@

EXTRA_DIST = .cvsignore

DEFS += -DCSP_INTERNALS

SUBDIRS = constraints values variables

uninstall-local:
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/heuristics"
	-rmdir "$(prefix)/include/csp-@VERSION@/csp/"
	-rmdir "$(prefix)/include/csp-@VERSION@/"
	-rmdir "$(prefix)/include"
