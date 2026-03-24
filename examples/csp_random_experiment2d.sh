#! /bin/sh

###
### Copyright (C) 1998-2006 Tudor Hulubei <tudor@hulubei.net>.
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

# $Id: csp_random_experiment2d.sh,v 1.15 2007/01/16 03:12:58 tudor Exp $


EXE_PATH=~/src/csp/optimized/examples;
OS=`uname -s`;
if [ $OS = "Darwin" ]; then
	# Just in case...
	which gzcat > /dev/null;
	if [ $? -ne 0 ]; then
		ZCAT_EXE="zcat";
	else
	    ZCAT_EXE="gzcat";
	fi;
else
    ZCAT_EXE="zcat";
fi;

function now
{
    date "+%d/%m/%Y %H:%M:%S";
}

function detect_heuristics
{
    #echo "${program}: [`now`]: Detecting ordering heuristics...";

    local VARIABLE_OH=`
        ${ZCAT_EXE} "${1}.txt" |
        head -n100 |
        grep -m1 "Variable ordering" |
        sed 's/.*heuristics: //g' |
        sed 's/^[^(]*(/(/g' |
        sed 's/,[^(]*(/, (/g' |
        sed 's/(\|)//g'`;
    local VALUE_OH=`
        ${ZCAT_EXE} "${1}.txt" |
        head -n100 |
        grep -m1 "Value ordering" |
        sed 's/.*heuristics: //g' |
        sed 's/^[^(]*(/(/g' |
        sed 's/,[^(]*(/, (/g' |
        sed 's/(\|)//g'`;

    echo "${VARIABLE_OH}; ${VALUE_OH}" > "${CACHE}/${EXPERIMENT2D_NAME}.heuristics.txt";

    #echo "${program}: [`now`]:   Variable ordering heuristics: ${VARIABLE_OH}";
    #echo "${program}: [`now`]:   Value ordering heuristics: ${VARIABLE_OH}";
}


function detect_x_variable
{
    if [ x"${DENSITY}" = x"" ]; then
        if [ x"${TIGHTNESS}" = x"" ]; then
            echo "${program}: [`now`]: Please set DENSITY or TIGHTNESS" 1>&2;
            exit 13;
        else
            X_VARIABLE="Density";
            X_POSITION="3";
            X_VARIABLE_FLAG="-D";
            X_VARIABLE_INITIAL_FLAG="--initial-density=";
            X_VARIABLE_FINAL_FLAG="--final-density=";
            X_VARIABLE_STEP_FLAG="--density-step=";
        fi;
    else
        if [ x"${TIGHTNESS}" = x"" ]; then
            X_VARIABLE="Tightness";
            X_POSITION="4";
            X_VARIABLE_FLAG="-T";
            X_VARIABLE_INITIAL_FLAG="--initial-tightness=";
            X_VARIABLE_FINAL_FLAG="--final-tightness=";
            X_VARIABLE_STEP_FLAG="--tightness-step=";
        else
            echo "${program}: [`now`]: Please set only one of DENSITY and TIGHTNESS" 1>&2;
            exit 13;
        fi;
    fi
}


function detect_fixed_variable
{
    if [ x"${DENSITY}" = x"" ]; then
        if [ x"${TIGHTNESS}" = x"" ]; then
            echo "${program}: [`now`]: Please set DENSITY or TIGHTNESS" 1>&2;
            exit 13;
        else
            F_VARIABLE="Tightness"; # The fixed variable,
            F_VARIABLE_VALUE="${TIGHTNESS}"; # its value,
            F_VARIABLE_FLAG="-T"; # and its flag.
            echo "T=${F_VARIABLE_VALUE}" > "${CACHE}/${EXPERIMENT2D_NAME}.fixed.txt";
        fi;
    else
        if [ x"${TIGHTNESS}" = x"" ]; then
            F_VARIABLE="Density"; # The fixed variable,
            F_VARIABLE_VALUE="${DENSITY}"; # its value,
            F_VARIABLE_FLAG="-D"; # and its flag.
            echo "D=${F_VARIABLE_VALUE}" > "${CACHE}/${EXPERIMENT2D_NAME}.fixed.txt";
        else
            echo "${program}: [`now`]: Please set only one of DENSITY and TIGHTNESS" 1>&2;
            exit 13;
        fi;
    fi
}


function detect_x_range
{
    echo -n "${program}: [`now`]:   Detecting X (`echo ${X_VARIABLE} | tr [:upper:] [:lower:]`) range...";

    _RANGE_BEGIN=`head -n1 "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt"`;
    _RANGE_END=`tail -n1 "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt"`;

    local RB_EQUAL=`echo "${_RANGE_BEGIN} == ${RANGE_BEGIN}" | bc -l`;
    local RE_EQUAL=`echo "${_RANGE_END} == ${RANGE_END}" | bc -l`;
    #if [ x"${RB_EQUAL}" != x"1" -o\
    #     x"${RE_EQUAL}" != x"1" ]; then
    #    echo;
    #    echo -n "${program}: [`now`]:     Invalid data!" 1>&2;
    #fi;

    echo " [${_RANGE_BEGIN}-${_RANGE_END}] (expected [${RANGE_BEGIN}-${RANGE_END}])";
}


function detect_kappa_range
{
    # FIXME: If an instance would fail and we get an error message in
    # the output, that instance would still be counted.
    echo -n "${program}: [`now`]:   Detecting Y (kappa) range...";
    local _MAX_KAPPA=`sort -n "${CACHE}/${EXPERIMENT2D_NAME}.kappa.txt" | uniq | tail -n1`;
    local _MIN_KAPPA=`sort -n "${CACHE}/${EXPERIMENT2D_NAME}.kappa.txt" | uniq | head -n1`;
    _MIN_KAPPA=`echo ${_MIN_KAPPA} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_KAPPA=`echo ${_MAX_KAPPA} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_KAPPA}" = x"" ]; then _MIN_KAPPA=0; fi;
    if [ x"${_MAX_KAPPA}" = x"" ]; then _MAX_KAPPA=0; fi;
    local gt=`echo "${_MAX_KAPPA} > ${MAX_KAPPA}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_KAPPA=${_MAX_KAPPA};
    fi;
    local lt=`echo "${_MIN_KAPPA} < ${MIN_KAPPA}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_KAPPA=${_MIN_KAPPA};
    fi;
    echo " [${_MIN_KAPPA}-${_MAX_KAPPA}]";
}


function detect_scattered_time_range
{
    # FIXME: If an instance would fail and we get an error message in
    # the output, that instance would still be counted.
    echo -n "${program}: [`now`]:   Detecting Y (scattered time) range...";
    local _MAX_SCATTERED_TIME=`sort -n "${CACHE}/${EXPERIMENT2D_NAME}.time-scattered.txt" | uniq | tail -n1`;
    local _MIN_SCATTERED_TIME=`sort -n "${CACHE}/${EXPERIMENT2D_NAME}.time-scattered.txt" | uniq | head -n1`;
    _MIN_SCATTERED_TIME=`echo ${_MIN_SCATTERED_TIME} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_SCATTERED_TIME=`echo ${_MAX_SCATTERED_TIME} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_SCATTERED_TIME}" = x"" ]; then _MIN_SCATTERED_TIME=0; fi;
    if [ x"${_MAX_SCATTERED_TIME}" = x"" ]; then _MAX_SCATTERED_TIME=0; fi;
    local gt=`echo "${_MAX_SCATTERED_TIME} > ${MAX_SCATTERED_TIME}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_SCATTERED_TIME=${_MAX_SCATTERED_TIME};
    fi;
    local lt=`echo "${_MIN_SCATTERED_TIME} < ${MIN_SCATTERED_TIME}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_SCATTERED_TIME=${_MIN_SCATTERED_TIME};
    fi;
    echo " [${_MIN_SCATTERED_TIME}-${_MAX_SCATTERED_TIME}]";
}


function detect_average_time_range
{
    # FIXME: If an instance would fail and we get an error message in
    # the output, that instance would still be counted.
    echo -n "${program}: [`now`]:   Detecting Y (average time) range...";
    local _MAX_AVERAGE_TIME=`sort -n "${CACHE}/${EXPERIMENT2D_NAME}.time-average.txt" | uniq | tail -n1`;
    local _MIN_AVERAGE_TIME=`sort -n "${CACHE}/${EXPERIMENT2D_NAME}.time-average.txt" | uniq | head -n1`;
    _MIN_AVERAGE_TIME=`echo ${_MIN_AVERAGE_TIME} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_AVERAGE_TIME=`echo ${_MAX_AVERAGE_TIME} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_AVERAGE_TIME}" = x"" ]; then _MIN_AVERAGE_TIME=0; fi;
    if [ x"${_MAX_AVERAGE_TIME}" = x"" ]; then _MAX_AVERAGE_TIME=0; fi;
    local gt=`echo "${_MAX_AVERAGE_TIME} > ${MAX_AVERAGE_TIME}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_AVERAGE_TIME=${_MAX_AVERAGE_TIME};
    fi;
    local lt=`echo "${_MIN_AVERAGE_TIME} < ${MIN_AVERAGE_TIME}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_AVERAGE_TIME=${_MIN_AVERAGE_TIME};
    fi;
    echo " [${_MIN_AVERAGE_TIME}-${_MAX_AVERAGE_TIME}]";
}


function detect_median_time_range
{
    # FIXME: If an instance would fail and we get an error message in
    # the output, that instance would still be counted.
    echo -n "${program}: [`now`]:   Detecting Y (median time) range...";
    local _MAX_MEDIAN_TIME=`sort -n "${CACHE}/${EXPERIMENT2D_NAME}.time-median.txt" | uniq | tail -n1`;
    local _MIN_MEDIAN_TIME=`sort -n "${CACHE}/${EXPERIMENT2D_NAME}.time-median.txt" | uniq | head -n1`;
    _MIN_MEDIAN_TIME=`echo ${_MIN_MEDIAN_TIME} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_MEDIAN_TIME=`echo ${_MAX_MEDIAN_TIME} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_MEDIAN_TIME}" = x"" ]; then _MIN_MEDIAN_TIME=0; fi;
    if [ x"${_MAX_MEDIAN_TIME}" = x"" ]; then _MAX_MEDIAN_TIME=0; fi;
    local gt=`echo "${_MAX_MEDIAN_TIME} > ${MAX_MEDIAN_TIME}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_MEDIAN_TIME=${_MAX_MEDIAN_TIME};
    fi;
    local lt=`echo "${_MIN_MEDIAN_TIME} < ${MIN_MEDIAN_TIME}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_MEDIAN_TIME=${_MIN_MEDIAN_TIME};
    fi;
    echo " [${_MIN_MEDIAN_TIME}-${_MAX_MEDIAN_TIME}]";
}


function detect_scattered_constraint_checks_range
{
    echo -n "${program}: [`now`]:   Detecting Y (scattered constraint checks) range...";
    local _MAX_SCATTERED_CCKS=`sort -n "${CACHE}/${EXPERIMENT2D_NAME}.ccks-scattered.txt" | uniq | tail -n1`;
    local _MIN_SCATTERED_CCKS=`sort -n "${CACHE}/${EXPERIMENT2D_NAME}.ccks-scattered.txt" | uniq | head -n1`;
    _MIN_SCATTERED_CCKS=`echo ${_MIN_SCATTERED_CCKS} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_SCATTERED_CCKS=`echo ${_MAX_SCATTERED_CCKS} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_SCATTERED_CCKS}" = x"" ]; then _MIN_SCATTERED_CCKS=0; fi;
    if [ x"${_MAX_SCATTERED_CCKS}" = x"" ]; then _MAX_SCATTERED_CCKS=0; fi;
    local gt=`echo "${_MAX_SCATTERED_CCKS} > ${MAX_SCATTERED_CCKS}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_SCATTERED_CCKS=${_MAX_SCATTERED_CCKS};
    fi;
    local lt=`echo "${_MIN_SCATTERED_CCKS} < ${MIN_SCATTERED_CCKS}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_SCATTERED_CCKS=${_MIN_SCATTERED_CCKS};
    fi;
    echo " [${_MIN_SCATTERED_CCKS}-${_MAX_SCATTERED_CCKS}]";
}


function detect_average_constraint_checks_range
{
    echo -n "${program}: [`now`]:   Detecting Y (average constraint checks) range...";
    local _MAX_AVERAGE_CCKS=`sort -n "${CACHE}/${EXPERIMENT2D_NAME}.ccks-average.txt" | uniq | tail -n1`;
    local _MIN_AVERAGE_CCKS=`sort -n "${CACHE}/${EXPERIMENT2D_NAME}.ccks-average.txt" | uniq | head -n1`;
    _MIN_AVERAGE_CCKS=`echo ${_MIN_AVERAGE_CCKS} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_AVERAGE_CCKS=`echo ${_MAX_AVERAGE_CCKS} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_AVERAGE_CCKS}" = x"" ]; then _MIN_AVERAGE_CCKS=0; fi;
    if [ x"${_MAX_AVERAGE_CCKS}" = x"" ]; then _MAX_AVERAGE_CCKS=0; fi;
    local gt=`echo "${_MAX_AVERAGE_CCKS} > ${MAX_AVERAGE_CCKS}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_AVERAGE_CCKS=${_MAX_AVERAGE_CCKS};
    fi;
    local lt=`echo "${_MIN_AVERAGE_CCKS} < ${MIN_AVERAGE_CCKS}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_AVERAGE_CCKS=${_MIN_AVERAGE_CCKS};
    fi;
    echo " [${_MIN_AVERAGE_CCKS}-${_MAX_AVERAGE_CCKS}]";
}


function detect_median_constraint_checks_range
{
    echo -n "${program}: [`now`]:   Detecting Y (median constraint checks) range...";
    local _MAX_MEDIAN_CCKS=`sort -n "${CACHE}/${EXPERIMENT2D_NAME}.ccks-median.txt" | uniq | tail -n1`;
    local _MIN_MEDIAN_CCKS=`sort -n "${CACHE}/${EXPERIMENT2D_NAME}.ccks-median.txt" | uniq | head -n1`;
    _MIN_MEDIAN_CCKS=`echo ${_MIN_MEDIAN_CCKS} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_MEDIAN_CCKS=`echo ${_MAX_MEDIAN_CCKS} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_MEDIAN_CCKS}" = x"" ]; then _MIN_MEDIAN_CCKS=0; fi;
    if [ x"${_MAX_MEDIAN_CCKS}" = x"" ]; then _MAX_MEDIAN_CCKS=0; fi;
    local gt=`echo "${_MAX_MEDIAN_CCKS} > ${MAX_MEDIAN_CCKS}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_MEDIAN_CCKS=${_MAX_MEDIAN_CCKS};
    fi;
    local lt=`echo "${_MIN_MEDIAN_CCKS} < ${MIN_MEDIAN_CCKS}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_MEDIAN_CCKS=${_MIN_MEDIAN_CCKS};
    fi;
    echo " [${_MIN_MEDIAN_CCKS}-${_MAX_MEDIAN_CCKS}]";
}


function detect_scattered_total_nodes_range
{
    echo -n "${program}: [`now`]:   Detecting Y (scattered total number of nodes) range...";
    local _MAX_SCATTERED_NODES=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.nodes-scattered.txt | uniq | tail -n1`;
    local _MIN_SCATTERED_NODES=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.nodes-average.txt | uniq | head -n1`;
    _MIN_SCATTERED_NODES=`echo ${_MIN_SCATTERED_NODES} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_SCATTERED_NODES=`echo ${_MAX_SCATTERED_NODES} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_SCATTERED_NODES}" = x"" ]; then _MIN_SCATTERED_NODES=0; fi;
    if [ x"${_MAX_SCATTERED_NODES}" = x"" ]; then _MAX_SCATTERED_NODES=0; fi;
    local gt=`echo "${_MAX_SCATTERED_NODES} > ${MAX_SCATTERED_NODES}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_SCATTERED_NODES=${_MAX_SCATTERED_NODES};
    fi;
    local lt=`echo "${_MIN_SCATTERED_NODES} < ${MIN_SCATTERED_NODES}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_SCATTERED_NODES=${_MIN_SCATTERED_NODES};
    fi;
    echo " [${_MIN_SCATTERED_NODES}-${_MAX_SCATTERED_NODES}]";
}


function detect_average_total_nodes_range
{
    echo -n "${program}: [`now`]:   Detecting Y (average total number of nodes) range...";
    local _MAX_AVERAGE_NODES=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.nodes-average.txt | uniq | tail -n1`;
    local _MIN_AVERAGE_NODES=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.nodes-average.txt | uniq | head -n1`;
    _MIN_AVERAGE_NODES=`echo ${_MIN_AVERAGE_NODES} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_AVERAGE_NODES=`echo ${_MAX_AVERAGE_NODES} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_AVERAGE_NODES}" = x"" ]; then _MIN_AVERAGE_NODES=0; fi;
    if [ x"${_MAX_AVERAGE_NODES}" = x"" ]; then _MAX_AVERAGE_NODES=0; fi;
    local gt=`echo "${_MAX_AVERAGE_NODES} > ${MAX_AVERAGE_NODES}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_AVERAGE_NODES=${_MAX_AVERAGE_NODES};
    fi;
    local lt=`echo "${_MIN_AVERAGE_NODES} < ${MIN_AVERAGE_NODES}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_AVERAGE_NODES=${_MIN_AVERAGE_NODES};
    fi;
    echo " [${_MIN_AVERAGE_NODES}-${_MAX_AVERAGE_NODES}]";
}


function detect_median_total_nodes_range
{
    echo -n "${program}: [`now`]:   Detecting Y (median total number of nodes) range...";
    local _MAX_MEDIAN_NODES=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.nodes-median.txt | uniq | tail -n1`;
    local _MIN_MEDIAN_NODES=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.nodes-median.txt | uniq | head -n1`;
    _MIN_MEDIAN_NODES=`echo ${_MIN_MEDIAN_NODES} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_MEDIAN_NODES=`echo ${_MAX_MEDIAN_NODES} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_MEDIAN_NODES}" = x"" ]; then _MIN_MEDIAN_NODES=0; fi;
    if [ x"${_MAX_MEDIAN_NODES}" = x"" ]; then _MAX_MEDIAN_NODES=0; fi;
    local gt=`echo "${_MAX_MEDIAN_NODES} > ${MAX_MEDIAN_NODES}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_MEDIAN_NODES=${_MAX_MEDIAN_NODES};
    fi;
    local lt=`echo "${_MIN_MEDIAN_NODES} < ${MIN_MEDIAN_NODES}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_MEDIAN_NODES=${_MIN_MEDIAN_NODES};
    fi;
    echo " [${_MIN_MEDIAN_NODES}-${_MAX_MEDIAN_NODES}]";
}


function detect_scattered_total_backtracks_range
{
    echo -n "${program}: [`now`]:   Detecting Y (scattered total number of backtracks) range...";
    local _MAX_SCATTERED_BACKTRACKS=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.backtracks-scattered.txt | uniq | tail -n1`;
    local _MIN_SCATTERED_BACKTRACKS=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.backtracks-average.txt | uniq | head -n1`;
    _MIN_SCATTERED_BACKTRACKS=`echo ${_MIN_SCATTERED_BACKTRACKS} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_SCATTERED_BACKTRACKS=`echo ${_MAX_SCATTERED_BACKTRACKS} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_SCATTERED_BACKTRACKS}" = x"" ]; then _MIN_SCATTERED_BACKTRACKS=0; fi;
    if [ x"${_MAX_SCATTERED_BACKTRACKS}" = x"" ]; then _MAX_SCATTERED_BACKTRACKS=0; fi;
    local gt=`echo "${_MAX_SCATTERED_BACKTRACKS} > ${MAX_SCATTERED_BACKTRACKS}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_SCATTERED_BACKTRACKS=${_MAX_SCATTERED_BACKTRACKS};
    fi;
    local lt=`echo "${_MIN_SCATTERED_BACKTRACKS} < ${MIN_SCATTERED_BACKTRACKS}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_SCATTERED_BACKTRACKS=${_MIN_SCATTERED_BACKTRACKS};
    fi;
    echo " [${_MIN_SCATTERED_BACKTRACKS}-${_MAX_SCATTERED_BACKTRACKS}]";
}


function detect_average_total_backtracks_range
{
    echo -n "${program}: [`now`]:   Detecting Y (average total number of backtracks) range...";
    local _MAX_AVERAGE_BACKTRACKS=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.backtracks-average.txt | uniq | tail -n1`;
    local _MIN_AVERAGE_BACKTRACKS=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.backtracks-average.txt | uniq | head -n1`;
    _MIN_AVERAGE_BACKTRACKS=`echo ${_MIN_AVERAGE_BACKTRACKS} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_AVERAGE_BACKTRACKS=`echo ${_MAX_AVERAGE_BACKTRACKS} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_AVERAGE_BACKTRACKS}" = x"" ]; then _MIN_AVERAGE_BACKTRACKS=0; fi;
    if [ x"${_MAX_AVERAGE_BACKTRACKS}" = x"" ]; then _MAX_AVERAGE_BACKTRACKS=0; fi;
    local gt=`echo "${_MAX_AVERAGE_BACKTRACKS} > ${MAX_AVERAGE_BACKTRACKS}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_AVERAGE_BACKTRACKS=${_MAX_AVERAGE_BACKTRACKS};
    fi;
    local lt=`echo "${_MIN_AVERAGE_BACKTRACKS} < ${MIN_AVERAGE_BACKTRACKS}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_AVERAGE_BACKTRACKS=${_MIN_AVERAGE_BACKTRACKS};
    fi;
    echo " [${_MIN_AVERAGE_BACKTRACKS}-${_MAX_AVERAGE_BACKTRACKS}]";
}


function detect_median_total_backtracks_range
{
    echo -n "${program}: [`now`]:   Detecting Y (median total number of backtracks) range...";
    local _MAX_MEDIAN_BACKTRACKS=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.backtracks-median.txt | uniq | tail -n1`;
    local _MIN_MEDIAN_BACKTRACKS=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.backtracks-median.txt | uniq | head -n1`;
    _MIN_MEDIAN_BACKTRACKS=`echo ${_MIN_MEDIAN_BACKTRACKS} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_MEDIAN_BACKTRACKS=`echo ${_MAX_MEDIAN_BACKTRACKS} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_MEDIAN_BACKTRACKS}" = x"" ]; then _MIN_MEDIAN_BACKTRACKS=0; fi;
    if [ x"${_MAX_MEDIAN_BACKTRACKS}" = x"" ]; then _MAX_MEDIAN_BACKTRACKS=0; fi;
    local gt=`echo "${_MAX_MEDIAN_BACKTRACKS} > ${MAX_MEDIAN_BACKTRACKS}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_MEDIAN_BACKTRACKS=${_MAX_MEDIAN_BACKTRACKS};
    fi;
    local lt=`echo "${_MIN_MEDIAN_BACKTRACKS} < ${MIN_MEDIAN_BACKTRACKS}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_MEDIAN_BACKTRACKS=${_MIN_MEDIAN_BACKTRACKS};
    fi;
    echo " [${_MIN_MEDIAN_BACKTRACKS}-${_MAX_MEDIAN_BACKTRACKS}]";
}


function detect_scattered_total_leaves_range
{
    echo -n "${program}: [`now`]:   Detecting Y (scattered total number of leaves) range...";
    local _MAX_SCATTERED_LEAVES=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.leaves-scattered.txt | uniq | tail -n1`;
    local _MIN_SCATTERED_LEAVES=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.leaves-scattered.txt | uniq | head -n1`;
    _MIN_SCATTERED_LEAVES=`echo ${_MIN_SCATTERED_LEAVES} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_SCATTERED_LEAVES=`echo ${_MAX_SCATTERED_LEAVES} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_SCATTERED_LEAVES}" = x"" ]; then _MIN_SCATTERED_LEAVES=0; fi;
    if [ x"${_MAX_SCATTERED_LEAVES}" = x"" ]; then _MAX_SCATTERED_LEAVES=0; fi;
    local gt=`echo "${_MAX_SCATTERED_LEAVES} > ${MAX_SCATTERED_LEAVES}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_SCATTERED_LEAVES=${_MAX_SCATTERED_LEAVES};
    fi;
    local lt=`echo "${_MIN_SCATTERED_LEAVES} < ${MIN_SCATTERED_LEAVES}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_SCATTERED_LEAVES=${_MIN_SCATTERED_LEAVES};
    fi;
    echo " [${_MIN_SCATTERED_LEAVES}-${_MAX_SCATTERED_LEAVES}]";
}


function detect_average_total_leaves_range
{
    echo -n "${program}: [`now`]:   Detecting Y (average total number of leaves) range...";
    local _MAX_AVERAGE_LEAVES=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.leaves-average.txt | uniq | tail -n1`;
    local _MIN_AVERAGE_LEAVES=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.leaves-average.txt | uniq | head -n1`;
    _MIN_AVERAGE_LEAVES=`echo ${_MIN_AVERAGE_LEAVES} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_AVERAGE_LEAVES=`echo ${_MAX_AVERAGE_LEAVES} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_AVERAGE_LEAVES}" = x"" ]; then _MIN_AVERAGE_LEAVES=0; fi;
    if [ x"${_MAX_AVERAGE_LEAVES}" = x"" ]; then _MAX_AVERAGE_LEAVES=0; fi;
    local gt=`echo "${_MAX_AVERAGE_LEAVES} > ${MAX_AVERAGE_LEAVES}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_AVERAGE_LEAVES=${_MAX_AVERAGE_LEAVES};
    fi;
    local lt=`echo "${_MIN_AVERAGE_LEAVES} < ${MIN_AVERAGE_LEAVES}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_AVERAGE_LEAVES=${_MIN_AVERAGE_LEAVES};
    fi;
    echo " [${_MIN_AVERAGE_LEAVES}-${_MAX_AVERAGE_LEAVES}]";
}


function detect_median_total_leaves_range
{
    echo -n "${program}: [`now`]:   Detecting Y (median total number of leaves) range...";
    local _MAX_MEDIAN_LEAVES=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.leaves-median.txt | uniq | tail -n1`;
    local _MIN_MEDIAN_LEAVES=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.leaves-median.txt | uniq | head -n1`;
    _MIN_MEDIAN_LEAVES=`echo ${_MIN_MEDIAN_LEAVES} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_MEDIAN_LEAVES=`echo ${_MAX_MEDIAN_LEAVES} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_MEDIAN_LEAVES}" = x"" ]; then _MIN_MEDIAN_LEAVES=0; fi;
    if [ x"${_MAX_MEDIAN_LEAVES}" = x"" ]; then _MAX_MEDIAN_LEAVES=0; fi;
    local gt=`echo "${_MAX_MEDIAN_LEAVES} > ${MAX_MEDIAN_LEAVES}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_MEDIAN_LEAVES=${_MAX_MEDIAN_LEAVES};
    fi;
    local lt=`echo "${_MIN_MEDIAN_LEAVES} < ${MIN_MEDIAN_LEAVES}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_MEDIAN_LEAVES=${_MIN_MEDIAN_LEAVES};
    fi;
    echo " [${_MIN_MEDIAN_LEAVES}-${_MAX_MEDIAN_LEAVES}]";
}


function detect_scattered_total_heuristic_mistakes_range
{
    echo -n "${program}: [`now`]:   Detecting Y (scattered total number of heuristic mistakes) range...";
    local _MAX_SCATTERED_VHMS=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.vhms-scattered.txt | uniq | tail -n1`;
    local _MIN_SCATTERED_VHMS=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.vhms-scattered.txt | uniq | head -n1`;
    _MIN_SCATTERED_VHMS=`echo ${_MIN_SCATTERED_VHMS} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_SCATTERED_VHMS=`echo ${_MAX_SCATTERED_VHMS} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_SCATTERED_VHMS}" = x"" ]; then _MIN_SCATTERED_VHMS=0; fi;
    if [ x"${_MAX_SCATTERED_VHMS}" = x"" ]; then _MAX_SCATTERED_VHMS=0; fi;
    local gt=`echo "${_MAX_SCATTERED_VHMS} > ${MAX_SCATTERED_VHMS}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_SCATTERED_VHMS=${_MAX_SCATTERED_VHMS};
    fi;
    local lt=`echo "${_MIN_SCATTERED_VHMS} < ${MIN_SCATTERED_VHMS}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_SCATTERED_VHMS=${_MIN_SCATTERED_VHMS};
    fi;
    echo " [${_MIN_SCATTERED_VHMS}-${_MAX_SCATTERED_VHMS}]";
}


function detect_average_total_heuristic_mistakes_range
{
    echo -n "${program}: [`now`]:   Detecting Y (average total number of heuristic mistakes) range...";
    local _MAX_AVERAGE_VHMS=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.vhms-average.txt | uniq | tail -n1`;
    local _MIN_AVERAGE_VHMS=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.vhms-average.txt | uniq | head -n1`;
    _MIN_AVERAGE_VHMS=`echo ${_MIN_AVERAGE_VHMS} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_AVERAGE_VHMS=`echo ${_MAX_AVERAGE_VHMS} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_AVERAGE_VHMS}" = x"" ]; then _MIN_AVERAGE_VHMS=0; fi;
    if [ x"${_MAX_AVERAGE_VHMS}" = x"" ]; then _MAX_AVERAGE_VHMS=0; fi;
    local gt=`echo "${_MAX_AVERAGE_VHMS} > ${MAX_AVERAGE_VHMS}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_AVERAGE_VHMS=${_MAX_AVERAGE_VHMS};
    fi;
    local lt=`echo "${_MIN_AVERAGE_VHMS} < ${MIN_AVERAGE_VHMS}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_AVERAGE_VHMS=${_MIN_AVERAGE_VHMS};
    fi;
    echo " [${_MIN_AVERAGE_VHMS}-${_MAX_AVERAGE_VHMS}]";
}


function detect_median_total_heuristic_mistakes_range
{
    echo -n "${program}: [`now`]:   Detecting Y (median total number of heuristic mistakes) range...";
    local _MAX_MEDIAN_VHMS=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.vhms-median.txt | uniq | tail -n1`;
    local _MIN_MEDIAN_VHMS=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.vhms-median.txt | uniq | head -n1`;
    _MIN_MEDIAN_VHMS=`echo ${_MIN_MEDIAN_VHMS} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_MEDIAN_VHMS=`echo ${_MAX_MEDIAN_VHMS} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_MEDIAN_VHMS}" = x"" ]; then _MIN_MEDIAN_VHMS=0; fi;
    if [ x"${_MAX_MEDIAN_VHMS}" = x"" ]; then _MAX_MEDIAN_VHMS=0; fi;
    local gt=`echo "${_MAX_MEDIAN_VHMS} > ${MAX_MEDIAN_VHMS}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_MEDIAN_VHMS=${_MAX_MEDIAN_VHMS};
    fi;
    local lt=`echo "${_MIN_MEDIAN_VHMS} < ${MIN_MEDIAN_VHMS}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_MEDIAN_VHMS=${_MIN_MEDIAN_VHMS};
    fi;
    echo " [${_MIN_MEDIAN_VHMS}-${_MAX_MEDIAN_VHMS}]";
}


function detect_scattered_overall_nodes_improvement_ratio_range
{
    echo -n "${program}: [`now`]:   Detecting Y (scattered overall nodes improvement ratio) range...";
    local _MAX_SCATTERED_ONIR=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.onir-scattered.txt | uniq | tail -n1`;
    local _MIN_SCATTERED_ONIR=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.onir-scattered.txt | uniq | head -n1`;
    _MIN_SCATTERED_ONIR=`echo ${_MIN_SCATTERED_ONIR} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_SCATTERED_ONIR=`echo ${_MAX_SCATTERED_ONIR} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_SCATTERED_ONIR}" = x"" ]; then _MIN_SCATTERED_ONIR=1; fi;
    if [ x"${_MAX_SCATTERED_ONIR}" = x"" ]; then _MAX_SCATTERED_ONIR=1; fi;
    local gt=`echo "${_MAX_SCATTERED_ONIR} > ${MAX_SCATTERED_ONIR}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_SCATTERED_ONIR=${_MAX_SCATTERED_ONIR};
    fi;
    local lt=`echo "${_MIN_SCATTERED_ONIR} < ${MIN_SCATTERED_ONIR}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_SCATTERED_ONIR=${_MIN_SCATTERED_ONIR};
    fi;
    echo " [${_MIN_SCATTERED_ONIR}-${_MAX_SCATTERED_ONIR}]";
}


function detect_average_overall_nodes_improvement_ratio_range
{
    echo -n "${program}: [`now`]:   Detecting Y (average overall nodes improvement ratio) range...";
    local _MAX_AVERAGE_ONIR=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.onir-average.txt | uniq | tail -n1`;
    local _MIN_AVERAGE_ONIR=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.onir-average.txt | uniq | head -n1`;
    _MIN_AVERAGE_ONIR=`echo ${_MIN_AVERAGE_ONIR} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_AVERAGE_ONIR=`echo ${_MAX_AVERAGE_ONIR} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_AVERAGE_ONIR}" = x"" ]; then _MIN_AVERAGE_ONIR=1; fi;
    if [ x"${_MAX_AVERAGE_ONIR}" = x"" ]; then _MAX_AVERAGE_ONIR=1; fi;
    local gt=`echo "${_MAX_AVERAGE_ONIR} > ${MAX_AVERAGE_ONIR}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_AVERAGE_ONIR=${_MAX_AVERAGE_ONIR};
    fi;
    local lt=`echo "${_MIN_AVERAGE_ONIR} < ${MIN_AVERAGE_ONIR}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_AVERAGE_ONIR=${_MIN_AVERAGE_ONIR};
    fi;
    echo " [${_MIN_AVERAGE_ONIR}-${_MAX_AVERAGE_ONIR}]";
}


function detect_median_overall_nodes_improvement_ratio_range
{
    echo -n "${program}: [`now`]:   Detecting Y (median overall nodes improvement ratio) range...";
    local _MAX_MEDIAN_ONIR=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.onir-median.txt | uniq | tail -n1`;
    local _MIN_MEDIAN_ONIR=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.onir-median.txt | uniq | head -n1`;
    _MIN_MEDIAN_ONIR=`echo ${_MIN_MEDIAN_ONIR} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_MEDIAN_ONIR=`echo ${_MAX_MEDIAN_ONIR} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_MEDIAN_ONIR}" = x"" ]; then _MIN_MEDIAN_ONIR=1; fi;
    if [ x"${_MAX_MEDIAN_ONIR}" = x"" ]; then _MAX_MEDIAN_ONIR=1; fi;
    local gt=`echo "${_MAX_MEDIAN_ONIR} > ${MAX_MEDIAN_ONIR}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_MEDIAN_ONIR=${_MAX_MEDIAN_ONIR};
    fi;
    local lt=`echo "${_MIN_MEDIAN_ONIR} < ${MIN_MEDIAN_ONIR}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_MEDIAN_ONIR=${_MIN_MEDIAN_ONIR};
    fi;
    echo " [${_MIN_MEDIAN_ONIR}-${_MAX_MEDIAN_ONIR}]";
}


function detect_scattered_overall_actual_number_of_nodes_range
{
    echo -n "${program}: [`now`]:   Detecting Y (scattered overall actual number of nodes) range...";
    local _MAX_SCATTERED_OANN=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.oann-scattered.txt | uniq | tail -n1`;
    local _MIN_SCATTERED_OANN=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.oann-scattered.txt | uniq | head -n1`;
    _MIN_SCATTERED_OANN=`echo ${_MIN_SCATTERED_OANN} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_SCATTERED_OANN=`echo ${_MAX_SCATTERED_OANN} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_SCATTERED_OANN}" = x"" ]; then _MIN_SCATTERED_OANN=1; fi;
    if [ x"${_MAX_SCATTERED_OANN}" = x"" ]; then _MAX_SCATTERED_OANN=1; fi;
    local gt=`echo "${_MAX_SCATTERED_OANN} > ${MAX_SCATTERED_OANN}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_SCATTERED_OANN=${_MAX_SCATTERED_OANN};
    fi;
    local lt=`echo "${_MIN_SCATTERED_OANN} < ${MIN_SCATTERED_OANN}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_SCATTERED_OANN=${_MIN_SCATTERED_OANN};
    fi;
    echo " [${_MIN_SCATTERED_OANN}-${_MAX_SCATTERED_OANN}]";
}


function detect_average_overall_actual_number_of_nodes_range
{
    echo -n "${program}: [`now`]:   Detecting Y (average overall actual number of nodes) range...";
    local _MAX_AVERAGE_OANN=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.oann-average.txt | uniq | tail -n1`;
    local _MIN_AVERAGE_OANN=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.oann-average.txt | uniq | head -n1`;
    _MIN_AVERAGE_OANN=`echo ${_MIN_AVERAGE_OANN} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_AVERAGE_OANN=`echo ${_MAX_AVERAGE_OANN} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_AVERAGE_OANN}" = x"" ]; then _MIN_AVERAGE_OANN=1; fi;
    if [ x"${_MAX_AVERAGE_OANN}" = x"" ]; then _MAX_AVERAGE_OANN=1; fi;
    local gt=`echo "${_MAX_AVERAGE_OANN} > ${MAX_AVERAGE_OANN}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_AVERAGE_OANN=${_MAX_AVERAGE_OANN};
    fi;
    local lt=`echo "${_MIN_AVERAGE_OANN} < ${MIN_AVERAGE_OANN}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_AVERAGE_OANN=${_MIN_AVERAGE_OANN};
    fi;
    echo " [${_MIN_AVERAGE_OANN}-${_MAX_AVERAGE_OANN}]";
}


function detect_median_overall_actual_number_of_nodes_range
{
    echo -n "${program}: [`now`]:   Detecting Y (median overall actual number of nodes) range...";
    local _MAX_MEDIAN_OANN=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.oann-median.txt | uniq | tail -n1`;
    local _MIN_MEDIAN_OANN=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.oann-median.txt | uniq | head -n1`;
    _MIN_MEDIAN_OANN=`echo ${_MIN_MEDIAN_OANN} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_MEDIAN_OANN=`echo ${_MAX_MEDIAN_OANN} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_MEDIAN_OANN}" = x"" ]; then _MIN_MEDIAN_OANN=1; fi;
    if [ x"${_MAX_MEDIAN_OANN}" = x"" ]; then _MAX_MEDIAN_OANN=1; fi;
    local gt=`echo "${_MAX_MEDIAN_OANN} > ${MAX_MEDIAN_OANN}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_MEDIAN_OANN=${_MAX_MEDIAN_OANN};
    fi;
    local lt=`echo "${_MIN_MEDIAN_OANN} < ${MIN_MEDIAN_OANN}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_MEDIAN_OANN=${_MIN_MEDIAN_OANN};
    fi;
    echo " [${_MIN_MEDIAN_OANN}-${_MAX_MEDIAN_OANN}]";
}


function detect_scattered_overall_shorter_number_of_nodes_range
{
    echo -n "${program}: [`now`]:   Detecting Y (scattered overall shorter number of nodes) range...";
    local _MAX_SCATTERED_OSNN=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.osnn-scattered.txt | uniq | tail -n1`;
    local _MIN_SCATTERED_OSNN=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.osnn-scattered.txt | uniq | head -n1`;
    _MIN_SCATTERED_OSNN=`echo ${_MIN_SCATTERED_OSNN} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_SCATTERED_OSNN=`echo ${_MAX_SCATTERED_OSNN} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_SCATTERED_OSNN}" = x"" ]; then _MIN_SCATTERED_OSNN=1; fi;
    if [ x"${_MAX_SCATTERED_OSNN}" = x"" ]; then _MAX_SCATTERED_OSNN=1; fi;
    local gt=`echo "${_MAX_SCATTERED_OSNN} > ${MAX_SCATTERED_OSNN}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_SCATTERED_OSNN=${_MAX_SCATTERED_OSNN};
    fi;
    local lt=`echo "${_MIN_SCATTERED_OSNN} < ${MIN_SCATTERED_OSNN}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_SCATTERED_OSNN=${_MIN_SCATTERED_OSNN};
    fi;
    echo " [${_MIN_SCATTERED_OSNN}-${_MAX_SCATTERED_OSNN}]";
}


function detect_average_overall_shorter_number_of_nodes_range
{
    echo -n "${program}: [`now`]:   Detecting Y (average overall shorter number of nodes) range...";
    local _MAX_AVERAGE_OSNN=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.osnn-average.txt | uniq | tail -n1`;
    local _MIN_AVERAGE_OSNN=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.osnn-average.txt | uniq | head -n1`;
    _MIN_AVERAGE_OSNN=`echo ${_MIN_AVERAGE_OSNN} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_AVERAGE_OSNN=`echo ${_MAX_AVERAGE_OSNN} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_AVERAGE_OSNN}" = x"" ]; then _MIN_AVERAGE_OSNN=1; fi;
    if [ x"${_MAX_AVERAGE_OSNN}" = x"" ]; then _MAX_AVERAGE_OSNN=1; fi;
    local gt=`echo "${_MAX_AVERAGE_OSNN} > ${MAX_AVERAGE_OSNN}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_AVERAGE_OSNN=${_MAX_AVERAGE_OSNN};
    fi;
    local lt=`echo "${_MIN_AVERAGE_OSNN} < ${MIN_AVERAGE_OSNN}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_AVERAGE_OSNN=${_MIN_AVERAGE_OSNN};
    fi;
    echo " [${_MIN_AVERAGE_OSNN}-${_MAX_AVERAGE_OSNN}]";
}


function detect_median_overall_shorter_number_of_nodes_range
{
    echo -n "${program}: [`now`]:   Detecting Y (median overall shorter number of nodes) range...";
    local _MAX_MEDIAN_OSNN=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.osnn-median.txt | uniq | tail -n1`;
    local _MIN_MEDIAN_OSNN=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.osnn-median.txt | uniq | head -n1`;
    _MIN_MEDIAN_OSNN=`echo ${_MIN_MEDIAN_OSNN} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    _MAX_MEDIAN_OSNN=`echo ${_MAX_MEDIAN_OSNN} | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
    if [ x"${_MIN_MEDIAN_OSNN}" = x"" ]; then _MIN_MEDIAN_OSNN=1; fi;
    if [ x"${_MAX_MEDIAN_OSNN}" = x"" ]; then _MAX_MEDIAN_OSNN=1; fi;
    local gt=`echo "${_MAX_MEDIAN_OSNN} > ${MAX_MEDIAN_OSNN}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_MEDIAN_OSNN=${_MAX_MEDIAN_OSNN};
    fi;
    local lt=`echo "${_MIN_MEDIAN_OSNN} < ${MIN_MEDIAN_OSNN}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_MEDIAN_OSNN=${_MIN_MEDIAN_OSNN};
    fi;
    echo " [${_MIN_MEDIAN_OSNN}-${_MAX_MEDIAN_OSNN}]";
}


function detect_optimistic_search_failures_range
{
    echo -n "${program}: [`now`]:   Detecting Y (number of optimistic search failures) range...";
    local _MAX_OSFS=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.osfs.txt | uniq | tail -n1`;
    local _MIN_OSFS=`sort -n ${CACHE}/${EXPERIMENT2D_NAME}.osfs.txt | uniq | head -n1`;
    if [ x"${_MIN_OSFS}" = x"" ]; then _MIN_OSFS=0; fi;
    if [ x"${_MAX_OSFS}" = x"" ]; then _MAX_OSFS=0; fi;
    local gt=`echo "${_MAX_OSFS} > ${MAX_OSFS}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${gt} -eq 1 ]; then
        MAX_OSFS=${_MAX_OSFS};
    fi;
    local lt=`echo "${_MIN_OSFS} < ${MIN_OSFS}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc`;
    if [ ${lt} -eq 1 ]; then
        MIN_OSFS=${_MIN_OSFS};
    fi;
    echo " [${_MIN_OSFS}-${_MAX_OSFS}]";
}


function process_instance_files
{
    dt="${1}";
    runs="${2}";

    if [ -d "${instances}/0.000000-0.000000" ]; then
        rmdir "${instances}/0.000000-0.000000";
    fi;

    # Warn if not enough instances.
    number_of_instances=`ls "${instances}/${dt}"/instance-*.txt | wc -l`;
    if [ ${number_of_instances} -ne ${runs} ]; then
        echo -n "${program}: [`now`]: Not enough instances in ${instances}/${dt}: " 1>&2;
        echo " ${number_of_instances}, expected ${runs}" 1>&2;
    fi;

    # Check that all instances are of the same type!
    n=`grep "Random(" "${instances}/${dt}"/instance-*.txt |
        cut -d: -f6- |
	cut -d, -f1-4 |
	uniq |
	wc -l`;
    if [ $n -ne 1 ]; then
        echo "${program}: [`now`]: Invalid data!" 1>&2;
        exit 13;
    fi;

    # Rename and compress the files in the "${instances}/${dt}" directory.
    for i in "${instances}/${dt}"/instance-*.txt; do
	MD5SUM=`cat "${i}" | md5sum | sed 's/[^a-z0-9]//g'`;
	mv -i "${i}" "${instances}/${dt}/${MD5SUM}.txt";
        gzip -9 "${instances}/${dt}/${MD5SUM}.txt";
    done;
}


function filter_log
{
    if [ -f "${1}-raw.txt.gz" -a "${CACHE}/${1}.txt.gz" -nt "${1}-raw.txt.gz" ]; then
        echo "${program}: [`now`]:   Already filtered";
        return;
    fi;

    local r="0";
    local s="0";
    local d="0";
    local file;
    local log="${CACHE}/${1}-log.txt";
    local diff="${CACHE}/${1}-diff.txt";
    rm -f "${log}";
    if [ -f "${diff}.gz" ]; then
        mv "${diff}.gz" "${diff}.gz~";
    fi;
    rm -f "${diff}";
    local n;
    rm -f "${CACHE}"/instance-*.txt;
    local instances="${CACHE}/${1}-instances";
    rm -rf "${instances}";
    mkdir -p "${instances}";

    if ! zgrep "EXPERIMENT_COMPLETE" "${1}-raw.txt" >/dev/null; then
        echo "${0}: error: Incomplete experiment" 1>&2;
        exit 13;
    fi;

    ${ZCAT_EXE} "${1}-raw.txt" | ${SPLIT_EXE} ${RUNS};
    for rawfile in raw/*/instance-*.txt; do
        file="${CACHE}/instance-`printf %08d ${r}`.txt";
        mv "${rawfile}" "${file}";
        if ! grep "Solutions found: 0" "${file}" >/dev/null; then
            s=$((s + 1));
            if [ x"${CROSSOVER_POINT}" = x"" -a ${s} -gt ${RUNS} ]; then
                echo "$0: error: too many instances with solutions" 1>&2;
                exit 13;
            fi;
        fi;

	local header=`head -n6 "${file}" | grep "Random(" | cut -d\( -f2 | sed 's/ //g'`;
	local density=`echo "${header}" | cut -d, -f3`;
	local tightness=`echo "${header}" | cut -d, -f4`;
        density=`printf %08f ${density}`;
        tightness=`printf %08f ${tightness}`;
	mkdir -p "${instances}/${density}-${tightness}";

        # uc = -1: don't care, crossover point not set.
        # uc = 1: crossover point set, in underconstrained area.
        # uc = 0: crossover point set, in overconstrained area.
        local uc=-1;
        if [ x"${CROSSOVER_POINT}" != x"" ]; then
            if [ x"${F_VARIABLE}" = x"Density" ]; then
                uc=`echo "${tightness} <= ${CROSSOVER_POINT}" | bc`;
            else
                uc=`echo "${density} <= ${CROSSOVER_POINT}" | bc`;
            fi;
        fi;

        r=$((r + 1));
        if [ ${r} -ge ${RUNS} ]; then
            d=$((r - s));
            if [ ${uc} -eq -1 ]; then
                # No crossover point set.
                if [ ${s} -eq 0 -o ${s} -eq ${RUNS} -o ${d} -ge ${RUNS} ]; then
                    # Copy into the processed log the relevant instances.
                    if [ ${s} -eq 0 ]; then
                        cat "${CACHE}"/instance-*.txt >> "${log}";
                        mv "${CACHE}"/instance-*.txt "${instances}/${density}-${tightness}";
                    elif [ ${s} -eq ${RUNS} ]; then
                        for i in "${CACHE}"/instance-*.txt; do
                            if ! grep "Solutions found: 0" "${i}" >/dev/null; then
                                cat "${i}" >> "${log}";
                                mv "${i}" "${instances}/${density}-${tightness}";
                            else
                                cat "${i}" >> "${diff}";
                                rm -f "${i}";
                            fi;
                        done;
                    elif [ ${d} -eq ${RUNS} ]; then
                        n=0;
                        for i in "${CACHE}"/instance-*.txt; do
                            if grep "Solutions found: 0" "${i}" >/dev/null; then
                                if [ ${n} -lt ${RUNS} ]; then
                                    cat "${i}" >> "${log}";
                                    mv "${i}" "${instances}/${density}-${tightness}";
                                    n=$((n + 1));
                                else
                                    cat "${i}" >> "${diff}";
                                    rm -f "${i}";
                                fi;
                            else
                                cat "${i}" >> "${diff}";
                                rm -f "${i}";
                            fi;
                        done;
                    fi;

                    r=0;
                    s=0;
                    process_instance_files ${density}-${tightness} ${RUNS};
                fi;
            else
                # Crossover point set.
                if [ ${uc} -eq 1 ]; then
                    # In the underconstrained area.
                    if [ ${s} -eq ${RUNS} ]; then
                        for i in "${CACHE}"/instance-*.txt; do
                            if ! grep "Solutions found: 0" "${i}" >/dev/null; then
                                cat "${i}" >> "${log}";
                                mv "${i}" "${instances}/${density}-${tightness}";
                            else
                                cat "${i}" >> "${diff}";
                                rm -f "${i}";
                            fi;
                        done;
                        r=0;
                        s=0;
                        process_instance_files ${density}-${tightness} ${RUNS};
                    fi;
                else
                    # In the overconstrained area.
                    if [ ${d} -eq ${RUNS} ]; then
                        for i in "${CACHE}"/instance-*.txt; do
                            if grep "Solutions found: 0" "${i}" >/dev/null; then
                                cat "${i}" >> "${log}";
                                mv "${i}" "${instances}/${density}-${tightness}";
                            else
                                cat "${i}" >> "${diff}";
                                rm -f "${i}";
                            fi;
                        done;
                        r=0;
                        s=0;
                        process_instance_files ${density}-${tightness} ${RUNS};
                    fi;
                fi;
            fi;
        fi;
    done;

    rm -rf "raw";
    rm -f "${CACHE}"/instance-*.txt;
    echo >> "${log}";
    echo "EXPERIMENT_COMPLETE" >> "${log}";
    mv "${log}" "${CACHE}/${1}.txt";
    rm -f "${CACHE}/${1}.txt.gz";
    gzip -9 "${CACHE}/${1}.txt";
    rm -f "${diff}.gz";
    gzip -9f "${diff}" 2>/dev/null;
}


function compute_x_axis_data
{
    echo "${program}: [`now`]:   Computing X axis data for experiment ${1}...";

    zgrep "Random(" "${1}.txt" |
      cut -d, -f${X_POSITION} |
      sed 's/ //g' > "${1}.x-scattered.txt";

    uniq "${1}.x-scattered.txt" > "${1}.x-average.txt";
    uniq "${1}.x-scattered.txt" > "${1}.x-median.txt";
}


function compute_kappa_data
{
    echo "${program}: [`now`]:   Computing kappa data for experiment ${1}...";

    # This is really an average.  We do it because we may have
    # multiple runs, but in practice all runs will be equal.
    rm -f "${1}.kappa.txt";
    zgrep "Constrainedness (Kappa):" "${1}.txt" |
      cut -d: -f6 |
      (while read a; do
         r=$((RUNS - 1));
         while [ ${r} -ne 0 ]; do
           read n;
           a=`echo "${a} + ${n}" | bc -l`;
           r=$((r - 1));
         done;
         a=`echo ${a} / ${RUNS} | bc -l | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
         echo "${a}" >> "${1}.kappa.txt";
       done);
}


function compute_time_data
{
    echo "${program}: [`now`]:   Computing time data for experiment ${1}...";

    rm -f "${1}.time-scattered.txt";
    rm -f "${1}.time-average.txt";
    rm -f "${1}.time-median.txt";
    rm -f "${1}.time-median.txt.tmp";
    zgrep "User/System/Total/Real" "${1}.txt" |
      cut -d/ -f8 |
      ${TIME_CONVERTER_EXE} |
      (while read a; do
         echo "${a}" >> "${1}.time-scattered.txt";
         echo "${a}" >> "${1}.time-median.txt.tmp";
         r=$((RUNS - 1));
         while [ ${r} -ne 0 ]; do
           read n;
           echo "${n}" >> "${1}.time-scattered.txt";
           echo "${n}" >> "${1}.time-median.txt.tmp";
           a=$((a + n));
           r=$((r - 1));
         done;
         a=`echo ${a} / ${RUNS} | bc -l | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
         echo "${a}" >> "${1}.time-average.txt";
	 cat "${1}.time-median.txt.tmp" |
             ${MEDIAN_EXE} -1 >> "${1}.time-median.txt";
	 rm -f "${1}.time-median.txt.tmp";
       done);
}


function compute_constraint_checks_data
{
    echo "${program}: [`now`]:   Computing constraint checks data for experiment ${1}...";

    rm -f "${1}.ccks-scattered.txt";
    rm -f "${1}.ccks-average.txt";
    rm -f "${1}.ccks-median.txt";
    rm -f "${1}.ccks-median.txt.tmp";
    zgrep "Constraint checks: " "${1}.txt" |
      sed 's/.*Constraint checks: //g' |
      (while read a; do
         echo "${a}" >> "${1}.ccks-scattered.txt";
         echo "${a}" >> "${1}.ccks-median.txt.tmp";
         r=$((RUNS - 1));
         while [ ${r} -ne 0 ]; do
           read n;
           echo "${n}" >> "${1}.ccks-scattered.txt";
           echo "${n}" >> "${1}.ccks-median.txt.tmp";
           a=$((a + n));
           r=$((r - 1));
         done;
         a=`echo ${a} / ${RUNS} | bc -l | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
         echo "${a}" >> "${1}.ccks-average.txt";
	 cat "${1}.ccks-median.txt.tmp" |
             ${MEDIAN_EXE} -1 >> "${1}.ccks-median.txt";
	 rm -f "${1}.ccks-median.txt.tmp";
       done);
}


function compute_total_nodes_data
{
    echo "${program}: [`now`]:   Computing total nodes data for experiment ${1}...";

    # For some reason, "-m 1" doesn't work with zgrep!
    ${ZCAT_EXE} "${1}.txt" | grep -m 1 "Total nodes: " > /dev/null;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]: Command line option \`--nodes' not given" 1>&2;
        exit 13;
    fi;

    rm -f "${1}.nodes-scattered.txt";
    rm -f "${1}.nodes-average.txt";
    rm -f "${1}.nodes-median.txt";
    rm -f "${1}.nodes-median.txt.tmp";
    zgrep "Total nodes: " "${1}.txt" |
      sed 's/.*Total nodes: //g' |
      (while read a; do
         echo "${a}" >> "${1}.nodes-scattered.txt";
         echo "${a}" >> "${1}.nodes-median.txt.tmp";
         r=$((RUNS - 1));
         while [ ${r} -ne 0 ]; do
           read n;
           echo "${n}" >> "${1}.nodes-scattered.txt";
           echo "${n}" >> "${1}.nodes-median.txt.tmp";
           a=$((a + n));
           r=$((r - 1));
         done;
         a=`echo ${a} / ${RUNS} | bc -l | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
         echo "${a}" >> "${1}.nodes-average.txt";
	 cat "${1}.nodes-median.txt.tmp" |
             ${MEDIAN_EXE} -1 >> "${1}.nodes-median.txt";
	 rm -f "${1}.nodes-median.txt.tmp";
       done);
}


function compute_total_backtracks_data
{
    echo "${program}: [`now`]:   Computing total backtracks data for experiment ${1}...";

    ${ZCAT_EXE} "${1}.txt" | grep -m 1 "Total backtracks: " > /dev/null;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]: Command line option \`--backtracks' not given" 1>&2;
        exit 13;
    fi;

    rm -f "${1}.backtracks-scattered.txt";
    rm -f "${1}.backtracks-average.txt";
    rm -f "${1}.backtracks-median.txt";
    rm -f "${1}.backtracks-median.txt.tmp";
    zgrep "Total backtracks: " "${1}.txt" |
      sed 's/.*Total backtracks: //g' |
      (while read a; do
         echo "${a}" >> "${1}.backtracks-scattered.txt";
         echo "${a}" >> "${1}.backtracks-median.txt.tmp";
         r=$((RUNS - 1));
         while [ ${r} -ne 0 ]; do
           read n;
           echo "${n}" >> "${1}.backtracks-scattered.txt";
           echo "${n}" >> "${1}.backtracks-median.txt.tmp";
           a=$((a + n));
           r=$((r - 1));
         done;
         a=`echo ${a} / ${RUNS} | bc -l | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
         echo "${a}" >> "${1}.backtracks-average.txt";
	 cat "${1}.backtracks-median.txt.tmp" |
             ${MEDIAN_EXE} -1 >> "${1}.backtracks-median.txt";
	 rm -f "${1}.backtracks-median.txt.tmp";
       done);
}


function compute_total_leaves_data
{
    echo "${program}: [`now`]:   Computing total leaves data for experiment ${1}...";

    ${ZCAT_EXE} "${1}.txt" | grep -m 1 "Total leaves: " > /dev/null;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]: Command line option \`--leaves' not given" 1>&2;
        exit 13;
    fi;

    rm -f "${1}.leaves-scattered.txt";
    rm -f "${1}.leaves-average.txt";
    rm -f "${1}.leaves-median.txt";
    rm -f "${1}.leaves-median.txt.tmp";
    zgrep "Total leaves: " "${1}.txt" |
      sed 's/.*Total leaves: //g' |
      (while read a; do
         echo "${a}" >> "${1}.leaves-scattered.txt";
         echo "${a}" >> "${1}.leaves-median.txt.tmp";
         r=$((RUNS - 1));
         while [ ${r} -ne 0 ]; do
           read n;
           echo "${n}" >> "${1}.leaves-scattered.txt";
           echo "${n}" >> "${1}.leaves-median.txt.tmp";
           a=$((a + n));
           r=$((r - 1));
         done;
         a=`echo ${a} / ${RUNS} | bc -l | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
         echo "${a}" >> "${1}.leaves-average.txt";
	 cat "${1}.leaves-median.txt.tmp" |
             ${MEDIAN_EXE} -1 >> "${1}.leaves-median.txt";
	 rm -f "${1}.leaves-median.txt.tmp";
       done);
}


function compute_total_heuristic_mistakes_data
{
    echo "${program}: [`now`]:   Computing total heuristic mistakes data for experiment ${1}...";

    ${ZCAT_EXE} "${1}.txt" | grep -m 1 "Total heuristic mistakes: " > /dev/null;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]: Command line option \`--heuristic-mistakes' not given" 1>&2;
        exit 13;
    fi;

    rm -f "${1}.vhms-scattered.txt";
    rm -f "${1}.vhms-average.txt";
    rm -f "${1}.vhms-median.txt";
    rm -f "${1}.vhms-median.txt.tmp";
    zgrep "Total heuristic mistakes: " "${1}.txt" |
      sed 's/.*Total heuristic mistakes: //g' |
      (while read a; do
         echo "${a}" >> "${1}.vhms-scattered.txt";
         echo "${a}" >> "${1}.vhms-median.txt.tmp";
         r=$((RUNS - 1));
         while [ ${r} -ne 0 ]; do
           read n;
           echo "${n}" >> "${1}.vhms-scattered.txt";
           echo "${n}" >> "${1}.vhms-median.txt.tmp";
           a=$((a + n));
           r=$((r - 1));
         done;
         a=`echo ${a} / ${RUNS} | bc -l | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
         echo "${a}" >> "${1}.vhms-average.txt";
	 cat "${1}.vhms-median.txt.tmp" |
             ${MEDIAN_EXE} -1 >> "${1}.vhms-median.txt";
	 rm -f "${1}.vhms-median.txt.tmp";
       done);
}


function compute_overall_nodes_improvement_ratio_data
{
    echo "${program}: [`now`]:   Computing overall nodes improvement ratio data for experiment ${1}...";

    ${ZCAT_EXE} "${1}.txt" | grep -m 1 "Overall refutation improvement ratios" >/dev/null;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]: Command line option \`--refutation-analysis' not given" 1>&2;
        exit 13;
    fi;

    rm -f "${1}.onir-scattered.txt";
    rm -f "${1}.onir-average.txt";
    rm -f "${1}.onir-median.txt";
    rm -f "${1}.onir-median.txt.tmp";
    zgrep "Overall refutation improvement ratios " "${1}.txt" |
      grep -v mistakes |
      sed 's/.*Overall refutation improvement ratios.*: //g' |
      sed 's/nan/1/g' |
      cut -d/ -f1 |
      (while read a; do
         a=`echo 1 / ${a} | bc -l`;
         echo "${a}" >> "${1}.onir-scattered.txt";
         echo "${a}" >> "${1}.onir-median.txt.tmp";
         r=$((RUNS - 1));
         while [ ${r} -ne 0 ]; do
           read n;
	   ia=`echo "1 / ${n}" | bc -l`;
           echo "${ia}" >> "${1}.onir-scattered.txt";
           echo "${ia}" >> "${1}.onir-median.txt.tmp";
           a=`echo ${a} + ${ia} | bc -l`;
           r=$((r - 1));
         done;
         a=`echo ${a} / ${RUNS} | bc -l | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
         echo "${a}" >> "${1}.onir-average.txt";
	 cat "${1}.onir-median.txt.tmp" |
             ${MEDIAN_EXE} -1 >> "${1}.onir-median.txt";
	 rm -f "${1}.onir-median.txt.tmp";
       done);
}


function compute_overall_actual_number_of_nodes_data
{
    echo "${program}: [`now`]:   Computing overall actual number of nodes data for experiment ${1}...";

    ${ZCAT_EXE} "${1}.txt" | grep -m 1 "Overall actual" >/dev/null;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]: Command line option \`--refutation-analysis' not given" 1>&2;
        exit 13;
    fi;

    rm -f "${1}.oann-scattered.txt";
    rm -f "${1}.oann-average.txt";
    rm -f "${1}.oann-median.txt";
    rm -f "${1}.oann-median.txt.tmp";
    zgrep "Overall actual refutation nodes:" "${1}.txt" |
      grep -v mistakes |
      sed 's/.*Overall actual refutation.*: //g' |
      cut -d/ -f2 |
      (while read a; do
         #a=`echo 1 / ${a} | bc -l`;
         echo "${a}" >> "${1}.oann-scattered.txt";
         echo "${a}" >> "${1}.oann-median.txt.tmp";
         r=$((RUNS - 1));
         while [ ${r} -ne 0 ]; do
           read n;
           echo "${n}" >> "${1}.oann-scattered.txt";
           echo "${n}" >> "${1}.oann-median.txt.tmp";
           a=$((a + n));
           r=$((r - 1));
         done;
         a=`echo ${a} / ${RUNS} | bc -l | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
         echo "${a}" >> "${1}.oann-average.txt";
	 cat "${1}.oann-median.txt.tmp" |
             ${MEDIAN_EXE} -1 >> "${1}.oann-median.txt";
	 rm -f "${1}.oann-median.txt.tmp";
       done);
}


function compute_overall_shorter_number_of_nodes_data
{
    echo "${program}: [`now`]:   Computing overall shorter number of nodes data for experiment ${1}...";

    ${ZCAT_EXE} "${1}.txt" | grep -m 1 "Overall shortest" >/dev/null;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]: Command line option \`--refutation-analysis' not given" 1>&2;
        exit 13;
    fi;

    rm -f "${1}.osnn-scattered.txt";
    rm -f "${1}.osnn-average.txt";
    rm -f "${1}.osnn-median.txt";
    rm -f "${1}.osnn-median.txt.tmp";
    zgrep "Overall shortest refutation nodes:" "${1}.txt" |
      grep -v mistakes |
      grep -v optimal |
      sed 's/.*Overall shortest refutation.*: //g' |
      (while read a; do
         echo "${a}" >> "${1}.osnn-scattered.txt";
         echo "${a}" >> "${1}.osnn-median.txt.tmp";
         r=$((RUNS - 1));
         while [ ${r} -ne 0 ]; do
           read n;
           echo "${n}" >> "${1}.osnn-scattered.txt";
           echo "${n}" >> "${1}.osnn-median.txt.tmp";
           a=$((a + n));
           r=$((r - 1));
         done;
         a=`echo ${a} / ${RUNS} | bc -l | sed 's/\([.][0-9]*[1-9]\|[.]0\)0*$/\1/g'`;
         echo "${a}" >> "${1}.osnn-average.txt";
	 cat "${1}.osnn-median.txt.tmp" |
             ${MEDIAN_EXE} -1 >> "${1}.osnn-median.txt";
	 rm -f "${1}.osnn-median.txt.tmp";
       done);
}


function compute_mistake_actual_shorter_nodes_data
{
    echo "${program}: [`now`]:   Computing mistake actual/shorter nodes data for experiment ${1}...";

    gzcat "${1}.txt" | grep -m 1 "Overall refutation improvement ratios" >/dev/null;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]: Command line option \`--refutation-analysis' not given" 1>&2;
        exit 13;
    fi;

    rm -f "${1}.masnn-scattered.txt";
    zgrep -e "Initial|Shortest" "${1}.txt" |
      grep -v Overall |
      grep -v variables |
      grep -v optimal |
      cut -d: -f6 |
      cut -d/ -f1 |
      (while read a; do
         read s;
         echo "${a} ${s}" >> "${1}.masnn-scattered.txt";
       done);
}


function compute_optimistic_search_failure_data
{
    echo "${program}: [`now`]:   Computing optimistic search failure data for experiment ${1}...";

    # Count the number of optimistic search failures (i.e. searches that
    # have to be reverted to complete searches).
    zgrep --after-context=10 "Random(" "${1}.txt" |
        (r="0";
         s="0";
         while read line; do
             if echo "${line}" | grep "optimism" >/dev/null; then
             s=$((s + 1));
             elif [ x"${line}" = x"--" ]; then
                 r=$((r + 1));
                 if [ ${r} -eq ${RUNS} ]; then
                     echo "${s}" >> "${1}.osfs.txt";
                     s="0";
                     r="0";
                 fi;
             fi;
         done;
         r=$((r + 1));
         if [ ${r} -eq ${RUNS} ]; then
             echo "${s}" >> "${1}.osfs.txt";
             s="0";
         else
             echo "${program}: [`now`]: Invalid data!" 1>&2;
         exit 13;
         fi);
}


function fix_x_kappa_data
{
    # This (rather inefficient) code allows you to plot only the area
    # where solutions have been found.  The overconstrained area will
    # be plotted as 1 (we don't plot it as 0 so that we can plot a
    # logarithmic scale).
    if [ x"${PLOT_OVERCONSTRAINED}" != x"yes" ]; then
        cat "${1}.x-kappa.txt" |
            (while read n; do
                 x=`echo ${n} | cut -d' ' -f1`;
                 s=`egrep "^${x} " "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-average.txt" |
                    cut -d' ' -f2`;
                 if [ x"$s" = x"ONE" ]; then
                     echo "${n}";
                 else
                     echo "${x} 1";
                 fi;
             done) > "${1}.x-kappa.txt.tmp";
        mv "${1}.x-kappa.txt.tmp" "${1}.x-kappa.txt";
    fi
}


function fix_x_time_data
{
    # This (rather inefficient) code allows you to plot only the area
    # where solutions have been found.  The overconstrained area will
    # be plotted as 1 (we don't plot it as 0 so that we can plot a
    # logarithmic scale).
    if [ x"${PLOT_OVERCONSTRAINED}" != x"yes" ]; then
        cat "${1}.x-time-${2}.txt" |
            (while read n; do
                 x=`echo ${n} | cut -d' ' -f1`;
                 s=`egrep "^${x} " "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-${2}.txt" |
                    cut -d' ' -f2`;
                 if [ x"$s" = x"ONE" ]; then
                     echo "${n}";
                 else
                     echo "${x} 1";
                 fi;
             done) > "${1}.x-time-${2}.txt.tmp";
        mv "${1}.x-time-${2}.txt.tmp" "${1}.x-time-${2}.txt";
    fi
}


function fix_x_constraint_checks_data
{
    # This (rather inefficient) code allows you to plot only the area
    # where solutions have been found.  The overconstrained area will
    # be plotted as 1 (we don't plot it as 0 so that we can plot a
    # logarithmic scale).
    if [ x"${PLOT_OVERCONSTRAINED}" != x"yes" ]; then
        cat "${1}.x-ccks-${2}.txt" |
            (while read n; do
                 x=`echo ${n} | cut -d' ' -f1`;
                 s=`egrep "^${x} " "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-${2}.txt" |
                    cut -d' ' -f2`;
                 if [ x"$s" = x"ONE" ]; then
                     echo "${n}";
                 else
                     echo "${x} 1";
                 fi;
             done) > "${1}.x-ccks-${2}.txt.tmp";
        mv "${1}.x-ccks-${2}.txt.tmp" "${1}.x-ccks-${2}.txt";
    fi
}


function fix_time_constraint_checks_data
{
    # This (rather inefficient) code allows you to plot only the area
    # where solutions have been found.  The overconstrained area will
    # be plotted as 1 (we don't plot it as 0 so that we can plot a
    # logarithmic scale).
    if [ x"${PLOT_OVERCONSTRAINED}" != x"yes" ]; then
        cat "${1}.time-ccks-scattered.txt" |
            (while read n; do
                 x=`echo ${n} | cut -d' ' -f1`;
                 s=`egrep "^${x} " "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-scattered.txt" |
                    cut -d' ' -f2`;
                 if [ x"$s" = x"ONE" ]; then
                     echo "${n}";
                 else
                     echo "${x} 1";
                 fi;
             done) > "${1}.time-ccks-scattered.txt.tmp";
        mv "${1}.time-ccks-scattered.txt.tmp" "${1}.time-ccks-scattered.txt";
    fi
}


function fix_x_total_backtracks_data
{
    # This (rather inefficient) code allows you to plot only the area
    # where solutions have been found.  The overconstrained area will
    # be plotted as 1 (we don't plot it as 0 so that we can plot a
    # logarithmic scale).
    if [ x"${PLOT_OVERCONSTRAINED}" != x"yes" ]; then
        cat "${1}.x-backtracks-${2}.txt" |
            (while read n; do
                 x=`echo ${n} | cut -d' ' -f1`;
                 s=`egrep "^${x} " "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-${2}.txt" |
                    cut -d' ' -f2`;
                 if [ x"$s" = x"ONE" ]; then
                     echo "${n}";
                 else
                     echo "${x} 1";
                 fi;
             done) > "${1}.x-backtracks-${2}.txt.tmp";
        mv "${1}.x-backtracks-${2}.txt.tmp" "${1}.x-backtracks-${2}.txt";
    fi
}


function fix_time_total_backtracks_data
{
    # This (rather inefficient) code allows you to plot only the area
    # where solutions have been found.  The overconstrained area will
    # be plotted as 1 (we don't plot it as 0 so that we can plot a
    # logarithmic scale).
    if [ x"${PLOT_OVERCONSTRAINED}" != x"yes" ]; then
        cat "${1}.time-backtracks-scattered.txt" |
            (while read n; do
                 x=`echo ${n} | cut -d' ' -f1`;
                 s=`egrep "^${x} " "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-scattered.txt" |
                    cut -d' ' -f2`;
                 if [ x"$s" = x"ONE" ]; then
                     echo "${n}";
                 else
                     echo "${x} 1";
                 fi;
             done) > "${1}.time-backtracks-scattered.txt.tmp";
        mv "${1}.time-backtracks-scattered.txt.tmp" "${1}.time-backtracks-scattered.txt";
    fi
}


function fix_x_total_nodes_data
{
    # This (rather inefficient) code allows you to plot only the area
    # where solutions have been found.  The overconstrained area will
    # be plotted as 1 (we don't plot it as 0 so that we can plot a
    # logarithmic scale).
    if [ x"${PLOT_OVERCONSTRAINED}" != x"yes" ]; then
        cat "${1}.x-nodes-${2}.txt" |
            (while read n; do
                 x=`echo ${n} | cut -d' ' -f1`;
                 s=`egrep "^${x} " "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-${2}.txt" |
                    cut -d' ' -f2`;
                 if [ x"$s" = x"ONE" ]; then
                     echo "${n}";
                 else
                     echo "${x} 1";
                 fi;
             done) > "${1}.x-nodes-${2}.txt.tmp";
        mv "${1}.x-nodes-${2}.txt.tmp" "${1}.x-nodes-${2}.txt";
    fi
}


function fix_time_total_nodes_data
{
    # This (rather inefficient) code allows you to plot only the area
    # where solutions have been found.  The overconstrained area will
    # be plotted as 1 (we don't plot it as 0 so that we can plot a
    # logarithmic scale).
    if [ x"${PLOT_OVERCONSTRAINED}" != x"yes" ]; then
        cat "${1}.time-nodes-scattered.txt" |
            (while read n; do
                 x=`echo ${n} | cut -d' ' -f1`;
                 s=`egrep "^${x} " "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-scattered.txt" |
                    cut -d' ' -f2`;
                 if [ x"$s" = x"ONE" ]; then
                     echo "${n}";
                 else
                     echo "${x} 1";
                 fi;
             done) > "${1}.time-nodes-scattered.txt.tmp";
        mv "${1}.time-nodes-scattered.txt.tmp" "${1}.time-nodes-scattered.txt";
    fi
}


function fix_x_total_leaves_data
{
    # This (rather inefficient) code allows you to plot only the area
    # where solutions have been found.  The overconstrained area will
    # be plotted as 1 (we don't plot it as 0 so that we can plot a
    # logarithmic scale).
    if [ x"${PLOT_OVERCONSTRAINED}" != x"yes" ]; then
        cat "${1}.x-leaves-${2}.txt" |
            (while read n; do
                 x=`echo ${n} | cut -d' ' -f1`;
                 s=`egrep "^${x} " "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-${2}.txt" |
                    cut -d' ' -f2`;
                 if [ x"$s" = x"ONE" ]; then
                     echo "${n}";
                 else
                     echo "${x} 1";
                 fi;
             done) > "${1}.x-leaves-${2}.txt.tmp";
        mv "${1}.x-leaves-${2}.txt.tmp" "${1}.x-leaves-${2}.txt";
    fi
}


function fix_time_total_leaves_data
{
    # This (rather inefficient) code allows you to plot only the area
    # where solutions have been found.  The overconstrained area will
    # be plotted as 1 (we don't plot it as 0 so that we can plot a
    # logarithmic scale).
    if [ x"${PLOT_OVERCONSTRAINED}" != x"yes" ]; then
        cat "${1}.time-leaves-scattered.txt" |
            (while read n; do
                 x=`echo ${n} | cut -d' ' -f1`;
                 s=`egrep "^${x} " "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-scattered.txt" |
                    cut -d' ' -f2`;
                 if [ x"$s" = x"ONE" ]; then
                     echo "${n}";
                 else
                     echo "${x} 1";
                 fi;
             done) > "${1}.time-leaves-scattered.txt.tmp";
        mv "${1}.time-leaves-scattered.txt.tmp" "${1}.time-leaves-scattered.txt";
    fi
}


function fix_x_total_heuristic_mistakes_data
{
    # This (rather inefficient) code allows you to plot only the area
    # where solutions have been found.  The overconstrained area will
    # be plotted as 1 (we don't plot it as 0 so that we can plot a
    # logarithmic scale).
    if [ x"${PLOT_OVERCONSTRAINED}" != x"yes" ]; then
        cat "${1}.x-vhms-${2}.txt" |
            (while read n; do
                 x=`echo ${n} | cut -d' ' -f1`;
                 s=`egrep "^${x} " "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-${2}.txt" |
                    cut -d' ' -f2`;
                 if [ x"$s" = x"ONE" ]; then
                     echo "${n}";
                 else
                     echo "${x} 1";
                 fi;
             done) > "${1}.x-vhms-${2}.txt.tmp";
        mv "${1}.x-vhms-${2}.txt.tmp" "${1}.x-vhms-${2}.txt";
    fi
}


function fix_time_total_heuristic_mistakes_data
{
    # This (rather inefficient) code allows you to plot only the area
    # where solutions have been found.  The overconstrained area will
    # be plotted as 1 (we don't plot it as 0 so that we can plot a
    # logarithmic scale).
    if [ x"${PLOT_OVERCONSTRAINED}" != x"yes" ]; then
        cat "${1}.time-vhms-scattered.txt" |
            (while read n; do
                 x=`echo ${n} | cut -d' ' -f1`;
                 s=`egrep "^${x} " "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-scattered.txt" |
                    cut -d' ' -f2`;
                 if [ x"$s" = x"ONE" ]; then
                     echo "${n}";
                 else
                     echo "${x} 1";
                 fi;
             done) > "${1}.time-vhms-scattered.txt.tmp";
        mv "${1}.time-vhms-scattered.txt.tmp" "${1}.time-vhms-scattered.txt";
    fi
}


function fix_x_overall_nodes_improvement_ratio_data
{
    # This (rather inefficient) code allows you to plot only the area
    # where solutions have been found.  The overconstrained area will
    # be plotted as 1 (we don't plot it as 0 so that we can plot a
    # logarithmic scale).
    if [ x"${PLOT_OVERCONSTRAINED}" != x"yes" ]; then
        cat "${1}.x-onir-${2}.txt" |
            (while read n; do
                 x=`echo ${n} | cut -d' ' -f1`;
                 s=`egrep "^${x} " "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-${2}.txt" |
                    cut -d' ' -f2`;
                 if [ x"$s" = x"ONE" ]; then
                     echo "${n}";
                 else
                     echo "${x} 1";
                 fi;
             done) > "${1}.x-onir-${2}.txt.tmp";
        mv "${1}.x-onir-${2}.txt.tmp" "${1}.x-onir-${2}.txt";
    fi
}


function fix_time_overall_nodes_improvement_ratio_data
{
    # This (rather inefficient) code allows you to plot only the area
    # where solutions have been found.  The overconstrained area will
    # be plotted as 1 (we don't plot it as 0 so that we can plot a
    # logarithmic scale).
    if [ x"${PLOT_OVERCONSTRAINED}" != x"yes" ]; then
        cat "${1}.time-onir-scattered.txt" |
            (while read n; do
                 x=`echo ${n} | cut -d' ' -f1`;
                 s=`egrep "^${x} " "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-scattered.txt" |
                    cut -d' ' -f2`;
                 if [ x"$s" = x"ONE" ]; then
                     echo "${n}";
                 else
                     echo "${x} 1";
                 fi;
             done) > "${1}.time-onir-scattered.txt.tmp";
        mv "${1}.time-onir-scattered.txt.tmp" "${1}.time-onir-scattered.txt";
    fi
}


function fix_x_overall_actual_number_of_nodes_data
{
    # This (rather inefficient) code allows you to plot only the area
    # where solutions have been found.  The overconstrained area will
    # be plotted as 1 (we don't plot it as 0 so that we can plot a
    # logarithmic scale).
    if [ x"${PLOT_OVERCONSTRAINED}" != x"yes" ]; then
        cat "${1}.x-oann-${2}.txt" |
            (while read n; do
                 x=`echo ${n} | cut -d' ' -f1`;
                 s=`egrep "^${x} " "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-${2}.txt" |
                    cut -d' ' -f2`;
                 if [ x"$s" = x"ONE" ]; then
                     echo "${n}";
                 else
                     echo "${x} 1";
                 fi;
             done) > "${1}.x-oann-${2}.txt.tmp";
        mv "${1}.x-oann-${2}.txt.tmp" "${1}.x-oann-${2}.txt";
    fi
}


function fix_time_overall_actual_number_of_nodes_data
{
    # This (rather inefficient) code allows you to plot only the area
    # where solutions have been found.  The overconstrained area will
    # be plotted as 1 (we don't plot it as 0 so that we can plot a
    # logarithmic scale).
    if [ x"${PLOT_OVERCONSTRAINED}" != x"yes" ]; then
        cat "${1}.time-oann-scattered.txt" |
            (while read n; do
                 x=`echo ${n} | cut -d' ' -f1`;
                 s=`egrep "^${x} " "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-scattered.txt" |
                    cut -d' ' -f2`;
                 if [ x"$s" = x"ONE" ]; then
                     echo "${n}";
                 else
                     echo "${x} 1";
                 fi;
             done) > "${1}.time-oann-scattered.txt.tmp";
        mv "${1}.time-oann-scattered.txt.tmp" "${1}.time-oann-scattered.txt";
    fi
}


function fix_x_overall_shorter_number_of_nodes_data
{
    # This (rather inefficient) code allows you to plot only the area
    # where solutions have been found.  The overconstrained area will
    # be plotted as 1 (we don't plot it as 0 so that we can plot a
    # logarithmic scale).
    if [ x"${PLOT_OVERCONSTRAINED}" != x"yes" ]; then
        cat "${1}.x-osnn-${2}.txt" |
            (while read n; do
                 x=`echo ${n} | cut -d' ' -f1`;
                 s=`egrep "^${x} " "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-${2}.txt" |
                    cut -d' ' -f2`;
                 if [ x"$s" = x"ONE" ]; then
                     echo "${n}";
                 else
                     echo "${x} 1";
                 fi;
             done) > "${1}.x-osnn-${2}.txt.tmp";
        mv "${1}.x-osnn-${2}.txt.tmp" "${1}.x-osnn-${2}.txt";
    fi
}


function fix_time_overall_shorter_number_of_nodes_data
{
    # This (rather inefficient) code allows you to plot only the area
    # where solutions have been found.  The overconstrained area will
    # be plotted as 1 (we don't plot it as 0 so that we can plot a
    # logarithmic scale).
    if [ x"${PLOT_OVERCONSTRAINED}" != x"yes" ]; then
        cat "${1}.time-osnn-scattered.txt" |
            (while read n; do
                 x=`echo ${n} | cut -d' ' -f1`;
                 s=`egrep "^${x} " "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-scattered.txt" |
                    cut -d' ' -f2`;
                 if [ x"$s" = x"ONE" ]; then
                     echo "${n}";
                 else
                     echo "${x} 1";
                 fi;
             done) > "${1}.time-osnn-scattered.txt.tmp";
        mv "${1}.time-osnn-scattered.txt.tmp" "${1}.time-osnn-scattered.txt";
    fi
}


function fix_x_optimistic_search_failures_data
{
    # This (rather inefficient) code allows you to plot only the area
    # where solutions have been found.  The overconstrained area will
    # be plotted as 0.  We'll never plot this with a logarithmic scale.
    if [ x"${PLOT_OVERCONSTRAINED}" != x"yes" ]; then
        cat "${1}.x-osfs.txt" |
            (while read n; do
                 x=`echo ${n} | cut -d' ' -f1`;
                 s=`egrep "^${x} " "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-${2}.txt" |
                    cut -d' ' -f2`;
                 if [ x"$s" = x"ONE" ]; then
                     echo "${n}";
                 else
                     echo "${x} 0";
                 fi;
             done) > "${1}.x-osfs.txt.tmp";
        mv "${1}.x-osfs.txt.tmp ${1}.x-osfs.txt";
    fi
}


function prepare_solution_data
{
    echo "${program}: [`now`]:   Preparing solution data for experiment ${1}...";

    rm -f "${1}.solutions-scattered.txt"
    rm -f "${1}.solutions-average.txt"
    rm -f "${1}.solutions-median.txt"
    zgrep "Solutions" "${1}.txt" |
      sed 's/.*Solutions found: //g' |
      sed 's/(.*)//g' |
      sed 's/0/ZERO/g' |
      sed 's/1/ONE/g' |
      (r=${RUNS};
       while read n; do
         echo "${n}" >> "${1}.solutions-scattered.txt"
         r=$((r - 1));
         if [ ${r} -eq 0 ]; then
           echo "${n}" >> "${1}.solutions-average.txt";
           r=${RUNS};
         fi;
       done);
    cp "${1}.solutions-average.txt" "${1}.solutions-median.txt";
}


function compute_nodes_per_depth_data
{
    echo "${program}: [`now`]:   Computing nodes/depth data for experiment ${1}...";

    local MAX_DEPTH=`
        zgrep "Nodes per depth:" "${1}.txt" |
        sed 's/^.*depth: '// |
        (while read n; do echo ${n} | wc -w; done) |
        sort -n |
        tail -n1`;

    if [ x"${MAX_DEPTH}" = x"" ]; then
        echo "${program}: [`now`]: Command line option \`--nodes' not given" 1>&2;
        exit 13;
    fi;

    rm -f "${1}.x-y-btpd-scattered.txt";
    rm -f "${1}.x-y-btpd-average.txt";
    rm -f "${1}.x-y-btpd-median.txt";
    zgrep "Nodes per depth:" "${1}.txt" |
        sed 's/^.*depth:'// |
        (k=${RANGE_BEGIN};
         i=0;
         while [ ${i} -lt ${ITERATIONS} ]; do
             rm -f "${CACHE}"/*.run-${i}-*.txt;
             rm -f "${CACHE}"/*.depth-${i}.txt;
             r=0;
             while [ ${r} -lt ${RUNS} ]; do
                 read line;
                 d=0;
                 rm -f "${CACHE}/${EXPERIMENT2D_NAME}.run-${i}-${r}.txt";
                 for l in ${line}; do
                     echo ${l} >> "${CACHE}/${EXPERIMENT2D_NAME}.run-${i}-${r}.txt";
                     d=$((d + 1));
                 done;
                 # We can try to artificially extend the list of
                 # nodes per depth with 0s, so that GNU Plot can
                 # display the grid.
                 if [ x"${PLOT_GRID}" = x"yes" ]; then
                     while [ ${d} -lt ${MAX_DEPTH} ]; do
                         echo 0 >> "${CACHE}/${EXPERIMENT2D_NAME}.run-${i}-${r}.txt";
                         d=$((d + 1));
                     done;
                 fi;
                 r=$((r + 1));
             done;
             # Compute the longest *.run-${i}-*.txt file.
             MAX_LINES=`wc -l "${CACHE}"/*.run-${i}-*.txt 2>/dev/null |
                            egrep -v '^ *[0-9]+ total$' |
                            sort -n | tail -n1 |
                            sed 's/^ *//g' | cut -d' ' -f1`;
             # Make sure all files have the same number of lines.  We
             # need this because csp_merge stops at the shortest file!
             for f in "${CACHE}"/*.run-${i}-*.txt; do
                 lines=`cat ${f} | wc -l`;
                 while [ ${lines} -lt ${MAX_LINES} ]; do
                     echo 0 >> "${f}";
                     lines=$((lines + 1));
                 done;
             done;
             # Merge the results into a single file.
             ${MERGE_EXE} "${CACHE}"/*.run-${i}-*.txt >\
                 "${CACHE}/${EXPERIMENT2D_NAME}.depth-${i}.txt";
             # Compute the average & median number of nodes per depth.
             cat "${CACHE}/${EXPERIMENT2D_NAME}.depth-${i}.txt" |
                 (d=0;
                  while read line; do
                      # We may have artificially added 0s at the end
                      # so that csp_merge works ok (see comment above).
		      # Get rid of those 0s to avoid skewing the average
		      # and the median.
		      line=`echo ${line} | sed 's/ 0//g' | sed 's/^0//g'`;
                      for l in ${line}; do
                          echo "${d} ${k} ${l}" >> "${1}.x-y-btpd-scattered.txt";
                      done;
		      if [ x"${line}" = x"" ]; then
		          average="";
		          median="";
		      else
		          average=`echo "${line}" | ${AVERAGE_EXE} -1`;
		          median=`echo "${line}" | ${MEDIAN_EXE} -1`;
		      fi;
		      if [ x"${PLOT_GRID}" = x"yes" ]; then
			  if [ x"${average}" = x"" ]; then average=0; fi;
			  if [ x"${median}" = x"" ]; then median=0; fi;
                          echo "${d} ${k} ${average}" >> "${1}.x-y-btpd-average.txt";
                          echo "${d} ${k} ${median}" >> "${1}.x-y-btpd-median.txt";
		      else
			  if [ x"${average}" != x"" ]; then
                              echo "${d} ${k} ${average}" >> "${1}.x-y-btpd-average.txt";
			  fi;
			  if [ x"${median}" != x"" ]; then
                              echo "${d} ${k} ${median}" >> "${1}.x-y-btpd-median.txt";
			  fi;
		      fi;
                      d=$((d + 1));
                  done);
             echo >> "${1}.x-y-btpd-scattered.txt";
             echo >> "${1}.x-y-btpd-average.txt";
             echo >> "${1}.x-y-btpd-median.txt";
             rm -f "${CACHE}"/*.run-${i}-*.txt;
             rm -f "${CACHE}"/*.depth-${i}.txt;
             k=`echo ${k} + ${GRANULARITY} | bc -l`;
             i=$((i + 1));
         done);
}


function compute_heuristic_mistakes_per_depth_data
{
    echo "${program}: [`now`]:   Computing heuristic mistakes/depth data for experiment ${1}...";

    local MAX_DEPTH=`
        zgrep "euristic mistakes per depth:" "${1}.txt" |
        sed 's/^.*depth: '// |
        (while read n; do echo ${n} | wc -w; done) |
        sort -n |
        tail -n1`;

    if [ x"${MAX_DEPTH}" = x"" ]; then
        echo "${program}: [`now`]: Command line option \`--heuristic-mistakes' not given" 1>&2;
        exit 13;
    fi;

    rm -f "${1}.x-y-hmpd-scattered.txt";
    rm -f "${1}.x-y-hmpd-average.txt";
    rm -f "${1}.x-y-hmpd-median.txt";
    # The second 'sed' is for the case where the search failed
    # and we have no heuristic mistakes, thus no space after ':'.
    zgrep "euristic mistakes per depth:" "${1}.txt" |
        sed 's/^.*depth: '// |
        sed 's/^.*depth:'// |
        (k=${RANGE_BEGIN};
         i=0;
         while [ ${i} -lt ${ITERATIONS} ]; do
             rm -f "${CACHE}"/*.run-${i}-*.txt;
             rm -f "${CACHE}"/*.depth-${i}.txt;
             r=0;
             while [ ${r} -lt ${RUNS} ]; do
                 read line;
                 if [ x"${line}" = x"" ]; then line="0"; fi;
                 d=0;
                 rm -f "${CACHE}/${EXPERIMENT2D_NAME}.run-${i}-${r}.txt";
                 for l in ${line}; do
                     echo ${l} >> "${CACHE}/${EXPERIMENT2D_NAME}.run-${i}-${r}.txt";
                     d=$((d + 1));
                 done;
                 # We can try to artificially extend the list of heuristic
                 # mistakes per depth with 0s, so that GNU Plot can
                 # display the grid.
                 if [ x"${PLOT_GRID}" = x"yes" ]; then
                     while [ ${d} -lt ${MAX_DEPTH} ]; do
                         echo 0 >> "${CACHE}/${EXPERIMENT2D_NAME}.run-${i}-${r}.txt";
                         d=$((d + 1));
                     done;
                 fi;
                 r=$((r + 1));
             done;
             # Compute the longest *.run-${i}-*.txt file.
             MAX_LINES=`wc -l "${CACHE}"/*.run-${i}-*.txt 2>/dev/null |
                            egrep -v '^ *[0-9]+ total$' |
                            sort -n | tail -n1 |
                            sed 's/^ *//g' | cut -d' ' -f1`;
             # Make sure all files have the same number of lines.  We
             # need this because csp_merge stops at the shortest file!
             for f in "${CACHE}"/*.run-${i}-*.txt; do
                 lines=`cat ${f} | wc -l`;
                 while [ ${lines} -lt ${MAX_LINES} ]; do
                     echo 0 >> "${f}";
                     lines=$((lines + 1));
                 done;
             done;
             # Merge the results into a single file.
             ${MERGE_EXE} "${CACHE}"/*.run-${i}-*.txt >\
                 "${CACHE}/${EXPERIMENT2D_NAME}.depth-${i}.txt";
             # Compute the average & median number of heuristic mistakes per depth.
             cat "${CACHE}/${EXPERIMENT2D_NAME}.depth-${i}.txt" |
                 (d=0;
                  while read line; do
                      # We may have artificially added 0s at the end
                      # so that csp_merge works ok (see comment above).
		      # Get rid of those 0s to avoid skewing the average
		      # and the median.
		      line=`echo ${line} | sed 's/ 0//g' | sed 's/^0//g'`;
                      for l in ${line}; do
                          echo "${d} ${k} ${l}" >> "${1}.x-y-hmpd-scattered.txt";
                      done;
		      if [ x"${line}" = x"" ]; then
		          average="";
		          median="";
		      else
		          average=`echo "${line}" | ${AVERAGE_EXE} -1`;
		          median=`echo "${line}" | ${MEDIAN_EXE} -1`;
		      fi;
		      if [ x"${PLOT_GRID}" = x"yes" ]; then
			  if [ x"${average}" = x"" ]; then average=0; fi;
			  if [ x"${median}" = x"" ]; then median=0; fi;
                          echo "${d} ${k} ${average}" >> "${1}.x-y-hmpd-average.txt";
                          echo "${d} ${k} ${median}" >> "${1}.x-y-hmpd-median.txt";
		      else
			  if [ x"${average}" != x"" ]; then
                              echo "${d} ${k} ${average}" >> "${1}.x-y-hmpd-average.txt";
			  fi;
			  if [ x"${median}" != x"" ]; then
                              echo "${d} ${k} ${median}" >> "${1}.x-y-hmpd-median.txt";
			  fi;
		      fi;
                      d=$((d + 1));
                  done);
             echo >> "${1}.x-y-hmpd-scattered.txt";
             echo >> "${1}.x-y-hmpd-average.txt";
             echo >> "${1}.x-y-hmpd-median.txt";
             rm -f "${CACHE}"/*.run-${i}-*.txt;
             rm -f "${CACHE}"/*.depth-${i}.txt;
             k=`echo ${k} + ${GRANULARITY} | bc -l`;
             i=$((i + 1));
         done);
}


function prepare_3d_kappa_data
{
    if [ x"${EXPERIMENT3D_NAME}" = x"" ]; then
        return;
    fi;

    echo "${program}: [`now`]:   Preparing 3D kappa data for experiment ${1}...";

    # Can't use *.kappa.txt, because it contains the raw data, unaffected by
    # ${PLOT_OVERCONSTRAINED}.  We create a new one from *.x-kappa.txt.
    cut -d' ' -f2 "${1}.x-kappa.txt" > "${1}.kappa.txt.tmp";

    ${MERGE_EXE}\
        "${1}.n-fixed-average.txt"\
        "${1}.x-average.txt"\
        "${1}.kappa.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-kappa.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-kappa.txt";

    rm -f "${1}.kappa.txt.tmp";
}


function prepare_3d_time_data
{
    if [ x"${EXPERIMENT3D_NAME}" = x"" ]; then
        return;
    fi;

    echo "${program}: [`now`]:   Preparing 3D time data for experiment ${1}...";

    # Can't use *.time-*.txt, because it contains the raw data, unaffected by
    # ${PLOT_OVERCONSTRAINED}.  We create a new one from *.x-time-*.txt.
    cut -d' ' -f2 "${1}.x-time-scattered.txt" > "${1}.time-scattered.txt.tmp";
    cut -d' ' -f2 "${1}.x-time-average.txt" > "${1}.time-average.txt.tmp";
    cut -d' ' -f2 "${1}.x-time-median.txt" > "${1}.time-median.txt.tmp";

    ${MERGE_EXE}\
        "${1}.n-fixed-scattered.txt"\
        "${1}.x-scattered.txt"\
        "${1}.time-scattered.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-time-scattered.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-time-scattered.txt";

    ${MERGE_EXE}\
        "${1}.n-fixed-average.txt"\
        "${1}.x-average.txt"\
        "${1}.time-average.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-time-average.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-time-average.txt";

    ${MERGE_EXE}\
        "${1}.n-fixed-median.txt"\
        "${1}.x-median.txt"\
        "${1}.time-median.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-time-median.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-time-median.txt";

    rm -f "${1}.time-scattered.txt.tmp";
    rm -f "${1}.time-average.txt.tmp";
    rm -f "${1}.time-median.txt.tmp";
}


function prepare_3d_constraint_checks_data
{
    if [ x"${EXPERIMENT3D_NAME}" = x"" ]; then
        return;
    fi;

    echo "${program}: [`now`]:   Preparing 3D constraint checks data for experiment ${1}...";

    # Can't use *.ccks-*.txt, because it contains the raw data, unaffected by
    # ${PLOT_OVERCONSTRAINED}.  We create a new one from *.x-ccks-*.txt.
    cut -d' ' -f2 "${1}.x-ccks-scattered.txt" > "${1}.ccks-scattered.txt.tmp";
    cut -d' ' -f2 "${1}.x-ccks-average.txt" > "${1}.ccks-average.txt.tmp";
    cut -d' ' -f2 "${1}.x-ccks-median.txt" > "${1}.ccks-median.txt.tmp";

    ${MERGE_EXE}\
        "${1}.n-fixed-scattered.txt"\
        "${1}.x-scattered.txt"\
        "${1}.ccks-scattered.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-ccks-scattered.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-ccks-scattered.txt";

    ${MERGE_EXE}\
        "${1}.n-fixed-average.txt"\
        "${1}.x-average.txt"\
        "${1}.ccks-average.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-ccks-average.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-ccks-average.txt";

    ${MERGE_EXE}\
        "${1}.n-fixed-median.txt"\
        "${1}.x-median.txt"\
        "${1}.ccks-median.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-ccks-median.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-ccks-median.txt";

    rm -f "${1}.ccks-scattered.txt.tmp";
    rm -f "${1}.ccks-average.txt.tmp";
    rm -f "${1}.ccks-median.txt.tmp";
}


function prepare_3d_total_nodes_data
{
    if [ x"${EXPERIMENT3D_NAME}" = x"" ]; then
        return;
    fi;

    echo "${program}: [`now`]:   Preparing 3D total nodes data for experiment ${1}...";

    # Can't use *.nodes-*.txt, because it contains the raw data, unaffected by
    # ${PLOT_OVERCONSTRAINED}.  We create a new one from *.x-nodes-*.txt.
    cut -d' ' -f2 "${1}.x-nodes-scattered.txt" > "${1}.nodes-scattered.txt.tmp";
    cut -d' ' -f2 "${1}.x-nodes-average.txt" > "${1}.nodes-average.txt.tmp";
    cut -d' ' -f2 "${1}.x-nodes-median.txt" > "${1}.nodes-median.txt.tmp";

    ${MERGE_EXE}\
        "${1}.n-fixed-scattered.txt"\
        "${1}.x-scattered.txt"\
        "${1}.nodes-scattered.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-nodes-scattered.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-nodes-scattered.txt";

    ${MERGE_EXE}\
        "${1}.n-fixed-average.txt"\
        "${1}.x-average.txt"\
        "${1}.nodes-average.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-nodes-average.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-nodes-average.txt";

    ${MERGE_EXE}\
        "${1}.n-fixed-median.txt"\
        "${1}.x-median.txt"\
        "${1}.nodes-median.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-nodes-median.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-nodes-median.txt";

    rm -f "${1}.nodes-scattered.txt.tmp";
    rm -f "${1}.nodes-average.txt.tmp";
    rm -f "${1}.nodes-median.txt.tmp";
}


function prepare_3d_total_backtracks_data
{
    if [ x"${EXPERIMENT3D_NAME}" = x"" ]; then
        return;
    fi;

    echo "${program}: [`now`]:   Preparing 3D total backtracks data for experiment ${1}...";

    # Can't use *.backtracks-*.txt, because it contains the raw data, unaffected by
    # ${PLOT_OVERCONSTRAINED}.  We create a new one from *.x-backtracks-*.txt.
    cut -d' ' -f2 "${1}.x-backtracks-scattered.txt" > "${1}.backtracks-scattered.txt.tmp";
    cut -d' ' -f2 "${1}.x-backtracks-average.txt" > "${1}.backtracks-average.txt.tmp";
    cut -d' ' -f2 "${1}.x-backtracks-median.txt" > "${1}.backtracks-median.txt.tmp";

    ${MERGE_EXE}\
        "${1}.n-fixed-scattered.txt"\
        "${1}.x-scattered.txt"\
        "${1}.backtracks-scattered.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-backtracks-scattered.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-backtracks-scattered.txt";

    ${MERGE_EXE}\
        "${1}.n-fixed-average.txt"\
        "${1}.x-average.txt"\
        "${1}.backtracks-average.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-backtracks-average.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-backtracks-average.txt";

    ${MERGE_EXE}\
        "${1}.n-fixed-median.txt"\
        "${1}.x-median.txt"\
        "${1}.backtracks-median.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-backtracks-median.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-backtracks-median.txt";

    rm -f "${1}.backtracks-scattered.txt.tmp";
    rm -f "${1}.backtracks-average.txt.tmp";
    rm -f "${1}.backtracks-median.txt.tmp";
}


function prepare_3d_total_leaves_data
{
    if [ x"${EXPERIMENT3D_NAME}" = x"" ]; then
        return;
    fi;

    echo "${program}: [`now`]:   Preparing 3D total leaves data for experiment ${1}...";

    # Can't use *.leaves-*.txt, because it contains the raw data, unaffected by
    # ${PLOT_OVERCONSTRAINED}.  We create a new one from *.x-leaves-*.txt.
    cut -d' ' -f2 "${1}.x-leaves-scattered.txt" > "${1}.leaves-scattered.txt.tmp";
    cut -d' ' -f2 "${1}.x-leaves-average.txt" > "${1}.leaves-average.txt.tmp";
    cut -d' ' -f2 "${1}.x-leaves-median.txt" > "${1}.leaves-median.txt.tmp";

    ${MERGE_EXE}\
        "${1}.n-fixed-scattered.txt"\
        "${1}.x-scattered.txt"\
        "${1}.leaves-scattered.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-leaves-scattered.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-leaves-scattered.txt";

    ${MERGE_EXE}\
        "${1}.n-fixed-average.txt"\
        "${1}.x-average.txt"\
        "${1}.leaves-average.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-leaves-average.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-leaves-average.txt";

    ${MERGE_EXE}\
        "${1}.n-fixed-median.txt"\
        "${1}.x-median.txt"\
        "${1}.leaves-median.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-leaves-median.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-leaves-median.txt";

    rm -f "${1}.leaves-scattered.txt.tmp";
    rm -f "${1}.leaves-average.txt.tmp";
    rm -f "${1}.leaves-median.txt.tmp";
}


function prepare_3d_total_heuristic_mistakes_data
{
    if [ x"${EXPERIMENT3D_NAME}" = x"" ]; then
        return;
    fi;

    echo "${program}: [`now`]:   Preparing 3D total heuristic mistakes data for experiment ${1}...";

    # Can't use *.vhms-*.txt, because it contains the raw data, unaffected by
    # ${PLOT_OVERCONSTRAINED}.  We create a new one from *.x-vhms-*.txt.
    cut -d' ' -f2 "${1}.x-vhms-scattered.txt" > "${1}.vhms-scattered.txt.tmp";
    cut -d' ' -f2 "${1}.x-vhms-average.txt" > "${1}.vhms-average.txt.tmp";
    cut -d' ' -f2 "${1}.x-vhms-median.txt" > "${1}.vhms-median.txt.tmp";

    ${MERGE_EXE}\
        "${1}.n-fixed-scattered.txt"\
        "${1}.x-scattered.txt"\
        "${1}.vhms-scattered.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-vhms-scattered.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-vhms-scattered.txt";

    ${MERGE_EXE}\
        "${1}.n-fixed-average.txt"\
        "${1}.x-average.txt"\
        "${1}.vhms-average.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-vhms-average.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-vhms-average.txt";

    ${MERGE_EXE}\
        "${1}.n-fixed-median.txt"\
        "${1}.x-median.txt"\
        "${1}.vhms-median.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-vhms-median.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-vhms-median.txt";

    rm -f "${1}.vhms-scattered.txt.tmp";
    rm -f "${1}.vhms-average.txt.tmp";
    rm -f "${1}.vhms-median.txt.tmp";
}


function prepare_3d_overall_nodes_improvement_ratio_data
{
    if [ x"${EXPERIMENT3D_NAME}" = x"" ]; then
        return;
    fi;

    echo "${program}: [`now`]:   Preparing 3D overall nodes improvement ratio data for experiment ${1}...";

    # Can't use *.onir-*.txt, because it contains the raw data, unaffected by
    # ${PLOT_OVERCONSTRAINED}.  We create a new one from *.x-onir-*.txt.
    cut -d' ' -f2 "${1}.x-onir-scattered.txt" > "${1}.onir-scattered.txt.tmp";
    cut -d' ' -f2 "${1}.x-onir-average.txt" > "${1}.onir-average.txt.tmp";
    cut -d' ' -f2 "${1}.x-onir-median.txt" > "${1}.onir-median.txt.tmp";

    ${MERGE_EXE}\
        "${1}.n-fixed-scattered.txt"\
        "${1}.x-scattered.txt"\
        "${1}.onir-scattered.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-onir-scattered.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-onir-scattered.txt";

    ${MERGE_EXE}\
        "${1}.n-fixed-average.txt"\
        "${1}.x-average.txt"\
        "${1}.onir-average.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-onir-average.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-onir-average.txt";

    ${MERGE_EXE}\
        "${1}.n-fixed-median.txt"\
        "${1}.x-median.txt"\
        "${1}.onir-median.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-onir-median.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-onir-median.txt";

    rm -f "${1}.onir-scattered.txt.tmp";
    rm -f "${1}.onir-average.txt.tmp";
    rm -f "${1}.onir-median.txt.tmp";
}


function prepare_3d_overall_actual_number_of_nodes_data
{
    if [ x"${EXPERIMENT3D_NAME}" = x"" ]; then
        return;
    fi;

    echo "${program}: [`now`]:   Preparing 3D overall actual number of nodes data for experiment ${1}...";

    # Can't use *.oann-*.txt, because it contains the raw data, unaffected by
    # ${PLOT_OVERCONSTRAINED}.  We create a new one from *.x-oann-*.txt.
    cut -d' ' -f2 "${1}.x-oann-scattered.txt" > "${1}.oann-scattered.txt.tmp";
    cut -d' ' -f2 "${1}.x-oann-average.txt" > "${1}.oann-average.txt.tmp";
    cut -d' ' -f2 "${1}.x-oann-median.txt" > "${1}.oann-median.txt.tmp";

    ${MERGE_EXE}\
        "${1}.n-fixed-scattered.txt"\
        "${1}.x-scattered.txt"\
        "${1}.oann-scattered.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-oann-scattered.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-oann-scattered.txt";

    ${MERGE_EXE}\
        "${1}.n-fixed-average.txt"\
        "${1}.x-average.txt"\
        "${1}.oann-average.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-oann-average.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-oann-average.txt";

    ${MERGE_EXE}\
        "${1}.n-fixed-median.txt"\
        "${1}.x-median.txt"\
        "${1}.oann-median.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-oann-median.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-oann-median.txt";

    rm -f "${1}.oann-scattered.txt.tmp";
    rm -f "${1}.oann-average.txt.tmp";
    rm -f "${1}.oann-median.txt.tmp";
}


function prepare_3d_overall_shorter_number_of_nodes_data
{
    if [ x"${EXPERIMENT3D_NAME}" = x"" ]; then
        return;
    fi;

    echo "${program}: [`now`]:   Preparing 3D overall shorter number of nodes data for experiment ${1}...";

    # Can't use *.osnn-*.txt, because it contains the raw data, unaffected by
    # ${PLOT_OVERCONSTRAINED}.  We create a new one from *.x-osnn-*.txt.
    cut -d' ' -f2 "${1}.x-osnn-scattered.txt" > "${1}.osnn-scattered.txt.tmp";
    cut -d' ' -f2 "${1}.x-osnn-average.txt" > "${1}.osnn-average.txt.tmp";
    cut -d' ' -f2 "${1}.x-osnn-median.txt" > "${1}.osnn-median.txt.tmp";

    ${MERGE_EXE}\
        "${1}.n-fixed-scattered.txt"\
        "${1}.x-scattered.txt"\
        "${1}.osnn-scattered.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-osnn-scattered.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-osnn-scattered.txt";

    ${MERGE_EXE}\
        "${1}.n-fixed-average.txt"\
        "${1}.x-average.txt"\
        "${1}.osnn-average.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-osnn-average.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-osnn-average.txt";

    ${MERGE_EXE}\
        "${1}.n-fixed-median.txt"\
        "${1}.x-median.txt"\
        "${1}.osnn-median.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-osnn-median.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-osnn-median.txt";

    rm -f "${1}.osnn-scattered.txt.tmp";
    rm -f "${1}.osnn-average.txt.tmp";
    rm -f "${1}.osnn-median.txt.tmp";
}


function prepare_3d_optimistic_search_failures_data
{
    if [ x"${EXPERIMENT3D_NAME}" = x"" ]; then
        return;
    fi;

    echo "${program}: [`now`]:   Preparing 3D optimistic search failures data for experiment ${1}...";

    # Can't use *.osfs.txt, because it contains the raw data, unaffected by
    # ${PLOT_OVERCONSTRAINED}.  We create a new one from *.x-osfs.txt.
    cut -d' ' -f2 "${1}.x-osfs.txt" > "${1}.osfs.txt.tmp";

    ${MERGE_EXE}\
        "${1}.n-fixed.txt"\
        "${1}.x-average.txt"\
        "${1}.osfs.txt.tmp"\
        > "${CACHE}/${EXPERIMENT3D_NAME}.x-y-osfs.txt";
    echo >> "${CACHE}/${EXPERIMENT3D_NAME}.x-y-osfs.txt";

    rm -f "${1}.osfs.txt.tmp";
}


function check_configuration
{
    local _VARIABLES=`
        ${ZCAT_EXE} "${1}.txt" |
        head -n1000 |
        grep -m1 "Variables" |
        cut -d/ -f4 |
        cut -d' ' -f2`;
    local _DOMAIN_SIZE=`
        ${ZCAT_EXE} "${1}.txt" |
        head -n1000 |
        grep "Domain size" |
        tail -n1 |
        sed 's/.*Domain size: //g'`;

    if [ x"${_VARIABLES}" != x"${VARIABLES}" -o\
         x"${_DOMAIN_SIZE}" != x"${DOMAIN_SIZE}" ]; then
        echo "${program}: [`now`]:   Bad data!" 1>&2;
        exit 13;
    fi
}


function fix_experiment_name
{
    if [ x"${CACHE}/${EXPERIMENT2D_NAME}" = x"" ]; then
        # The name of the experiment.  This default is to be ignored
        # if the experiment name has already been set up in the
        # configuration file.
        EXPERIMENT2D_NAME="${BRANCHING}+${FILTER}-${VARIABLES}-${DOMAIN_SIZE}";
        if [ x"${DENSITY}" = x"" ]; then
            EXPERIMENT2D_NAME="${CACHE}/${EXPERIMENT2D_NAME}-[${RANGE_BEGIN}-${RANGE_END}]-${TIGHTNESS}";
        fi;
        if [ x"${TIGHTNESS}" = x"" ]; then
            EXPERIMENT2D_NAME="${CACHE}/${EXPERIMENT2D_NAME}-${DENSITY}-[${RANGE_BEGIN}-${RANGE_END}]";
        fi;
    fi
}


function run_experiment
{
    DATA="${EXPERIMENT2D_NAME}-raw.txt";
    if [ -f ${DATA} ]; then
        mv "${DATA}" "${DATA}~";
    fi;
    rm -f "${DATA}";

    if [ x"${SAVE_PROBLEMS}" = x"yes" ]; then
        mkdir -p "problems/${EXPERIMENT2D_NAME}";
	FLAGS="${FLAGS} --save-problem=problems/${EXPERIMENT2D_NAME}/";
    fi;

    if [ x"${SAVE_SOLUTIONS}" = x"yes" ]; then
        mkdir -p "solutions/${EXPERIMENT2D_NAME}";
	FLAGS="${FLAGS} --save-solutions=solutions/${EXPERIMENT2D_NAME}/";
    fi;

    if [ x"${SAVE_GRAPHS}" = x"yes" ]; then
        mkdir -p "graphs/${EXPERIMENT2D_NAME}";
	FLAGS="${FLAGS} --problem-graph=graphs/${EXPERIMENT2D_NAME}/";
    fi;
    if [ x"${SAVE_TREES}" = x"yes" ]; then
        mkdir -p "trees/${EXPERIMENT2D_NAME}";
	FLAGS="${FLAGS} --search-tree=trees/${EXPERIMENT2D_NAME}/";
    fi;

    COMMAND="${EXE_PATH}/${PROBLEM} -b${BRANCHING} -f${FILTER} ${FLAGS} --loop";
    if [ x"${CROSSOVER_POINT}" != x"" ]; then
        COMMAND="${COMMAND} --crossover-point=${CROSSOVER_POINT}";
    fi;

    # Make sure we run at the lowest priority so that the machine is
    # as responsive as possible.  Set COLUMNS, for ease of scripting,
    # although the library should do that automatically since 0.4.2.
    COLUMNS=32768;
    nice -n ${PRIORITY} ${COMMAND} --runs ${RUNS}\
      ${X_VARIABLE_INITIAL_FLAG}${RANGE_BEGIN}\
      ${X_VARIABLE_FINAL_FLAG}${RANGE_END}\
      ${X_VARIABLE_STEP_FLAG}${GRANULARITY} >> "${DATA}" 2>&1;
    errno=$?;
    if [ ${errno} -ne 0 ]; then
        echo "${program}: [`now`]: Command failed with error code ${errno}" 1>&2;
        exit 13;
    fi;

    echo >> "${DATA}";
    echo "EXPERIMENT_COMPLETE" >> "${DATA}";

    echo -n "${program}: [`now`]:   Compressing data...";
    rm -f "${DATA}.gz";
    gzip -9 "${DATA}";
    echo " done";

    # Loop to avoid "Argument list too long errors".
    if [ x"${SAVE_PROBLEMS}" = x"yes" ]; then
        echo -n "${program}: [`now`]:   Compressing problem descriptions...";
        for i in 0 1 2 3 4 5 6 7 8 9; do
	    gzip -9 "problems/${EXPERIMENT2D_NAME}/"*"/problem"-*${i}.txt 2>/dev/null;
        done;
        echo " done";
    fi;

    if [ x"${SAVE_SOLUTIONS}" = x"yes" ]; then
        echo -n "${program}: [`now`]:   Compressing problem solutions...";
        for i in 0 1 2 3 4 5 6 7 8 9; do
	    gzip -9 "solutions/${EXPERIMENT2D_NAME}/"*"/solutions"-*${i}.txt 2>/dev/null;
        done;
        echo " done";
    fi;

    if [ x"${SAVE_GRAPHS}" = x"yes" ]; then
        echo -n "${program}: [`now`]:   Compressing problem graphs...";
        for i in 0 1 2 3 4 5 6 7 8 9; do
	    gzip -9 "graphs/${EXPERIMENT2D_NAME}/"*"/graph"-*${i}-downwards.dot 2>/dev/null;
	    gzip -9 "graphs/${EXPERIMENT2D_NAME}/"*"/graph"-*${i}-upwards.dot 2>/dev/null;
        done;
        echo " done";
    fi;

    if [ x"${SAVE_TREES}" = x"yes" ]; then
        echo -n "${program}: [`now`]:   Compressing search trees...";
        for i in 0 1 2 3 4 5 6 7 8 9; do
	    gzip -9 "trees/${EXPERIMENT2D_NAME}/"*"/tree"-*${i}.dot 2>/dev/null;
        done;
        echo " done";
    fi
}


function run
{
    for experiment in *-run.conf; do
        if [ x"${experiment}" = x"common-run.conf" ]; then
            continue;
        fi;
        echo "${program}: [`now`]: Reading in \`${experiment}'...";

        unset EXPERIMENT2D_NAME;
        COMMON_FLAGS="${FLAGS}";
        unset OPTIONS;

        . ${experiment};

        FLAGS="${COMMON_FLAGS} ${OPTIONS}";

        fix_experiment_name;
        detect_fixed_variable;

        FLAGS="${FLAGS} ${F_VARIABLE_FLAG}${F_VARIABLE_VALUE}";

        zgrep "EXPERIMENT_COMPLETE" "${EXPERIMENT2D_NAME}-raw.txt" >/dev/null 2>&1;
        COMPLETE=$?;
        if [ ! -f "${EXPERIMENT2D_NAME}-raw.txt.gz" -o\
             "${experiment}" -nt "${EXPERIMENT2D_NAME}-raw.txt.gz" -o\
             "common-run.conf" -nt "${EXPERIMENT2D_NAME}-raw.txt.gz" -o\
             ${COMPLETE} -ne 0 ]; then
            echo "${program}: [`now`]:   Running experiment...";
            run_experiment;
        else
            echo "${program}: [`now`]:   Experiment data up to date";
        fi;

        echo "${program}: [`now`]:   Filtering experiment log...";
        filter_log "${EXPERIMENT2D_NAME}";
        FLAGS="${COMMON_FLAGS}";
    done;
}


function process
{
    for experiment in *-run.conf; do
        if [ x"${experiment}" = x"common-run.conf" ]; then
            continue;
        fi;
        echo "${program}: [`now`]: Reading in \`${experiment}'...";

        unset EXPERIMENT2D_NAME;

        . ${experiment};

        fix_experiment_name;

        DATA="${CACHE}/${EXPERIMENT2D_NAME}.txt";

        if [ ! -f "${DATA}.gz" ]; then
            echo "${program}: [`now`]:   Data file ${DATA} not found; skipping experiment";
            continue;
        fi;

        detect_heuristics "${CACHE}/${EXPERIMENT2D_NAME}";

        if [ "output.conf" -nt "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-scattered.txt" -o\
             "output.conf" -nt "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-average.txt" -o\
             "output.conf" -nt "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-median.txt" ]; then
            rm -f *.ps *.gplt;
            rm -f "${CACHE}/experiment2d_${PLOT_NAME}"*.txt;
            # These need to be removed to honor PLOT_GRID.
            rm -f "${CACHE}/"*x-y-*.txt;
        fi;

        if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -a\
             -f "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -a\
             -f "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -a\
             "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -nt "${DATA}.gz" -a\
             "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -nt "${DATA}.gz" -a\
             "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -nt "${DATA}.gz" ]; then
            echo "${program}: [`now`]:   Using existing processed axis data";
        else
            compute_x_axis_data "${CACHE}/${EXPERIMENT2D_NAME}";
        fi;

        if [ x"${PLOT_KAPPA}" = x"yes" ]; then
            if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.kappa.txt" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.kappa.txt" -nt "${DATA}.gz" ]; then
                echo "${program}: [`now`]:   Using existing processed kappa data";
            else
                compute_kappa_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        if [ x"${PLOT_TIME}" = x"yes" ]; then
            if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.time-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.time-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.time-median.txt" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.time-scattered.txt" -nt "${DATA}.gz" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.time-average.txt" -nt "${DATA}.gz" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.time-median.txt" -nt "${DATA}.gz" ]; then
                echo "${program}: [`now`]:   Using existing processed time data";
            else
                compute_time_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        if [ x"${PLOT_CONSTRAINT_CHECKS}" = x"yes" ]; then
            if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.ccks-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.ccks-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.ccks-median.txt" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.ccks-scattered.txt" -nt "${DATA}.gz" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.ccks-average.txt" -nt "${DATA}.gz" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.ccks-median.txt" -nt "${DATA}.gz" ]; then
                echo "${program}: [`now`]:   Using existing processed constraint checks data";
            else
                compute_constraint_checks_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        if [ x"${PLOT_TOTAL_NODES}" = x"yes" ]; then
            if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.nodes-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.nodes-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.nodes-median.txt" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.nodes-scattered.txt" -nt "${DATA}.gz" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.nodes-average.txt" -nt "${DATA}.gz" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.nodes-median.txt" -nt "${DATA}.gz" ]; then
                echo "${program}: [`now`]:   Using existing processed total nodes data";
            else
                compute_total_nodes_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        if [ x"${PLOT_TOTAL_BACKTRACKS}" = x"yes" ]; then
            if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.backtracks-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.backtracks-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.backtracks-median.txt" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.backtracks-scattered.txt" -nt "${DATA}.gz" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.backtracks-average.txt" -nt "${DATA}.gz" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.backtracks-median.txt" -nt "${DATA}.gz" ]; then
                echo "${program}: [`now`]:   Using existing processed total backtracks data";
            else
                compute_total_backtracks_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        if [ x"${PLOT_TOTAL_LEAVES}" = x"yes" ]; then
            if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.leaves-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.leaves-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.leaves-median.txt" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.leaves-scattered.txt" -nt "${DATA}.gz" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.leaves-average.txt" -nt "${DATA}.gz" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.leaves-median.txt" -nt "${DATA}.gz" ]; then
                echo "${program}: [`now`]:   Using existing processed total leaves data";
            else
                compute_total_leaves_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        if [ x"${PLOT_TOTAL_HEURISTIC_MISTAKES}" = x"yes" ]; then
            if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.vhms-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.vhms-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.vhms-median.txt" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.vhms-scattered.txt" -nt "${DATA}.gz" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.vhms-average.txt" -nt "${DATA}.gz" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.vhms-median.txt" -nt "${DATA}.gz" ]; then
                echo "${program}: [`now`]:   Using existing processed total heuristic mistakes data";
            else
                compute_total_heuristic_mistakes_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        if [ x"${PLOT_OVERALL_NODES_IMPROVEMENT_RATIO}" = x"yes" ]; then
            if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.onir-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.onir-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.onir-median.txt" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.onir-scattered.txt" -nt "${DATA}.gz" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.onir-average.txt" -nt "${DATA}.gz" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.onir-median.txt" -nt "${DATA}.gz" ]; then
                echo "${program}: [`now`]:   Using existing processed overall nodes improvement ratio data";
            else
                compute_overall_nodes_improvement_ratio_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        if [ x"${PLOT_OVERALL_ACTUAL_NUMBER_OF_NODES}" = x"yes" ]; then
            if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.oann-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.oann-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.oann-median.txt" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.oann-scattered.txt" -nt "${DATA}.gz" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.oann-average.txt" -nt "${DATA}.gz" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.oann-median.txt" -nt "${DATA}.gz" ]; then
                echo "${program}: [`now`]:   Using existing processed overall actual number of nodes data";
            else
                compute_overall_actual_number_of_nodes_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        if [ x"${PLOT_OVERALL_SHORTER_NUMBER_OF_NODES}" = x"yes" ]; then
            if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.osnn-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.osnn-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.osnn-median.txt" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.osnn-scattered.txt" -nt "${DATA}.gz" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.osnn-average.txt" -nt "${DATA}.gz" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.osnn-median.txt" -nt "${DATA}.gz" ]; then
                echo "${program}: [`now`]:   Using existing processed overall shorter number of nodes data";
            else
                compute_overall_shorter_number_of_nodes_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        if [ x"${PLOT_MISTAKE_ACTUAL_SHORTER_NUMBER_OF_NODES}" = x"yes" ]; then
            if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.masnn-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.masnn-scattered.txt" -nt "${DATA}.gz" ]; then
                echo "${program}: [`now`]:   Using existing processed mistake actual/shorter number of nodes data";
            else
                compute_mistake_actual_shorter_nodes_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        if [ x"${PLOT_OPTIMISTIC_SEARCH_FAILURES}" = x"yes" ]; then
            if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.osfs.txt" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.osfs.txt" -nt "${DATA}.gz" ]; then
                echo "${program}: [`now`]:   Using existing processed optimistic search failures data";
            else
                compute_optimistic_search_failure_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        if [ x"${PLOT_NODES_PER_DEPTH}" = x"yes" ]; then
            if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.x-y-btpd-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-y-btpd-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-y-btpd-median.txt" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-y-btpd-scattered.txt" -nt "${DATA}.gz" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-y-btpd-average.txt" -nt "${DATA}.gz" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-y-btpd-median.txt" -nt "${DATA}.gz" ]; then
                echo "${program}: [`now`]:   Using existing processed nodes/depth data";
            else
                compute_nodes_per_depth_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        if [ x"${PLOT_HEURISTIC_MISTAKES_PER_DEPTH}" = x"yes" ]; then
            if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.x-y-hmpd-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-y-hmpd-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-y-hmpd-median.txt" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-y-hmpd-scattered.txt" -nt "${DATA}.gz" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-y-hmpd-average.txt" -nt "${DATA}.gz" -a\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-y-hmpd-median.txt" -nt "${DATA}.gz" ]; then
                echo "${program}: [`now`]:   Using existing processed heuristic mistakes/depth data";
            else
                compute_heuristic_mistakes_per_depth_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        detect_x_range;

        if [ x"${PLOT_KAPPA}" = x"yes" ]; then
            detect_kappa_range;
        fi;
        if [ x"${PLOT_TIME}" = x"yes" ]; then
            detect_scattered_time_range;
            detect_average_time_range;
            detect_median_time_range;
        fi;
        if [ x"${PLOT_CONSTRAINT_CHECKS}" = x"yes" ]; then
            detect_scattered_constraint_checks_range;
            detect_average_constraint_checks_range;
            detect_median_constraint_checks_range;
        fi;
        if [ x"${PLOT_TOTAL_NODES}" = x"yes" ]; then
            detect_scattered_total_nodes_range;
            detect_average_total_nodes_range;
            detect_median_total_nodes_range;
        fi;
        if [ x"${PLOT_TOTAL_BACKTRACKS}" = x"yes" ]; then
            detect_scattered_total_backtracks_range;
            detect_average_total_backtracks_range;
            detect_median_total_backtracks_range;
        fi;
        if [ x"${PLOT_TOTAL_LEAVES}" = x"yes" ]; then
            detect_scattered_total_leaves_range;
            detect_average_total_leaves_range;
            detect_median_total_leaves_range;
        fi;
        if [ x"${PLOT_TOTAL_HEURISTIC_MISTAKES}" = x"yes" ]; then
            detect_scattered_total_heuristic_mistakes_range;
            detect_average_total_heuristic_mistakes_range;
            detect_median_total_heuristic_mistakes_range;
        fi;
        if [ x"${PLOT_OVERALL_NODES_IMPROVEMENT_RATIO}" = x"yes" ]; then
            detect_scattered_overall_nodes_improvement_ratio_range;
            detect_average_overall_nodes_improvement_ratio_range;
            detect_median_overall_nodes_improvement_ratio_range;
        fi;
        if [ x"${PLOT_OVERALL_ACTUAL_NUMBER_OF_NODES}" = x"yes" ]; then
            detect_scattered_overall_actual_number_of_nodes_range;
            detect_average_overall_actual_number_of_nodes_range;
            detect_median_overall_actual_number_of_nodes_range;
        fi;
        if [ x"${PLOT_OVERALL_SHORTER_NUMBER_OF_NODES}" = x"yes" ]; then
            detect_scattered_overall_shorter_number_of_nodes_range;
            detect_average_overall_shorter_number_of_nodes_range;
            detect_median_overall_shorter_number_of_nodes_range;
        fi;
        if [ x"${PLOT_OPTIMISTIC_SEARCH_FAILURES}" = x"yes" ]; then
            detect_optimistic_search_failures_range;
        fi;

        if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.solutions-scattered.txt" -a\
             -f "${CACHE}/${EXPERIMENT2D_NAME}.solutions-average.txt" -a\
             -f "${CACHE}/${EXPERIMENT2D_NAME}.solutions-median.txt" -a\
             "${CACHE}/${EXPERIMENT2D_NAME}.solutions-scattered.txt" -nt "${DATA}.gz" -a\
             "${CACHE}/${EXPERIMENT2D_NAME}.solutions-average.txt" -nt "${DATA}.gz" -a\
             "${CACHE}/${EXPERIMENT2D_NAME}.solutions-median.txt" -nt "${DATA}.gz" ]; then
            echo "${program}: [`now`]:   Using existing processed solution data";
        else
            prepare_solution_data "${CACHE}/${EXPERIMENT2D_NAME}";
        fi;

        check_configuration "${CACHE}/${EXPERIMENT2D_NAME}";

        if test x"${BRANCHING}" = x"idc" -o x"${BRANCHING}" = x"idcmc"; then
            FACTOR=`zgrep Fact ${DATA}|head -n1|cut -d: -f2|sed 's/        \| //g'`;
            WS=`zgrep spots ${DATA}|head -n1|cut -d: -f2|sed 's/        \| //g'`;
            EXTRA_NAME="-${FACTOR}-${WS}";
            EXTRA_TITLE=" [cf: ${FACTOR}] [ws: ${WS}]";
        else
            EXTRA_NAME="";
            EXTRA_TITLE="";
        fi;

        # Create the .solutions-*.txt files as the ones that have the fewest timeouts.
        timeouts=`zgrep timeout ${DATA} | wc -l | sed 's/ //g'`;
        echo -n "${program}: [`now`]:   ${timeouts} timeouts in ${CACHE}/${EXPERIMENT2D_NAME}";
        if [ ${timeouts} -lt ${MIN_TIMEOUTS} ]; then
            MIN_TIMEOUTS=${timeouts};
            ${MERGE_EXE}\
                "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt"\
                "${CACHE}/${EXPERIMENT2D_NAME}.solutions-scattered.txt"\
                > "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-scattered.txt";
            ${MERGE_EXE}\
                "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt"\
                "${CACHE}/${EXPERIMENT2D_NAME}.solutions-average.txt"\
                > "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-average.txt";
            ${MERGE_EXE}\
                "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt"\
                "${CACHE}/${EXPERIMENT2D_NAME}.solutions-median.txt"\
                > "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-median.txt";
            echo " (fewest timeouts so far)";
        else
            echo;
        fi;

        # Create the kappa input data file.
        if [ x"${PLOT_KAPPA}" = x"yes" ]; then
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-kappa.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-kappa.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-kappa.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.kappa.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-kappa.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.kappa.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-kappa.txt";
                fix_x_kappa_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        # Create the time input data file.
        if [ x"${PLOT_TIME}" = x"yes" ]; then
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-time-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-time-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-time-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.time-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-time-scattered.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.time-scattered.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-time-scattered.txt";
                fix_x_time_data "${CACHE}/${EXPERIMENT2D_NAME}" "scattered";
            fi;
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-time-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-time-average.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-time-average.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.time-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-time-average.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.time-average.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-time-average.txt";
                fix_x_time_data "${CACHE}/${EXPERIMENT2D_NAME}" "average";
            fi;
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-time-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-time-median.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-time-median.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.time-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-time-median.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.time-median.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-time-median.txt";
                fix_x_time_data "${CACHE}/${EXPERIMENT2D_NAME}" "median";
            fi;
        fi;

        # Create the constraint checks input data file.
        if [ x"${PLOT_CONSTRAINT_CHECKS}" = x"yes" ]; then
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-ccks-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-ccks-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-ccks-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.ccks-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-ccks-scattered.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.ccks-scattered.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-ccks-scattered.txt";
                fix_x_constraint_checks_data "${CACHE}/${EXPERIMENT2D_NAME}" "scattered";
            fi;
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-ccks-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-ccks-average.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-ccks-average.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.ccks-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-ccks-average.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.ccks-average.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-ccks-average.txt";
                fix_x_constraint_checks_data "${CACHE}/${EXPERIMENT2D_NAME}" "average";
            fi;
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-ccks-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-ccks-median.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-ccks-median.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.ccks-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-ccks-median.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.ccks-median.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-ccks-median.txt";
                fix_x_constraint_checks_data "${CACHE}/${EXPERIMENT2D_NAME}" "median";
            fi;
            if [ x"${PLOT_TIME}" = x"yes" ]; then
	        if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.time-ccks-scattered.txt" -o\
                     "${CACHE}/${EXPERIMENT2D_NAME}.time-ccks-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.time-scattered.txt" -o\
                     "${CACHE}/${EXPERIMENT2D_NAME}.time-ccks-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.ccks-scattered.txt" -o\
                     "${CACHE}/${EXPERIMENT2D_NAME}.time-ccks-scattered.txt" -ot "${DATA}.gz" ]; then
                    ${MERGE_EXE}\
                        "${CACHE}/${EXPERIMENT2D_NAME}.time-scattered.txt"\
                        "${CACHE}/${EXPERIMENT2D_NAME}.ccks-scattered.txt"\
                        > "${CACHE}/${EXPERIMENT2D_NAME}.time-ccks-scattered.txt";
                    fix_time_constraint_checks_data "${CACHE}/${EXPERIMENT2D_NAME}";
                fi;
	    fi;
        fi;

        # Create the nodes input data file.
        if [ x"${PLOT_TOTAL_NODES}" = x"yes" ]; then
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-nodes-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-nodes-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-nodes-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.nodes-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-nodes-scattered.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.nodes-scattered.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-nodes-scattered.txt";
                fix_x_total_nodes_data "${CACHE}/${EXPERIMENT2D_NAME}" "scattered";
            fi;
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-nodes-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-nodes-average.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-nodes-average.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.nodes-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-nodes-average.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.nodes-average.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-nodes-average.txt";
                fix_x_total_nodes_data "${CACHE}/${EXPERIMENT2D_NAME}" "average";
            fi;
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-nodes-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-nodes-median.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-nodes-median.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.nodes-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-nodes-median.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.nodes-median.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-nodes-median.txt";
                fix_x_total_nodes_data "${CACHE}/${EXPERIMENT2D_NAME}" "median";
            fi;
            if [ x"${PLOT_TIME}" = x"yes" ]; then
                if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.time-nodes-scattered.txt" -o\
                     "${CACHE}/${EXPERIMENT2D_NAME}.time-nodes-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.time-scattered.txt" -o\
                     "${CACHE}/${EXPERIMENT2D_NAME}.time-nodes-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.nodes-scattered.txt" -o\
                     "${CACHE}/${EXPERIMENT2D_NAME}.time-nodes-scattered.txt" -ot "${DATA}.gz" ]; then
                    ${MERGE_EXE}\
                        "${CACHE}/${EXPERIMENT2D_NAME}.time-scattered.txt"\
                        "${CACHE}/${EXPERIMENT2D_NAME}.nodes-scattered.txt"\
                        > "${CACHE}/${EXPERIMENT2D_NAME}.time-nodes-scattered.txt";
                    fix_time_total_nodes_data "${CACHE}/${EXPERIMENT2D_NAME}";
                fi;
	    fi;
        fi;

        # Create the backtracks input data file.
        if [ x"${PLOT_TOTAL_BACKTRACKS}" = x"yes" ]; then
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-backtracks-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-backtracks-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-backtracks-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.backtracks-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-backtracks-scattered.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.backtracks-scattered.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-backtracks-scattered.txt";
                fix_x_total_backtracks_data "${CACHE}/${EXPERIMENT2D_NAME}" "scattered";
            fi;
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-backtracks-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-backtracks-average.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-backtracks-average.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.backtracks-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-backtracks-average.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.backtracks-average.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-backtracks-average.txt";
                fix_x_total_backtracks_data "${CACHE}/${EXPERIMENT2D_NAME}" "average";
            fi;
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-backtracks-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-backtracks-median.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-backtracks-median.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.backtracks-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-backtracks-median.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.backtracks-median.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-backtracks-median.txt";
                fix_x_total_backtracks_data "${CACHE}/${EXPERIMENT2D_NAME}" "median";
            fi;
            if [ x"${PLOT_TIME}" = x"yes" ]; then
                if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.time-backtracks-scattered.txt" -o\
                     "${CACHE}/${EXPERIMENT2D_NAME}.time-backtracks-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.time-scattered.txt" -o\
                     "${CACHE}/${EXPERIMENT2D_NAME}.time-backtracks-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.backtracks-scattered.txt" -o\
                     "${CACHE}/${EXPERIMENT2D_NAME}.time-backtracks-scattered.txt" -ot "${DATA}.gz" ]; then
                    ${MERGE_EXE}\
                        "${CACHE}/${EXPERIMENT2D_NAME}.time-scattered.txt"\
                        "${CACHE}/${EXPERIMENT2D_NAME}.backtracks-scattered.txt"\
                        > "${CACHE}/${EXPERIMENT2D_NAME}.time-backtracks-scattered.txt";
                    fix_time_total_backtracks_data "${CACHE}/${EXPERIMENT2D_NAME}";
                fi;
	    fi;
        fi;

        # Create the leaves input data file.
        if [ x"${PLOT_TOTAL_LEAVES}" = x"yes" ]; then
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-leaves-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-leaves-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-leaves-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.leaves-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-leaves-scattered.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.leaves-scattered.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-leaves-scattered.txt";
                fix_x_total_leaves_data "${CACHE}/${EXPERIMENT2D_NAME}" "scattered";
            fi;
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-leaves-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-leaves-average.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-leaves-average.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.leaves-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-leaves-average.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.leaves-average.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-leaves-average.txt";
                fix_x_total_leaves_data "${CACHE}/${EXPERIMENT2D_NAME}" "average";
            fi;
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-leaves-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-leaves-median.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-leaves-median.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.leaves-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-leaves-median.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.leaves-median.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-leaves-median.txt";
                fix_x_total_leaves_data "${CACHE}/${EXPERIMENT2D_NAME}" "median";
            fi;
            if [ x"${PLOT_TIME}" = x"yes" ]; then
                if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.time-leaves-scattered.txt" -o\
                     "${CACHE}/${EXPERIMENT2D_NAME}.time-leaves-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.time-scattered.txt" -o\
                     "${CACHE}/${EXPERIMENT2D_NAME}.time-leaves-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.leaves-scattered.txt" -o\
                     "${CACHE}/${EXPERIMENT2D_NAME}.time-leaves-scattered.txt" -ot "${DATA}.gz" ]; then
                    ${MERGE_EXE}\
                        "${CACHE}/${EXPERIMENT2D_NAME}.time-scattered.txt"\
                        "${CACHE}/${EXPERIMENT2D_NAME}.leaves-scattered.txt"\
                        > "${CACHE}/${EXPERIMENT2D_NAME}.time-leaves-scattered.txt";
                    fix_time_total_leaves_data "${CACHE}/${EXPERIMENT2D_NAME}";
                fi;
	    fi;
        fi;

        # Create the value ordering heuristic mistakes input data file.
        if [ x"${PLOT_TOTAL_HEURISTIC_MISTAKES}" = x"yes" ]; then
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-vhms-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-vhms-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-vhms-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.vhms-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-vhms-scattered.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.vhms-scattered.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-vhms-scattered.txt";
                fix_x_total_heuristic_mistakes_data "${CACHE}/${EXPERIMENT2D_NAME}" "scattered";
            fi;
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-vhms-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-vhms-average.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-vhms-average.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.vhms-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-vhms-average.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.vhms-average.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-vhms-average.txt";
                fix_x_total_heuristic_mistakes_data "${CACHE}/${EXPERIMENT2D_NAME}" "average";
            fi;
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-vhms-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-vhms-median.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-vhms-median.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.vhms-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-vhms-median.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.vhms-median.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-vhms-median.txt";
                fix_x_total_heuristic_mistakes_data "${CACHE}/${EXPERIMENT2D_NAME}" "median";
            fi;
            if [ x"${PLOT_TIME}" = x"yes" ]; then
                if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.time-vhms-scattered.txt" -o\
                     "${CACHE}/${EXPERIMENT2D_NAME}.time-vhms-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.time-scattered.txt" -o\
                     "${CACHE}/${EXPERIMENT2D_NAME}.time-vhms-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.vhms-scattered.txt" -o\
                     "${CACHE}/${EXPERIMENT2D_NAME}.time-vhms-scattered.txt" -ot "${DATA}.gz" ]; then
                    ${MERGE_EXE}\
                        "${CACHE}/${EXPERIMENT2D_NAME}.time-scattered.txt"\
                        "${CACHE}/${EXPERIMENT2D_NAME}.vhms-scattered.txt"\
                        > "${CACHE}/${EXPERIMENT2D_NAME}.time-vhms-scattered.txt";
                    fix_time_total_heuristic_mistakes_data "${CACHE}/${EXPERIMENT2D_NAME}";
                fi;
	    fi;
        fi;

        # Create the overall nodes improvement ratio data file.
        if [ x"${PLOT_OVERALL_NODES_IMPROVEMENT_RATIO}" = x"yes" ]; then
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-onir-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-onir-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-onir-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.onir-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-onir-scattered.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.onir-scattered.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-onir-scattered.txt";
                fix_x_overall_nodes_improvement_ratio_data "${CACHE}/${EXPERIMENT2D_NAME}" "scattered";
            fi;
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-onir-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-onir-average.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-onir-average.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.onir-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-onir-average.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.onir-average.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-onir-average.txt";
                fix_x_overall_nodes_improvement_ratio_data "${CACHE}/${EXPERIMENT2D_NAME}" "average";
            fi;
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-onir-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-onir-median.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-onir-median.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.onir-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-onir-median.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.onir-median.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-onir-median.txt";
                fix_x_overall_nodes_improvement_ratio_data "${CACHE}/${EXPERIMENT2D_NAME}" "median";
            fi;
            if [ x"${PLOT_TIME}" = x"yes" ]; then
                if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.time-onir-scattered.txt" -o\
                     "${CACHE}/${EXPERIMENT2D_NAME}.time-onir-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.time-scattered.txt" -o\
                     "${CACHE}/${EXPERIMENT2D_NAME}.time-onir-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.onir-scattered.txt" -o\
                     "${CACHE}/${EXPERIMENT2D_NAME}.time-onir-scattered.txt" -ot "${DATA}.gz" ]; then
                    ${MERGE_EXE}\
                        "${CACHE}/${EXPERIMENT2D_NAME}.time-scattered.txt"\
                        "${CACHE}/${EXPERIMENT2D_NAME}.onir-scattered.txt"\
                        > "${CACHE}/${EXPERIMENT2D_NAME}.time-onir-scattered.txt";
                    fix_time_overall_nodes_improvement_ratio_data "${CACHE}/${EXPERIMENT2D_NAME}";
                fi;
	    fi;
	fi;

        if [ x"${PLOT_OVERALL_ACTUAL_NUMBER_OF_NODES}" = x"yes" ]; then
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-oann-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-oann-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-oann-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.oann-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-oann-scattered.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.oann-scattered.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-oann-scattered.txt";
                fix_x_overall_actual_number_of_nodes_data "${CACHE}/${EXPERIMENT2D_NAME}" "scattered";
            fi;
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-oann-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-oann-average.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-oann-average.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.oann-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-oann-average.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.oann-average.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-oann-average.txt";
                fix_x_overall_actual_number_of_nodes_data "${CACHE}/${EXPERIMENT2D_NAME}" "average";
            fi;
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-oann-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-oann-median.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-oann-median.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.oann-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-oann-median.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.oann-median.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-oann-median.txt";
                fix_x_overall_actual_number_of_nodes_data "${CACHE}/${EXPERIMENT2D_NAME}" "median";
            fi;
            if [ x"${PLOT_TIME}" = x"yes" ]; then
                if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.time-oann-scattered.txt" -o\
                     "${CACHE}/${EXPERIMENT2D_NAME}.time-oann-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.time-scattered.txt" -o\
                     "${CACHE}/${EXPERIMENT2D_NAME}.time-oann-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.oann-scattered.txt" -o\
                     "${CACHE}/${EXPERIMENT2D_NAME}.time-oann-scattered.txt" -ot "${DATA}.gz" ]; then
                    ${MERGE_EXE}\
                        "${CACHE}/${EXPERIMENT2D_NAME}.time-scattered.txt"\
                        "${CACHE}/${EXPERIMENT2D_NAME}.oann-scattered.txt"\
                        > "${CACHE}/${EXPERIMENT2D_NAME}.time-oann-scattered.txt";
                    fix_time_overall_actual_number_of_nodes_data "${CACHE}/${EXPERIMENT2D_NAME}";
                fi;
	    fi;
	fi;

        if [ x"${PLOT_OVERALL_SHORTER_NUMBER_OF_NODES}" = x"yes" ]; then
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-osnn-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-osnn-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-osnn-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.osnn-scattered.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-osnn-scattered.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.osnn-scattered.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-osnn-scattered.txt";
                fix_x_overall_shorter_number_of_nodes_data "${CACHE}/${EXPERIMENT2D_NAME}" "scattered";
            fi;
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-osnn-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-osnn-average.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-osnn-average.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.osnn-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-osnn-average.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.osnn-average.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-osnn-average.txt";
                fix_x_overall_shorter_number_of_nodes_data "${CACHE}/${EXPERIMENT2D_NAME}" "average";
            fi;
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-osnn-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-osnn-median.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-osnn-median.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.osnn-median.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-osnn-median.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.osnn-median.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-osnn-median.txt";
                fix_x_overall_shorter_number_of_nodes_data "${CACHE}/${EXPERIMENT2D_NAME}" "median";
            fi;
            if [ x"${PLOT_TIME}" = x"yes" ]; then
                if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.time-osnn-scattered.txt" -o\
                     "${CACHE}/${EXPERIMENT2D_NAME}.time-osnn-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.time-scattered.txt" -o\
                     "${CACHE}/${EXPERIMENT2D_NAME}.time-osnn-scattered.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.osnn-scattered.txt" -o\
                     "${CACHE}/${EXPERIMENT2D_NAME}.time-osnn-scattered.txt" -ot "${DATA}.gz" ]; then
                    ${MERGE_EXE}\
                        "${CACHE}/${EXPERIMENT2D_NAME}.time-scattered.txt"\
                        "${CACHE}/${EXPERIMENT2D_NAME}.osnn-scattered.txt"\
                        > "${CACHE}/${EXPERIMENT2D_NAME}.time-osnn-scattered.txt";
                    fix_time_overall_shorter_number_of_nodes_data "${CACHE}/${EXPERIMENT2D_NAME}";
                fi;
	    fi;
	fi;

        # Create the optimism input data file.
        if [ x"${PLOT_OPTIMISTIC_SEARCH_FAILURES}" = x"yes" ]; then
            if [ ! -f "${CACHE}/${EXPERIMENT2D_NAME}.x-osfs.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-osfs.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-osfs.txt" -ot "${CACHE}/${EXPERIMENT2D_NAME}.osfs.txt" -o\
                 "${CACHE}/${EXPERIMENT2D_NAME}.x-osfs.txt" -ot "${DATA}.gz" ]; then
                ${MERGE_EXE}\
                    "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt"\
                    "${CACHE}/${EXPERIMENT2D_NAME}.osfs.txt"\
                    > "${CACHE}/${EXPERIMENT2D_NAME}.x-osfs.txt";
                fix_x_optimistic_search_failures_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        if [ x"${TIGHTNESS}" = x"" ]; then
            continue;
        fi;

        # Create 2 files containing the tightness on a number of lines
        # equal to ${ITERATIONS} and ${ITERATIONS} * ${RUNS}, to be
        # used in creating 3D data files.
        if [ "${DATA}.gz" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-scattered.txt" ]; then
            n=0;
	    max=`expr ${ITERATIONS} \* ${RUNS}`;
            rm -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-scattered.txt";
            while [ ${n} -ne ${max} ]; do
                echo ${TIGHTNESS} >> "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-scattered.txt";
                n=$((n + 1));
            done;
        fi;
        if [ "${DATA}.gz" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-average.txt" ]; then
            n=0;
	    max=${ITERATIONS};
            rm -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-average.txt";
            while [ ${n} -ne ${max} ]; do
                echo ${TIGHTNESS} >> "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-average.txt";
                n=$((n + 1));
            done;
        fi;
	cp "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-average.txt"\
           "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-median.txt";

        if [ x"${PLOT_KAPPA}" = x"yes" ]; then
            if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-kappa.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-kappa.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-kappa.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.kappa.txt" ]; then
                 echo "${program}: [`now`]:   Using existing processed 3D kappa data";
            else
                prepare_3d_kappa_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        if [ x"${PLOT_TIME}" = x"yes" ]; then
            if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-median.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-time-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-time-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-time-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-time-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-time-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-time-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-time-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.time-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-time-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.time-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-time-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.time-median.txt" ]; then
                 echo "${program}: [`now`]:   Using existing processed 3D time data";
            else
                prepare_3d_time_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        if [ x"${PLOT_CONSTRAINT_CHECKS}" = x"yes" ]; then
            if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-median.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-ccks-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-ccks-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-ccks-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-ccks-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-ccks-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-ccks-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-ccks-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.ccks-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-ccks-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.ccks-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-ccks-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.ccks-median.txt" ]; then
                 echo "${program}: [`now`]:   Using existing processed 3D constraint checks data";
            else
                prepare_3d_constraint_checks_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        if [ x"${PLOT_TOTAL_NODES}" = x"yes" ]; then
            if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-median.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-nodes-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-nodes-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-nodes-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-nodes-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-nodes-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-nodes-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-nodes-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.nodes-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-nodes-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.nodes-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-nodes-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.nodes-median.txt" ]; then
                 echo "${program}: [`now`]:   Using existing processed 3D nodes data";
            else
                prepare_3d_total_nodes_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        if [ x"${PLOT_TOTAL_BACKTRACKS}" = x"yes" ]; then
            if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-median.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-backtracks-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-backtracks-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-backtracks-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-backtracks-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-backtracks-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-backtracks-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-backtracks-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.backtracks-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-backtracks-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.backtracks-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-backtracks-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.backtracks-median.txt" ]; then
                 echo "${program}: [`now`]:   Using existing processed 3D backtracks data";
            else
                prepare_3d_total_backtracks_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        if [ x"${PLOT_TOTAL_LEAVES}" = x"yes" ]; then
            if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-median.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-leaves-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-leaves-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-leaves-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-leaves-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-leaves-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-leaves-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-leaves-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.leaves-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-leaves-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.leaves-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-leaves-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.leaves-median.txt" ]; then
                 echo "${program}: [`now`]:   Using existing processed 3D leaves data";
            else
                prepare_3d_total_leaves_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        if [ x"${PLOT_TOTAL_HEURISTIC_MISTAKES}" = x"yes" ]; then
            if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-median.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-vhms-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-vhms-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-vhms-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-vhms-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-vhms-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-vhms-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-vhms-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.vhms-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-vhms-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.vhms-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-vhms-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.vhms-median.txt" ]; then
                 echo "${program}: [`now`]:   Using existing processed 3D heuristic mistakes data";
            else
                prepare_3d_total_heuristic_mistakes_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        if [ x"${PLOT_OVERALL_NODES_IMPROVEMENT_RATIO}" = x"yes" ]; then
            if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-median.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-onir-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-onir-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-onir-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-onir-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-onir-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-onir-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-onir-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.onir-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-onir-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.onir-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-onir-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.onir-median.txt" ]; then
                 echo "${program}: [`now`]:   Using existing processed 3D overall nodes improvement ratio data";
            else
                prepare_3d_overall_nodes_improvement_ratio_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        if [ x"${PLOT_OVERALL_ACTUAL_NUMBER_OF_NODES}" = x"yes" ]; then
            if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-median.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-oann-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-oann-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-oann-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-oann-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-oann-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-oann-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-oann-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.oann-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-oann-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.oann-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-oann-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.oann-median.txt" ]; then
                 echo "${program}: [`now`]:   Using existing processed 3D overall actual number of nodes data";
            else
                prepare_3d_overall_actual_number_of_nodes_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        if [ x"${PLOT_OVERALL_SHORTER_NUMBER_OF_NODES}" = x"yes" ]; then
            if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-median.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-osnn-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-osnn-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-osnn-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-osnn-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-osnn-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-osnn-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-median.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-osnn-scattered.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.osnn-scattered.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-osnn-average.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.osnn-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-osnn-median.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.osnn-median.txt" ]; then
                 echo "${program}: [`now`]:   Using existing processed 3D overall shorter number of nodes data";
            else
                prepare_3d_overall_shorter_number_of_nodes_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;

        if [ x"${PLOT_OPTIMISTIC_SEARCH_FAILURES}" = x"yes" ]; then
            if [ -f "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed.txt" -a\
                 -f "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-osfs.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.n-fixed.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-osfs.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.x-average.txt" -a\
                 "${CACHE}/${EXPERIMENT3D_NAME}.x-y-osfs.txt" -nt "${CACHE}/${EXPERIMENT2D_NAME}.osfs.txt" ]; then
                 echo "${program}: [`now`]:   Using existing processed 3D optimism data";
            else
                prepare_3d_optimistic_search_failures_data "${CACHE}/${EXPERIMENT2D_NAME}";
            fi;
        fi;
    done;
}


function check_fixed_parameter
{
    # See if all the experiments used the same fixed parameter
    # (density or tightness).  If they did, plot the solution
    # found/!found line.
    REFERENCE=`ls "${CACHE}"/*.fixed.txt | head -n1`;
    SOLUTION_PLOT="yes";
    for i in "${CACHE}"/*.fixed.txt; do
        cmp ${i} ${REFERENCE} >/dev/null 2>&1;
        if [ $? -ne 0 ]; then
            SOLUTION_PLOT="no";
        fi;
    done;
}


function initialize_gplt_file
{
    local file="${1}";
    local type="${2}";
    local axis="${3}";
    local line;

    rm -f "${file}";
    echo "set grid" >> "${file}";
    echo "set size ${PS_SIZE}" >> "${file}";
    echo "set terminal postscript color" >> "${file}";
    echo -n "set title \"Variables = ${VARIABLES}, " >> "${file}";
    echo -n "Domain Size = ${DOMAIN_SIZE}, " >> "${file}";
    echo "Runs = ${RUNS}\"" >> "${file}";

    if [ x"${type}" = x"3d" ]; then
        echo "set contour both" >> "${file}";
        echo "show contour" >> "${file}";
    fi;

    if [ x"${LOGARITHMIC_SCALE}" = x"yes" ]; then
        LOGARITHMIC_SCALE_COMMENT="";
    else
        LOGARITHMIC_SCALE_COMMENT="#";
    fi;

    if [ x"${axis}" == x"x" -o\
         x"${axis}" == x"y" -o\
         x"${axis}" == x"z" ]; then
        echo "${LOGARITHMIC_SCALE_COMMENT}set logscale ${axis}" >> ${file};
    fi;
}


function finalize_gplt_file
{
    local file="${1}";
    local type="${2}";
    local name="${3}";
    local line;

    if [ x"${type}" = x"3d" ]; then
        line="lines";
    else
        line="linespoints";
    fi;

    if [ ${PREVIEW_TIME} -eq 0 ]; then
        PREVIEW_COMMENT="#";
    else
        PREVIEW_COMMENT="";
    fi;

    echo "${PREVIEW_COMMENT}set terminal x11" >> "${file}";
    echo "${PREVIEW_COMMENT}set data style ${line}" >> "${file}";
    echo "${PREVIEW_COMMENT}set size 1,1" >> "${file}";
    echo "${PREVIEW_COMMENT}replot" >> "${file}";
    echo "${PREVIEW_COMMENT}pause ${PREVIEW_TIME}" >> "${file}";
    cat "${file}" |
        gnuplot > "experiment${type}_${PLOT_NAME}.${name}.ps" 2>/dev/null &
}


function x_plot_kappa
{
    echo -n "${program}: [`now`]: Plotting (2D) kappa";
    echo -n " as f(`echo ${X_VARIABLE} | tr [:upper:] [:lower:]`)...";
    echo " (detached, on for ${PREVIEW_TIME} seconds)";

    ls "${CACHE}"/*."x-kappa.txt" >/dev/null 2>&1;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]:   Nothing to do";
        return;
    fi;

    YES=`echo "${MAX_KAPPA} + ${MAX_KAPPA} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    NO=`echo "${MIN_KAPPA} - ${MAX_KAPPA} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;

    cat "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-average.txt" |
      sed "s/ZERO/${NO}/g" |
      sed "s/ONE/${YES}/g" >\
      "${CACHE}/experiment2d_${PLOT_NAME}.kappa.x-solutions-average.txt";

    check_fixed_parameter;

    OUT="experiment2d_${PLOT_NAME}.kappa.gplt";
    initialize_gplt_file "${OUT}" "2d" "y";

    echo "set xlabel '${X_VARIABLE}'" >> "${OUT}";
    echo "set ylabel 'Kappa'" >> "${OUT}";

    echo "plot\\" >> "${OUT}";
    unset COMMA;
    for i in "${CACHE}"/*."x-kappa.txt"; do
        o=`echo ${i} | sed s/[.]x-kappa//`;
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        echo "    '${i}'\\" >> "${OUT}";
        echo -n "        title '`${ZCAT_EXE} \"${o}\" | grep -m1 \"Search algorithm\" | sed s/.*\(// | sed s/\).*//`" >> "${OUT}";
        echo -n "; "`echo "${i}" | sed s/[.]x-kappa/.fixed/ | xargs cat` >> "${OUT}";
        echo "; "`echo "${i}" | sed s/[.]x-kappa/.heuristics/ | xargs cat`"'\\" >> "${OUT}";
	echo -n "        with linespoints" >> "${OUT}";
        COMMA=",";
    done;
    if [ x"${SOLUTION_PLOT}" = x"yes" ]; then
        echo ",\\" >> "${OUT}";
        echo "    '${CACHE}/experiment2d_${PLOT_NAME}.kappa.x-solutions-average.txt'\\" >> "${OUT}";
        echo "        title 'HIGH=solution found, LOW=no solution'\\" >> "${OUT}";
        echo "        with points" >> "${OUT}";
    else
        echo >> "${OUT}";
    fi;

    finalize_gplt_file "${OUT}" "2d" "kappa";
}


function x_plot_time
{
    echo -n "${program}: [`now`]: Plotting (2D) ${1} time";
    echo -n " as f(`echo ${X_VARIABLE} | tr [:upper:] [:lower:]`)...";
    echo " (detached, on for ${PREVIEW_TIME} seconds)";

    ls "${CACHE}"/*."x-time-${1}.txt" >/dev/null 2>&1;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]:   Nothing to do";
        return;
    fi;

    if [ x"${1}" = x"scattered" ]; then
        YES=`echo "${MAX_SCATTERED_TIME} + ${MAX_SCATTERED_TIME} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_SCATTERED_TIME} - ${MAX_SCATTERED_TIME} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    elif [ x"${1}" = x"average" ]; then
        YES=`echo "${MAX_AVERAGE_TIME} + ${MAX_AVERAGE_TIME} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_AVERAGE_TIME} - ${MAX_AVERAGE_TIME} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    else
        YES=`echo "${MAX_MEDIAN_TIME} + ${MAX_MEDIAN_TIME} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_MEDIAN_TIME} - ${MAX_MEDIAN_TIME} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    fi;

    cat "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-${1}.txt" |
      sed "s/ZERO/${NO}/g" |
      sed "s/ONE/${YES}/g" >\
      "${CACHE}/experiment2d_${PLOT_NAME}.time.x-solutions-${1}.txt";

    check_fixed_parameter;

    OUT="experiment2d_${PLOT_NAME}.time-${1}.gplt";
    initialize_gplt_file "${OUT}" "2d" "y";

    first=`echo "${1}" | cut -c1 | tr [:lower:] [:upper:]`;
    rest=`echo "${1}" | cut -c2-`;
    echo "set xlabel '${X_VARIABLE}'" >> "${OUT}";
    echo "set ylabel '${first}${rest} Time (milliseconds)'" >> "${OUT}";

    echo "plot\\" >> "${OUT}";
    unset COMMA;
    for i in "${CACHE}"/*."x-time-${1}.txt"; do
        o=`echo ${i} | sed s/[.]x-time-${1}//`;
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        echo "    '${i}'\\" >> "${OUT}";
        echo -n "        title '`${ZCAT_EXE} \"${o}\" | grep -m1 \"Search algorithm\" | sed s/.*\(// | sed s/\).*//`" >> "${OUT}";
        echo -n "; "`echo "${i}" | sed s/[.]x-time-${1}/.fixed/ | xargs cat` >> "${OUT}";
        echo "; "`echo "${i}" | sed s/[.]x-time-${1}/.heuristics/ | xargs cat`"'\\" >> "${OUT}";
        if [ x"${1}" = x"scattered" ]; then
            echo -n "        with points" >> "${OUT}";
        else
            echo -n "        with linespoints" >> "${OUT}";
        fi;
        COMMA=",";
    done;
    if [ x"${SOLUTION_PLOT}" = x"yes" ]; then
        echo ",\\" >> "${OUT}";
        echo "    '${CACHE}/experiment2d_${PLOT_NAME}.time.x-solutions-${1}.txt'\\" >> "${OUT}";
        echo "        title 'HIGH=solution found, LOW=no solution'\\" >> "${OUT}";
        echo "        with points" >> "${OUT}";
    else
        echo >> "${OUT}";
    fi;

    finalize_gplt_file "${OUT}" "2d" "time-${1}";
}


function x_plot_constraint_checks
{
    echo -n "${program}: [`now`]: Plotting (2D) ${1} constraint checks";
    echo -n " as f(`echo ${X_VARIABLE} | tr [:upper:] [:lower:]`)...";
    echo " (detached, on for ${PREVIEW_TIME} seconds)";

    ls "${CACHE}"/*."x-ccks-${1}.txt" >/dev/null 2>&1;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]:   Nothing to do";
        return;
    fi;

    if [ x"${1}" = x"scattered" ]; then
        YES=`echo "${MAX_SCATTERED_CCKS} + ${MAX_SCATTERED_CCKS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_SCATTERED_CCKS} - ${MAX_SCATTERED_CCKS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    elif [ x"${1}" = x"average" ]; then
        YES=`echo "${MAX_AVERAGE_CCKS} + ${MAX_AVERAGE_CCKS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_AVERAGE_CCKS} - ${MAX_AVERAGE_CCKS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    else
        YES=`echo "${MAX_MEDIAN_CCKS} + ${MAX_MEDIAN_CCKS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_MEDIAN_CCKS} - ${MAX_MEDIAN_CCKS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    fi;

    cat "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-${1}.txt" |
      sed "s/ZERO/${NO}/g" |
      sed "s/ONE/${YES}/g" >\
      "${CACHE}/experiment2d_${PLOT_NAME}.ccks.x-solutions-${1}.txt";

    check_fixed_parameter;

    OUT="experiment2d_${PLOT_NAME}.ccks-${1}.gplt";
    initialize_gplt_file "${OUT}" "2d" "y";

    first=`echo "${1}" | cut -c1 | tr [:lower:] [:upper:]`;
    rest=`echo "${1}" | cut -c2-`;
    echo "set xlabel '${X_VARIABLE}'" >> "${OUT}";
    echo "set ylabel '${first}${rest} Constraint Checks'" >> "${OUT}";

    echo "plot\\" >> "${OUT}";
    unset COMMA;
    for i in "${CACHE}"/*."x-ccks-${1}.txt"; do
        o=`echo ${i} | sed s/[.]x-ccks-${1}//`;
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        echo "    '${i}'\\" >> "${OUT}";
        echo -n "        title '`${ZCAT_EXE} \"${o}\" | grep -m1 \"Search algorithm\" | sed s/.*\(// | sed s/\).*//`" >> "${OUT}";
        echo -n "; "`echo "${i}" | sed s/[.]x-ccks-${1}/.fixed/ | xargs cat` >> "${OUT}";
        echo "; "`echo "${i}" | sed s/[.]x-ccks-${1}/.heuristics/ | xargs cat`"'\\" >> "${OUT}";
        if [ x"${1}" = x"scattered" ]; then
            echo -n "        with points" >> "${OUT}";
        else
            echo -n "        with linespoints" >> "${OUT}";
        fi;
        COMMA=",";
    done;
    if [ x"${SOLUTION_PLOT}" = x"yes" ]; then
        echo ",\\" >> "${OUT}";
        echo "    '${CACHE}/experiment2d_${PLOT_NAME}.ccks.x-solutions-${1}.txt'\\" >> "${OUT}";
        echo "        title 'HIGH=solution found, LOW=no solution '\\" >> "${OUT}";
        echo "        with points" >> "${OUT}";
    else
        echo >> "${OUT}";
    fi;

    finalize_gplt_file "${OUT}" "2d" "ccks-${1}";
}


function time_plot_constraint_checks
{
    echo -n "${program}: [`now`]: Plotting (2D) scattered constraint checks";
    echo -n " as f(time)... ";
    echo " (detached, on for ${PREVIEW_TIME} seconds)";

    ls "${CACHE}"/*."time-ccks-scattered.txt" >/dev/null 2>&1;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]:   Nothing to do";
        return;
    fi;

    YES=`echo "${MAX_SCATTERED_CCKS} + ${MAX_SCATTERED_CCKS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    NO=`echo "${MIN_SCATTERED_CCKS} - ${MAX_SCATTERED_CCKS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;

    OUT="experiment2d_${PLOT_NAME}.time-ccks-scattered.gplt";
    initialize_gplt_file "${OUT}" "2d" "y";

    echo "set xlabel 'Time (milliseconds)'" >> "${OUT}";
    echo "set ylabel 'Scattered Constraint Checks'" >> "${OUT}";

    echo "plot\\" >> "${OUT}";
    unset COMMA;
    for i in "${CACHE}"/*."time-ccks-scattered.txt"; do
        o=`echo ${i} | sed s/[.]time-ccks-scattered//`;
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        echo "    '${i}'\\" >> "${OUT}";
        echo -n "        title '`${ZCAT_EXE} \"${o}\" | grep -m1 \"Search algorithm\" | sed s/.*\(// | sed s/\).*//`" >> "${OUT}";
        echo -n "; "`echo "${i}" | sed s/[.]time-ccks-scattered/.fixed/ | xargs cat` >> "${OUT}";
        echo "; "`echo "${i}" | sed s/[.]time-ccks-scattered/.heuristics/ | xargs cat`"'\\" >> "${OUT}";
	echo -n "        with points" >> "${OUT}";
        COMMA=",";
    done;
    echo >> "${OUT}";

    finalize_gplt_file "${OUT}" "2d" "time-ccks-scattered";
}


function x_plot_total_nodes
{
    echo -n "${program}: [`now`]: Plotting (2D) ${1} total nodes";
    echo -n " as f(`echo ${X_VARIABLE} | tr [:upper:] [:lower:]`)...";
    echo " (detached, on for ${PREVIEW_TIME} seconds)";

    ls "${CACHE}"/*."x-nodes-${1}.txt" >/dev/null 2>&1;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]:   Nothing to do";
        return;
    fi;

    if [ x"${1}" = x"scattered" ]; then
        YES=`echo "${MAX_SCATTERED_NODES} + ${MAX_SCATTERED_NODES} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_SCATTERED_NODES} - ${MAX_SCATTERED_NODES} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    elif [ x"${1}" = x"average" ]; then
        YES=`echo "${MAX_AVERAGE_NODES} + ${MAX_AVERAGE_NODES} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_AVERAGE_NODES} - ${MAX_AVERAGE_NODES} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    else
        YES=`echo "${MAX_MEDIAN_NODES} + ${MAX_MEDIAN_NODES} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_MEDIAN_NODES} - ${MAX_MEDIAN_NODES} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    fi;

    cat "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-${1}.txt" |
      sed "s/ZERO/${NO}/g" |
      sed "s/ONE/${YES}/g" >\
      "${CACHE}/experiment2d_${PLOT_NAME}.nodes.x-solutions-${1}.txt";

    check_fixed_parameter;

    OUT="experiment2d_${PLOT_NAME}.nodes-${1}.gplt";
    initialize_gplt_file "${OUT}" "2d" "y";

    first=`echo "${1}" | cut -c1 | tr [:lower:] [:upper:]`;
    rest=`echo "${1}" | cut -c2-`;
    echo "set xlabel '${X_VARIABLE}'" >> "${OUT}";
    echo "set ylabel '${first}${rest} Total Nodes'" >> "${OUT}";

    echo "plot\\" >> "${OUT}";
    unset COMMA;
    for i in "${CACHE}"/*."x-nodes-${1}.txt"; do
        o=`echo ${i} | sed s/[.]x-nodes-${1}//`;
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        echo "    '${i}'\\" >> "${OUT}";
        echo -n "        title '`${ZCAT_EXE} \"${o}\" | grep -m1 \"Search algorithm\" | sed s/.*\(// | sed s/\).*//`" >> "${OUT}";
        echo -n "; "`echo "${i}" | sed s/[.]x-nodes-${1}/.fixed/ | xargs cat` >> "${OUT}";
        echo "; "`echo "${i}" | sed s/[.]x-nodes-${1}/.heuristics/ | xargs cat`"'\\" >> "${OUT}";
        if [ x"${1}" = x"scattered" ]; then
            echo -n "        with points" >> "${OUT}";
        else
            echo -n "        with linespoints" >> "${OUT}";
        fi;
        COMMA=",";
    done;
    if [ x"${SOLUTION_PLOT}" = x"yes" ]; then
        echo ",\\" >> "${OUT}";
        echo "    '${CACHE}/experiment2d_${PLOT_NAME}.nodes.x-solutions-${1}.txt'\\" >> "${OUT}";
        echo "        title 'HIGH=solution found, LOW=no solution '\\" >> "${OUT}";
        echo "        with points" >> "${OUT}";
    else
        echo >> "${OUT}";
    fi;

    finalize_gplt_file "${OUT}" "2d" "nodes-${1}";
}


function time_plot_total_nodes
{
    echo -n "${program}: [`now`]: Plotting (2D) scattered total nodes";
    echo -n " as f(time)... ";
    echo " (detached, on for ${PREVIEW_TIME} seconds)";

    ls "${CACHE}"/*."time-nodes-scattered.txt" >/dev/null 2>&1;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]:   Nothing to do";
        return;
    fi;

    YES=`echo "${MAX_SCATTERED_NODES} + ${MAX_SCATTERED_NODES} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    NO=`echo "${MIN_SCATTERED_NODES} - ${MAX_SCATTERED_NODES} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;

    OUT="experiment2d_${PLOT_NAME}.time-nodes-scattered.gplt";
    initialize_gplt_file "${OUT}" "2d" "y";

    echo "set xlabel 'Time (milliseconds)'" >> "${OUT}";
    echo "set ylabel 'Scattered Total Nodes'" >> "${OUT}";

    echo "plot\\" >> "${OUT}";
    unset COMMA;
    for i in "${CACHE}"/*."time-nodes-scattered.txt"; do
        o=`echo ${i} | sed s/[.]time-nodes-scattered//`;
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        echo "    '${i}'\\" >> "${OUT}";
        echo -n "        title '`${ZCAT_EXE} \"${o}\" | grep -m1 \"Search algorithm\" | sed s/.*\(// | sed s/\).*//`" >> "${OUT}";
        echo -n "; "`echo "${i}" | sed s/[.]time-nodes-scattered/.fixed/ | xargs cat` >> "${OUT}";
        echo "; "`echo "${i}" | sed s/[.]time-nodes-scattered/.heuristics/ | xargs cat`"'\\" >> "${OUT}";
	echo -n "        with points" >> "${OUT}";
        COMMA=",";
    done;
    echo >> "${OUT}";

    finalize_gplt_file "${OUT}" "2d" "time-nodes-scattered";
}


function x_plot_total_backtracks
{
    echo -n "${program}: [`now`]: Plotting (2D) ${1} total backtracks";
    echo -n " as f(`echo ${X_VARIABLE} | tr [:upper:] [:lower:]`)...";
    echo " (detached, on for ${PREVIEW_TIME} seconds)";

    ls "${CACHE}"/*."x-backtracks-${1}.txt" >/dev/null 2>&1;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]:   Nothing to do";
        return;
    fi;

    if [ x"${1}" = x"scattered" ]; then
        YES=`echo "${MAX_SCATTERED_BACKTRACKS} + ${MAX_SCATTERED_BACKTRACKS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_SCATTERED_BACKTRACKS} - ${MAX_SCATTERED_BACKTRACKS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    elif [ x"${1}" = x"average" ]; then
        YES=`echo "${MAX_AVERAGE_BACKTRACKS} + ${MAX_AVERAGE_BACKTRACKS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_AVERAGE_BACKTRACKS} - ${MAX_AVERAGE_BACKTRACKS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    else
        YES=`echo "${MAX_MEDIAN_BACKTRACKS} + ${MAX_MEDIAN_BACKTRACKS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_MEDIAN_BACKTRACKS} - ${MAX_MEDIAN_BACKTRACKS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    fi;

    cat "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-${1}.txt" |
      sed "s/ZERO/${NO}/g" |
      sed "s/ONE/${YES}/g" >\
      "${CACHE}/experiment2d_${PLOT_NAME}.backtracks.x-solutions-${1}.txt";

    check_fixed_parameter;

    OUT="experiment2d_${PLOT_NAME}.backtracks-${1}.gplt";
    initialize_gplt_file "${OUT}" "2d" "y";

    first=`echo "${1}" | cut -c1 | tr [:lower:] [:upper:]`;
    rest=`echo "${1}" | cut -c2-`;
    echo "set xlabel '${X_VARIABLE}'" >> "${OUT}";
    echo "set ylabel '${first}${rest} Total Backtracks'" >> "${OUT}";

    echo "plot\\" >> "${OUT}";
    unset COMMA;
    for i in "${CACHE}"/*."x-backtracks-${1}.txt"; do
        o=`echo ${i} | sed s/[.]x-backtracks-${1}//`;
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        echo "    '${i}'\\" >> "${OUT}";
        echo -n "        title '`${ZCAT_EXE} \"${o}\" | grep -m1 \"Search algorithm\" | sed s/.*\(// | sed s/\).*//`" >> "${OUT}";
        echo -n "; "`echo "${i}" | sed s/[.]x-backtracks-${1}/.fixed/ | xargs cat` >> "${OUT}";
        echo "; "`echo "${i}" | sed s/[.]x-backtracks-${1}/.heuristics/ | xargs cat`"'\\" >> "${OUT}";
        if [ x"${1}" = x"scattered" ]; then
            echo -n "        with points" >> "${OUT}";
        else
            echo -n "        with linespoints" >> "${OUT}";
        fi;
        COMMA=",";
    done;
    if [ x"${SOLUTION_PLOT}" = x"yes" ]; then
        echo ",\\" >> "${OUT}";
        echo "    '${CACHE}/experiment2d_${PLOT_NAME}.backtracks.x-solutions-${1}.txt'\\" >> "${OUT}";
        echo "        title 'HIGH=solution found, LOW=no solution '\\" >> "${OUT}";
        echo "        with points" >> "${OUT}";
    else
        echo >> "${OUT}";
    fi;

    finalize_gplt_file "${OUT}" "2d" "backtracks-${1}";
}


function time_plot_total_backtracks
{
    echo -n "${program}: [`now`]: Plotting (2D) scattered total backtracks";
    echo -n " as f(time)... ";
    echo " (detached, on for ${PREVIEW_TIME} seconds)";

    ls "${CACHE}"/*."time-backtracks-scattered.txt" >/dev/null 2>&1;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]:   Nothing to do";
        return;
    fi;

    YES=`echo "${MAX_SCATTERED_BACKTRACKS} + ${MAX_SCATTERED_BACKTRACKS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    NO=`echo "${MIN_SCATTERED_BACKTRACKS} - ${MAX_SCATTERED_BACKTRACKS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;

    OUT="experiment2d_${PLOT_NAME}.time-backtracks-scattered.gplt";
    initialize_gplt_file "${OUT}" "2d" "y";

    echo "set xlabel 'Time (milliseconds)'" >> "${OUT}";
    echo "set ylabel 'Scattered Total Backtracks'" >> "${OUT}";

    echo "plot\\" >> "${OUT}";
    unset COMMA;
    for i in "${CACHE}"/*."time-backtracks-scattered.txt"; do
        o=`echo ${i} | sed s/[.]time-backtracks-scattered//`;
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        echo "    '${i}'\\" >> "${OUT}";
        echo -n "        title '`${ZCAT_EXE} \"${o}\" | grep -m1 \"Search algorithm\" | sed s/.*\(// | sed s/\).*//`" >> "${OUT}";
        echo -n "; "`echo "${i}" | sed s/[.]time-backtracks-scattered/.fixed/ | xargs cat` >> "${OUT}";
        echo "; "`echo "${i}" | sed s/[.]time-backtracks-scattered/.heuristics/ | xargs cat`"'\\" >> "${OUT}";
	echo -n "        with points" >> "${OUT}";
        COMMA=",";
    done;
    echo >> "${OUT}";

    finalize_gplt_file "${OUT}" "2d" "time-backtracks-scattered";
}


function x_plot_total_leaves
{
    echo -n "${program}: [`now`]: Plotting (2D) ${1} total leaves";
    echo -n " as f(`echo ${X_VARIABLE} | tr [:upper:] [:lower:]`)...";
    echo " (detached, on for ${PREVIEW_TIME} seconds)";

    ls "${CACHE}"/*."x-leaves-${1}.txt" >/dev/null 2>&1;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]:   Nothing to do";
        return;
    fi;

    if [ x"${1}" = x"scattered" ]; then
        YES=`echo "${MAX_SCATTERED_LEAVES} + ${MAX_SCATTERED_LEAVES} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_SCATTERED_LEAVES} - ${MAX_SCATTERED_LEAVES} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    elif [ x"${1}" = x"average" ]; then
        YES=`echo "${MAX_AVERAGE_LEAVES} + ${MAX_AVERAGE_LEAVES} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_AVERAGE_LEAVES} - ${MAX_AVERAGE_LEAVES} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    else
        YES=`echo "${MAX_MEDIAN_LEAVES} + ${MAX_MEDIAN_LEAVES} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_MEDIAN_LEAVES} - ${MAX_MEDIAN_LEAVES} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    fi;

    cat "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-${1}.txt" |
      sed "s/ZERO/${NO}/g" |
      sed "s/ONE/${YES}/g" >\
      "${CACHE}/experiment2d_${PLOT_NAME}.leaves.x-solutions-${1}.txt";

    check_fixed_parameter;

    OUT="experiment2d_${PLOT_NAME}.leaves-${1}.gplt";
    initialize_gplt_file "${OUT}" "2d" "y";

    first=`echo "${1}" | cut -c1 | tr [:lower:] [:upper:]`;
    rest=`echo "${1}" | cut -c2-`;
    echo "set xlabel '${X_VARIABLE}'" >> "${OUT}";
    echo "set ylabel '${first}${rest} Leaves'" >> "${OUT}";

    echo "plot\\" >> "${OUT}";
    unset COMMA;
    for i in "${CACHE}"/*."x-leaves-${1}.txt"; do
        o=`echo ${i} | sed s/[.]x-leaves-${1}//`;
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        echo "    '${i}'\\" >> "${OUT}";
        echo -n "        title '`${ZCAT_EXE} \"${o}\" | grep -m1 \"Search algorithm\" | sed s/.*\(// | sed s/\).*//`" >> "${OUT}";
        echo -n "; "`echo "${i}" | sed s/[.]x-leaves-${1}/.fixed/ | xargs cat` >> "${OUT}";
        echo "; "`echo "${i}" | sed s/[.]x-leaves-${1}/.heuristics/ | xargs cat`"'\\" >> "${OUT}";
        if [ x"${1}" = x"scattered" ]; then
            echo -n "        with points" >> "${OUT}";
        else
            echo -n "        with linespoints" >> "${OUT}";
        fi;
        COMMA=",";
    done;
    if [ x"${SOLUTION_PLOT}" = x"yes" ]; then
        echo ",\\" >> "${OUT}";
        echo "    '${CACHE}/experiment2d_${PLOT_NAME}.leaves.x-solutions-${1}.txt'\\" >> "${OUT}";
        echo "        title 'HIGH=solution found, LOW=no solution '\\" >> "${OUT}";
        echo "        with points" >> "${OUT}";
    else
        echo >> "${OUT}";
    fi;

    finalize_gplt_file "${OUT}" "2d" "leaves-${1}";
}


function time_plot_total_leaves
{
    echo -n "${program}: [`now`]: Plotting (2D) scattered total leaves";
    echo -n " as f(time)... ";
    echo " (detached, on for ${PREVIEW_TIME} seconds)";

    ls "${CACHE}"/*."time-leaves-scattered.txt" >/dev/null 2>&1;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]:   Nothing to do";
        return;
    fi;

    YES=`echo "${MAX_SCATTERED_LEAVES} + ${MAX_SCATTERED_LEAVES} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    NO=`echo "${MIN_SCATTERED_LEAVES} - ${MAX_SCATTERED_LEAVES} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;

    OUT="experiment2d_${PLOT_NAME}.time-leaves-scattered.gplt";
    initialize_gplt_file "${OUT}" "2d" "y";

    echo "set xlabel 'Time (milliseconds)'" >> "${OUT}";
    echo "set ylabel 'Scattered Total Leaves'" >> "${OUT}";

    echo "plot\\" >> "${OUT}";
    unset COMMA;
    for i in "${CACHE}"/*."time-leaves-scattered.txt"; do
        o=`echo ${i} | sed s/[.]time-leaves-scattered//`;
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        echo "    '${i}'\\" >> "${OUT}";
        echo -n "        title '`${ZCAT_EXE} \"${o}\" | grep -m1 \"Search algorithm\" | sed s/.*\(// | sed s/\).*//`" >> "${OUT}";
        echo -n "; "`echo "${i}" | sed s/[.]time-leaves-scattered/.fixed/ | xargs cat` >> "${OUT}";
        echo "; "`echo "${i}" | sed s/[.]time-leaves-scattered/.heuristics/ | xargs cat`"'\\" >> "${OUT}";
	echo -n "        with points" >> "${OUT}";
        COMMA=",";
    done;
    echo >> "${OUT}";

    finalize_gplt_file "${OUT}" "2d" "time-leaves-scattered";
}


function x_plot_total_heuristic_mistakes
{
    echo -n "${program}: [`now`]: Plotting (2D) ${1} total heuristic mistakes";
    echo -n " as f(`echo ${X_VARIABLE} | tr [:upper:] [:lower:]`)...";
    echo " (detached, on for ${PREVIEW_TIME} seconds)";

    ls "${CACHE}"/*."x-vhms-${1}.txt" >/dev/null 2>&1;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]:   Nothing to do";
        return;
    fi;

    if [ x"${1}" = x"scattered" ]; then
        YES=`echo "${MAX_SCATTERED_VHMS} + ${MAX_SCATTERED_VHMS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_SCATTERED_VHMS} - ${MAX_SCATTERED_VHMS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    elif [ x"${1}" = x"average" ]; then
        YES=`echo "${MAX_AVERAGE_VHMS} + ${MAX_AVERAGE_VHMS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_AVERAGE_VHMS} - ${MAX_AVERAGE_VHMS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    else
        YES=`echo "${MAX_MEDIAN_VHMS} + ${MAX_MEDIAN_VHMS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_MEDIAN_VHMS} - ${MAX_MEDIAN_VHMS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    fi;

    cat "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-${1}.txt" |
      sed "s/ZERO/${NO}/g" |
      sed "s/ONE/${YES}/g" >\
      "${CACHE}/experiment2d_${PLOT_NAME}.vhms.x-solutions-${1}.txt";

    check_fixed_parameter;

    OUT="experiment2d_${PLOT_NAME}.vhms-${1}.gplt";
    initialize_gplt_file "${OUT}" "2d" "y";

    first=`echo "${1}" | cut -c1 | tr [:lower:] [:upper:]`;
    rest=`echo "${1}" | cut -c2-`;
    echo "set xlabel '${X_VARIABLE}'" >> "${OUT}";
    echo "set ylabel '${first}${rest} Total Heuristic Mistakes'" >> "${OUT}";

    echo "plot\\" >> "${OUT}";
    unset COMMA;
    for i in "${CACHE}"/*."x-vhms-${1}.txt"; do
        o=`echo ${i} | sed s/[.]x-vhms-${1}//`;
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        echo "    '${i}'\\" >> "${OUT}";
        echo -n "        title '`${ZCAT_EXE} \"${o}\" | grep -m1 \"Search algorithm\" | sed s/.*\(// | sed s/\).*//`" >> "${OUT}";
        echo -n "; "`echo "${i}" | sed s/[.]x-vhms-${1}/.fixed/ | xargs cat` >> "${OUT}";
        echo "; "`echo "${i}" | sed s/[.]x-vhms-${1}/.heuristics/ | xargs cat`"'\\" >> "${OUT}";
        if [ x"${1}" = x"scattered" ]; then
            echo -n "        with points" >> "${OUT}";
        else
            echo -n "        with linespoints" >> "${OUT}";
        fi;
        COMMA=",";
    done;
    if [ x"${SOLUTION_PLOT}" = x"yes" ]; then
        echo ",\\" >> "${OUT}";
        echo "    '${CACHE}/experiment2d_${PLOT_NAME}.vhms.x-solutions-${1}.txt'\\" >> "${OUT}";
        echo "        title 'HIGH=solution found, LOW=no solution '\\" >> "${OUT}";
        echo "        with points" >> "${OUT}";
    else
        echo >> "${OUT}";
    fi;

    finalize_gplt_file "${OUT}" "2d" "vhms-${1}";
}


function time_plot_total_heuristic_mistakes
{
    echo -n "${program}: [`now`]: Plotting (2D) scattered total heuristic mistakes";
    echo -n " as f(time)... ";
    echo " (detached, on for ${PREVIEW_TIME} seconds)";

    ls "${CACHE}"/*."time-vhms-scattered.txt" >/dev/null 2>&1;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]:   Nothing to do";
        return;
    fi;

    YES=`echo "${MAX_SCATTERED_VHMS} + ${MAX_SCATTERED_VHMS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    NO=`echo "${MIN_SCATTERED_VHMS} - ${MAX_SCATTERED_VHMS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;

    OUT="experiment2d_${PLOT_NAME}.time-vhms-scattered.gplt";
    initialize_gplt_file "${OUT}" "2d" "y";

    echo "set xlabel 'Time (milliseconds)'" >> "${OUT}";
    echo "set ylabel 'Scattered Total Heuristic Mistakes'" >> "${OUT}";

    echo "plot\\" >> "${OUT}";
    unset COMMA;
    for i in "${CACHE}"/*."time-vhms-scattered.txt"; do
        o=`echo ${i} | sed s/[.]time-vhms-scattered//`;
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        echo "    '${i}'\\" >> "${OUT}";
        echo -n "        title '`${ZCAT_EXE} \"${o}\" | grep -m1 \"Search algorithm\" | sed s/.*\(// | sed s/\).*//`" >> "${OUT}";
        echo -n "; "`echo "${i}" | sed s/[.]time-vhms-scattered/.fixed/ | xargs cat` >> "${OUT}";
        echo "; "`echo "${i}" | sed s/[.]time-vhms-scattered/.heuristics/ | xargs cat`"'\\" >> "${OUT}";
	echo -n "        with points" >> "${OUT}";
        COMMA=",";
    done;
    echo >> "${OUT}";

    finalize_gplt_file "${OUT}" "2d" "time-vhms-scattered";
}


function x_plot_overall_nodes_improvement_ratio
{
    echo -n "${program}: [`now`]: Plotting (2D) ${1} overall nodes improvement ratio";
    echo -n " as f(`echo ${X_VARIABLE} | tr [:upper:] [:lower:]`)...";
    echo " (detached, on for ${PREVIEW_TIME} seconds)";

    ls "${CACHE}"/*."x-onir-${1}.txt" >/dev/null 2>&1;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]:   Nothing to do";
        return;
    fi;

    if [ x"${1}" = x"scattered" ]; then
        YES=`echo "${MAX_SCATTERED_ONIR} + ${MAX_SCATTERED_ONIR} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_SCATTERED_ONIR} - ${MAX_SCATTERED_ONIR} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    elif [ x"${1}" = x"average" ]; then
        YES=`echo "${MAX_AVERAGE_ONIR} + ${MAX_AVERAGE_ONIR} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_AVERAGE_ONIR} - ${MAX_AVERAGE_ONIR} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    else
        YES=`echo "${MAX_MEDIAN_ONIR} + ${MAX_MEDIAN_ONIR} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_MEDIAN_ONIR} - ${MAX_MEDIAN_ONIR} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    fi;

    cat "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-${1}.txt" |
      sed "s/ZERO/${NO}/g" |
      sed "s/ONE/${YES}/g" >\
      "${CACHE}/experiment2d_${PLOT_NAME}.onir.x-solutions-${1}.txt";

    check_fixed_parameter;

    OUT="experiment2d_${PLOT_NAME}.onir-${1}.gplt";
    initialize_gplt_file "${OUT}" "2d" "y";

    first=`echo "${1}" | cut -c1 | tr [:lower:] [:upper:]`;
    rest=`echo "${1}" | cut -c2-`;
    echo "set xlabel '${X_VARIABLE}'" >> "${OUT}";
    echo "set ylabel '${first}${rest} Overall Refutation Nodes Improvement Ratio'" >> "${OUT}";

    echo "plot\\" >> "${OUT}";
    unset COMMA;
    for i in "${CACHE}"/*."x-onir-${1}.txt"; do
        o=`echo ${i} | sed s/[.]x-onir-${1}//`;
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        echo "    '${i}'\\" >> "${OUT}";
        echo -n "        title '`${ZCAT_EXE} \"${o}\" | grep -m1 \"Search algorithm\" | sed s/.*\(// | sed s/\).*//`" >> "${OUT}";
        echo -n "; "`echo "${i}" | sed s/[.]x-onir-${1}/.fixed/ | xargs cat` >> "${OUT}";
        echo "; "`echo "${i}" | sed s/[.]x-onir-${1}/.heuristics/ | xargs cat`"'\\" >> "${OUT}";
        if [ x"${1}" = x"scattered" ]; then
            echo -n "        with points" >> "${OUT}";
        else
            echo -n "        with linespoints" >> "${OUT}";
        fi;
        COMMA=",";
    done;
    if [ x"${SOLUTION_PLOT}" = x"yes" ]; then
        echo ",\\" >> "${OUT}";
        echo "    '${CACHE}/experiment2d_${PLOT_NAME}.onir.x-solutions-${1}.txt'\\" >> "${OUT}";
        echo "        title 'HIGH=solution found, LOW=no solution '\\" >> "${OUT}";
        echo "        with points" >> "${OUT}";
    else
        echo >> "${OUT}";
    fi;

    finalize_gplt_file "${OUT}" "2d" "onir-${1}";
}


function time_plot_overall_nodes_improvement_ratio
{
    echo -n "${program}: [`now`]: Plotting (2D) scattered overall nodes improvement ratio";
    echo -n " as f(time)... ";
    echo " (detached, on for ${PREVIEW_TIME} seconds)";

    ls "${CACHE}"/*."time-onir-scattered.txt" >/dev/null 2>&1;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]:   Nothing to do";
        return;
    fi;

    YES=`echo "${MAX_SCATTERED_ONIR} + ${MAX_SCATTERED_ONIR} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    NO=`echo "${MIN_SCATTERED_ONIR} - ${MAX_SCATTERED_ONIR} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;

    OUT="experiment2d_${PLOT_NAME}.time-onir-scattered.gplt";
    initialize_gplt_file "${OUT}" "2d" "y";

    echo "set xlabel 'Time (milliseconds)'" >> "${OUT}";
    echo "set ylabel 'Scattered Overall Refutation Nodes Improvement Ratio'" >> "${OUT}";

    echo "plot\\" >> "${OUT}";
    unset COMMA;
    for i in "${CACHE}"/*."time-onir-scattered.txt"; do
        o=`echo ${i} | sed s/[.]time-onir-scattered//`;
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        echo "    '${i}'\\" >> "${OUT}";
        echo -n "        title '`${ZCAT_EXE} \"${o}\" | grep -m1 \"Search algorithm\" | sed s/.*\(// | sed s/\).*//`" >> "${OUT}";
        echo -n "; "`echo "${i}" | sed s/[.]time-onir-scattered/.fixed/ | xargs cat` >> "${OUT}";
        echo "; "`echo "${i}" | sed s/[.]time-onir-scattered/.heuristics/ | xargs cat`"'\\" >> "${OUT}";
	echo -n "        with points" >> "${OUT}";
        COMMA=",";
    done;
    echo >> "${OUT}";

    finalize_gplt_file "${OUT}" "2d" "time-onir-scattered";
}


function x_plot_overall_actual_number_of_nodes
{
    echo -n "${program}: [`now`]: Plotting (2D) ${1} overall actual number of nodes";
    echo -n " as f(`echo ${X_VARIABLE} | tr [:upper:] [:lower:]`)...";
    echo " (detached, on for ${PREVIEW_TIME} seconds)";

    ls "${CACHE}"/*."x-oann-${1}.txt" >/dev/null 2>&1;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]:   Nothing to do";
        return;
    fi;

    if [ x"${1}" = x"scattered" ]; then
        YES=`echo "${MAX_SCATTERED_OANN} + ${MAX_SCATTERED_OANN} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_SCATTERED_OANN} - ${MAX_SCATTERED_OANN} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    elif [ x"${1}" = x"average" ]; then
        YES=`echo "${MAX_AVERAGE_OANN} + ${MAX_AVERAGE_OANN} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_AVERAGE_OANN} - ${MAX_AVERAGE_OANN} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    else
        YES=`echo "${MAX_MEDIAN_OANN} + ${MAX_MEDIAN_OANN} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_MEDIAN_OANN} - ${MAX_MEDIAN_OANN} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    fi;

    cat "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-${1}.txt" |
      sed "s/ZERO/${NO}/g" |
      sed "s/ONE/${YES}/g" >\
      "${CACHE}/experiment2d_${PLOT_NAME}.oann.x-solutions-${1}.txt";

    check_fixed_parameter;

    OUT="experiment2d_${PLOT_NAME}.oann-${1}.gplt";
    initialize_gplt_file "${OUT}" "2d" "y";

    first=`echo "${1}" | cut -c1 | tr [:lower:] [:upper:]`;
    rest=`echo "${1}" | cut -c2-`;
    echo "set xlabel '${X_VARIABLE}'" >> "${OUT}";
    echo "set ylabel '${first}${rest} Overall Actual Number of Nodes'" >> "${OUT}";

    echo "plot\\" >> "${OUT}";
    unset COMMA;
    for i in "${CACHE}"/*."x-oann-${1}.txt"; do
        o=`echo ${i} | sed s/[.]x-oann-${1}//`;
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        echo "    '${i}'\\" >> "${OUT}";
        echo -n "        title '`${ZCAT_EXE} \"${o}\" | grep -m1 \"Search algorithm\" | sed s/.*\(// | sed s/\).*//`" >> "${OUT}";
        echo -n "; "`echo "${i}" | sed s/[.]x-oann-${1}/.fixed/ | xargs cat` >> "${OUT}";
        echo "; "`echo "${i}" | sed s/[.]x-oann-${1}/.heuristics/ | xargs cat`"'\\" >> "${OUT}";
        if [ x"${1}" = x"scattered" ]; then
            echo -n "        with points" >> "${OUT}";
        else
            echo -n "        with linespoints" >> "${OUT}";
        fi;
        COMMA=",";
    done;
    if [ x"${SOLUTION_PLOT}" = x"yes" ]; then
        echo ",\\" >> "${OUT}";
        echo "    '${CACHE}/experiment2d_${PLOT_NAME}.oann.x-solutions-${1}.txt'\\" >> "${OUT}";
        echo "        title 'HIGH=solution found, LOW=no solution '\\" >> "${OUT}";
        echo "        with points" >> "${OUT}";
    else
        echo >> "${OUT}";
    fi;

    finalize_gplt_file "${OUT}" "2d" "oann-${1}";
}


function time_plot_overall_actual_number_of_nodes
{
    echo -n "${program}: [`now`]: Plotting (2D) scattered overall actual number of nodes";
    echo -n " as f(time)... ";
    echo " (detached, on for ${PREVIEW_TIME} seconds)";

    ls "${CACHE}"/*."time-oann-scattered.txt" >/dev/null 2>&1;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]:   Nothing to do";
        return;
    fi;

    YES=`echo "${MAX_SCATTERED_OANN} + ${MAX_SCATTERED_OANN} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    NO=`echo "${MIN_SCATTERED_OANN} - ${MAX_SCATTERED_OANN} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;

    OUT="experiment2d_${PLOT_NAME}.time-oann-scattered.gplt";
    initialize_gplt_file "${OUT}" "2d" "y";

    echo "set xlabel 'Time (milliseconds)'" >> "${OUT}";
    echo "set ylabel 'Scattered Overall Actual Number of Nodes'" >> "${OUT}";

    echo "plot\\" >> "${OUT}";
    unset COMMA;
    for i in "${CACHE}"/*."time-oann-scattered.txt"; do
        o=`echo ${i} | sed s/[.]time-oann-scattered//`;
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        echo "    '${i}'\\" >> "${OUT}";
        echo -n "        title '`${ZCAT_EXE} \"${o}\" | grep -m1 \"Search algorithm\" | sed s/.*\(// | sed s/\).*//`" >> "${OUT}";
        echo -n "; "`echo "${i}" | sed s/[.]time-oann-scattered/.fixed/ | xargs cat` >> "${OUT}";
        echo "; "`echo "${i}" | sed s/[.]time-oann-scattered/.heuristics/ | xargs cat`"'\\" >> "${OUT}";
	echo -n "        with points" >> "${OUT}";
        COMMA=",";
    done;
    echo >> "${OUT}";

    finalize_gplt_file "${OUT}" "2d" "time-oann-scattered";
}


function x_plot_overall_shorter_number_of_nodes
{
    echo -n "${program}: [`now`]: Plotting (2D) ${1} overall shorter number of nodes";
    echo -n " as f(`echo ${X_VARIABLE} | tr [:upper:] [:lower:]`)...";
    echo " (detached, on for ${PREVIEW_TIME} seconds)";

    ls "${CACHE}"/*."x-osnn-${1}.txt" >/dev/null 2>&1;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]:   Nothing to do";
        return;
    fi;

    if [ x"${1}" = x"scattered" ]; then
        YES=`echo "${MAX_SCATTERED_OSNN} + ${MAX_SCATTERED_OSNN} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_SCATTERED_OSNN} - ${MAX_SCATTERED_OSNN} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    elif [ x"${1}" = x"average" ]; then
        YES=`echo "${MAX_AVERAGE_OSNN} + ${MAX_AVERAGE_OSNN} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_AVERAGE_OSNN} - ${MAX_AVERAGE_OSNN} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    else
        YES=`echo "${MAX_MEDIAN_OSNN} + ${MAX_MEDIAN_OSNN} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
        NO=`echo "${MIN_MEDIAN_OSNN} - ${MAX_MEDIAN_OSNN} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    fi;

    cat "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-${1}.txt" |
      sed "s/ZERO/${NO}/g" |
      sed "s/ONE/${YES}/g" >\
      "${CACHE}/experiment2d_${PLOT_NAME}.osnn.x-solutions-${1}.txt";

    check_fixed_parameter;

    OUT="experiment2d_${PLOT_NAME}.osnn-${1}.gplt";
    initialize_gplt_file "${OUT}" "2d" "y";

    first=`echo "${1}" | cut -c1 | tr [:lower:] [:upper:]`;
    rest=`echo "${1}" | cut -c2-`;
    echo "set xlabel '${X_VARIABLE}'" >> "${OUT}";
    echo "set ylabel '${first}${rest} Overall Shorter Number of Nodes'" >> "${OUT}";

    echo "plot\\" >> "${OUT}";
    unset COMMA;
    for i in "${CACHE}"/*."x-osnn-${1}.txt"; do
        o=`echo ${i} | sed s/[.]x-osnn-${1}//`;
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        echo "    '${i}'\\" >> "${OUT}";
        echo -n "        title '`${ZCAT_EXE} \"${o}\" | grep -m1 \"Search algorithm\" | sed s/.*\(// | sed s/\).*//`" >> "${OUT}";
        echo -n "; "`echo "${i}" | sed s/[.]x-osnn-${1}/.fixed/ | xargs cat` >> "${OUT}";
        echo "; "`echo "${i}" | sed s/[.]x-osnn-${1}/.heuristics/ | xargs cat`"'\\" >> "${OUT}";
        if [ x"${1}" = x"scattered" ]; then
            echo -n "        with points" >> "${OUT}";
        else
            echo -n "        with linespoints" >> "${OUT}";
        fi;
        COMMA=",";
    done;
    if [ x"${SOLUTION_PLOT}" = x"yes" ]; then
        echo ",\\" >> "${OUT}";
        echo "    '${CACHE}/experiment2d_${PLOT_NAME}.osnn.x-solutions-${1}.txt'\\" >> "${OUT}";
        echo "        title 'HIGH=solution found, LOW=no solution '\\" >> "${OUT}";
        echo "        with points" >> "${OUT}";
    else
        echo >> "${OUT}";
    fi;

    finalize_gplt_file "${OUT}" "2d" "osnn-${1}";
}


function time_plot_overall_shorter_number_of_nodes
{
    echo -n "${program}: [`now`]: Plotting (2D) scattered overall shorter number of nodes";
    echo -n " as f(time)... ";
    echo " (detached, on for ${PREVIEW_TIME} seconds)";

    ls "${CACHE}"/*."time-osnn-scattered.txt" >/dev/null 2>&1;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]: Nothing to do";
        return;
    fi;

    OUT="experiment2d_${PLOT_NAME}.time-osnn-scattered.gplt";
    initialize_gplt_file "${OUT}" "2d" "y";

    echo "set xlabel 'Time (milliseconds)'" >> "${OUT}";
    echo "set ylabel 'Scattered Overall Shorter Number of Nodes'" >> "${OUT}";

    echo "plot\\" >> "${OUT}";
    unset COMMA;
    for i in "${CACHE}"/*."time-osnn-scattered.txt"; do
        o=`echo ${i} | sed s/[.]time-osnn-scattered//`;
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        echo "    '${i}'\\" >> "${OUT}";
        echo -n "        title '`${ZCAT_EXE} \"${o}\" | grep -m1 \"Search algorithm\" | sed s/.*\(// | sed s/\).*//`" >> "${OUT}";
        echo -n "; "`echo "${i}" | sed s/[.]time-osnn-scattered/.fixed/ | xargs cat` >> "${OUT}";
        echo "; "`echo "${i}" | sed s/[.]time-osnn-scattered/.heuristics/ | xargs cat`"'\\" >> "${OUT}";
	echo -n "        with points" >> "${OUT}";
        COMMA=",";
    done;
    echo >> "${OUT}";

    finalize_gplt_file "${OUT}" "2d" "time-osnn-scattered";
}


function x_plot_mistake_actual_shorter_number_of_nodes
{
    echo -n "${program}: [`now`]: Plotting (2D) scattered mistake actual/shorter number of nodes";
    echo -n " as f(time)... ";
    echo " (detached, on for ${PREVIEW_TIME} seconds)";

    ls "${CACHE}"/*."masnn-scattered.txt" >/dev/null 2>&1;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]: Nothing to do";
        return;
    fi;

    OUT="experiment2d_${PLOT_NAME}.masnn-scattered.gplt";
    initialize_gplt_file "${OUT}" "2d" "y";

    echo "set xlabel 'Shorter Number of Nodes'" >> "${OUT}";
    echo "set ylabel 'Actual Number of Nodes'" >> "${OUT}";

    echo "plot\\" >> "${OUT}";
    unset COMMA;
    for i in "${CACHE}"/*."masnn-scattered.txt"; do
        o=`echo ${i} | sed s/[.]masnn-scattered//`;
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        echo "    '${i}'\\" >> "${OUT}";
        echo -n "        title '`${ZCAT_EXE} \"${o}\" | grep -m 1 \"Search algorithm\" | sed s/.*\(// | sed s/\).*//`" >> "${OUT}";
        echo -n "; "`echo "${i}" | sed s/[.]masnn-scattered/.fixed/ | xargs cat` >> "${OUT}";
        echo "; "`echo "${i}" | sed s/[.]masnn-scattered/.heuristics/ | xargs cat`"'\\" >> "${OUT}";
	echo -n "        with points" >> "${OUT}";
        COMMA=",";
    done;
    echo >> "${OUT}";

    finalize_gplt_file "${OUT}" "2d" "masnn-scattered";
}


function x_plot_optimistic_search_failures
{
    echo -n "${program}: [`now`]: Plotting (2D) optimistic search failures";
    echo -n " as f(`echo ${X_VARIABLE} | tr [:upper:] [:lower:]`)...";
    echo " (detached, on for ${PREVIEW_TIME} seconds)";

    ls "${CACHE}"/*."x-osfs.txt" >/dev/null 2>&1;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]:   Nothing to do";
        return;
    fi;

    YES=`echo "${MAX_OSFS} + ${MAX_OSFS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
    NO=`echo "${MIN_OSFS} - ${MAX_OSFS} * ${CLEARANCE} / 100" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;

    cat "${CACHE}/experiment2d_${PLOT_NAME}.x-solutions-average.txt" |
      sed "s/ZERO/${NO}/g" |
      sed "s/ONE/${YES}/g" >\
      "${CACHE}/experiment2d_${PLOT_NAME}.osfs.x-solutions-average.txt";

    check_fixed_parameter;

    OUT="experiment2d_${PLOT_NAME}.osfs.gplt";
    # It makes no sense to ever plot this on a logarithmic scale.
    initialize_gplt_file "${OUT}" "2d" "!";

    echo "set xlabel '${X_VARIABLE}'" >> "${OUT}";
    echo "set ylabel 'Optimistic Search Failures'" >> "${OUT}";

    echo "plot\\" >> "${OUT}";
    unset COMMA;
    for i in "${CACHE}"/*."x-osfs.txt"; do
        o=`echo ${i} | sed s/[.]x-osfs//`;
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        echo "    '${i}'\\" >> "${OUT}";
        echo -n "        title '`${ZCAT_EXE} \"${o}\" | grep -m1 \"Search algorithm\" | sed s/.*\(// | sed s/\).*//`" >> "${OUT}";
        echo -n "; "`echo "${i}" | sed s/[.]x-osfs/.fixed/ | xargs cat` >> "${OUT}";
        echo "; "`echo "${i}" | sed s/[.]x-osfs/.heuristics/ | xargs cat`"'\\" >> "${OUT}";
        echo -n "        with linespoints" >> "${OUT}";
        COMMA=",";
    done;
    if [ x"${SOLUTION_PLOT}" = x"yes" ]; then
        echo ",\\" >> "${OUT}";
        echo "    '${CACHE}/experiment2d_${PLOT_NAME}.osfs.x-solutions-average.txt'\\" >> "${OUT}";
        echo "        title 'HIGH=solution found, LOW=no solution '\\" >> "${OUT}";
        echo "        with points" >> "${OUT}";
    else
        echo >> "${OUT}";
    fi;

    finalize_gplt_file "${OUT}" "2d" "osfs";
}


function x_plot_nodes_per_depth
{
    echo -n "${program}: [`now`]: Plotting (3D) ${1} nodes per depth...";
    echo " (detached, on for ${PREVIEW_TIME} seconds)";

    ls "${CACHE}"/*."x-y-btpd-${1}.txt" >/dev/null 2>&1;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]:   Nothing to do";
        return;
    fi;

    OUT="experiment3d_${PLOT_NAME}.btpd-${1}.gplt";
    initialize_gplt_file "${OUT}" "3d" "z";

    first=`echo "${1}" | cut -c1 | tr [:lower:] [:upper:]`;
    rest=`echo "${1}" | cut -c2-`;
    echo "set xlabel 'Search Depth'" >> "${OUT}";
    echo "set ylabel '${X_VARIABLE}'" >> "${OUT}";
    echo "set zlabel '${first}${rest} Nodes'" >> "${OUT}";

    echo "splot\\" >> "${OUT}";
    unset COMMA;
    for i in "${CACHE}"/*.x-y-btpd-${1}.txt; do
        o=`echo ${i} | sed s/[.]x-y-btpd-${1}//`;
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        echo "    '${i}'\\" >> "${OUT}";
        echo -n "        title '`${ZCAT_EXE} \"${o}\" | grep -m1 \"Search algorithm\" | sed s/.*\(// | sed s/\).*//`" >> "${OUT}";
        echo -n "; "`echo "${i}" | sed s/[.]x-y-btpd-${1}/.fixed/ | xargs cat` >> "${OUT}";
        echo "; "`echo "${i}" | sed s/[.]x-y-btpd-${1}/.heuristics/ | xargs cat`"'\\" >> "${OUT}";
        if [ x"${1}" = x"scattered" ]; then
            echo -n "        with points" >> "${OUT}";
        else
            echo -n "        with linespoints" >> "${OUT}";
        fi;
        COMMA=",";
    done;
    echo >> "${OUT}";

    finalize_gplt_file "${OUT}" "3d" "btpd-${1}";
}


function x_plot_heuristic_mistakes_per_depth
{
    echo -n "${program}: [`now`]: Plotting (3D) ${1} heuristic mistakes per depth...";
    echo " (detached, on for ${PREVIEW_TIME} seconds)";

    ls "${CACHE}"/*."x-y-hmpd-${1}.txt" >/dev/null 2>&1;
    if [ $? -ne 0 ]; then
        echo "${program}: [`now`]:   Nothing to do";
        return;
    fi;

    OUT="experiment3d_${PLOT_NAME}.hmpd-${1}.gplt";
    initialize_gplt_file "${OUT}" "3d" "z";

    first=`echo "${1}" | cut -c1 | tr [:lower:] [:upper:]`;
    rest=`echo "${1}" | cut -c2-`;
    echo "set xlabel 'Search Depth'" >> "${OUT}";
    echo "set ylabel '${X_VARIABLE}'" >> "${OUT}";
    echo "set zlabel '${first}${rest} Heuristic Mistakes'" >> "${OUT}";

    echo "splot\\" >> "${OUT}";
    unset COMMA;
    for i in "${CACHE}"/*.x-y-hmpd-${1}.txt; do
        o=`echo ${i} | sed s/[.]x-y-hmpd-${1}//`;
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        echo "    '${i}'\\" >> "${OUT}";
        echo -n "        title '`${ZCAT_EXE} \"${o}\" | grep -m1 \"Search algorithm\" | sed s/.*\(// | sed s/\).*//`" >> "${OUT}";
        echo -n "; "`echo "${i}" | sed s/[.]x-y-hmpd-${1}/.fixed/ | xargs cat` >> "${OUT}";
        echo "; "`echo "${i}" | sed s/[.]x-y-hmpd-${1}/.heuristics/ | xargs cat`"'\\" >> "${OUT}";
        if [ x"${1}" = x"scattered" ]; then
            echo -n "        with points" >> "${OUT}";
        else
            echo -n "        with linespoints" >> "${OUT}";
        fi;
        COMMA=",";
    done;
    echo >> "${OUT}";

    finalize_gplt_file "${OUT}" "3d" "hmpd-${1}";
}


function clean
{
    rm -rf "${CACHE}";
    rm -f *.txt *.gz *.ps *.gplt;
    rm -f x y z tutu gogu;
}


program=`basename "${0}"`;

# Limit the memory available to experiments to 512Mb.
ulimit -v 524288;

# The default graph preview time.  Can be overwritten by output.conf.
PREVIEW_TIME=0;

MERGE_TIME_FIELDS="";
MERGE_SOLUTIONS_FIELDS="";
MIN_TIMEOUTS=2000000000;

MIN_KAPPA=0;
MAX_KAPPA=0;
MIN_SCATTERED_TIME=0;
MAX_SCATTERED_TIME=0;
MIN_AVERAGE_TIME=0;
MAX_AVERAGE_TIME=0;
MIN_MEDIAN_TIME=0;
MAX_MEDIAN_TIME=0;
MIN_SCATTERED_CCKS=0;
MAX_SCATTERED_CCKS=0;
MIN_AVERAGE_CCKS=0;
MAX_AVERAGE_CCKS=0;
MIN_MEDIAN_CCKS=0;
MAX_MEDIAN_CCKS=0;
MIN_SCATTERED_NODES=0;
MAX_SCATTERED_NODES=0;
MIN_AVERAGE_NODES=0;
MAX_AVERAGE_NODES=0;
MIN_MEDIAN_NODES=0;
MAX_MEDIAN_NODES=0;
MIN_SCATTERED_BACKTRACKS=0;
MAX_SCATTERED_BACKTRACKS=0;
MIN_AVERAGE_BACKTRACKS=0;
MAX_AVERAGE_BACKTRACKS=0;
MIN_MEDIAN_BACKTRACKS=0;
MAX_MEDIAN_BACKTRACKS=0;
MIN_SCATTERED_LEAVES=0;
MAX_SCATTERED_LEAVES=0;
MIN_AVERAGE_LEAVES=0;
MAX_AVERAGE_LEAVES=0;
MIN_MEDIAN_LEAVES=0;
MAX_MEDIAN_LEAVES=0;
MIN_SCATTERED_VHMS=0;
MAX_SCATTERED_VHMS=0;
MIN_AVERAGE_VHMS=0;
MAX_AVERAGE_VHMS=0;
MIN_MEDIAN_VHMS=0;
MAX_MEDIAN_VHMS=0;
MIN_SCATTERED_ONIR=1;
MAX_SCATTERED_ONIR=1;
MIN_AVERAGE_ONIR=1;
MAX_AVERAGE_ONIR=1;
MIN_MEDIAN_ONIR=1;
MAX_MEDIAN_ONIR=1;
MIN_SCATTERED_OANN=1;
MAX_SCATTERED_OANN=1;
MIN_AVERAGE_OANN=1;
MAX_AVERAGE_OANN=1;
MIN_MEDIAN_OANN=1;
MAX_MEDIAN_OANN=1;
MIN_SCATTERED_OSNN=1;
MAX_SCATTERED_OSNN=1;
MIN_AVERAGE_OSNN=1;
MAX_AVERAGE_OSNN=1;
MIN_MEDIAN_OSNN=1;
MAX_MEDIAN_OSNN=1;
MIN_OSFS=0;
MAX_OSFS=0;

CLEARANCE=5;

# The name of the cache directory.
CACHE="cache";

mkdir -p "${CACHE}";

. common-run.conf;
if [ $? -ne 0 ]; then
    exit 13;
fi;

. output.conf
if [ $? -ne 0 ]; then
    exit 13;
fi;

. name.conf
if [ $? -ne 0 ]; then
    exit 13;
fi;

# Respect the given priority even for this script.
renice ${PRIORITY} $$ >/dev/null;

if [ x"${CROSSOVER_POINT}" != x"" ]; then
    vpt=`echo "${CROSSOVER_POINT} >= 0 && ${CROSSOVER_POINT} <= 1" | bc`;
    if [ ${vpt} -ne 1 ]; then
        echo "${program}: [`now`]: Invalid CROSSOVER_POINT, (must be in [0,1])!" 1>&2;
        exit 13;
    fi;
fi;

ZERO_INTERVAL=`echo "${RANGE_BEGIN} == ${RANGE_END}" | sed 's/[eE]+/*10^/g' | sed 's/[eE]-/*0.1^/g' | bc -l`;
if [ x"${ZERO_INTERVAL}" = x"1" ]; then
    GRANULARITY=0;
    ITERATIONS=0;
else
    ITERATIONS=`echo \(${RANGE_END} - ${RANGE_BEGIN} + ${GRANULARITY}\) /\
                ${GRANULARITY} | bc`;
fi;
FLAGS="-v${VARIABLES} -S${DOMAIN_SIZE} -t${TIMEOUT} ${OPTIONS}";

echo "${program}: [`now`]: 2D Experiment:";
echo "${program}: [`now`]:   Name: ${PLOT_NAME}";
echo "${program}: [`now`]:   Variables: ${VARIABLES}";
echo "${program}: [`now`]:   Domain size: ${DOMAIN_SIZE}";

if [ x"${DENSITY}" != x"" ]; then
    echo "${program}: [`now`]:   Density: ${DENSITY}";
    echo "${program}: [`now`]:   Tightness range: ${RANGE_BEGIN}-${RANGE_END}";
    echo "${program}: [`now`]:   Tightness granularity: ${GRANULARITY}";
else
    echo "${program}: [`now`]:   Tightness: ${TIGHTNESS}";
    echo "${program}: [`now`]:   Density range: ${RANGE_BEGIN}-${RANGE_END}";
    echo "${program}: [`now`]:   Density granularity: ${GRANULARITY}";
fi;

if [ x"${CROSSOVER_POINT}" != x"" ]; then
    echo "${program}: [`now`]:   Crossover point: ${CROSSOVER_POINT}";
else
    echo "${program}: [`now`]:   Crossover point: N/A";
fi;

echo "${program}: [`now`]:   Problem: \"${PROBLEM}\"";
echo "${program}: [`now`]:   Save problems: \"${SAVE_PROBLEMS}\"";
echo "${program}: [`now`]:   Save solutions: \"${SAVE_SOLUTIONS}\"";
echo "${program}: [`now`]:   Save graphs: \"${SAVE_GRAPHS}\"";
echo "${program}: [`now`]:   Save trees: \"${SAVE_TREES}\"";
echo "${program}: [`now`]:   Options: \"${OPTIONS}\"";
echo "${program}: [`now`]:   Priority: ${PRIORITY}";
echo "${program}: [`now`]:   Timeout: ${TIMEOUT}s";
echo "${program}: [`now`]:   Runs: ${RUNS}";

MERGE_EXE=${EXE_PATH}/csp_merge;
SPLIT_EXE=${EXE_PATH}/csp_split;
TIME_CONVERTER_EXE=${EXE_PATH}/csp_time_converter;
AVERAGE_EXE=${EXE_PATH}/csp_average;
MEDIAN_EXE=${EXE_PATH}/csp_median;

detect_x_variable;
run;
process;

if [ x"${PLOT_KAPPA}" = x"yes" ]; then
    x_plot_kappa;
fi;

if [ x"${PLOT_TIME}" = x"yes" ]; then
    x_plot_time "scattered";
    x_plot_time "average";
    x_plot_time "median";
fi;

if [ x"${PLOT_CONSTRAINT_CHECKS}" = x"yes" ]; then
    x_plot_constraint_checks "scattered";
    x_plot_constraint_checks "average";
    x_plot_constraint_checks "median";
    if [ x"${PLOT_TIME}" = x"yes" ]; then
        time_plot_constraint_checks;
    fi;
fi;

if [ x"${PLOT_TOTAL_NODES}" = x"yes" ]; then
    x_plot_total_nodes "scattered";
    x_plot_total_nodes "average";
    x_plot_total_nodes "median";
    if [ x"${PLOT_TIME}" = x"yes" ]; then
        time_plot_total_nodes;
    fi;
fi;

if [ x"${PLOT_TOTAL_BACKTRACKS}" = x"yes" ]; then
    x_plot_total_backtracks "scattered";
    x_plot_total_backtracks "average";
    x_plot_total_backtracks "median";
    if [ x"${PLOT_TIME}" = x"yes" ]; then
        time_plot_total_backtracks;
    fi;
fi;

if [ x"${PLOT_TOTAL_LEAVES}" = x"yes" ]; then
    x_plot_total_leaves "scattered";
    x_plot_total_leaves "average";
    x_plot_total_leaves "median";
    if [ x"${PLOT_TIME}" = x"yes" ]; then
        time_plot_total_leaves;
    fi;
fi;

if [ x"${PLOT_TOTAL_HEURISTIC_MISTAKES}" = x"yes" ]; then
    x_plot_total_heuristic_mistakes "scattered";
    x_plot_total_heuristic_mistakes "average";
    x_plot_total_heuristic_mistakes "median";
    if [ x"${PLOT_TIME}" = x"yes" ]; then
        time_plot_total_heuristic_mistakes;
    fi;
fi;

if [ x"${PLOT_OVERALL_NODES_IMPROVEMENT_RATIO}" = x"yes" ]; then
    x_plot_overall_nodes_improvement_ratio "scattered";
    x_plot_overall_nodes_improvement_ratio "average";
    x_plot_overall_nodes_improvement_ratio "median";
    if [ x"${PLOT_TIME}" = x"yes" ]; then
        time_plot_overall_nodes_improvement_ratio;
    fi;
fi;

if [ x"${PLOT_OVERALL_ACTUAL_NUMBER_OF_NODES}" = x"yes" ]; then
    x_plot_overall_actual_number_of_nodes "scattered";
    x_plot_overall_actual_number_of_nodes "average";
    x_plot_overall_actual_number_of_nodes "median";
    if [ x"${PLOT_TIME}" = x"yes" ]; then
        time_plot_overall_actual_number_of_nodes;
    fi;
fi;

if [ x"${PLOT_OVERALL_SHORTER_NUMBER_OF_NODES}" = x"yes" ]; then
    x_plot_overall_shorter_number_of_nodes "scattered";
    x_plot_overall_shorter_number_of_nodes "average";
    x_plot_overall_shorter_number_of_nodes "median";
    if [ x"${PLOT_TIME}" = x"yes" ]; then
        time_plot_overall_shorter_number_of_nodes;
    fi;
fi;

if [ x"${PLOT_MISTAKE_ACTUAL_SHORTER_NUMBER_OF_NODES}" = x"yes" ]; then
    x_plot_mistake_actual_shorter_number_of_nodes;
fi;

if [ x"${PLOT_OPTIMISTIC_SEARCH_FAILURES}" = x"yes" ]; then
    x_plot_optimistic_search_failures "scattered";
    x_plot_optimistic_search_failures "average";
    x_plot_optimistic_search_failures "median";
fi;

if [ x"${PLOT_NODES_PER_DEPTH}" = x"yes" ]; then
    x_plot_nodes_per_depth "scattered";
    x_plot_nodes_per_depth "average";
    x_plot_nodes_per_depth "median";
fi;

if [ x"${PLOT_HEURISTIC_MISTAKES_PER_DEPTH}" = x"yes" ]; then
    x_plot_heuristic_mistakes_per_depth "scattered";
    x_plot_heuristic_mistakes_per_depth "average";
    x_plot_heuristic_mistakes_per_depth "median";
fi;

echo "${program}: [`now`]: Done";

exit 0;
