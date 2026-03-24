dnl configure.ac.in -- Autoconf input file.

dnl Copyright (C) 2003-2009 Tudor Hulubei <tudor@hulubei.net>.
dnl
dnl This program is free software; you can redistribute it and/or modify
dnl it under the terms of the GNU Lesser General Public License as
dnl published by the Free Software Foundation; either version 2, or (at
dnl your option) any later version.
dnl
dnl This program is distributed in the hope that it will be useful,
dnl but WITHOUT ANY WARRANTY; without even the implied warranty of
dnl MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
dnl GNU General Public License for more details.
dnl
dnl You should have received a copy of the GNU Lesser General Public
dnl License along with this program; if not, write to the Free Software
dnl Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.


dnl Initialize the autoconf stuff.
AC_REVISION($Revision: 1.69 $)
AC_INIT(CSP Library, 1.0.1, tudor@hulubei.net, csp)
AC_CONFIG_SRCDIR(csp.spec.in)

PRODUCT="CSP Library";
PRODUCT_URL="http://hulubei.net/tudor/csp";
AUTHOR_NAME="Tudor Hulubei";
AUTHOR_EMAIL="tudor@hulubei.net";
AUTHOR_URL="http://hulubei.net/tudor";
YEARS="1997-1999, 2003-2006";
PACKAGE="csp";
PACKAGE_CAPS="CSP";
MAJOR_VERSION="1.0";
MINOR_VERSION="1";
VERSION="1.0.1";
VERSION_WIN32="1,0,1";

AH_TOP(
    [
/*
 * Copyright (C) 1997-1999, 2003-2006 Tudor Hulubei <tudor@hulubei.net>.
 * $Id: configure.ac.in,v 1.69 2009/05/06 05:33:51 tudor Exp $
 */

#ifndef _CSP_csp_config_H
#define _CSP_csp_config_H


#include "csp_config_top.h"
    ])

AH_BOTTOM(
    [
#include "csp_config_bottom.h"


#ifdef _AIX
#include <pthreads.h>
#endif

#include <sys/types.h>

/* Define to activate GNU extensions.  */
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

/* Define to get MT-safe behavior on many Unices.  */
#ifndef _REENTRANT
#define _REENTRANT
#endif

/* Define to get MT_SAFE behavior on AIX.  */
#ifndef _THREAD_SAFE
#define _THREAD_SAFE
#endif

/* Define to get 64bit I/O support.  */
#ifndef _LARGEFILE64_SOURCE
#define _LARGEFILE64_SOURCE
#endif


#ifdef _MSC_VER
/* Disable a Microsoft Visual C++ warning about debug symbols greater
   than 255 characters being truncated.  */
#pragma warning(disable: 4503)
#pragma warning(disable: 4786)

/* Disable some Microsoft Visual C++ warning about using templates in DLLs.  */
#pragma warning(disable: 4251)
#pragma warning(disable: 4275)
#endif /* _MSC_VER */


#ifdef _WIN32

#ifndef longlong
#define longlong __int64
#endif /* longlong */

#ifndef ulonglong
#define ulonglong unsigned __int64
#endif /* ulonglong */

#ifndef LLN
#define LLN(x) x##I64
#endif

#ifndef ULLN
#define ULLN(x) x##UI64
#endif

#else /* !_WIN32 */

#ifndef longlong
#define longlong long long
#endif /* longlong */

#ifndef ulonglong
#define ulonglong unsigned long long
#endif /* ulonglong */

#ifndef LLN
#define LLN(x) x##LL
#endif

#ifndef ULLN
#define ULLN(x) x##ULL
#endif

#endif /* !_WIN32 */


#define LONGLONG_MAX LLN(9223372036854775807)
#define LONGLONG_MIN (-LONGLONG_MAX - 1)
#define ULONGLONG_MAX ULLN(18446744073709551615)
#define ULONGLONG_MIN ULLN(0)

#ifndef SIZE_T_MAX
#define SIZE_T_MAX (static_cast<size_t>(-1))
#endif /* !SIZE_T_MAX */

/*
 * These are some preprocessor symbols that can be used to
 * differentiate among various systems and compilers:
 *
 *   Apple Mac OS X: __APPLE__
 *   Linux: linux
 *   Sun Solaris: sun
 *   HP-UX: hpux
 *   AIX: _AIX
 *   Microsoft Windows: _WIN32
 *   Cygwin: __CYGWIN__
 *   GNU C Compiler: __GNUC__
 *   GNU C++ Compiler: __GNUG__
 *   Intel C Compiler: __ICC
 *   Microsoft Visual C++: _MSC_VER
 */

/* GNU C++ defines STL extensions in the __gnu_cxx namespace, whereas
   Microsoft Visual C++ defines them in the stdext namespace.  No biggie.  */
#ifdef _WIN32
#define stlext stdext
#else
#define stlext __gnu_cxx
#endif /* !_WIN32 */


/*
 * If this package is a library that exports functions, this code will
 * cause them to apear to the outside world as being imported from a
 * DLL, while the code inside this module will see them as exported.
 * The CSP_INTERNALS symbol shouldn't be defined in any
 * other module.
 */
#ifdef _WIN32
/* Under Windows no symbols are exported unless explicitly requested.  */
#ifdef CSP_INTERNALS
#define CSP_API __declspec(dllexport)
#define CSP_API_TEMPLATE
#else  /* !CSP_INTERNALS */
#define CSP_API __declspec(dllimport)
#define CSP_API_TEMPLATE extern
#endif /* !CSP_INTERNALS */
#else  /* !_WIN32 */
/* Unix exports all symbols by default.  */
#define CSP_API
#define CSP_API_TEMPLATE
#endif /* !_WIN32 */

/* Define if the GNU CGI library (CGICC) is installed.  */
#undef HAVE_CGI

/* Define if the MPI library is installed.  */
#undef HAVE_MPI

#endif /* _CSP_csp_config_H */

/* Local Variables: */
/* mode: C++ */
/* End: */])


AM_CONFIG_HEADER([csp_config.h])
AC_CANONICAL_HOST
AC_PROG_INSTALL

dnl Continue with the autoconf configuration.
minor=`echo "$VERSION" | cut -d. -f2`; beta=`expr $minor % 2`;
if test $beta -eq 1; then BETA="beta-"; fi;
dnl The following options to AM_INIT_AUTOMAKE allow long file names in tar.
AM_INIT_AUTOMAKE([1.9 tar-ustar])
AC_PROG_MAKE_SET
AM_SANITY_CHECK
AC_PREREQ(2.54)
AC_LANG_CPLUSPLUS
AC_PROG_CC
AC_PROG_CXX

YACC="bison -y -d";
AC_REQUIRE_CPP
AC_LIBTOOL_DLOPEN
AC_ENABLE_SHARED
AC_PROG_LIBTOOL

HOST=$host;

dnl Get the operating system and architecture.
OS="`uname -s`";
ARCH="`uname -m`";

dnl Check that we're using a version of GCC newer than 3.2.
AC_MSG_CHECKING([for GNU C++ >= 3.2])
CXXVERSION=`${CXX} -dumpversion`;
CXXVERSION_MAJOR=`echo ${CXXVERSION} | sed 's/^.*-//g' | cut -d. -f1`;
CXXVERSION_MINOR=`echo ${CXXVERSION} | sed 's/^.*-//g' | cut -d. -f2`;
if test ${CXXVERSION_MAJOR} -ge 3 -a ${CXXVERSION_MINOR} -ge 2 -o\
        ${CXXVERSION_MAJOR} -ge 4; then
    AC_MSG_RESULT([yes])
else
    AC_MSG_RESULT([no])
    AC_MSG_ERROR([GNU C++ 3.2 or newer is required])
    LIBSTDCPP="-lstdc++";
fi;

dnl Read the configure command line arguments.
AC_ARG_ENABLE(optimizations,
        [  --enable-optimizations  enable compile time optimizations],
        OPTIMIZATIONS="$enableval",)

AC_ARG_ENABLE(profiling,
        [  --enable-profiling      enable code profiling],
        PROFILING="$enableval",)

AC_ARG_ENABLE(debugging,
        [  --enable-debugging      enable debugging support in the library],
        DEBUGGING="$enableval",)

dnl Respect the number of CPUs specified by the user.
AC_MSG_CHECKING([for total number of CPUs (MOSIX or SMP)])
NCPUS=`$srcdir/CPUs.sh 2>/dev/null`;
CPUS="\$(shell if test \$\$CPUS; then echo \$\$CPUS; else echo $NCPUS; fi)";
AC_MSG_RESULT([$NCPUS])

dnl Detect gcc's prefix and include the corresponding "include" directory.
CXXEXE=`echo "hash -r; type -path ${CXX}" | /bin/bash --noprofile --norc --posix`
CXXBINDIR=`dirname ${CXXEXE}`
CXXPREFIX=`dirname ${CXXBINDIR}`
INCLUDES="${INCLUDES} -I${CXXPREFIX}/include"
LDFLAGS="${LDFLAGS} -L${CXXPREFIX}/lib"
if test "${OS}" = "Darwin"; then
    # Default stack size on Mac OS X is 8Mb.  Maximum is 64Mb, i.e. 0x4000000.
    STACK_FLAGS="-Xlinker -stack_size -Xlinker 4000000";
fi;

AC_ARG_ENABLE(
    standalone,
    [  --enable-standalone     build standalone binaries],
    if test x"${enableval}" = x"yes"; then STANDALONE="-all-static"; fi,
    STANDALONE="")

AC_ARG_ENABLE(
     spheres,
     [  --enable-spheres    Compile Spheres],
     [case "${enableval}" in
       yes) spheres=true;;
       no)  spheres=false;;
       *) AC_MSG_ERROR(bad value ${enableval} for --enable-spheres);;
      esac],[spheres=false])
     AM_CONDITIONAL(SPHERES, test x$spheres = xtrue)


dnl Increase the warnings level if using GNU C.
dnl We don't pass -ansi here, since it disables 64bit I/O.
dnl Most of the flags we turn on for C don't make sense for C++.
if test "${CC}" = "gcc"; then
    CFLAGS="";
    CFLAGS="${CFLAGS} -W -Wall -Wtraditional -Waggregate-return";
    CFLAGS="${CFLAGS} -Wbad-function-cast -fstrict-aliasing";
    CFLAGS="${CFLAGS} -Winline -Wpointer-arith -Wcast-qual";
fi;

if test x"${CXX}" = x"c++" -o x"${CXX}" = x"g++"; then
    CXXFLAGS="-Wno-deprecated";
    CXXFLAGS="${CXXFLAGS} -ftemplate-depth-23 -fstrict-aliasing";
    CXXFLAGS="${CXXFLAGS} -W -Wall -Wwrite-strings -Wcast-qual";
    CXXFLAGS="${CXXFLAGS} -Woverloaded-virtual -Wpointer-arith";
    if test `echo ${CXXVERSION} | sed 's/^.*-//g' | cut -d. -f2` -ge 4; then
        CXXFLAGS="${CXXFLAGS} -Winvalid-pch";
    fi;
fi;

dnl Solaris needs this for crypt().
if test x"${OS}" = x"SunOS"; then
    CXXFLAGS="${CXXFLAGS} -D__EXTENSIONS__";
else
    if test x"${OS}" != x"Darwin"; then
        LIBS="$LIBS -lutil";
    fi;
fi;

dnl if test x"${OS}" = x"Darwin"; then
dnl     LIBS="$LIBS -liconv";
dnl fi;

dnl If no flags are given, turn optimization on.
if test x"${DEBUGGING}" = x"" -a x"${OPTIMIZATIONS}" = x""; then
    OPTIMIZATIONS="yes";
fi;

if test x"${DEBUGGING}" = x"yes"; then
    CFLAGS="${CFLAGS} -g3";
    CXXFLAGS="${CXXFLAGS} -g3";
else
    CFLAGS="${CFLAGS} -g0";
    CXXFLAGS="${CXXFLAGS} -g0";

    # If optimizations are turned on, -DNDEBUG will be added anyway.
    if test x"${OPTIMIZATIONS}" != x"yes"; then
        CFLAGS="${CFLAGS} -DNDEBUG";
        CXXFLAGS="${CXXFLAGS} -DNDEBUG";
    fi;
fi;

if test x"${OPTIMIZATIONS}" = x"yes"; then
    dnl GNU C/C++ optimization flags.
    if test x"${CXX}" = x"c++" -o x"${CXX}" = x"g++"; then
        if test x"${OS}" = x"AIX"; then
            OFLAGS="-O1";
        else
            OFLAGS="-O3 -funroll-loops -fforce-addr";
        fi;
    fi;

    CFLAGS="${CFLAGS} -DNDEBUG ${OFLAGS}"
    CXXFLAGS="${CXXFLAGS} -DNDEBUG ${OFLAGS}"
fi;

if test x"${PROFILING}" = x"yes"; then
    CFLAGS="${CFLAGS} -pg";
    CXXFLAGS="${CXXFLAGS} -pg";
fi;

dnl Checking for C header files.
AC_HEADER_STDC
AC_CHECK_HEADERS(\
    unistd.h\
    stdlib.h\
    stdexcept\
    climits\
    cfloat\
    cmath\
    cstddef\
    ext/hash_set\
    ext/hash_map\
    ext/functional)

dnl Switch to testing in C mode.
AC_LANG_C

dnl Figure out the endianess.
AC_C_BIGENDIAN

dnl Checks for library functions.
AC_CHECK_FUNCS(gettimeofday strtod strtoul getcwd strcasecmp strncasecmp)

dnl Check for gethostbyname()
dnl AC_CHECK_LIB(nsl, gethostbyname)

dnl Checks for typedefs, structures, and compiler characteristics.
AC_TYPE_SIGNAL
AC_TYPE_PID_T
AC_TYPE_SIZE_T
AC_CHECK_HEADERS(sys/time.h)
AC_HEADER_TIME

dnl Switch back to testing in C++ mode.
AC_LANG_CPLUSPLUS


dnl Check for GMP and its C++ wrapper.
AC_MSG_CHECKING(for -lgmpxx)
OLDLIBS="${LIBS}";
dnl This is disabled for now, since the code using GMP is disabled by
dnl default.  We have to find a better solution, i.e. detect if we're
dnl actually gonna use GMP and link it in only if that's the case.
dnl Even better, make it optional, with --with-gmp or something.
dnl LIBS="${LIBS} -lgmpxx -lgmp";
AC_TRY_LINK([#include <gmpxx.h>],
            [mpf_class f(1.5, 512);],
            csp_cv_have_gmpxx=yes,
            csp_cv_have_gmpxx=no)
if test x"${csp_cv_have_gmpxx}" = x"yes"; then
    AC_MSG_RESULT(yes)
    AC_DEFINE(HAVE_LIBGMP, [], [Defined if the GMP library is to be linked in])
    AC_DEFINE(HAVE_LIBGMPXX, [], [Defined if the GMP C++ library is to be linked in])
else
    AC_MSG_RESULT(no)
    LIBS="${OLDLIBS}";
fi;


MAINTAINERCLEANFILES="\
    Makefile.in";
DISTCLEANFILES="\
    *.stamp NewMakefile.am *.generated *.o.lock *.sch.back *~\
    autom4te.cache/*";
CLEANFILES="\
    core tutu gogu *.out sta[[0-9]]* *.rpo t tt *.ocx *.lock\
    *.log *.dvi *.aux *.bbl *.blg *.toc *.tp *.vr *.pg *.log\
    *.ky *.fn *.cp code/* *.stamp NewMakefile.am *.o.lock\
    *.sch.back *.h.gch *~";

dnl Only touch these if we need to alter the default library or header
dnl installation directories.
dnl libdir=${libdir}/$MAJOR_VERSION;
dnl includedir=${includedir}/$MAJOR_VERSION;

SRCDIR="$srcdir";
SHELL="/bin/bash";

dnl Make final variable substitutions.
AC_SUBST(HOST)
AC_SUBST(CPUS)
AC_SUBST(SET_MAKE)
AC_SUBST(SRCDIR)

AC_SUBST(INSTALL)
AC_SUBST(INSTALL_PROGRAM)
AC_SUBST(INSTALL_DATA)

AC_SUBST(PRODUCT)
AC_SUBST(PRODUCT_URL)
dnl AC_SUBST(PACKAGE) dnl PACKAGE is automatically substituted.
AC_SUBST(PACKAGE_CAPS)
AC_SUBST(AUTHOR_NAME)
AC_SUBST(AUTHOR_EMAIL)
AC_SUBST(AUTHOR_URL)
AC_SUBST(YEARS)
AC_SUBST(MAJOR_VERSION)
AC_SUBST(MINOR_VERSION)
dnl AC_SUBST(VERSION) dnl VERSION is automatically substituted.
AC_SUBST(VERSION_WIN32)
AC_SUBST(BETA)

AC_SUBST(OS)
AC_SUBST(ARCH)

AC_SUBST(LIBSTDCPP)

AC_SUBST(CXXFLAGS)
AC_SUBST(CFLAGS)
AC_SUBST(CXXCPP)
AC_SUBST(CPP)
AC_SUBST(DEFS)
AC_SUBST(LIBS)
AC_SUBST(LDFLAGS)
AC_SUBST(STANDALONE)
AC_SUBST(INCLUDES)
AC_SUBST(STACK_FLAGS)

AC_SUBST(MAINTAINERCLEANFILES)
AC_SUBST(DISTCLEANFILES)
AC_SUBST(CLEANFILES)

AC_SUBST(EXTRA_BINS)
AC_SUBST(MPILIB)
AC_SUBST(CGILIB)

EXTRA_FILES="smp.mk"
AC_SUBST(EXTRA_FILES)

AC_SUBST_FILE(SMP_MAKE)
SMP_MAKE="$srcdir/smp.mk"

dnl Generate csp_package.h based on info gathered from package.conf.
mkdir "src" 2>/dev/null;
PACKAGE_H='src/csp_package.h';
TP1='    inline const wchar_t* ';
TP2='() { return L"';
TP3='"; }';

echo '/* csp_package.h -- CSP Library information functions.  */'\
     > ${PACKAGE_H};
echo >> ${PACKAGE_H};
echo '/*' >> ${PACKAGE_H};
echo ' * Copyright (C) '"${YEARS}"' '"${AUTHOR_NAME}"'.' >> ${PACKAGE_H};
echo ' * Covered by the GNU Lesser General Public License' >> ${PACKAGE_H};
echo ' */' >> ${PACKAGE_H};
echo >> ${PACKAGE_H};
echo >> ${PACKAGE_H};
echo '#ifndef _CSP_csp_package_H' >> ${PACKAGE_H};
echo '#define _CSP_csp_package_H' >> ${PACKAGE_H};
echo >> ${PACKAGE_H};
echo >> ${PACKAGE_H};
echo 'namespace csp {' >> ${PACKAGE_H};
echo "${TP1}Product${TP2}${PRODUCT}${TP3}" >> ${PACKAGE_H};
echo "${TP1}ProductURL${TP2}${PRODUCT_URL}${TP3}" >> ${PACKAGE_H};
echo "${TP1}AuthorName${TP2}${AUTHOR_NAME}${TP3}" >> ${PACKAGE_H};
echo "${TP1}AuthorEmail${TP2}${AUTHOR_EMAIL}${TP3}" >> ${PACKAGE_H};
echo "${TP1}AuthorURL${TP2}${AUTHOR_URL}${TP3}" >> ${PACKAGE_H};
echo "${TP1}Package${TP2}${PACKAGE}${TP3}" >> ${PACKAGE_H};
echo "${TP1}Version${TP2}${VERSION}${TP3}" >> ${PACKAGE_H};
echo "${TP1}VersionWIN32${TP2}${VERSION_WIN32}${TP3}" >> ${PACKAGE_H};
echo "${TP1}MajorVersion${TP2}${MAJOR_VERSION}${TP3}" >> ${PACKAGE_H};
echo "${TP1}MinorVersion${TP2}${MINOR_VERSION}${TP3}" >> ${PACKAGE_H};
echo '} /* namespace csp */' >> ${PACKAGE_H};
echo >> ${PACKAGE_H};
echo >> ${PACKAGE_H};
echo '#endif /* _CSP_csp_package_H */' >> ${PACKAGE_H};
echo >> ${PACKAGE_H};
echo >> ${PACKAGE_H};
echo '/* Local Variables: */' >> ${PACKAGE_H};
echo '/* mode: C++ */' >> ${PACKAGE_H};
echo '/* End: */' >> ${PACKAGE_H};

dnl Create all the necessary directories.
BUILDDIR=`pwd`;
cd "${SRCDIR}";
rm -rf "${BETA}${PACKAGE}-${VERSION}"
find . -name '*.in' -o -name '.*.in' |\
(while read d; do ./mkinstalldirs "${BUILDDIR}"/`dirname "$d"` >/dev/null 2>&1; done)
cd "${BUILDDIR}";

dnl Generate the .in files.
AC_OUTPUT(LSM Makefile csp.spec csp_config_bottom.h csp_config_top.h doc/Makefile examples/Makefile src/Makefile src/branchings/Makefile src/caches/Makefile src/constraints/Makefile src/filters/Makefile src/heuristics/Makefile src/heuristics/constraints/Makefile src/heuristics/values/Makefile src/heuristics/variables/Makefile src/kernel/Makefile src/retractions/Makefile src/values/Makefile src/variables/Makefile)

dnl Replace the HAVE_* symbols with CSP_HAVE_* so that we can install
dnl the ${PACKAGE}_config.h header without fear of confusing other
dnl packages including it.  This is a nasty hack that could easily
dnl break in newer versions of autoconf/automake/autoheader. --Tudor
AC_MSG_NOTICE([Personalizing config.status])
cat config.status |\
    sed 's/HAVE_/'${PACKAGE_CAPS}'_HAVE_/g'\
        > config.status.new &&\
mv config.status.new config.status;
chmod +x config.status;
AC_MSG_NOTICE([Re-generating ${PACKAGE}_config.h])
rm -f ${PACKAGE}_config.h;
./config.status ${PACKAGE}_config.h;
if ! grep ${PACKAGE_CAPS}_HAVE_ ${PACKAGE}_config.h >/dev/null; then
    AC_MSG_NOTICE([Failed to properly re-generate ${PACKAGE}_config.h])
    exit 13;
fi;
exit 0;

dnl Local Variables:
dnl mode: autoconf
dnl End:
