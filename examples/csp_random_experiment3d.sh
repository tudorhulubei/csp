#! /bin/sh

###
### Copyright (C) 2003-2006 Tudor Hulubei <tudor@hulubei.net>.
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

# $Id: csp_random_experiment3d.sh,v 1.2 2007/01/11 03:19:10 tudor Exp $



function initialize_gplt_file
{
    local file="${1}";
    local axis="${2}";

    rm -f "${file}";
    echo "set grid" >> "${file}";
    echo "set size ${PS_SIZE}" >> "${file}";
    echo "set terminal postscript color" >> "${file}";
    echo -n "set title \"Variables = ${VARIABLES}, " >> "${file}";
    echo -n "Domain Size = ${DOMAIN_SIZE}, " >> "${file}";
    echo "Runs = ${RUNS}\"" >> "${file}";
    echo "set xlabel 'Tightness'" >> "${file}";
    echo "set ylabel 'Density'" >> "${file}";
    echo "set contour both" >> "${file}";
    echo "show contour" >> "${file}";

    if [ x"${LOGARITHMIC_SCALE}" = x"yes" ]; then
        LOGARITHMIC_SCALE_COMMENT="";
    else
        LOGARITHMIC_SCALE_COMMENT="#";
    fi;

    if [ x"${axis}" = x"z" ]; then
        echo "${LOGARITHMIC_SCALE_COMMENT}set logscale z" >> ${file};
    fi;
}


function finalize_gplt_file
{
    local file="${1}";
    local name="${2}";

    if [ ${PREVIEW_TIME} -eq 0 ]; then
        PREVIEW_COMMENT="#";
    else
        PREVIEW_COMMENT="";
    fi;
    echo "${PREVIEW_COMMENT}set terminal x11" >> "${file}";
    echo "${PREVIEW_COMMENT}set data style lines" >> "${file}";
    echo "${PREVIEW_COMMENT}set size 1,1" >> "${file}";
    echo "${PREVIEW_COMMENT}replot" >> "${file}";
    echo "${PREVIEW_COMMENT}pause ${PREVIEW_TIME}" >> "${file}";
    cat "${file}" | sed 's/,$//' > "${file}.tmp";
    mv "${file}.tmp" "${file}";
    cat "${file}" | gnuplot > "experiment3d.${name}.ps" 2>/dev/null &
}


function plot_kappa
{
    echo "${program}: Plotting (3D) kappa... (detached, on for ${PREVIEW_TIME} seconds)";

    OUT="experiment3d.kappa.gplt";
    initialize_gplt_file "${OUT}" "z";

    echo "set cntrparam levels incremental 0,0.2,2" >> "${OUT}";
    echo "set zlabel \"Kappa\"" >> "${OUT}";
    echo "splot\\" >> "${OUT}";
    unset COMMA;
    for i in *.x-y-kappa.txt; do
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        stem=`echo ${i} | sed "s/[.]x-y-kappa[.]txt//"`;
        echo "    '${i}'\\" >> "${OUT}";
	echo "        title '${stem}'\\" >> "${OUT}";
        echo -n "        with lines" >> "${OUT}";
	COMMA=",";
    done;
    echo >> "${OUT}";

    finalize_gplt_file "${OUT}" "kappa";
}


function plot_time
{
    echo "${program}: Plotting (3D) ${1} time... (detached, on for ${PREVIEW_TIME} seconds)";

    OUT="experiment3d.time-${1}.gplt";
    initialize_gplt_file "${OUT}" "z";

    first=`echo "${1}" | cut -c1 | tr [:lower:] [:upper:]`;
    rest=`echo "${1}" | cut -c2-`;
    echo "set zlabel \"${first}${rest}\nTime\"" >> "${OUT}";
    echo "splot\\" >> "${OUT}";
    unset COMMA;
    for i in *.x-y-time-${1}.txt; do
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        stem=`echo ${i} | sed "s/[.]x-y-time-${1}[.]txt//"`;
        echo "    '${i}'\\" >> "${OUT}";
	echo "        title '${stem}'\\" >> "${OUT}";
        if [ x"${1}" = x"scattered" ]; then
            echo -n "        with points" >> "${OUT}";
        else
            echo -n "        with lines" >> "${OUT}";
        fi;
	COMMA=",";
    done;
    echo >> "${OUT}";

    finalize_gplt_file "${OUT}" "time-${1}";
}


function plot_constraint_checks
{
    echo "${program}: Plotting (3D) ${1} constraint checks... (detached, on for ${PREVIEW_TIME} seconds)";

    OUT="experiment3d.ccks-${1}.gplt";
    initialize_gplt_file "${OUT}" "z";

    first=`echo "${1}" | cut -c1 | tr [:lower:] [:upper:]`;
    rest=`echo "${1}" | cut -c2-`;
    echo "set zlabel \"${first}${rest}\nConstraint Checks\"" >> "${OUT}";
    echo "splot\\" >> "${OUT}";
    unset COMMA;
    for i in *.x-y-ccks-${1}.txt; do
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        stem=`echo ${i} | sed "s/[.]x-y-ccks-${1}[.]txt//"`;
        echo "    '${i}'\\" >> "${OUT}";
	echo "        title '${stem}'\\" >> "${OUT}";
        if [ x"${1}" = x"scattered" ]; then
            echo -n "        with points" >> "${OUT}";
        else
            echo -n "        with lines" >> "${OUT}";
        fi;
	COMMA=",";
    done;
    echo >> "${OUT}";

    finalize_gplt_file "${OUT}" "ccks-${1}";
}


function plot_total_nodes
{
    echo "${program}: Plotting (3D) ${1} total nodes... (detached, on for ${PREVIEW_TIME} seconds)";

    OUT="experiment3d.nodes-${1}.gplt";
    initialize_gplt_file "${OUT}" "z";

    first=`echo "${1}" | cut -c1 | tr [:lower:] [:upper:]`;
    rest=`echo "${1}" | cut -c2-`;
    echo "set zlabel \"${first}${rest}\nNodes\"" >> "${OUT}";
    echo "splot\\" >> "${OUT}";
    unset COMMA;
    for i in *.x-y-nodes-${1}.txt; do
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        stem=`echo ${i} | sed "s/[.]x-y-nodes-${1}[.]txt//"`;
        echo "    '${i}'\\" >> "${OUT}";
	echo "        title '${stem}'\\" >> "${OUT}";
        if [ x"${1}" = x"scattered" ]; then
            echo -n "        with points" >> "${OUT}";
        else
            echo -n "        with lines" >> "${OUT}";
        fi;
	COMMA=",";
    done;
    echo >> "${OUT}";

    finalize_gplt_file "${OUT}" "nodes-${1}";
}


function plot_total_backtracks
{
    echo "${program}: Plotting (3D) ${1} total backtracks... (detached, on for ${PREVIEW_TIME} seconds)";

    OUT="experiment3d.backtracks-${1}.gplt";
    initialize_gplt_file "${OUT}" "z";

    first=`echo "${1}" | cut -c1 | tr [:lower:] [:upper:]`;
    rest=`echo "${1}" | cut -c2-`;
    echo "set zlabel \"${first}${rest}\nBacktracks\"" >> "${OUT}";
    echo "splot\\" >> "${OUT}";
    unset COMMA;
    for i in *.x-y-backtracks-${1}.txt; do
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        stem=`echo ${i} | sed "s/[.]x-y-backtracks-${1}[.]txt//"`;
        echo "    '${i}'\\" >> "${OUT}";
	echo "        title '${stem}'\\" >> "${OUT}";
        if [ x"${1}" = x"scattered" ]; then
            echo -n "        with points" >> "${OUT}";
        else
            echo -n "        with lines" >> "${OUT}";
        fi;
	COMMA=",";
    done;
    echo >> "${OUT}";

    finalize_gplt_file "${OUT}" "backtracks-${1}";
}


function plot_total_leaves
{
    echo "${program}: Plotting (3D) ${1} total leaves... (detached, on for ${PREVIEW_TIME} seconds)";

    OUT="experiment3d.leaves-${1}.gplt";
    initialize_gplt_file "${OUT}" "z";

    first=`echo "${1}" | cut -c1 | tr [:lower:] [:upper:]`;
    rest=`echo "${1}" | cut -c2-`;
    echo "set zlabel \"${first}${rest}\nLeaves\"" >> "${OUT}";
    echo "splot\\" >> "${OUT}";
    unset COMMA;
    for i in *.x-y-leaves-${1}.txt; do
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        stem=`echo ${i} | sed "s/[.]x-y-leaves-${1}[.]txt//"`;
        echo "    '${i}'\\" >> "${OUT}";
	echo "        title '${stem}'\\" >> "${OUT}";
        if [ x"${1}" = x"scattered" ]; then
            echo -n "        with points" >> "${OUT}";
        else
            echo -n "        with lines" >> "${OUT}";
        fi;
	COMMA=",";
    done;
    echo >> "${OUT}";

    finalize_gplt_file "${OUT}" "leaves-${1}";
}


function plot_total_heuristic_mistakes
{
    echo "${program}: Plotting (3D) ${1} total heuristic mistakes... (detached, on for ${PREVIEW_TIME} seconds)";

    OUT="experiment3d.vhms-${1}.gplt";
    initialize_gplt_file "${OUT}" "z";

    first=`echo "${1}" | cut -c1 | tr [:lower:] [:upper:]`;
    rest=`echo "${1}" | cut -c2-`;
    echo "set zlabel \"${first}${rest}\nHeuristic Mistakes\"" >> "${OUT}";
    echo "splot\\" >> "${OUT}";
    unset COMMA;
    for i in *.x-y-vhms-${1}.txt; do
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        stem=`echo ${i} | sed "s/[.]x-y-vhms-${1}[.]txt//"`;
        echo "    '${i}'\\" >> "${OUT}";
	echo "        title '${stem}'\\" >> "${OUT}";
        if [ x"${1}" = x"scattered" ]; then
            echo -n "        with points" >> "${OUT}";
        else
            echo -n "        with lines" >> "${OUT}";
        fi;
	COMMA=",";
    done;
    echo >> "${OUT}";

    finalize_gplt_file "${OUT}" "vhms-${1}";
}


function plot_overall_nodes_improvement_ratio
{
    echo "${program}: Plotting (3D) ${1} overall nodes improvement ratio... (detached, on for ${PREVIEW_TIME} seconds)";

    OUT="experiment3d.onir-${1}.gplt";
    initialize_gplt_file "${OUT}" "z";

    first=`echo "${1}" | cut -c1 | tr [:lower:] [:upper:]`;
    rest=`echo "${1}" | cut -c2-`;
    echo "set zlabel \"${first}${rest}\nRefutation Nodes\nImprovement Ratio\"" >> "${OUT}";
    echo "splot\\" >> "${OUT}";
    unset COMMA;
    for i in *.x-y-onir-${1}.txt; do
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        stem=`echo ${i} | sed "s/[.]x-y-onir-${1}[.]txt//"`;
        echo "    '${i}'\\" >> "${OUT}";
	echo "        title '${stem}'\\" >> "${OUT}";
        if [ x"${1}" = x"scattered" ]; then
            echo -n "        with points" >> "${OUT}";
        else
            echo -n "        with lines" >> "${OUT}";
        fi;
	COMMA=",";
    done;
    echo >> "${OUT}";

    finalize_gplt_file "${OUT}" "onir-${1}";
}


function plot_overall_actual_number_of_nodes
{
    echo "${program}: Plotting (3D) ${1} overall actual number of nodes... (detached, on for ${PREVIEW_TIME} seconds)";

    OUT="experiment3d.oonn-${1}.gplt";
    initialize_gplt_file "${OUT}" "z";

    first=`echo "${1}" | cut -c1 | tr [:lower:] [:upper:]`;
    rest=`echo "${1}" | cut -c2-`;
    echo "set zlabel \"${first}${rest}\nOverall Actual\nNumber Of Nodes\"" >> "${OUT}";
    echo "splot\\" >> "${OUT}";
    unset COMMA;
    for i in *.x-y-oonn-${1}.txt; do
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        stem=`echo ${i} | sed "s/[.]x-y-oonn-${1}[.]txt//"`;
        echo "    '${i}'\\" >> "${OUT}";
	echo "        title '${stem}'\\" >> "${OUT}";
        if [ x"${1}" = x"scattered" ]; then
            echo -n "        with points" >> "${OUT}";
        else
            echo -n "        with lines" >> "${OUT}";
        fi;
	COMMA=",";
    done;
    echo >> "${OUT}";

    finalize_gplt_file "${OUT}" "oonn-${1}";
}


function plot_overall_shorter_number_of_nodes
{
    echo "${program}: Plotting (3D) ${1} overall shorter number of nodes... (detached, on for ${PREVIEW_TIME} seconds)";

    OUT="experiment3d.opnn-${1}.gplt";
    initialize_gplt_file "${OUT}" "z";

    first=`echo "${1}" | cut -c1 | tr [:lower:] [:upper:]`;
    rest=`echo "${1}" | cut -c2-`;
    echo "set zlabel \"${first}${rest}\nOverall Shorter\nNumber Of Nodes\"" >> "${OUT}";
    echo "splot\\" >> "${OUT}";
    unset COMMA;
    for i in *.x-y-opnn-${1}.txt; do
        if [ x"${COMMA}" != x"" ]; then echo "${COMMA}\\" >> "${OUT}"; fi;
        stem=`echo ${i} | sed "s/[.]x-y-opnn-${1}[.]txt//"`;
        echo "    '${i}'\\" >> "${OUT}";
	echo "        title '${stem}'\\" >> "${OUT}";
        if [ x"${1}" = x"scattered" ]; then
            echo -n "        with points" >> "${OUT}";
        else
            echo -n "        with lines" >> "${OUT}";
        fi;
	COMMA=",";
    done;
    echo >> "${OUT}";

    finalize_gplt_file "${OUT}" "opnn-${1}";
}


function plot_optimistic_search_failures
{
    echo "${program}: Plotting (3D) optimistic search failures... (detached, on for ${PREVIEW_TIME} seconds)";

    OUT="experiment3d.osfs.gplt";
    # It makes no sense to ever plot this on a logarithmic scale.
    initialize_gplt_file "${OUT}" "!";

    echo "set zlabel 'Optimistic Search Failures'" >> "${OUT}";
    echo "splot `for i in *.x-y-osfs.txt; do\
                     stem=\`echo ${i} | sed 's/[.]x-y-osfs[.]txt//'\`;\
                     echo -n \"'${i}' title '${stem}',\";\
                 done;`" >> "${OUT}";

    finalize_gplt_file "${OUT}" "osfs";
}


function patch_common_file
{
    file="${1}";
    echo >> "${file}";
    echo "# Automatically generated tightness." >> "${file}";
    echo "TIGHTNESS=\"${TIGHTNESS}\"" >> "${file}";
}


function patch_output_file
{
    file="${1}";

    # We only want to preview the 3D data.
    sed 's/PREVIEW_TIME=/#PREVIEW_TIME=/g' "${file}" > "tmp-${file}";
    mv "tmp-${file}" "${file}";
}


program=`basename "${0}"`;
srcdir=`dirname "${0}"`;

# The name of the cache directory inside each experiment's directory.
CACHE="cache";

. common-run.conf;
if [ $? -ne 0 ]; then
    exit 13;
fi;

. output.conf;
if [ $? -ne 0 ]; then
    exit 13;
fi;

. name.conf
if [ $? -ne 0 ]; then
    exit 13;
fi;

# Respect the given priority even for this script.
renice ${PRIORITY} $$ >/dev/null;

echo "${program}: 3D Experiment:";
echo "${program}:   Name: ${PLOT_NAME}";
echo "${program}:   Variables: ${VARIABLES}";
echo "${program}:   Domain size: ${DOMAIN_SIZE}";
echo "${program}:   Density range: ${RANGE_BEGIN}-${RANGE_END}";
echo "${program}:   Density granularity: ${GRANULARITY}";
echo "${program}:   Tightness range: ${TIGHTNESS_RANGE_BEGIN}-${TIGHTNESS_RANGE_END}";
echo "${program}:   Tightness granularity: ${TIGHTNESS_GRANULARITY}";

if [ x"${PHASE_TRANSITION}" != x"" ]; then
    echo "${program}:   Phase transition: ${PHASE_TRANSITION}";
else
    echo "${program}:   Phase transition: N/A";
fi;

echo "${program}:   Options: \"${OPTIONS}\"";
echo "${program}:   Priority: ${PRIORITY}";
echo "${program}:   Timeout: ${TIMEOUT}s";
echo "${program}:   Runs: ${RUNS}";


TIGHTNESS=${TIGHTNESS_RANGE_BEGIN};
while true; do
    TIGHTNESS=`echo ${TIGHTNESS} | sed s/^[.]/0./`;
    DIRECTORY=`printf %.08f ${TIGHTNESS}`;

    echo "${program}:";
    if [ ! -d "${DIRECTORY}" ]; then
        echo "${program}: Creating 2D experiment directory for ${TIGHTNESS}";
        mkdir "${DIRECTORY}" >/dev/null 2>&1;
        cp *.conf "${DIRECTORY}";
        patch_common_file "${DIRECTORY}/common-run.conf";
    else
        echo "${program}: Directory for tightness ${TIGHTNESS} already exists" 1>&2;
        # Make sure we'll have the latest and greatest configuration files.
        for c in *.conf; do
            if [ x"${c}" = x"common-run.conf" ]; then
                file="tmp-common-run.txt";
                cp "common-run.conf" "${file}";
                patch_common_file "${file}";
            elif [ x"${c}" = x"output.conf" ]; then
                file="tmp-output.txt";
                cp "output.conf" "${file}";
                patch_output_file "${file}";
            else
                file="${c}";
            fi;

            diff "${file}" "${DIRECTORY}/${c}" > /dev/null;
            if [ $? -ne 0 ]; then
                cp "${file}" "${DIRECTORY}/${c}";
            fi;

            if [ x"${c}" = x"common-run.conf" -o\
                 x"${c}" = x"output.conf" ]; then
                rm -f "${file}";
            fi;
        done;
    fi;

    cd "${DIRECTORY}" >/dev/null 2>&1;

    ${srcdir}/csp_random_experiment2d.sh;
    if [ $? -ne 0 ]; then
        exit 13;
    fi;

    cd -;

    TIGHTNESS=`echo ${TIGHTNESS} + ${TIGHTNESS_GRANULARITY} | bc -l`;
    gt=`echo "${TIGHTNESS} > ${TIGHTNESS_RANGE_END}" | bc`;
    if [ ${gt} -eq 1 ]; then
        break;
    fi;
done;

for i in *-run.conf; do
    if [ ${i} = "common-run.conf" ]; then
        continue;
    fi;
    unset EXPERIMENT3D_NAME;
    . ${i};
    stem=`echo "${i}" | sed 's/-run[.]conf//'`;
    echo "${program}:";
    echo "${program}: Combining 3D data for ${stem}...";

    if [ x"${PLOT_KAPPA}" = x"yes" ]; then
        rm -f "${stem}.x-y-kappa.txt";
    fi;
    if [ x"${PLOT_TIME}" = x"yes" ]; then
        rm -f "${stem}.x-y-time-scattered.txt";
        rm -f "${stem}.x-y-time-average.txt";
        rm -f "${stem}.x-y-time-median.txt";
    fi;
    if [ x"${PLOT_CONSTRAINT_CHECKS}" = x"yes" ]; then
        rm -f "${stem}.x-y-ccks-scattered.txt";
        rm -f "${stem}.x-y-ccks-average.txt";
        rm -f "${stem}.x-y-ccks-median.txt";
    fi;
    if [ x"${PLOT_TOTAL_NODES}" = x"yes" ]; then
        rm -f "${stem}.x-y-nodes-scattered.txt";
        rm -f "${stem}.x-y-nodes-average.txt";
        rm -f "${stem}.x-y-nodes-median.txt";
    fi;
    if [ x"${PLOT_TOTAL_BACKTRACKS}" = x"yes" ]; then
        rm -f "${stem}.x-y-backtracks-scattered.txt";
        rm -f "${stem}.x-y-backtracks-average.txt";
        rm -f "${stem}.x-y-backtracks-median.txt";
    fi;
    if [ x"${PLOT_TOTAL_LEAVES}" = x"yes" ]; then
        rm -f "${stem}.x-y-leaves-scattered.txt";
        rm -f "${stem}.x-y-leaves-average.txt";
        rm -f "${stem}.x-y-leaves-median.txt";
    fi;
    if [ x"${PLOT_TOTAL_HEURISTIC_MISTAKES}" = x"yes" ]; then
        rm -f "${stem}.x-y-vhms-scattered.txt";
        rm -f "${stem}.x-y-vhms-average.txt";
        rm -f "${stem}.x-y-vhms-median.txt";
    fi;
    if [ x"${PLOT_OVERALL_NODES_IMPROVEMENT_RATIO}" = x"yes" ]; then
        rm -f "${stem}.x-y-onir-scattered.txt";
        rm -f "${stem}.x-y-onir-average.txt";
        rm -f "${stem}.x-y-onir-median.txt";
    fi;
    if [ x"${PLOT_OVERALL_ACTUAL_NUMBER_OF_NODES}" = x"yes" ]; then
        rm -f "${stem}.x-y-oonn-scattered.txt";
        rm -f "${stem}.x-y-oonn-average.txt";
        rm -f "${stem}.x-y-oonn-median.txt";
    fi;
    if [ x"${PLOT_OVERALL_SHORTER_NUMBER_OF_NODES}" = x"yes" ]; then
        rm -f "${stem}.x-y-opnn-scattered.txt";
        rm -f "${stem}.x-y-opnn-average.txt";
        rm -f "${stem}.x-y-opnn-median.txt";
    fi;
    if [ x"${PLOT_OPTIMISTIC_SEARCH_FAILURES}" = x"yes" ]; then
        rm -f "${stem}.x-y-osfs.txt";
    fi;

    TIGHTNESS=${TIGHTNESS_RANGE_BEGIN};
    while true; do
        TIGHTNESS=`echo ${TIGHTNESS} | sed s/^[.]/0./`;
       DIRECTORY=`printf %.08f ${TIGHTNESS}`;

        if [ x"${PLOT_KAPPA}" = x"yes" ]; then
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-kappa.txt"\
                >> "${stem}.x-y-kappa.txt";
            if [ x"${PLOT_GRID}" != x"yes" ]; then
                echo >> "${stem}.x-y-kappa.txt";
            fi;
        fi;

        if [ x"${PLOT_TIME}" = x"yes" ]; then
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-time-scattered.txt"\
                >> "${stem}.x-y-time-scattered.txt";
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-time-average.txt"\
                >> "${stem}.x-y-time-average.txt";
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-time-median.txt"\
                >> "${stem}.x-y-time-median.txt";
            if [ x"${PLOT_GRID}" != x"yes" ]; then
                echo >> "${stem}.x-y-time-scattered.txt";
                echo >> "${stem}.x-y-time-average.txt";
                echo >> "${stem}.x-y-time-median.txt";
            fi;
        fi;

        if [ x"${PLOT_CONSTRAINT_CHECKS}" = x"yes" ]; then
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-ccks-scattered.txt"\
                >> "${stem}.x-y-ccks-scattered.txt";
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-ccks-average.txt"\
                >> "${stem}.x-y-ccks-average.txt";
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-ccks-median.txt"\
                >> "${stem}.x-y-ccks-median.txt";
            if [ x"${PLOT_GRID}" != x"yes" ]; then
                echo >> "${stem}.x-y-ccks-scattered.txt";
                echo >> "${stem}.x-y-ccks-average.txt";
                echo >> "${stem}.x-y-ccks-median.txt";
            fi;
        fi;

        if [ x"${PLOT_TOTAL_NODES}" = x"yes" ]; then
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-nodes-scattered.txt"\
                >> "${stem}.x-y-nodes-scattered.txt";
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-nodes-average.txt"\
                >> "${stem}.x-y-nodes-average.txt";
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-nodes-median.txt"\
                >> "${stem}.x-y-nodes-median.txt";
            if [ x"${PLOT_GRID}" != x"yes" ]; then
                echo >> "${stem}.x-y-nodes-scattered.txt";
                echo >> "${stem}.x-y-nodes-average.txt";
                echo >> "${stem}.x-y-nodes-median.txt";
            fi;
        fi;

        if [ x"${PLOT_TOTAL_BACKTRACKS}" = x"yes" ]; then
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-backtracks-scattered.txt"\
                >> "${stem}.x-y-backtracks-scattered.txt";
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-backtracks-average.txt"\
                >> "${stem}.x-y-backtracks-average.txt";
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-backtracks-median.txt"\
                >> "${stem}.x-y-backtracks-median.txt";
            if [ x"${PLOT_GRID}" != x"yes" ]; then
                echo >> "${stem}.x-y-backtracks-scattered.txt";
                echo >> "${stem}.x-y-backtracks-average.txt";
                echo >> "${stem}.x-y-backtracks-median.txt";
            fi;
        fi;

        if [ x"${PLOT_TOTAL_LEAVES}" = x"yes" ]; then
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-leaves-scattered.txt"\
                >> "${stem}.x-y-leaves-scattered.txt";
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-leaves-average.txt"\
                >> "${stem}.x-y-leaves-average.txt";
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-leaves-median.txt"\
                >> "${stem}.x-y-leaves-median.txt";
            if [ x"${PLOT_GRID}" != x"yes" ]; then
                echo >> "${stem}.x-y-leaves-scattered.txt";
                echo >> "${stem}.x-y-leaves-average.txt";
                echo >> "${stem}.x-y-leaves-median.txt";
            fi;
        fi;

        if [ x"${PLOT_TOTAL_HEURISTIC_MISTAKES}" = x"yes" ]; then
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-vhms-scattered.txt"\
                >> "${stem}.x-y-vhms-scattered.txt";
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-vhms-average.txt"\
                >> "${stem}.x-y-vhms-average.txt";
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-vhms-median.txt"\
                >> "${stem}.x-y-vhms-median.txt";
            if [ x"${PLOT_GRID}" != x"yes" ]; then
                echo >> "${stem}.x-y-vhms-scattered.txt";
                echo >> "${stem}.x-y-vhms-average.txt";
                echo >> "${stem}.x-y-vhms-median.txt";
            fi;
        fi;

        if [ x"${PLOT_OVERALL_NODES_IMPROVEMENT_RATIO}" = x"yes" ]; then
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-onir-scattered.txt"\
                >> "${stem}.x-y-onir-scattered.txt";
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-onir-average.txt"\
                >> "${stem}.x-y-onir-average.txt";
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-onir-median.txt"\
                >> "${stem}.x-y-onir-median.txt";
            if [ x"${PLOT_GRID}" != x"yes" ]; then
                echo >> "${stem}.x-y-onir-scattered.txt";
                echo >> "${stem}.x-y-onir-average.txt";
                echo >> "${stem}.x-y-onir-median.txt";
            fi;
        fi;

        if [ x"${PLOT_OVERALL_ACTUAL_NUMBER_OF_NODES}" = x"yes" ]; then
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-oonn-scattered.txt"\
                >> "${stem}.x-y-oonn-scattered.txt";
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-oonn-average.txt"\
                >> "${stem}.x-y-oonn-average.txt";
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-oonn-median.txt"\
                >> "${stem}.x-y-oonn-median.txt";
            if [ x"${PLOT_GRID}" != x"yes" ]; then
                echo >> "${stem}.x-y-oonn-scattered.txt";
                echo >> "${stem}.x-y-oonn-average.txt";
                echo >> "${stem}.x-y-oonn-median.txt";
            fi;
        fi;

        if [ x"${PLOT_OVERALL_SHORTER_NUMBER_OF_NODES}" = x"yes" ]; then
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-opnn-scattered.txt"\
                >> "${stem}.x-y-opnn-scattered.txt";
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-opnn-average.txt"\
                >> "${stem}.x-y-opnn-average.txt";
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-opnn-median.txt"\
                >> "${stem}.x-y-opnn-median.txt";
            if [ x"${PLOT_GRID}" != x"yes" ]; then
                echo >> "${stem}.x-y-opnn-scattered.txt";
                echo >> "${stem}.x-y-opnn-average.txt";
                echo >> "${stem}.x-y-opnn-median.txt";
            fi;
        fi;

        if [ x"${PLOT_OPTIMISTIC_SEARCH_FAILURES}" = x"yes" ]; then
            cat "${DIRECTORY}/${CACHE}/${EXPERIMENT3D_NAME}.x-y-osfs.txt"\
                >> "${stem}.x-y-osfs.txt";
            if [ x"${PLOT_GRID}" != x"yes" ]; then
                echo >> "${stem}.x-y-osfs.txt";
            fi;
        fi;

        TIGHTNESS=`echo ${TIGHTNESS} + ${TIGHTNESS_GRANULARITY} | bc -l`;
        gt=`echo "${TIGHTNESS} > ${TIGHTNESS_RANGE_END}" | bc`;
        if [ ${gt} -eq 1 ]; then
            break;
        fi;
    done;
done;

if [ x"${PLOT_KAPPA}" = x"yes" ]; then
    plot_kappa;
fi;

if [ x"${PLOT_TIME}" = x"yes" ]; then
    plot_time "scattered";
    plot_time "average";
    plot_time "median";
fi;

if [ x"${PLOT_CONSTRAINT_CHECKS}" = x"yes" ]; then
    plot_constraint_checks "scattered";
    plot_constraint_checks "average";
    plot_constraint_checks "median";
fi;

if [ x"${PLOT_TOTAL_NODES}" = x"yes" ]; then
    plot_total_nodes "scattered";
    plot_total_nodes "average";
    plot_total_nodes "median";
fi;

if [ x"${PLOT_TOTAL_BACKTRACKS}" = x"yes" ]; then
    plot_total_backtracks "scattered";
    plot_total_backtracks "average";
    plot_total_backtracks "median";
fi;

if [ x"${PLOT_TOTAL_LEAVES}" = x"yes" ]; then
    plot_total_leaves "scattered";
    plot_total_leaves "average";
    plot_total_leaves "median";
fi;

if [ x"${PLOT_TOTAL_HEURISTIC_MISTAKES}" = x"yes" ]; then
    plot_total_heuristic_mistakes "scattered";
    plot_total_heuristic_mistakes "average";
    plot_total_heuristic_mistakes "median";
fi;

if [ x"${PLOT_OVERALL_NODES_IMPROVEMENT_RATIO}" = x"yes" ]; then
    plot_overall_nodes_improvement_ratio "scattered";
    plot_overall_nodes_improvement_ratio "average";
    plot_overall_nodes_improvement_ratio "median";
fi;

if [ x"${PLOT_OVERALL_ACTUAL_NUMBER_OF_NODES}" = x"yes" ]; then
    plot_overall_actual_number_of_nodes "scattered";
    plot_overall_actual_number_of_nodes "average";
    plot_overall_actual_number_of_nodes "median";
fi;

if [ x"${PLOT_OVERALL_SHORTER_NUMBER_OF_NODES}" = x"yes" ]; then
    plot_overall_shorter_number_of_nodes "scattered";
    plot_overall_shorter_number_of_nodes "average";
    plot_overall_shorter_number_of_nodes "median";
fi;

if [ x"${PLOT_OPTIMISTIC_SEARCH_FAILURES}" = x"yes" ]; then
    plot_optimistic_search_failures;
fi;

exit 0;
