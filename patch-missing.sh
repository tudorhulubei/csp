#! /bin/sh

# Hack to make sure that whenever autoheader is executed we patch
# "csp_config.h.in" properly.

echo "Patching \`missing'...";

if grep autoheader-fix missing >/dev/null 2>&1; then
    # Already patched.
    exit 0;
fi

# Check the code around the point where we need to insert our code.
# We want to make sure we're modifying a version of `missing' that
# is at least similar to the one we tested this code with...
if ! egrep 'run=$' missing >/dev/null 2>&1; then
    echo "${0}: Can't patch \`missing'" 1>&2;
    exit 1;
fi

# More checks.
instances=`egrep 'run=$' missing | wc -l`;
if [ ${instances} -ne 1 ]; then
    echo "${0}: Can't patch \`missing'" 1>&2;
    exit 2;
fi

# Find out the line number where we need to insert our code.
line=`egrep -n 'run=$' missing | cut -d: -f1`;

# Even more checks.  The next line should contain "shift".
next_line=`expr ${line} + 1`;
if ! head -n ${next_line} missing | tail -n 1 |\
       egrep "shift$" >/dev/null 2>&1; then
    echo "${0}: Can't patch \`missing'" 1>&2;
    exit 3;
fi

# And the next should contain '"$@" && exit 0'.
replaced_line=`expr ${line} + 2`;
if ! head -n ${replaced_line} missing | tail -n 1 |\
       egrep '"\$@" && exit 0$' >/dev/null 2>&1; then
    echo "${0}: Can't patch \`missing'" 1>&2;
    exit 4;
fi

# Create the new `missing' file.
head -n ${next_line} missing > missing.new
total_lines=`wc -l missing | sed 's/missing//g' | sed 's/ //g'`;
diff_lines=`expr ${total_lines} - ${replaced_line}`;
echo '  "$@"' >> missing.new;
echo '  if test $? -eq 0; then' >> missing.new;
echo -n '    if echo "$1" | grep autoheader >/dev/null 2>&1; ' >> missing.new;
echo 'then ./autoheader-fix.sh; fi' >> missing.new
echo '    exit 0' >> missing.new;
echo '  fi' >> missing.new;
tail -n ${diff_lines} missing >> missing.new;
chmod 755 missing.new;
mv missing.new missing;

exit 0;
