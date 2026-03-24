#! /bin/sh

# Patch ${PACKAGE}_config.h.in to use symbols prefixed with the name
# of the program/library to avoid confusion when installed globally.
# It's too sad that autoheader doesn't do that automatically.

echo "Reading in 'package.conf'...";
if [ -f package.conf ]; then
    . package.conf;
else
    echo "$0: Can't find \`package.conf'; aborting" 1>&2;
    exit 13;
fi

echo "Checking 'package.conf'...";
if test -z "${PACKAGE}"; then
    echo "$0: 'package.conf' doesn't define PACKAGE; aborting" 1>&2;
    exit 13;
fi

PACKAGE_CAPS=`echo "${PACKAGE}" | awk '{ print toupper($0); }'`;

# Replace the HAVE_* symbols with CSP_HAVE_* so that we can install
# the ${PACKAGE}_config.h header without fear of confusing other
# packages including it.  This is a nasty hack that could easily
# break in newer versions of autoconf/automake/autoheader.
# See the end of configure.ac.in for the rest of this hack.
echo "Personalizing ${PACKAGE}_config.h.in...";
if grep ${PACKAGE_CAPS}_HAVE ${PACKAGE}_config.h.in >/dev/null 2>&1; then
    # Already patched.
    exit 0;
fi
sed 's/HAVE_/'${PACKAGE_CAPS}'_HAVE_/g' ${PACKAGE}_config.h.in\
        > ${PACKAGE}_config.h.in.new &&\
mv ${PACKAGE}_config.h.in.new ${PACKAGE}_config.h.in;
rm -f ${PACKAGE}_config.h.in~
exit 0;
