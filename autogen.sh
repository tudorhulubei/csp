#! /bin/sh

# Prepare a freshly checked out copy of the CVS tree for compilation.

# Copyright (C) 1998-2003 Tudor Hulubei <tudor@hulubei.net>.
#
# This program is free software; you can redistribute it and/or modify
# it under the terms of the GNU Lesser General Public License as
# published by the Free Software Foundation; either version 2, or (at
# your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU Lesser General Public
# License along with this program; if not, write to the Free Software
# Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.

# $Id: autogen.sh,v 1.11 2006/09/24 18:32:56 tudor Exp $


# Check the operating system type.
echo "Checking operating system type...";
uname -s | grep -i cygwin >/dev/null;
if [ $? -ne 0 ]; then OS=Unix; else OS=Windows; fi
echo "Operating system type is ${OS}.";

if [ x"${OS}" = x"Unix" ]; then
    CONFIGURE_AC=configure.ac;
else
    # Not really used, for now.
    CONFIGURE_AC=configure-windows.ac;
fi

# Read in package.conf.  Some configuration settings are stored there.
echo "Reading in 'package.conf'...";
if [ -f package.conf ]; then
    . package.conf;
else
    echo "${0}: Can't find \`package.conf'; aborting" 1>&2;
    exit 13;
fi

echo "Checking 'package.conf'...";
if test -z "${PRODUCT}"; then
    echo "${0}: 'package.conf' doesn't define PRODUCT; aborting" 1>&2;
    exit 13;
fi
if test -z "${PRODUCT_URL}"; then
    echo "${0}: 'package.conf' doesn't define PRODUCT_URL; aborting" 1>&2;
    exit 13;
fi
if test -z "${AUTHOR_NAME}"; then
    echo "${0}: 'package.conf' doesn't define AUTHOR_NAME; aborting" 1>&2;
    exit 13;
fi
if test -z "${AUTHOR_EMAIL}"; then
    echo "${0}: 'package.conf' doesn't define AUTHOR_EMAIL; aborting" 1>&2;
    exit 13;
fi
if test -z "${AUTHOR_URL}"; then
    echo "${0}: 'package.conf' doesn't define AUTHOR_URL; aborting" 1>&2;
    exit 13;
fi
if test -z "${YEARS}"; then
    echo "${0}: 'package.conf' doesn't define YEARS; aborting" 1>&2;
    exit 13;
fi
if test -z "${PACKAGE}"; then
    echo "${0}: 'package.conf' doesn't define PACKAGE; aborting" 1>&2;
    exit 13;
fi
if test -z "${MAJOR_VERSION}"; then
    echo "${0}: 'package.conf' doesn't define MAJOR_VERSION; aborting" 1>&2;
    exit 13;
fi
if test -z "${MINOR_VERSION}"; then
    echo "${0}: 'package.conf' doesn't define MINOR_VERSION; aborting" 1>&2;
    exit 13;
fi

# The name and version of this package.
PACKAGE_CAPS=`echo "${PACKAGE}" | awk '{ print toupper($0); }'`;
VERSION="${MAJOR_VERSION}.${MINOR_VERSION}";
# Same as VERSION, but with the dots replaced by commas,
# for Windows version properties.
VERSION_WIN32=`echo "${VERSION}" | sed 's/\./,/g'`;

# Cygwin's `sed' puts '\r\n' at the end of each line.
# This Perl script removes the '\r'.
RMCR='$f = join("", <STDIN>); $f =~ s/\r//g; binmode STDOUT; print $f;';

# Accumulate a list of '*.in' files in the package.  Stay out of trouble
# by taking out of the list configure.ac, config.h.in, stamp-h.in, etc.
echo "Locating '*.in' files...";
DOT_IN_FILES=`find . -name '*.in' -o -name '.*.in' -o -name '*.am' |\
                  grep -v /configure\.ac |\
		  egrep -v /.*config\.h\.in |\
		  grep -v /Makefile\.in |\
		  grep -v stamp-h |\
		  sed 's/^\.\///g' |\
		  sed 's/\.in$//g' |\
		  sed 's/\.am$//g' |\
		  perl -e "${RMCR}" |\
		  xargs`;
DOT_IN_FILES="`echo ${DOT_IN_FILES} | sed 's/\//\\\\\//g'`";

# Detect if we have lex files in this package.
if ls "${PACKAGE}"/*.ll >/dev/null 2>&1; then
    AM_PROG_LEX="AM_PROG_LEX";
fi

# Remove all the files created by the maintainer through this script.
echo "Removing maintainer files...";
rm -f "aclocal.m4 config.guess config.sub mkinstalldirs missing install-sh";
rm -f "Makefile.am depcomp libtool ltmain.sh config.cache stamp-h.in stamp-h";
rm -f "configure.ac config.h.in config.h";
rm -rf "autom4te.cache";

# Based on what we read from package.conf, generate the configure
# template.  For now, these are just substitutions (limited to one
# line).
echo "Generating 'configure.ac'...";
# If config.status hangs, you may have '/'s or other undesirable
# characters in a substituted variable.  For now, we're only escaping '/'s.
ESCAPED_PRODUCT=`echo ${PRODUCT} | sed s/\\\//\\\\\\\\\\\//g`;
ESCAPED_PRODUCT_URL=`echo ${PRODUCT_URL} | sed s/\\\//\\\\\\\\\\\//g`;
ESCAPED_AUTHOR_URL=`echo ${AUTHOR_URL} | sed s/\\\//\\\\\\\\\\\//g`;
cat ${CONFIGURE_AC}.in |\
    sed "s/@PRODUCT@/${ESCAPED_PRODUCT}/g" |\
    sed "s/@PRODUCT_URL@/${ESCAPED_PRODUCT_URL}/g" |\
    sed "s/@AUTHOR_NAME@/${AUTHOR_NAME}/g" |\
    sed "s/@AUTHOR_EMAIL@/${AUTHOR_EMAIL}/g" |\
    sed "s/@AUTHOR_URL@/${ESCAPED_AUTHOR_URL}/g" |\
    sed "s/@YEARS@/${YEARS}/g" |\
    sed "s/@PACKAGE@/${PACKAGE}/g" |\
    sed "s/@PACKAGE_CAPS@/${PACKAGE_CAPS}/g" |\
    sed "s/@MAJOR_VERSION@/${MAJOR_VERSION}/g" |\
    sed "s/@MINOR_VERSION@/${MINOR_VERSION}/g" |\
    sed "s/@VERSION@/${VERSION}/g" |\
    sed "s/@VERSION_WIN32@/${VERSION_WIN32}/g" |\
    sed "s/@DOT_IN_FILES@/${DOT_IN_FILES}/g" |\
    sed "s/@AM_PROG_LEX@/${AM_PROG_LEX}/g" |\
    perl -e "${RMCR}"\
    > configure.ac;

# Prepare the package for building.
echo "Running aclocal...";
aclocal || exit 13;

echo "Running libtoolize...";
if [ x"${OS}" = x"Unix" ]; then
    libtoolize --automake --copy --force || exit 13;
else
    libtoolize --copy --force || exit 13;
fi

echo "Running autoheader...";
(autoheader && (test ! -f autoheader-fix.sh || ./autoheader-fix.sh)) || exit 13;

echo "Re-running aclocal...";
aclocal || exit 13;

# Make sure we get the latest version of all these files.
if [ x"${OS}" = x"Unix" ]; then
    echo "Running automake...";
    automake --add-missing --copy --foreign || exit 13;
    # Fix `missing' so that it runs `autoheader-fix.sh'.
    test ! -f patch-missing.sh || ./patch-missing.sh || exit 13;
fi

echo "Running autoconf...";
autoconf || exit 13;

echo "Done."
exit 0;
