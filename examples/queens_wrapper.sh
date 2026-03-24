#! /bin/bash

### $Id: queens_wrapper.sh,v 1.13 2004/04/18 19:18:10 tudor Exp $

###
### Copyright (C) 1998-1999 Tudor Hulubei <tudor@hulubei.net>.
###
### This program is free software; you can redistribute it and/or modify
### it under the terms of the GNU General Public License as published by
### the Free Software Foundation; either version 2, or (at your option)
### any later version.
###
### This program is distributed in the hope that it will be useful,
### but WITHOUT ANY WARRANTY; without even the implied warranty of
### MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
### GNU General Public License for more details.
###
### You should have received a copy of the GNU General Public License
### along with this program; if not, write to the Free Software
### Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
###

###
### This script will check that the `csp_queens' program returns the
### correct number of solutions and that there are no duplicates.  The
### `csp_queens' program should be available in the current directory.
###

program=$0;

ARGUMENTS="--statistics -s --verify $@";

# $1 - -v
# $2 - the number of variables.
# $3 - if `-a', then compute the number of expected solutions.
#      Otherwise the expected number of solutions is 1.

# Try with --predictable as well.
uname -a | grep Cygwin >/dev/null 2>&1;
if [ $? -eq 0 ]; then
    if [ -x Release/csp_queens/csp_queens.exe ]; then
        QUEENS_EXE="Release/csp_queens/csp_queens";
    elif [ -x Debug/csp_queens/csp_queens.exe ]; then
        QUEENS_EXE="Debug/csp_queens/csp_queens";
    else
        echo "$0: csp_queens executable not found";
        exit 13;
    fi
else
    # Limit the memory available to 512Mb.
    ulimit -v 524288;
    QUEENS_EXE="./csp_queens";
fi

if test $# -lt 1; then
    echo "$program: ** invalid command line: \`${QUEENS_EXE} $@'";
    exit 13;
fi

case "$2" in
    0) expected_solutions=0;;
    1) expected_solutions=1;;
    2) expected_solutions=0;;
    3) expected_solutions=0;;
    4) expected_solutions=1;;
    5) expected_solutions=1;;
    6) expected_solutions=1;;
    7) expected_solutions=1;;
    8) expected_solutions=1;;
    9) expected_solutions=1;;
    10) expected_solutions=1;;
    11) expected_solutions=1;;
    12) expected_solutions=1;;
    13) expected_solutions=1;;
    14) expected_solutions=1;;
    15) expected_solutions=1;;
esac

if test $# -ge 3; then
    if test $3 = "-a"; then
	case "$2" in
	    0) expected_solutions=0;;
	    1) expected_solutions=1;;
	    2) expected_solutions=0;;
	    3) expected_solutions=0;;
	    4) expected_solutions=2;;
	    5) expected_solutions=10;;
	    6) expected_solutions=4;;
	    7) expected_solutions=40;;
	    8) expected_solutions=92;;
	    9) expected_solutions=352;;
	    10) expected_solutions=724;;
	    11) expected_solutions=2680;;
	    12) expected_solutions=14200;;
	    13) expected_solutions=73712;;
	    14) expected_solutions=365596;;
	    15) expected_solutions=2279184;;
	esac
    fi
fi


# Make sure we run at the lowest priority so that the machine is as
# responsive as possible.
echo ${QUEENS_EXE} ${ARGUMENTS};
nice -n 20 ${QUEENS_EXE} ${ARGUMENTS} >results$$.out 2>&1;

# Test for csp_queens failure.
status=$?;
if test $status -ne 0; then
    echo "${QUEENS_EXE}: ** failed (code ${status})";
    exit 1;
fi

egrep "Solution [0-9]*:" results$$.out > solutions$$.out;
solutions=`cat solutions$$.out | wc -l | sed 's/ //g'`;

# Check for duplicate solutions.
uniq solutions$$.out > unique$$.out;
unique_solutions=`cat unique$$.out | wc -l | sed 's/ //g'`;
rm -f results$$.out solutions$$.out unique$$.out;

if test "${solutions}" -ne "${unique_solutions}"; then
    echo "${QUEENS_EXE}: ** duplicate solutions";
    exit 2;
fi

# Check for the right number of solutions.
if test "${solutions}" -ne "${expected_solutions}"; then
    echo -e "${QUEENS_EXE}: ** invalid no. of solutions: "\
	"${expected_solutions}/${solutions}";
    exit 3;
fi

exit 0;
