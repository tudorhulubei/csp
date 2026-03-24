#! /bin/bash

### $Id: random-model-tests.sh,v 1.4 2006/05/07 22:38:05 tudor Exp $

###
### Copyright (C) 2004 Tudor Hulubei <tudor@hulubei.net>.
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
### This script will check that the `csp_random' program properly outputs
### model specific warnings.
###


program=`basename $0`;

uname -a | grep Cygwin >/dev/null 2>&1;
if [ $? -eq 0 ]; then
    if [ -x Release/csp_random/csp_random.exe ]; then
        exe="Release/csp_random/csp_random";
    elif [ -x Debug/csp_random/csp_random.exe ]; then
        exe="Debug/csp_random/csp_random";
    else
        echo "$0: csp_random executable not found";
        exit 13;
    fi
else
    ulimit -v 524288;
    exe="./csp_random";
fi

VARIABLES=100;
DOMAIN=50;
LOW_TIGHTNESS=`echo 1 / ${DOMAIN} | bc -l`;
UNDER_LOW_TIGHTNESS=`echo ${LOW_TIGHTNESS} - 0.001 | bc -l`;

function model_test
{
    local options="$1";
    local expected_output="$2";
    local expected_result="$3";

    echo -n "${program}: Testing w/ options \"${options}\" ";
    echo "(expecting \"${expected_output}\")"
    nice -n 20 ${exe} -b binary -f ac3 -v${VARIABLES} -S${DOMAIN} -D0.3 -l\
         --consistency-only ${options} > result.log 2>&1;
    if [ $? -ne 0 ]; then
        echo "${program}: failed";
    fi
    cat result.log |\
        grep "warning" |\
        grep "${expected_output}" >/dev/null;
    if [ $? -ne ${expected_result} ]; then
        echo "${program}: failed";
    fi;
}


# Models A & D are always gonna be flawed with --flawed.
# Expect a warning.
model_test "-T${UNDER_LOW_TIGHTNESS} --model A --flawed" "may be flawed" 0;
model_test "-T${UNDER_LOW_TIGHTNESS} --model D --flawed" "may be flawed" 0;
# Model B & C should have no issue for tightness < 0.2.
model_test "-T${UNDER_LOW_TIGHTNESS} --model B --flawed" "flaw" 1;
model_test "-T${UNDER_LOW_TIGHTNESS} --model C --flawed" "flaw" 1;


# All models are gonna generate flawed instances with --flawed.
model_test "-T${LOW_TIGHTNESS} --model A --flawed" "may be flawed" 0;
model_test "-T${LOW_TIGHTNESS} --model B --flawed" "may be flawed" 0;
model_test "-T${LOW_TIGHTNESS} --model C --flawed" "may be flawed" 0;
model_test "-T${LOW_TIGHTNESS} --model D --flawed" "may be flawed" 0;


# All models are gonna generate flawed instances when the tightness is
# equal or above 0.2 and --flawed is given.  Expect a warning.
model_test "-T0.499 --model A --flawed" "may be flawed" 0;
model_test "-T0.499 --model B --flawed" "may be flawed" 0;
model_test "-T0.499 --model C --flawed" "may be flawed" 0;
model_test "-T0.499 --model D --flawed" "may be flawed" 0;
model_test "-T0.5 --model A --flawed" "may be flawed" 0;
model_test "-T0.5 --model B --flawed" "may be flawed" 0;
model_test "-T0.5 --model C --flawed" "may be flawed" 0;
model_test "-T0.5 --model D --flawed" "may be flawed" 0;


# No flaws expected.
model_test "-T${UNDER_LOW_TIGHTNESS} --model A" "flaw" 1;
model_test "-T${UNDER_LOW_TIGHTNESS} --model B" "flaw" 1;
model_test "-T${UNDER_LOW_TIGHTNESS} --model C" "flaw" 1;
model_test "-T${UNDER_LOW_TIGHTNESS} --model D" "flaw" 1;
model_test "-T${LOW_TIGHTNESS} --model A" "flaw" 1;
model_test "-T${LOW_TIGHTNESS} --model B" "flaw" 1;
model_test "-T${LOW_TIGHTNESS} --model C" "flaw" 1;
model_test "-T${LOW_TIGHTNESS} --model D" "flaw" 1;
model_test "-T0.499 --model A" "flaw" 1;
model_test "-T0.499 --model B" "flaw" 1;
model_test "-T0.499 --model C" "flaw" 1;
model_test "-T0.499 --model D" "flaw" 1;

# Flaws expected.
model_test "-T0.5 --model A" "create flawless" 0;
model_test "-T0.5 --model B" "create flawless" 0;
model_test "-T0.5 --model C" "create flawless" 0;
model_test "-T0.5 --model D" "create flawless" 0;

rm -f result.log;
exit 0;
