#! /bin/sh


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

# $Id: csp_promise_experiment.sh,v 1.20 2004/10/25 18:38:30 tudor Exp $


function detect_bin
{
    echo "${program}: Detecting binary directory...";

    if [ -x ./csp_random ]; then BIN="."; else
    if [ -x ../csp_random ]; then BIN=".."; else
    if [ -x ../../csp_random ]; then BIN="../.."; else
    if [ -x ../../../csp_random ]; then BIN="../../.."; else
    if [ -x ../../../../csp_random ]; then BIN="../../../.."; fi; fi; fi; fi; fi
}


function create_postscript
{
    gnuplot "${1}".gplt > "${1}".ps 2> stderr;

    # Filter out stupid gnuplot info messages and empty lines.
    cat stderr |
        grep -v "contour for surfaces" |
        grep -v "as linear segments" |
        grep -v "automatic levels" |
        grep -v "contour line types are" |
        egrep -v ^$ > real_stderr;
    mv real_stderr stderr;
    ls -la stderr | grep " 0 " >/dev/null 2>&1;
    if [ $? -ne 0 ]; then
        echo;
        cat stderr;
    fi;

    rm -f stderr real_stderr;
}


function create_unified_postscript
{
    gnuplot "${1}" > "${2}" 2> stderr;

    # Filter out stupid gnuplot info messages and empty lines.
    cat stderr |
        grep -v "contour for surfaces" |
        grep -v "as linear segments" |
        grep -v "automatic levels" |
        grep -v "contour line types are" |
        egrep -v ^$ > real_stderr;
    mv real_stderr stderr;
    ls -la stderr | grep " 0 " >/dev/null 2>&1;
    if [ $? -ne 0 ]; then
        echo;
        cat stderr;
    fi;

    rm -f stderr real_stderr;
}


# $1: GNU Plot file stem.
# $2: x label.
# $3: y label.
# $4: style (points, linespoints, etc.).
function create_2d_gnuplot_file
{
    local file="${1}".gplt;

    > ${file};
    echo "set grid" >> ${file};
    echo "set size 1,1" >> ${file};
    echo "set terminal postscript color" >> ${file};
    echo -n "set title \"${HEURISTIC_NAME}\\n" >> ${file};
    echo -n "Variables = ${VARIABLES}" >> ${file};
    echo ", Domain Size = ${DOMAIN_SIZE}\"" >> ${file};
    echo "#set logscale y" >> ${file};
    echo "set xlabel \"${2}\"" >> ${file};
    echo "set ylabel \"${3}\"" >> ${file};
    echo "plot [] [] '${1}.txt' notitle with ${4}" >> ${file};
}


# $1: GNU Plot file stem.
# $2: x label.
# $3: y label.
# $4: y label.
# $5: style (points, linespoints, etc.).
function create_3d_gnuplot_file
{
    local file="${1}".gplt;

    > ${file};
    echo "set grid" >> ${file};
    echo "set size 1,1" >> ${file};
    echo "set terminal postscript color" >> ${file};
    echo -n "set title \"${HEURISTIC_NAME}\\n" >> ${file};
    echo -n "Variables = ${VARIABLES}" >> ${file};
    echo ", Domain Size = ${DOMAIN_SIZE}\"" >> ${file};
    echo "#set logscale z" >> ${file};
    echo "set contour both" >> ${file};
    echo "show contour" >> ${file};
    echo "set xlabel \"${2}\"" >> ${file};
    echo "set ylabel \"${3}\"" >> ${file};
    echo "set zlabel \"${4}\"" >> ${file};
    echo "splot [] [] [] '${1}.txt' notitle with ${5}" >> ${file};
}


function add_experiment
{
    rm -f tmp;
    t=${TIGHTNESS_BEGIN};
    while true; do
        echo "Tightness ${t}:";
        n=0;
        while [ ${n} -lt ${RUNS} ]; do
            while true; do
                echo -n "    Generating all solutions...";
                ${BIN}/${PROBLEM} -d k-way -f ac3\
                    -v ${VARIABLES} -S ${DOMAIN_SIZE} -T${t} -D${DENSITY}\
                    --fancy --greedy -q -a -s\
                    -h min-domain/degree-variable -h random-variable\
                    -h dynamic-min-conflicts-value -h random-value\
                    --save-problem=problem\
                    --save-solutions=solutions >tmp 2>&1;
                grep "No solutions" tmp >/dev/null;
                if [ $? -ne 0 ]; then
                    cat tmp >> "${log}";
                    echo " done";
                    break;
                else
                    echo " no solutions";
                fi;
            done
            echo -n "    Solving instance $n...";
            ${BIN}/${PROBLEM} -d k-way -f ac3 --fancy -s\
                -h min-domain/degree-variable -h random-variable\
                -h ${HEURISTIC}:1::on\
                --heuristic-mistakes --last-path-selections\
                --backtracks --nodes --leaves\
                --branching-assignments\
                --ffa --ffa-depth-limit=1\
                --load-problem=problem\
                --load-solutions=solutions -l >tmp 2>&1;
            echo " done";
            nn=`grep Original tmp | wc -l`;
            np=`grep proximity tmp | wc -l`;
            if [ $nn -eq $np ]; then
                cat tmp >> ${output};
                rm -f tmp;
            else
                echo "${program}: Data verification failed!" 1>&2;
                exit 13;
            fi;
            n=`expr ${n} + 1`;
        done;
        t=`echo ${t} + ${TIGHTNESS_STEP} | bc -l`;
        gt=`echo "${t} > ${TIGHTNESS_END}000001" | bc -l`;
        if [ $gt -eq 1 ]; then
            break;
        fi;
    done;

    rm -f problem-*.txt solutions-*.txt tmp;
}


function unify_plots
{
    echo "Generating unified plots:";
    rm -f *.gplt *.ps;
    for dir in *; do
        if [ -d "${dir}" ]; then
	    ls "${dir}"/*.gplt >/dev/null 2>&1;
	    if [ $? -eq 0 ]; then
                cp "${dir}"/*.gplt .;
	    fi;
        fi
    done;
    gplt="_tmp.gplt";
    rm -f ${gplt};
    for file in [a-z]*.gplt; do
        echo -n "    ${file}...";
        stem=`echo ${file} | sed 's/\.gplt//g'`;
        data=`echo ${file} | sed 's/gplt/txt/g'`;
        plot=`echo ${file} | sed 's/gplt/ps/g'`;

        rm -f "${gplt}" "${plot}";
        cat "${file}" |
            grep -v 'plot\|lines\|points\|dots\|contour' |
	    sed 's/set title ".*\\n/set title "/' >\
            "${gplt}";
        grep splot "${file}" >/dev/null;
        if [ $? -eq 0 ]; then
        echo "splot [] [] []\\" >> "${gplt}";
        style="lines";
        else
        echo "plot [] []\\" >> "${gplt}";
        style="linespoints";
        fi
        for dir in *; do
            if [ -d "${dir}" -a -f "${dir}/${data}" ]; then
                echo -n "    '${dir}/${data}' " >> "${gplt}";
                echo "title \"${dir}\" with ${style},\\" >> "${gplt}";
            fi
        done
        echo "    '' notitle" >> "${gplt}";

        create_unified_postscript "${gplt}" "${plot}";
        mv ${gplt} ${file};
        echo " done";
    done
}


function clean_experiment
{
    echo -n "${program}: Cleaning up...";
    rm -f "${log}" ${output} *.ps *.txt *.gplt;
    echo " done";
}


function clean_plot_data
{
    echo -n "${program}: Removing old data & plot files...";
    rm -f "[A-Z]*.txt" raw.txt *.ps *.gplt;
    echo " done";
}


function generate_RawData
{
    echo -n "    Raw data...";
    if [ ! -f ${raw} -o ${output} -nt ${raw} ]; then
        grep "proximity" ${output} | cut -d: -f8 > ${raw};
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Percentage
{
    echo -n "    Percentage...";
    if [ ! -f ${Percentage} -o ${raw} -nt ${Percentage} ]; then
        cut -d= -f3 ${raw} | cut -d/ -f1 | sed 's/%//g' > ${Percentage};
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Distance
{
    echo -n "    Distance...";
    if [ ! -f ${Distance} -o ${raw} -nt ${Distance} ]; then
        cut -d= -f3 ${raw} | cut -d/ -f2 | cut -d, -f1 > ${Distance};
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_MissDomainSize
{
    echo -n "    Miss Domain Size...";
    if [ ! -f ${MissDomainSize} -o ${raw} -nt ${MissDomainSize} ]; then
        cut -d= -f5 ${raw} | cut -d, -f1 > ${MissDomainSize};
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_HitDomainSize
{
    echo -n "    Hit Domain Size...";
    if [ ! -f ${HitDomainSize} -o ${output} -nt ${HitDomainSize} ]; then
        grep "Hit" ${output} |
            cut -d: -f8 |
        cut -d= -f4 |
        cut -d, -f1 >\
        ${HitDomainSize};
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_ScatteredMissProbability
{
    echo -n "    Scattered Miss Probability...";
    if [ ! -f ${ScatteredMissProbability} -o\
	 ${raw} -nt ${ScatteredMissProbability} ]; then
        cut -d= -f6 ${raw} |
	cut -d, -f1 |
	cut -d\) -f1 |
        (while read n; do echo "1 - ${n}"; done) |
        bc -l >\
            ${ScatteredMissProbability};
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_ScatteredHitProbability
{
    echo -n "    Scattered Hit Probability...";
    if [ ! -f ${ScatteredHitProbability} -o\
         ${output} -nt ${ScatteredHitProbability} ]; then
        grep "Hit" ${output} |
        cut -d: -f8 |
        cut -d= -f5 |
        cut -d, -f1 |
        cut -d\) -f1 >\
            ${ScatteredHitProbability};
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_ScatteredNodes
{
    echo -n "    Scattered Nodes...";
    if [ ! -f ${ScatteredNodes} -o ${output} -nt ${ScatteredNodes} ]; then
        grep "Original" ${output} |
            cut -d: -f6 |
            cut -d/ -f2 >\
            ${ScatteredNodes};
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Depth
{
    echo -n "    Depth...";
    if [ ! -f ${Depth} -o ${output} -nt ${Depth} ]; then
        grep "Mistake " ${output} |
        grep "depth" |
        cut -d, -f2 |
        sed 's/ depth //g' |
        cut -d' ' -f1 >\
            ${Depth};
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_MissTieBreakingRatio
{
    echo -n "    Miss Tie-Breaking...";
    if [ ! -f ${MissTieBreakingRatio} -o\
         ${output} -nt ${MissTieBreakingRatio} ]; then
        grep "tie-breaking for miss" ${output} |
            cut -d: -f8 |
            (while read n; do
		if [ $n -eq 1 ]; then
		    echo 0;
		else
		    echo 1;
		fi;
	    done) >\
            ${MissTieBreakingRatio};
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_PerfectDomainSize
{
    echo -n "    Perfect Domain Size...";
    if [ ! -f ${PerfectDomainSize} -o\
         ${output} -nt ${PerfectDomainSize} ]; then
        grep "Perfect position" ${output} |
        cut -d: -f7 |
        cut -d= -f2 |
        cut -d' ' -f1 >\
        ${PerfectDomainSize};
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_PerfectDepth
{
    echo -n "    Perfect Depth...";
    if [ ! -f ${PerfectDepth} -o\
	 ${output} -nt ${PerfectDepth} ]; then
        grep "Perfect position" ${output} |
        cut -d[ -f5 |
        cut -d] -f1 >\
        ${PerfectDepth};
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_PerfectPosition
{
    echo -n "    Perfect Position...";
    if [ ! -f ${PerfectPosition} -o\
         ${output} -nt ${PerfectPosition} ]; then
        grep "Perfect position" ${output} |
        cut -d: -f7 |
        cut -d= -f3 |
        cut -d' ' -f1 >\
        ${PerfectPosition};
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_FirstPerfectDomainSize
{
    echo -n "    First Perfect Domain Size...";
    if [ ! -f ${FirstPerfectDomainSize} -o\
         ${output} -nt ${FirstPerfectDomainSize} ]; then
        grep 'Perfect position #0' ${output} |
        cut -d= -f2 |
        cut -d' ' -f1 >\
        ${FirstPerfectDomainSize};
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_FirstPerfectDepth
{
    echo -n "    First Perfect Depth...";
    if [ ! -f ${FirstPerfectDepth} -o\
	 ${output} -nt ${FirstPerfectDepth} ]; then
        grep 'Perfect position #0' ${output} |
        cut -d[ -f5 |
        cut -d] -f1 >\
        ${FirstPerfectDepth};
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_FirstPerfectPosition
{
    echo -n "    First Perfect Position...";
    if [ ! -f ${FirstPerfectPosition} -o\
	 ${output} -nt ${FirstPerfectPosition} ]; then
        grep 'Perfect position #0' ${output} |
        cut -d= -f3 |
        cut -d' ' -f1 >\
        ${FirstPerfectPosition};
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Distance_ScatteredNodes
{
    echo -n "    Distance-ScatteredNodes plot...";
    if [ ! -f ${Distance_ScatteredNodes} -o\
         ! -f `echo ${Distance_ScatteredNodes}|sed 's/\.txt/.ps/'` -o\
         ${Distance} -nt ${Distance_ScatteredNodes} -o\
         ${ScatteredNodes} -nt ${Distance_ScatteredNodes} ]; then
        ${BIN}/csp_merge ${Distance} ${ScatteredNodes} |
            sort -n -k 1,1 -k 2,2 |
            uniq >\
            ${Distance_ScatteredNodes};
        create_2d_gnuplot_file\
            Distance-ScatteredNodes\
            "Distance To Perfect Value"\
            "Mistake Point Tree Size (# of nodes)"\
            "points";
        create_postscript Distance-ScatteredNodes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Percentage_ScatteredNodes
{
    echo -n "    Percentage-ScatteredNodes plot...";
    if [ ! -f ${Percentage_ScatteredNodes} -o\
         ! -f `echo ${Percentage_ScatteredNodes}|sed 's/\.txt/.ps/'` -o\
         ${Percentage} -nt ${Percentage_ScatteredNodes} -o\
         ${ScatteredNodes} -nt ${Percentage_ScatteredNodes} ]; then
        ${BIN}/csp_merge ${Percentage} ${ScatteredNodes} |
            sort -n -k 1,1 -k 2,2 |\
            uniq >\
            ${Percentage_ScatteredNodes};
        create_2d_gnuplot_file\
            Percentage-ScatteredNodes\
            "Proximity To Perfect Value (%)"\
            "Mistake Point Tree Size (# of nodes)"\
            "points";
        create_postscript Percentage-ScatteredNodes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Distance_Mistakes
{
    echo -n "    Distance-Mistakes plot...";
    if [ ! -f ${Distance_Mistakes} -o\
         ! -f `echo ${Distance_Mistakes}|sed 's/\.txt/.ps/'` -o\
         ${Distance} -nt ${Distance_Mistakes} ]; then
        sed 's/.*/1/g' ${Distance} > ones.txt;
        ${BIN}/csp_merge ${Distance} ones.txt |
            sort -n -k 1,1 |
            ${BIN}/csp_sum -2 >\
            ${Distance_Mistakes};
        rm -f ones.txt;
        create_2d_gnuplot_file\
            Distance-Mistakes\
            "Distance To Perfect Value"\
            "Number Of Mistakes"\
            "linespoints";
        create_postscript Distance-Mistakes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Distance_MissDomainSize
{
    echo -n "    Distance-MissDomainSize plot...";
    if [ ! -f ${Distance_MissDomainSize} -o\
         ! -f `echo ${Distance_MissDomainSize}|sed 's/\.txt/.ps/'` -o\
         ${Distance} -nt ${Distance_MissDomainSize} -o\
         ${MissDomainSize} -nt ${Distance_MissDomainSize} ]; then
        ${BIN}/csp_merge ${Distance} ${MissDomainSize} |
            sort -n -k 1,1 -k 2,2 >\
            ${Distance_MissDomainSize};
        create_2d_gnuplot_file\
            Distance-MissDomainSize\
            "Distance To Perfect Value"\
            "Domain Size"\
            "points";
        create_postscript Distance-MissDomainSize;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_MissDomainSize_Distance
{
    echo -n "    MissDomainSize-Distance plot...";
    if [ ! -f ${MissDomainSize_Distance} -o\
         ! -f `echo ${MissDomainSize_Distance}|sed 's/\.txt/.ps/'` -o\
         ${MissDomainSize} -nt ${MissDomainSize_Distance} -o\
         ${Distance} -nt ${MissDomainSize_Distance} ]; then
        ${BIN}/csp_merge ${MissDomainSize} ${Distance} |
            sort -n -k 1,1 -k 2,2 >\
            ${MissDomainSize_Distance};
        create_2d_gnuplot_file\
            MissDomainSize-Distance\
            "Domain Size"\
            "Distance To Perfect Value"\
            "points";
        create_postscript MissDomainSize-Distance;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Percentage_Mistakes
{
    echo -n "    Percentage-Mistakes plot...";
    if [ ! -f ${Percentage_Mistakes} -o\
         ! -f `echo ${Percentage_Mistakes}|sed 's/\.txt/.ps/'` -o\
         ${Percentage} -nt ${Percentage_Mistakes} ]; then
        sed 's/.*/1/g' ${Percentage} > ones.txt;
        ${BIN}/csp_merge ${Percentage} ones.txt |
            sort -n -k 1,1 |
            ${BIN}/csp_sum -2 >\
            ${Percentage_Mistakes};
        rm -f ones.txt;
        create_2d_gnuplot_file\
            Percentage-Mistakes\
            "Proximity To Perfect Value (%)"\
            "Number Of Mistakes"\
            "linespoints";
        create_postscript Percentage-Mistakes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Depth_Mistakes
{
    echo -n "    Depth-Mistakes plot...";
    if [ ! -f ${Depth_Mistakes} -o\
         ! -f `echo ${Depth_Mistakes}|sed 's/\.txt/.ps/'` -o\
         ${Depth} -nt ${Depth_Mistakes} ]; then
        sed 's/.*/1/g' ${Depth} > ones.txt;
        ${BIN}/csp_merge ${Depth} ones.txt |
            sort -n -k 1,1 |
            ${BIN}/csp_sum -2 >\
            ${Depth_Mistakes};
        rm -f ones.txt;
        create_2d_gnuplot_file\
            Depth-Mistakes\
            "Depth"\
            "Number Of Mistakes"\
            "linespoints";
        create_postscript Depth-Mistakes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Depth_AverageNodes
{
    echo -n "    Depth-AverageNodes plot...";
    if [ ! -f ${Depth_AverageNodes} -o\
         ! -f `echo ${Depth_AverageNodes}|sed 's/\.txt/.ps/'` -o\
         ${Depth} -nt ${Depth_AverageNodes} -o\
         ${ScatteredNodes} -nt ${Depth_AverageNodes} ]; then
        ${BIN}/csp_merge ${Depth} ${ScatteredNodes} |
            sort -n -k 1,1 -k 2,2 |
            ${BIN}/csp_average -2 > ${Depth_AverageNodes};
        create_2d_gnuplot_file\
            Depth-AverageNodes\
            "Depth"\
            "Average Mistake Point Tree Size"\
            "linespoints";
        create_postscript Depth-AverageNodes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Depth_MedianNodes
{
    echo -n "    Depth-MedianNodes plot...";
    if [ ! -f ${Depth_MedianNodes} -o\
         ! -f `echo ${Depth_MedianNodes}|sed 's/\.txt/.ps/'` -o\
         ${Depth} -nt ${Depth_MedianNodes} -o\
         ${ScatteredNodes} -nt ${Depth_MedianNodes} ]; then
        ${BIN}/csp_merge ${Depth} ${ScatteredNodes} |
            sort -n -k 1,1 -k 2,2 |
            ${BIN}/csp_median -2 > ${Depth_MedianNodes};
        create_2d_gnuplot_file\
            Depth-MedianNodes\
            "Depth"\
            "Median Mistake Point Tree Size"\
            "linespoints";
        create_postscript Depth-MedianNodes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Depth_TotalNodes
{
    echo -n "    Depth-TotalNodes plot...";
    if [ ! -f ${Depth_TotalNodes} -o\
         ! -f `echo ${Depth_TotalNodes}|sed 's/\.txt/.ps/'` -o\
         ${Depth} -nt ${Depth_TotalNodes} -o\
         ${ScatteredNodes} -nt ${Depth_TotalNodes} ]; then
        ${BIN}/csp_merge ${Depth} ${ScatteredNodes} |
            sort -n -k 1,1 -k 2,2 |
            ${BIN}/csp_sum -2 > ${Depth_TotalNodes};
        create_2d_gnuplot_file\
            Depth-TotalNodes\
            "Depth"\
            "Total Nodes In All Mistake Point Trees"\
            "linespoints";
        create_postscript Depth-TotalNodes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Distance_AverageNodes
{
    echo -n "    Distance-AverageNodes plot...";
    if [ ! -f ${Distance_AverageNodes} -o\
         ! -f `echo ${Distance_AverageNodes}|sed 's/\.txt/.ps/'` -o\
         ${Distance} -nt ${Distance_AverageNodes} -o\
         ${ScatteredNodes} -nt ${Distance_AverageNodes} ]; then
        ${BIN}/csp_merge ${Distance} ${ScatteredNodes} |
            sort -n -k 1,1 -k 2,2 |
            ${BIN}/csp_average -2 > ${Distance_AverageNodes};
        create_2d_gnuplot_file\
            Distance-AverageNodes\
            "Distance To Perfect Value"\
            "Average Mistake Point Tree Size (# of nodes)"\
            "linespoints";
        create_postscript Distance-AverageNodes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Percentage_AverageNodes
{
    echo -n "    Percentage-AverageNodes plot...";
    if [ ! -f ${Percentage_AverageNodes} -o\
         ! -f `echo ${Percentage_AverageNodes}|sed 's/\.txt/.ps/'` -o\
         ${Percentage} -nt ${Percentage_AverageNodes} -o\
         ${ScatteredNodes} -nt ${Percentage_AverageNodes} ]; then
        ${BIN}/csp_merge ${Percentage} ${ScatteredNodes} |
            sort -n -k 1,1 -k 2,2 |
            ${BIN}/csp_average -2 > ${Percentage_AverageNodes};
        create_2d_gnuplot_file\
            Percentage-AverageNodes\
            "Proximity To Perfect Value (%)"\
            "Average Mistake Point Tree Size (# of nodes)"\
            "linespoints";
        create_postscript Percentage-AverageNodes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Distance_TotalNodes
{
    echo -n "    Distance-TotalNodes plot...";
    if [ ! -f ${Distance_TotalNodes} -o\
         ! -f `echo ${Distance_TotalNodes}|sed 's/\.txt/.ps/'` -o\
         ${Distance} -nt ${Distance_TotalNodes} -o\
         ${ScatteredNodes} -nt ${Distance_TotalNodes} ]; then
        ${BIN}/csp_merge ${Distance} ${ScatteredNodes} |
            sort -n -k 1,1 -k 2,2 |
            ${BIN}/csp_sum -2 > ${Distance_TotalNodes};
        create_2d_gnuplot_file\
            Distance-TotalNodes\
            "Distance To Perfect Value"\
            "Total Nodes In All Mistake Point Trees"\
            "linespoints";
        create_postscript Distance-TotalNodes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Percentage_TotalNodes
{
    echo -n "    Percentage-TotalNodes plot...";
    if [ ! -f ${Percentage_TotalNodes} -o\
         ! -f `echo ${Percentage_TotalNodes}|sed 's/\.txt/.ps/'` -o\
        ${Percentage} -nt ${Percentage_TotalNodes} -o\
        ${ScatteredNodes} -nt ${Percentage_TotalNodes} ]; then
        ${BIN}/csp_merge ${Percentage} ${ScatteredNodes} |
            sort -n -k 1,1 -k 2,2 |
            ${BIN}/csp_sum -2 > ${Percentage_TotalNodes};
        create_2d_gnuplot_file\
            Percentage-TotalNodes\
            "Proximity To Perfect Value (%)"\
            "Total Nodes In All Mistake Point Trees"\
            "linespoints";
        create_postscript Percentage-TotalNodes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Distance_MedianNodes
{
    echo -n "    Distance-MedianNodes plot...";
    if [ ! -f ${Distance_MedianNodes} -o\
         ! -f `echo ${Distance_MedianNodes}|sed 's/\.txt/.ps/'` -o\
         ${Distance} -nt ${Distance_MedianNodes} -o\
         ${ScatteredNodes} -nt ${Distance_MedianNodes} ]; then
        ${BIN}/csp_merge ${Distance} ${ScatteredNodes} |
            sort -n -k 1,1 -k 2,2 |
            ${BIN}/csp_median -2 > ${Distance_MedianNodes};
        create_2d_gnuplot_file\
            Distance-MedianNodes\
            "Distance To Perfect Value"\
            "Median Mistake Point Tree Size (# of nodes)"\
            "linespoints";
        create_postscript Distance-MedianNodes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Percentage_MedianNodes
{
    echo -n "    Percentage-MedianNodes plot...";
    if [ ! -f ${Percentage_MedianNodes} -o\
         ! -f `echo ${Percentage_MedianNodes}|sed 's/\.txt/.ps/'` -o\
         ${Percentage} -nt ${Percentage_MedianNodes} -o\
         ${ScatteredNodes} -nt ${Percentage_MedianNodes} ]; then
        ${BIN}/csp_merge ${Percentage} ${ScatteredNodes} |
            sort -n -k 1,1 -k 2,2 |
            ${BIN}/csp_median -2 >\
            ${Percentage_MedianNodes};
        create_2d_gnuplot_file\
            Percentage-MedianNodes\
            "Proximity To Perfect Value (%)"\
            "Median Mistake Point Tree Size (# of nodes)"\
            "linespoints";
        create_postscript Percentage-MedianNodes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Distance_AverageDepth
{
    echo -n "    Distance-AverageDepth plot...";
    if [ ! -f ${Distance_AverageDepth} -o\
         ! -f `echo ${Distance_AverageDepth}|sed 's/\.txt/.ps/'` -o\
         ${Distance} -nt ${Distance_AverageDepth} -o\
         ${Depth} -nt ${Distance_AverageDepth} ]; then
        ${BIN}/csp_merge ${Distance} ${Depth} |
            sort -n -k 1,1 -k 2,2 |
            ${BIN}/csp_average -2 > ${Distance_AverageDepth};
        create_2d_gnuplot_file\
            Distance-AverageDepth\
            "Distance To Perfect Value"\
            "Average Mistake Depth"\
            "linespoints";
        create_postscript Distance-AverageDepth;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Distance_MedianDepth
{
    echo -n "    Distance-MedianDepth plot...";
    if [ ! -f ${Distance_MedianDepth} -o\
         ! -f `echo ${Distance_MedianDepth}|sed 's/\.txt/.ps/'` -o\
         ${Distance} -nt ${Distance_MedianDepth} -o\
         ${Depth} -nt ${Distance_MedianDepth} ]; then
        ${BIN}/csp_merge ${Distance} ${Depth} |
            sort -n -k 1,1 -k 2,2 |
            ${BIN}/csp_median -2 > ${Distance_MedianDepth};
        create_2d_gnuplot_file\
            Distance-MedianDepth\
            "Distance To Perfect Value"\
            "Median Mistake Depth"\
            "linespoints";
        create_postscript Distance-MedianDepth;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Depth_AverageDistance
{
    echo -n "    Depth-AverageDistance plot...";
    if [ ! -f ${Depth_AverageDistance} -o\
         ! -f `echo ${Depth_AverageDistance}|sed 's/\.txt/.ps/'` -o\
         ${Depth} -nt ${Depth_AverageDistance} -o\
         ${Distance} -nt ${Depth_AverageDistance} ]; then
        ${BIN}/csp_merge ${Depth} ${Distance} |
            sort -n -k 1,1 -k 2,2 |
            ${BIN}/csp_average -2 > ${Depth_AverageDistance};
        create_2d_gnuplot_file\
            Depth-AverageDistance\
            "Depth"\
            "Average Distance To Perfect Value"\
            "linespoints";
        create_postscript Depth-AverageDistance;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Depth_MedianDistance
{
    echo -n "    Depth-MedianDistance plot...";
    if [ ! -f ${Depth_MedianDistance} -o\
         ! -f `echo ${Depth_MedianDistance}|sed 's/\.txt/.ps/'` -o\
         ${Depth} -nt ${Depth_MedianDistance} -o\
         ${Distance} -nt ${Depth_MedianDistance} ]; then
        ${BIN}/csp_merge ${Depth} ${Distance} |
            sort -n -k 1,1 -k 2,2 |
            ${BIN}/csp_median -2 > ${Depth_MedianDistance};
        create_2d_gnuplot_file\
            Depth-MedianDistance\
            "Mistake Depth"\
            "Median Distance To Perfect Value"\
            "linespoints";
        create_postscript Depth-MedianDistance;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_HitDomainSize_ScatteredHitProbability
{
    echo -n "    HitDomainSize-ScatteredHitProbability plot...";
    if [ ! -f ${HitDomainSize_ScatteredHitProbability} -o\
         ! -f `echo ${HitDomainSize_ScatteredHitProbability}|sed 's/\.txt/.ps/'` -o\
         ${HitDomainSize} -nt ${HitDomainSize_ScatteredHitProbability} -o\
         ${ScatteredHitProbability} -nt ${HitDomainSize_ScatteredHitProbability} ]; then
        ${BIN}/csp_merge ${HitDomainSize} ${ScatteredHitProbability} |
            sort -n -k 1,1 -k 2,2 | uniq >\
            ${HitDomainSize_ScatteredHitProbability};
        create_2d_gnuplot_file\
            HitDomainSize-ScatteredHitProbability\
            "Domain Size (hits)"\
            "Probability Of A Hit"\
            "points";
        create_postscript HitDomainSize-ScatteredHitProbability;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_MissDomainSize_ScatteredMissProbability
{
    echo -n "    MissDomainSize-ScatteredMissProbability plot...";
    if [ ! -f ${MissDomainSize_ScatteredMissProbability} -o\
         ! -f `echo ${MissDomainSize_ScatteredMissProbability}|sed 's/\.txt/.ps/'` -o\
         ${MissDomainSize} -nt ${MissDomainSize_ScatteredMissProbability} -o\
         ${ScatteredMissProbability} -nt ${MissDomainSize_ScatteredMissProbability} ]; then
        ${BIN}/csp_merge ${MissDomainSize} ${ScatteredMissProbability} |
            sort -n -k 1,1 -k 2,2 | uniq >\
            ${MissDomainSize_ScatteredMissProbability};
        create_2d_gnuplot_file\
            MissDomainSize-ScatteredMissProbability\
            "Domain Size (misses)"\
            "Probability Of A Hit"\
            "points";
        create_postscript MissDomainSize-ScatteredMissProbability;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Distance_Depth_AverageNodes
{
    echo -n "    Distance-Depth-AverageNodes plot...";
    if [ ! -f ${Distance_Depth_AverageNodes} -o\
         ! -f `echo ${Distance_Depth_AverageNodes}|sed 's/\.txt/.ps/'` -o\
         ${Distance} -nt ${Distance_Depth_AverageNodes} -o\
         ${Depth} -nt ${Distance_Depth_AverageNodes} -o\
         ${ScatteredNodes} -nt ${Distance_Depth_AverageNodes} ]; then
        ${BIN}/csp_merge ${Distance} ${Depth} ${ScatteredNodes} |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_average -3 |
            ${BIN}/csp_grid 1 ${DOMAIN_SIZE} 1 0 ${VARIABLES} 1 >\
            ${Distance_Depth_AverageNodes};
        create_3d_gnuplot_file\
            Distance-Depth-AverageNodes\
            "Distance To\\nPerfect Value"\
            "Depth"\
            "Average Mistake Point\\nTree Size\\n(# of nodes)"\
            "lines";
        create_postscript Distance-Depth-AverageNodes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Distance_Depth_MedianNodes
{
    echo -n "    Distance-Depth-MedianNodes plot...";
    if [ ! -f ${Distance_Depth_MedianNodes} -o\
         ! -f `echo ${Distance_Depth_MedianNodes}|sed 's/\.txt/.ps/'` -o\
         ${Distance} -nt ${Distance_Depth_MedianNodes} -o\
         ${Depth} -nt ${Distance_Depth_MedianNodes} -o\
         ${ScatteredNodes} -nt ${Distance_Depth_MedianNodes} ]; then
        ${BIN}/csp_merge ${Distance} ${Depth} ${ScatteredNodes} |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_median -3 |
            ${BIN}/csp_grid 1 ${DOMAIN_SIZE} 1 0 ${VARIABLES} 1 >\
            ${Distance_Depth_MedianNodes};
        create_3d_gnuplot_file\
            Distance-Depth-MedianNodes\
            "Distance To\\nPerfect Value"\
            "Depth"\
            "Median Mistake Point\\nTree Size\\n(# of nodes)"\
            "lines";
        create_postscript Distance-Depth-MedianNodes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Distance_Depth_TotalNodes
{
    echo -n "    Distance-Depth-TotalNodes plot...";
    if [ ! -f ${Distance_Depth_TotalNodes} -o\
         ! -f `echo ${Distance_Depth_TotalNodes}|sed 's/\.txt/.ps/'` -o\
         ${Distance} -nt ${Distance_Depth_TotalNodes} -o\
         ${Depth} -nt ${Distance_Depth_TotalNodes} -o\
         ${ScatteredNodes} -nt ${Distance_Depth_TotalNodes} ]; then
        ${BIN}/csp_merge ${Distance} ${Depth} ${ScatteredNodes} |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_sum -3 |
            ${BIN}/csp_grid 1 ${DOMAIN_SIZE} 1 0 ${VARIABLES} 1 >\
            ${Distance_Depth_TotalNodes};
        create_3d_gnuplot_file\
            Distance-Depth-TotalNodes\
            "Distance To\\nPerfect Value"\
            "Depth"\
            "Total Mistake Point\\nTree Size\\n(# of nodes)"\
            "lines";
        create_postscript Distance-Depth-TotalNodes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Distance_Depth_Mistakes
{
    echo -n "    Distance-Depth-Mistakes plot...";
    if [ ! -f ${Distance_Depth_Mistakes} -o\
         ! -f `echo ${Distance_Depth_Mistakes}|sed 's/\.txt/.ps/'` -o\
         ${Distance} -nt ${Distance_Depth_Mistakes} -o\
         ${Depth} -nt ${Distance_Depth_Mistakes} ]; then
        sed 's/.*/1/g' ${Depth} > ones.txt;
        ${BIN}/csp_merge ${Distance} ${Depth} ones.txt |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_sum -3 |
            ${BIN}/csp_grid 1 ${DOMAIN_SIZE} 1 0 ${VARIABLES} 1 >\
            ${Distance_Depth_Mistakes};
        rm -f ones.txt;
        create_3d_gnuplot_file\
            Distance-Depth-Mistakes\
            "Distance To\\nPerfect Value"\
            "Depth"\
            "Number Of Mistakes"\
            "lines";
        create_postscript Distance-Depth-Mistakes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Distance_MissDomainSize_AverageNodes
{
    echo -n "    Distance-MissDomainSize-AverageNodes plot...";
    if [ ! -f ${Distance_MissDomainSize_AverageNodes} -o\
         ! -f `echo ${Distance_MissDomainSize_AverageNodes}|sed 's/\.txt/.ps/'` -o\
         ${Distance} -nt ${Distance_MissDomainSize_AverageNodes} -o\
         ${MissDomainSize} -nt ${Distance_MissDomainSize_AverageNodes} -o\
         ${ScatteredNodes} -nt ${Distance_MissDomainSize_AverageNodes} ]; then
        ${BIN}/csp_merge ${Distance} ${MissDomainSize} ${ScatteredNodes} |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_average -3 |
            ${BIN}/csp_grid 1 ${DOMAIN_SIZE} 1 1 ${DOMAIN_SIZE} 1 >\
            ${Distance_MissDomainSize_AverageNodes};
        create_3d_gnuplot_file\
            Distance-MissDomainSize-AverageNodes\
            "Distance To\\nPerfect Value"\
            "Domain Size"\
            "Average Mistake Point\\nTree Size\\n(# of nodes)"\
            "lines";
        create_postscript Distance-MissDomainSize-AverageNodes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Distance_MissDomainSize_MedianNodes
{
    echo -n "    Distance-MissDomainSize-MedianNodes plot...";
    if [ ! -f ${Distance_MissDomainSize_MedianNodes} -o\
         ! -f `echo ${Distance_MissDomainSize_MedianNodes}|sed 's/\.txt/.ps/'` -o\
         ${Distance} -nt ${Distance_MissDomainSize_MedianNodes} -o\
         ${MissDomainSize} -nt ${Distance_MissDomainSize_MedianNodes} -o\
         ${ScatteredNodes} -nt ${Distance_MissDomainSize_MedianNodes} ]; then
        ${BIN}/csp_merge ${Distance} ${MissDomainSize} ${ScatteredNodes} |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_median -3 |
            ${BIN}/csp_grid 1 ${DOMAIN_SIZE} 1 1 ${DOMAIN_SIZE} 1 >\
            ${Distance_MissDomainSize_MedianNodes};
        create_3d_gnuplot_file\
            Distance-MissDomainSize-MedianNodes\
            "Distance To\\nPerfect Value"\
            "Domain Size"\
            "Median Mistake Point\\nTree Size\\n(# of nodes)"\
            "lines";
        create_postscript Distance-MissDomainSize-MedianNodes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Distance_MissDomainSize_TotalNodes
{
    echo -n "    Distance-MissDomainSize-TotalNodes plot...";
    if [ ! -f ${Distance_MissDomainSize_TotalNodes} -o\
         ! -f `echo ${Distance_MissDomainSize_TotalNodes}|sed 's/\.txt/.ps/'` -o\
         ${Distance} -nt ${Distance_MissDomainSize_TotalNodes} -o\
         ${MissDomainSize} -nt ${Distance_MissDomainSize_TotalNodes} -o\
         ${ScatteredNodes} -nt ${Distance_MissDomainSize_TotalNodes} ]; then
        ${BIN}/csp_merge ${Distance} ${MissDomainSize} ${ScatteredNodes} |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_sum -3 |
            ${BIN}/csp_grid 1 ${DOMAIN_SIZE} 1 1 ${DOMAIN_SIZE} 1 >\
            ${Distance_MissDomainSize_TotalNodes};
        create_3d_gnuplot_file\
            Distance-MissDomainSize-TotalNodes\
            "Distance To\\nPerfect Value"\
            "Domain Size"\
            "Total Mistake Point\\nTree Size\\n(# of nodes)"\
            "lines";
        create_postscript Distance-MissDomainSize-TotalNodes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Distance_MissDomainSize_Mistakes
{
    echo -n "    Distance-MissDomainSize-Mistakes plot...";
    if [ ! -f ${Distance_MissDomainSize_Mistakes} -o\
         ! -f `echo ${Distance_MissDomainSize_Mistakes}|sed 's/\.txt/.ps/'` -o\
         ${Distance} -nt ${Distance_MissDomainSize_Mistakes} -o\
         ${MissDomainSize} -nt ${Distance_MissDomainSize_Mistakes} ]; then
        sed 's/.*/1/g' ${Distance} > ones.txt;
        ${BIN}/csp_merge ${Distance} ${MissDomainSize} ones.txt |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_sum -3 |
            ${BIN}/csp_grid 1 ${DOMAIN_SIZE} 1 1 ${DOMAIN_SIZE} 1 >\
            ${Distance_MissDomainSize_Mistakes};
        rm -f ones.txt;
        create_3d_gnuplot_file\
            Distance-MissDomainSize-Mistakes\
            "Distance To\\nPerfect Value"\
            "Domain Size"\
            "Number Of Mistakes"\
            "lines";
        create_postscript Distance-MissDomainSize-Mistakes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Distance_MissDomainSize_AverageDepth
{
    echo -n "    Distance-MissDomainSize-AverageDepth plot...";
    if [ ! -f ${Distance_MissDomainSize_AverageDepth} -o\
         ! -f `echo ${Distance_MissDomainSize_AverageDepth}|sed 's/\.txt/.ps/'` -o\
         ${Distance} -nt ${Distance_MissDomainSize_AverageDepth} -o\
         ${MissDomainSize} -nt ${Distance_MissDomainSize_AverageDepth} -o\
         ${Depth} -nt ${Distance_MissDomainSize_AverageDepth} ]; then
        ${BIN}/csp_merge ${Distance} ${MissDomainSize} ${Depth} |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_average -3 |
            ${BIN}/csp_grid 1 ${DOMAIN_SIZE} 1 1 ${DOMAIN_SIZE} 1 >\
            ${Distance_MissDomainSize_AverageDepth};
        create_3d_gnuplot_file\
            Distance-MissDomainSize-AverageDepth\
            "Distance To\\nPerfect Value"\
            "Domain Size"\
            "Average Mistake Depth"\
            "lines";
        create_postscript Distance-MissDomainSize-AverageDepth;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Distance_MissDomainSize_MedianDepth
{
    echo -n "    Distance-MissDomainSize-MedianDepth plot...";
    if [ ! -f ${Distance_MissDomainSize_MedianDepth} -o\
         ! -f `echo ${Distance_MissDomainSize_MedianDepth}|sed 's/\.txt/.ps/'` -o\
         ${Distance} -nt ${Distance_MissDomainSize_MedianDepth} -o\
         ${MissDomainSize} -nt ${Distance_MissDomainSize_MedianDepth} -o\
         ${Depth} -nt ${Distance_MissDomainSize_MedianDepth} ]; then
        ${BIN}/csp_merge ${Distance} ${MissDomainSize} ${Depth} |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_median -3 |
            ${BIN}/csp_grid 1 ${DOMAIN_SIZE} 1 1 ${DOMAIN_SIZE} 1 >\
            ${Distance_MissDomainSize_MedianDepth};
        create_3d_gnuplot_file\
            Distance-MissDomainSize-MedianDepth\
            "Distance To\\nPerfect Value"\
            "Domain Size"\
            "Median Mistake Depth"\
            "lines";
        create_postscript Distance-MissDomainSize-MedianDepth;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Depth_MissDomainSize_AverageNodes
{
    echo -n "    Depth-MissDomainSize-AverageNodes plot...";
    if [ ! -f ${Depth_MissDomainSize_AverageNodes} -o\
         ! -f `echo ${Depth_MissDomainSize_AverageNodes}|sed 's/\.txt/.ps/'` -o\
         ${Depth} -nt ${Depth_MissDomainSize_AverageNodes} -o\
         ${MissDomainSize} -nt ${Depth_MissDomainSize_AverageNodes} -o\
         ${ScatteredNodes} -nt ${Depth_MissDomainSize_AverageNodes} ]; then
        ${BIN}/csp_merge ${Depth} ${MissDomainSize} ${ScatteredNodes} |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_average -3 |
            ${BIN}/csp_grid 0 ${VARIABLES} 1 1 ${DOMAIN_SIZE} 1 >\
            ${Depth_MissDomainSize_AverageNodes};
        create_3d_gnuplot_file\
            Depth-MissDomainSize-AverageNodes\
            "Depth"\
            "Domain Size"\
            "Average Mistake Point\\nTree Size\\n(# of nodes)"\
            "lines";
        create_postscript Depth-MissDomainSize-AverageNodes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Depth_MissDomainSize_MedianNodes
{
    echo -n "    Depth-MissDomainSize-MedianNodes plot...";
    if [ ! -f ${Depth_MissDomainSize_MedianNodes} -o\
         ! -f `echo ${Depth_MissDomainSize_MedianNodes}|sed 's/\.txt/.ps/'` -o\
         ${Depth} -nt ${Depth_MissDomainSize_MedianNodes} -o\
         ${MissDomainSize} -nt ${Depth_MissDomainSize_MedianNodes} -o\
         ${ScatteredNodes} -nt ${Depth_MissDomainSize_MedianNodes} ]; then
        ${BIN}/csp_merge ${Depth} ${MissDomainSize} ${ScatteredNodes} |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_median -3 |
            ${BIN}/csp_grid 0 ${VARIABLES} 1 1 ${DOMAIN_SIZE} 1 >\
            ${Depth_MissDomainSize_MedianNodes};
        create_3d_gnuplot_file\
            Depth-MissDomainSize-MedianNodes\
            "Depth"\
            "Domain Size"\
            "Median Mistake Point\\nTree Size\\n(# of nodes)"\
            "lines";
        create_postscript Depth-MissDomainSize-MedianNodes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Depth_MissDomainSize_TotalNodes
{
    echo -n "    Depth-MissDomainSize-TotalNodes plot...";
    if [ ! -f ${Depth_MissDomainSize_TotalNodes} -o\
         ! -f `echo ${Depth_MissDomainSize_TotalNodes}|sed 's/\.txt/.ps/'` -o\
         ${Depth} -nt ${Depth_MissDomainSize_TotalNodes} -o\
         ${MissDomainSize} -nt ${Depth_MissDomainSize_TotalNodes} -o\
         ${ScatteredNodes} -nt ${Depth_MissDomainSize_TotalNodes} ]; then
        ${BIN}/csp_merge ${Depth} ${MissDomainSize} ${ScatteredNodes} |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_sum -3 |
            ${BIN}/csp_grid 0 ${VARIABLES} 1 1 ${DOMAIN_SIZE} 1 >\
            ${Depth_MissDomainSize_TotalNodes};
        create_3d_gnuplot_file\
            Depth-MissDomainSize-TotalNodes\
            "Depth"\
            "Domain Size"\
            "Total Mistake Point\\nTree Size\\n(# of nodes)"\
            "lines";
        create_postscript Depth-MissDomainSize-TotalNodes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Depth_MissDomainSize_Mistakes
{
    echo -n "    Depth-MissDomainSize-Mistakes plot...";
    if [ ! -f ${Depth_MissDomainSize_Mistakes} -o\
         ! -f `echo ${Depth_MissDomainSize_Mistakes}|sed 's/\.txt/.ps/'` -o\
         ${Depth} -nt ${Depth_MissDomainSize_Mistakes} -o\
         ${MissDomainSize} -nt ${Depth_MissDomainSize_Mistakes} ]; then
        sed 's/.*/1/g' ${Depth} > ones.txt;
        ${BIN}/csp_merge ${Depth} ${MissDomainSize} ones.txt |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_sum -3 |
            ${BIN}/csp_grid 0 ${VARIABLES} 1 1 ${DOMAIN_SIZE} 1 >\
            ${Depth_MissDomainSize_Mistakes};
        rm -f ones.txt;
        create_3d_gnuplot_file\
            Depth-MissDomainSize-Mistakes\
            "Depth"\
            "Domain Size"\
            "Number Of Mistakes"\
            "lines";
        create_postscript Depth-MissDomainSize-Mistakes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Depth_MissDomainSize_MissTieBreakingRatio
{
    echo -n "    Depth-MissDomainSize-MissTieBreakingRatio plot...";
    if [ ! -f ${Depth_MissDomainSize_MissTieBreakingRatio} -o\
         ! -f `echo ${Depth_MissDomainSize_MissTieBreakingRatio}|sed 's/\.txt/.ps/'` -o\
         ${Depth} -nt ${Depth_MissDomainSize_MissTieBreakingRatio} -o\
         ${MissDomainSize} -nt ${Depth_MissDomainSize_MissTieBreakingRatio} -o\
         ${MissTieBreakingRatio} -nt ${Depth_MissDomainSize_MissTieBreakingRatio} ]; then
        ${BIN}/csp_merge ${Depth} ${MissDomainSize} ${MissTieBreakingRatio} |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            egrep " 0$" |
            sed 's/ 0$/ 1/g' |
            ${BIN}/csp_sum -3 |
            ${BIN}/csp_grid 0 ${VARIABLES} 1 1 ${DOMAIN_SIZE} 1 |
            egrep -v "^$" |
            cut -d' ' -f3 >\
            no-tie-breaking.txt;
        ${BIN}/csp_merge ${Depth} ${MissDomainSize} ${MissTieBreakingRatio} |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            egrep " 1$" |
            ${BIN}/csp_sum -3 |
            ${BIN}/csp_grid 0 ${VARIABLES} 1 1 ${DOMAIN_SIZE} 1 |
            egrep -v "^$" |
            tee tmp |
            cut -d' ' -f3 >\
            tie-breaking.txt;
        ${BIN}/csp_merge tie-breaking.txt no-tie-breaking.txt |
            (while read y n; do
                if [ ${n} -eq 0 -a ${y} -eq 0 ]; then
                    echo 0;
                else
                    echo "(${y} / (${y} + ${n}))";
                fi;
            done) |
            bc -l >\
            ${MissTieBreakingRatio};
        cut -d' ' -f1 tmp > tmp1;
        cut -d' ' -f2 tmp > tmp2;
        ${BIN}/csp_merge tmp1 tmp2 ${MissTieBreakingRatio} |
            ${BIN}/csp_grid 0 ${VARIABLES} 1 1 ${DOMAIN_SIZE} 1 >\
            ${Depth_MissDomainSize_MissTieBreakingRatio};
        rm -f tie-breaking.txt no-tie-breaking.txt tmp tmp1 tmp2;
        create_3d_gnuplot_file\
            Depth-MissDomainSize-MissTieBreakingRatio\
            "Depth"\
            "Domain Size"\
            "Tie-Breaking Ratio\\nFor Mistake Points"\
            "lines";
        create_postscript Depth-MissDomainSize-MissTieBreakingRatio;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Depth_MissDomainSize_AverageHitProbability
{
    echo -n "    Depth-MissDomainSize-AverageHitProbability plot...";
    if [ ! -f ${Depth_MissDomainSize_AverageHitProbability} -o\
         ! -f `echo ${Depth_MissDomainSize_AverageHitProbability}|sed 's/\.txt/.ps/'` -o\
         ${Depth} -nt ${Depth_MissDomainSize_AverageHitProbability} -o\
         ${MissDomainSize} -nt ${Depth_MissDomainSize_AverageHitProbability} -o\
         ${ScatteredMissProbability} -nt ${Depth_MissDomainSize_AverageHitProbability} ]; then
        ${BIN}/csp_merge ${Depth} ${MissDomainSize} ${ScatteredMissProbability} |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_average -3 |
            ${BIN}/csp_grid 0 ${VARIABLES} 1 1 ${DOMAIN_SIZE} 1 >\
            ${Depth_MissDomainSize_AverageHitProbability};
        create_3d_gnuplot_file\
            Depth-MissDomainSize-AverageHitProbability\
            "Depth"\
            "Domain Size"\
            "Average Probability\\nOf A Hit"\
            "lines";
        create_postscript Depth-MissDomainSize-AverageHitProbability;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Depth_Distance_AverageNodes
{
    echo -n "    Depth-Distance-AverageNodes plot...";
    if [ ! -f ${Depth_Distance_AverageNodes} -o\
         ! -f `echo ${Depth_Distance_AverageNodes}|sed 's/\.txt/.ps/'` -o\
         ${Depth} -nt ${Depth_Distance_AverageNodes} -o\
         ${Distance} -nt ${Depth_Distance_AverageNodes} -o\
         ${ScatteredNodes} -nt ${Depth_Distance_AverageNodes} ]; then
        ${BIN}/csp_merge ${Depth} ${Distance} ${ScatteredNodes} |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_average -3 |
            ${BIN}/csp_grid 0 ${VARIABLES} 1 1 ${DOMAIN_SIZE} 1 >\
            ${Depth_Distance_AverageNodes};
        create_3d_gnuplot_file\
            Depth-Distance-AverageNodes\
            "Depth"\
            "Distance To\\nPerfect Value"\
            "Average Mistake Point\\nTree Size\\n(# of nodes)"\
            "lines";
        create_postscript Depth-Distance-AverageNodes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Depth_Distance_MedianNodes
{
    echo -n "    Depth-Distance-MedianNodes plot...";
    if [ ! -f ${Depth_Distance_MedianNodes} -o\
         ! -f `echo ${Depth_Distance_MedianNodes}|sed 's/\.txt/.ps/'` -o\
         ${Depth} -nt ${Depth_Distance_MedianNodes} -o\
         ${Distance} -nt ${Depth_Distance_MedianNodes} -o\
         ${ScatteredNodes} -nt ${Depth_Distance_MedianNodes} ]; then
        ${BIN}/csp_merge ${Depth} ${Distance} ${ScatteredNodes} |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_median -3 |
            ${BIN}/csp_grid 0 ${VARIABLES} 1 1 ${DOMAIN_SIZE} 1 >\
            ${Depth_Distance_MedianNodes};
        create_3d_gnuplot_file\
            Depth-Distance-MedianNodes\
            "Depth"\
            "Distance To\\nPerfect Value"\
            "Median Mistake Point\\nTree Size\\n(# of nodes)"\
            "lines";
        create_postscript Depth-Distance-MedianNodes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Depth_Distance_TotalNodes
{
    echo -n "    Depth-Distance-TotalNodes plot...";
    if [ ! -f ${Depth_Distance_TotalNodes} -o\
         ! -f `echo ${Depth_Distance_TotalNodes}|sed 's/\.txt/.ps/'` -o\
         ${Depth} -nt ${Depth_Distance_TotalNodes} -o\
         ${Distance} -nt ${Depth_Distance_TotalNodes} -o\
         ${ScatteredNodes} -nt ${Depth_Distance_TotalNodes} ]; then
        ${BIN}/csp_merge ${Depth} ${Distance} ${ScatteredNodes} |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_sum -3 |
            ${BIN}/csp_grid 0 ${VARIABLES} 1 1 ${DOMAIN_SIZE} 1 >\
            ${Depth_Distance_TotalNodes};
        create_3d_gnuplot_file\
            Depth-Distance-TotalNodes\
            "Depth"\
            "Distance To\\nPerfect Value"\
            "Total Mistake Point\\nTree Size\\n(# of nodes)"\
            "lines";
        create_postscript Depth-Distance-TotalNodes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Depth_Distance_Mistakes
{
    echo -n "    Depth-Distance-Mistakes plot...";
    if [ ! -f ${Depth_Distance_Mistakes} -o\
         ! -f `echo ${Depth_Distance_Mistakes}|sed 's/\.txt/.ps/'` -o\
         ${Depth} -nt ${Depth_Distance_Mistakes} -o\
         ${Distance} -nt ${Depth_Distance_Mistakes} ]; then
        sed 's/.*/1/g' ${Depth} > ones.txt;
        ${BIN}/csp_merge ${Depth} ${Distance} ones.txt |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_sum -3 |
            ${BIN}/csp_grid 0 ${VARIABLES} 1 1 ${DOMAIN_SIZE} 1 >\
            ${Depth_Distance_Mistakes};
        rm -f ones.txt;
        create_3d_gnuplot_file\
            Depth-Distance-Mistakes\
            "Depth"\
            "Distance To\\nPerfect Value"\
            "Number Of Mistakes"\
            "lines";
        create_postscript Depth-Distance-Mistakes;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Depth_Distance_AverageMissProbability
{
    echo -n "    Depth-Distance-AverageMissProbability plot...";
    if [ ! -f ${Depth_Distance_AverageMissProbability} -o\
         ! -f `echo ${Depth_Distance_AverageMissProbability}|sed 's/\.txt/.ps/'` -o\
         ${Depth} -nt ${Depth_Distance_AverageMissProbability} -o\
         ${Distance} -nt ${Depth_Distance_AverageMissProbability} -o\
         ${ScatteredMissProbability} -nt ${Depth_Distance_AverageMissProbability} ]; then
        ${BIN}/csp_merge ${Depth} ${Distance} ${ScatteredMissProbability} |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_average -3 |
            ${BIN}/csp_grid 0 ${VARIABLES} 1 1 ${DOMAIN_SIZE} 1 >\
            ${Depth_Distance_AverageMissProbability};
        create_3d_gnuplot_file\
            Depth-Distance-AverageMissProbability\
            "Depth"\
            "Distance To\\nPerfect Value"\
            "Average Probability\\nOf A Hit"\
            "lines";
        create_postscript Depth-Distance-AverageMissProbability;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Depth_MissDomainSize_Distance
{
    echo -n "    Depth-MissDomainSize-Distance plot...";
    if [ ! -f ${Depth_MissDomainSize_Distance} -o\
         ! -f `echo ${Depth_MissDomainSize_Distance}|sed 's/\.txt/.ps/'` -o\
         ${Depth} -nt ${Depth_MissDomainSize_Distance} -o\
         ${MissDomainSize} -nt ${Depth_MissDomainSize_Distance} -o\
         ${Distance} -nt ${Depth_MissDomainSize_Distance} ]; then
        ${BIN}/csp_merge ${Depth} ${MissDomainSize} ${Distance} |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_average -3 |
            ${BIN}/csp_grid 0 ${VARIABLES} 1 1 ${DOMAIN_SIZE} 1 >\
            ${Depth_MissDomainSize_Distance};
        create_3d_gnuplot_file\
            Depth-MissDomainSize-Distance\
            "Depth"\
            "Domain Size"\
            "Distance To\\nPerfect Value"\
            "lines";
        create_postscript Depth-MissDomainSize-Distance;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_Distance_MissDomainSize_AverageMissProbability
{
    echo -n "    Distance-MissDomainSize-AverageMissProbability plot...";
    if [ ! -f ${Distance_MissDomainSize_AverageMissProbability} -o\
         ! -f `echo ${Distance_MissDomainSize_AverageMissProbability}|sed 's/\.txt/.ps/'` -o\
         ${Distance} -nt ${Distance_MissDomainSize_AverageMissProbability} -o\
         ${MissDomainSize} -nt ${Distance_MissDomainSize_AverageMissProbability} -o\
         ${ScatteredMissProbability} -nt ${Distance_MissDomainSize_AverageMissProbability} ]; then
        ${BIN}/csp_merge ${Distance} ${MissDomainSize} ${ScatteredMissProbability} |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_average -3 |
            ${BIN}/csp_grid 1 ${DOMAIN_SIZE} 1 1 ${DOMAIN_SIZE} 1 >\
            ${Distance_MissDomainSize_AverageMissProbability};
        create_3d_gnuplot_file\
            Distance-MissDomainSize-AverageMissProbability\
            "Distance To\\nPerfect Value"\
            "Domain Size"\
            "Average Probability\\nOf A Hit"\
            "lines";
        create_postscript Distance-MissDomainSize-AverageMissProbability;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_HitDomainSize_HitProbability_Hits
{
    echo -n "    HitDomainSize-HitProbability_Hits plot...";
    if [ ! -f ${HitDomainSize_HitProbability_Hits} -o\
         ! -f `echo ${HitDomainSize_HitProbability_Hits}|sed 's/\.txt/.ps/'` -o\
         ${HitDomainSize} -nt ${HitDomainSize_HitProbability_Hits} -o\
         ${ScatteredHitProbability} -nt ${HitDomainSize_HitProbability_Hits} ]; then
        sed 's/.*/1/g' ${HitDomainSize} > ones.txt;
        (echo scale=2 && cat ${ScatteredHitProbability} |
        (while read n; do echo $n/1; done)) |
            bc > scaled.txt;
        ${BIN}/csp_merge ${HitDomainSize} scaled.txt ones.txt |
            sort -n -k 1,1 -k 2,2 |
            egrep -v "^1 " |
            ${BIN}/csp_sum -3 |
        ${BIN}/csp_grid 2 ${DOMAIN_SIZE} 1 0 1 0.01 >\
            ${HitDomainSize_HitProbability_Hits};
        rm -f scaled.txt ones.txt;
        create_3d_gnuplot_file\
            HitDomainSize-HitProbability-Hits\
            "Domain Size"\
            "Probability\\nOf A Hit"\
            "Number Of Hits"\
            "lines";
        create_postscript HitDomainSize-HitProbability-Hits;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_MissDomainSize_MissProbability_Misses
{
    echo -n "    MissDomainSize-MissProbability_Misses plot...";
    if [ ! -f ${MissDomainSize_MissProbability_Misses} -o\
         ! -f `echo ${MissDomainSize_MissProbability_Misses}|sed 's/\.txt/.ps/'` -o\
         ${MissDomainSize} -nt ${MissDomainSize_MissProbability_Misses} -o\
         ${ScatteredMissProbability} -nt ${MissDomainSize_MissProbability_Misses} ]; then
        sed 's/.*/1/g' ${MissDomainSize} > ones.txt;
        (echo scale=2 && cat ${ScatteredMissProbability} |
        (while read n; do echo $n/1; done)) |
            bc > scaled.txt;
        ${BIN}/csp_merge ${MissDomainSize} scaled.txt ones.txt |
            sort -n -k 1,1 -k 2,2 |
        egrep -v "^1 " |
            ${BIN}/csp_sum -3 |
        ${BIN}/csp_grid 2 ${DOMAIN_SIZE} 1 0 1 0.01 >\
            ${MissDomainSize_MissProbability_Misses};
        rm -f scaled.txt ones.txt;
        create_3d_gnuplot_file\
            MissDomainSize-MissProbability-Misses\
            "Domain Size"\
            "Probability\\nOf A Hit"\
            "Number Of Misses"\
            "lines";
        create_postscript MissDomainSize-MissProbability-Misses;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_PerfectDomainSize_PerfectPosition_Values
{
    echo -n "    PerfectDomainSize-PerfectPosition-Values plot...";
    if [ ! -f ${PerfectDomainSize_PerfectPosition_Values} -o\
         ! -f `echo ${PerfectDomainSize_PerfectPosition_Values}|sed 's/\.txt/.ps/'` -o\
         ${PerfectDomainSize} -nt ${PerfectDomainSize_PerfectPosition_Values} -o\
         ${PerfectPosition} -nt ${PerfectDomainSize_PerfectPosition_Values} ]; then
        sed 's/.*/1/g' ${PerfectDomainSize} > ones.txt;
        ${BIN}/csp_merge ${PerfectDomainSize} ${PerfectPosition} ones.txt |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_sum -3 |
            ${BIN}/csp_grid 1 ${DOMAIN_SIZE} 1 0 `expr ${DOMAIN_SIZE} - 1` 1 >\
            ${PerfectDomainSize_PerfectPosition_Values};
        rm -f ones.txt;
        create_3d_gnuplot_file\
            PerfectDomainSize-PerfectPosition-Values\
            "Domain Size"\
            "Position"\
            "Number Of\\nPerfect Values"\
            "lines";
        create_postscript PerfectDomainSize-PerfectPosition-Values;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_PerfectDomainSize_PerfectDepth_Values
{
    echo -n "    PerfectDomainSize-PerfectDepth-Values plot...";
    if [ ! -f ${PerfectDomainSize_PerfectDepth_Values} -o\
         ! -f `echo ${PerfectDomainSize_PerfectDepth_Values}|sed 's/\.txt/.ps/'` -o\
         ${PerfectDomainSize} -nt ${PerfectDomainSize_PerfectDepth_Values} -o\
         ${PerfectDepth} -nt ${PerfectDomainSize_PerfectDepth_Values} ]; then
        sed 's/.*/1/g' ${PerfectDomainSize} > ones.txt;
        ${BIN}/csp_merge ${PerfectDomainSize} ${PerfectDepth} ones.txt |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_sum -3 |
            ${BIN}/csp_grid 1 ${DOMAIN_SIZE} 1 0 `expr ${DOMAIN_SIZE} - 1` 1 >\
            ${PerfectDomainSize_PerfectDepth_Values};
        rm -f ones.txt;
        create_3d_gnuplot_file\
            PerfectDomainSize-PerfectDepth-Values\
            "Domain Size"\
            "Depth"\
            "Number Of\\nPerfect Values"\
            "lines";
        create_postscript PerfectDomainSize-PerfectDepth-Values;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_PerfectDepth_PerfectPosition_Values
{
    echo -n "    PerfectDepth-PerfectPosition-Values plot...";
    if [ ! -f ${PerfectDepth_PerfectPosition_Values} -o\
         ! -f `echo ${PerfectDepth_PerfectPosition_Values}|sed 's/\.txt/.ps/'` -o\
         ${PerfectDepth} -nt ${PerfectDepth_PerfectPosition_Values} -o\
         ${PerfectPosition} -nt ${PerfectDepth_PerfectPosition_Values} ]; then
        sed 's/.*/1/g' ${PerfectDepth} > ones.txt;
        ${BIN}/csp_merge ${PerfectDepth} ${PerfectPosition} ones.txt |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_sum -3 |
            ${BIN}/csp_grid 0 ${VARIABLES} 1 0 `expr ${DOMAIN_SIZE} - 1` 1 >\
            ${PerfectDepth_PerfectPosition_Values};
        rm -f ones.txt;
        create_3d_gnuplot_file\
            PerfectDepth-PerfectPosition-Values\
            "Depth"\
            "Position"\
            "Number Of\\nPerfect Values"\
            "lines";
        create_postscript PerfectDepth-PerfectPosition-Values;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_FirstPerfectDomainSize_FirstPerfectPosition_Values
{
    echo -n "    FirstPerfectDomainSize-FirstPerfectPosition-Values plot...";
    if [ ! -f ${FirstPerfectDomainSize_FirstPerfectPosition_Values} -o\
         ! -f `echo ${FirstPerfectDomainSize_FirstPerfectPosition_Values}|sed 's/\.txt/.ps/'` -o\
         ${FirstPerfectDomainSize} -nt ${FirstPerfectDomainSize_FirstPerfectPosition_Values} -o\
         ${FirstPerfectPosition} -nt ${FirstPerfectDomainSize_FirstPerfectPosition_Values} ]; then
        sed 's/.*/1/g' ${FirstPerfectDomainSize} > ones.txt;
        ${BIN}/csp_merge ${FirstPerfectDomainSize} ${FirstPerfectPosition} ones.txt |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_sum -3 |
            ${BIN}/csp_grid 1 ${DOMAIN_SIZE} 1 0 `expr ${DOMAIN_SIZE} - 1` 1 >\
            ${FirstPerfectDomainSize_FirstPerfectPosition_Values};
        rm -f ones.txt;
        create_3d_gnuplot_file\
            FirstPerfectDomainSize-FirstPerfectPosition-Values\
            "Domain Size"\
            "Position"\
            "Number Of\\nFirst Perfect Values"\
            "lines";
        create_postscript FirstPerfectDomainSize-FirstPerfectPosition-Values;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_FirstPerfectDomainSize_FirstPerfectDepth_Values
{
    echo -n "    FirstPerfectDomainSize-FirstPerfectDepth-Values plot...";
    if [ ! -f ${FirstPerfectDomainSize_FirstPerfectDepth_Values} -o\
         ! -f `echo ${FirstPerfectDomainSize_FirstPerfectDepth_Values}|sed 's/\.txt/.ps/'` -o\
         ${FirstPerfectDomainSize} -nt ${FirstPerfectDomainSize_FirstPerfectDepth_Values} -o\
         ${FirstPerfectDepth} -nt ${FirstPerfectDomainSize_FirstPerfectDepth_Values} ]; then
        sed 's/.*/1/g' ${FirstPerfectDomainSize} > ones.txt;
        ${BIN}/csp_merge ${FirstPerfectDomainSize} ${FirstPerfectDepth} ones.txt |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_sum -3 |
            ${BIN}/csp_grid 1 ${DOMAIN_SIZE} 1 0 ${VARIABLES} 1 >\
            ${FirstPerfectDomainSize_FirstPerfectDepth_Values};
        rm -f ones.txt;
        create_3d_gnuplot_file\
            FirstPerfectDomainSize-FirstPerfectDepth-Values\
            "Domain Size"\
            "Depth"\
            "Number Of\\nFirst Perfect Values"\
            "lines";
        create_postscript FirstPerfectDomainSize-FirstPerfectDepth-Values;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_FirstPerfectDepth_FirstPerfectPosition_Values
{
    echo -n "    FirstPerfectDepth-FirstPerfectPosition-Values plot...";
    if [ ! -f ${FirstPerfectDepth_FirstPerfectPosition_Values} -o\
         ! -f `echo ${FirstPerfectDepth_FirstPerfectPosition_Values}|sed 's/\.txt/.ps/'` -o\
         ${FirstPerfectDepth} -nt ${FirstPerfectDepth_FirstPerfectPosition_Values} -o\
         ${FirstPerfectPosition} -nt ${FirstPerfectDepth_FirstPerfectPosition_Values} ]; then
        sed 's/.*/1/g' ${FirstPerfectDepth} > ones.txt;
        ${BIN}/csp_merge ${FirstPerfectDepth} ${FirstPerfectPosition} ones.txt |
            sort -n -k 1,1 -k 2,2 -k 3,3 |
            ${BIN}/csp_sum -3 |
            ${BIN}/csp_grid 0 ${VARIABLES} 1 0 `expr ${DOMAIN_SIZE} - 1` 1 >\
            ${FirstPerfectDepth_FirstPerfectPosition_Values};
        rm -f ones.txt;
        create_3d_gnuplot_file\
            FirstPerfectDepth-FirstPerfectPosition-Values\
            "Depth"\
            "Position"\
            "Number Of\\nFirst Perfect Values"\
            "lines";
        create_postscript FirstPerfectDepth-FirstPerfectPosition-Values;
        echo " done";
    else
        echo " up to date";
    fi
}


function generate_data
{
    if [ ! -f ${output} ]; then
        echo "${program}: No data to process; ${output} file missing!" 1>&2;
        exit 13;
    fi;

    echo -n "Detecting value ordering heuristic: ";
    HEURISTIC_NAME=`grep "Value ordering heuristic" ${output} |\
        tail -n 1 |\
        cut -d: -f6 |\
        cut -d\( -f1 |\
        sed 's/^ *//g' |\
        sed 's/ *$//g'`;
    echo "${HEURISTIC_NAME}";

    echo "Generating data:";

    generate_RawData;
    generate_Percentage;
    generate_Distance;
    generate_MissDomainSize;
    generate_HitDomainSize;
    generate_ScatteredMissProbability;
    generate_ScatteredHitProbability;
    generate_ScatteredNodes;
    generate_Depth;
    generate_MissTieBreakingRatio;
    generate_PerfectDomainSize;
    generate_PerfectDepth;
    generate_PerfectPosition;
    generate_FirstPerfectDomainSize;
    generate_FirstPerfectPosition;
    generate_FirstPerfectDepth;

    echo "Generating plots:";

    generate_Distance_ScatteredNodes;
    generate_Percentage_ScatteredNodes;
    generate_Distance_Mistakes;
    generate_Distance_MissDomainSize;
    generate_MissDomainSize_Distance;
    generate_Percentage_Mistakes;
    generate_Depth_Mistakes;
    generate_Depth_AverageNodes;
    generate_Depth_MedianNodes;
    generate_Depth_TotalNodes;
    generate_Distance_AverageNodes;
    generate_Percentage_AverageNodes;
    generate_Distance_TotalNodes;
    generate_Percentage_TotalNodes;
    generate_Distance_MedianNodes;
    generate_Percentage_MedianNodes;
    generate_Distance_AverageDepth;
    generate_Distance_MedianDepth;
    generate_Depth_AverageDistance;
    generate_Depth_MedianDistance;
    generate_HitDomainSize_ScatteredHitProbability;
    generate_MissDomainSize_ScatteredMissProbability;
    generate_Distance_Depth_AverageNodes;
    generate_Distance_Depth_MedianNodes;
    generate_Distance_Depth_TotalNodes;
    generate_Distance_Depth_Mistakes;
    generate_Distance_MissDomainSize_AverageNodes;
    generate_Distance_MissDomainSize_MedianNodes;
    generate_Distance_MissDomainSize_TotalNodes;
    generate_Distance_MissDomainSize_Mistakes;
    generate_Distance_MissDomainSize_AverageDepth;
    generate_Distance_MissDomainSize_MedianDepth;
    generate_Depth_MissDomainSize_AverageNodes;
    generate_Depth_MissDomainSize_MedianNodes;
    generate_Depth_MissDomainSize_TotalNodes;
    generate_Depth_MissDomainSize_Mistakes;
    generate_Depth_MissDomainSize_MissTieBreakingRatio;
    generate_Depth_MissDomainSize_AverageHitProbability;
    generate_Depth_MissDomainSize_Distance;
    generate_Depth_Distance_AverageNodes;
    generate_Depth_Distance_MedianNodes;
    generate_Depth_Distance_TotalNodes;
    generate_Depth_Distance_Mistakes;
    generate_Depth_Distance_AverageMissProbability
    generate_Distance_MissDomainSize_AverageMissProbability;
    generate_HitDomainSize_HitProbability_Hits;
    generate_MissDomainSize_MissProbability_Misses;
    generate_PerfectDomainSize_PerfectPosition_Values;
    generate_PerfectDomainSize_PerfectDepth_Values;
    generate_PerfectDepth_PerfectPosition_Values;
    generate_FirstPerfectDomainSize_FirstPerfectPosition_Values;
    generate_FirstPerfectDomainSize_FirstPerfectDepth_Values;
    generate_FirstPerfectDepth_FirstPerfectPosition_Values;

    rm -f tmp;
}


function init
{
    rm -f problem-pd.txt solutions-ps.txt;
    if [ -f config.conf ]; then
        . config.conf;
    else
        echo "${program}: No config.conf file found in current directory!" 1>&2;
        exit 13;
    fi

    if [ x"${RUNS}" = x"" ]; then
        RUNS=100;
    fi
}

program=`basename ${0}`;

detect_bin;

raw="raw.txt";
log="log.txt";
output="output.txt";

# One-column generated data files.
MissDomainSize="MissDomainSize.txt";
HitDomainSize="HitDomainSize.txt";
Depth="Depth.txt";
MissTieBreakingRatio="MissTieBreakingRatio.txt";
ScatteredNodes="ScatteredNodes.txt";
Distance="Distance.txt";
Percentage="Percentage.txt";
ScatteredMissProbability="ScatteredMissProbability.txt";
ScatteredHitProbability="ScatteredHitProbability.txt";
PerfectDomainSize="PerfectDomainSize.txt";
PerfectDepth="PerfectDepth.txt";
PerfectPosition="PerfectPosition.txt";
FirstPerfectDomainSize="FirstPerfectDomainSize.txt";
FirstPerfectPosition="FirstPerfectPosition.txt";
FirstPerfectDepth="FirstPerfectDepth.txt";

# Two-columns generated data files.
Distance_ScatteredNodes="Distance-ScatteredNodes.txt";
Percentage_ScatteredNodes="Percentage-ScatteredNodes.txt";
Distance_Mistakes="Distance-Mistakes.txt";
Distance_MissDomainSize="Distance-MissDomainSize.txt";
MissDomainSize_Distance="MissDomainSize-Distance.txt";
Percentage_Mistakes="Percentage-Mistakes.txt";
Depth_Mistakes="Depth-Mistakes.txt";
Depth_AverageNodes="Depth-AverageNodes.txt";
Depth_MedianNodes="Depth-MedianNodes.txt";
Depth_TotalNodes="Depth-TotalNodes.txt";
Depth_AverageDistance="Depth-AverageDistance.txt";
Depth_MedianDistance="Depth-MedianDistance.txt";
Distance_AverageDepth="Distance-AverageDepth.txt";
Distance_MedianDepth="Distance-MedianDepth.txt";

# Three-columns generated data files.
Distance_AverageNodes="Distance-AverageNodes.txt";
Percentage_AverageNodes="Percentage-AverageNodes.txt";
Distance_TotalNodes="Distance-TotalNodes.txt";
Percentage_TotalNodes="Percentage-TotalNodes.txt";
Distance_MedianNodes="Distance-MedianNodes.txt";
Percentage_MedianNodes="Percentage-MedianNodes.txt";
Distance_Depth_AverageNodes="Distance-Depth-AverageNodes.txt";
Distance_Depth_MedianNodes="Distance-Depth-MedianNodes.txt";
Distance_Depth_TotalNodes="Distance-Depth-TotalNodes.txt";
Distance_Depth_Mistakes="Distance-Depth-Mistakes.txt";
Distance_MissDomainSize_AverageNodes="Distance-MissDomainSize-AverageNodes.txt";
Distance_MissDomainSize_MedianNodes="Distance-MissDomainSize-MedianNodes.txt";
Distance_MissDomainSize_TotalNodes="Distance-MissDomainSize-TotalNodes.txt";
Distance_MissDomainSize_Mistakes="Distance-MissDomainSize-Mistakes.txt";
Distance_MissDomainSize_AverageDepth="Distance-MissDomainSize-AverageDepth.txt";
Distance_MissDomainSize_MedianDepth="Distance-MissDomainSize-MedianDepth.txt";
Depth_MissDomainSize_AverageNodes="Depth-MissDomainSize-AverageNodes.txt";
Depth_MissDomainSize_MedianNodes="Depth-MissDomainSize-MedianNodes.txt";
Depth_MissDomainSize_TotalNodes="Depth-MissDomainSize-TotalNodes.txt";
Depth_MissDomainSize_Mistakes="Depth-MissDomainSize-Mistakes.txt";
Depth_MissDomainSize_MissTieBreakingRatio="Depth-MissDomainSize-MissTieBreakingRatio.txt";
Depth_MissDomainSize_AverageHitProbability="Depth-MissDomainSize-AverageHitProbability.txt";
Depth_MissDomainSize_Distance="Depth-MissDomainSize-Distance.txt";
Depth_Distance_AverageNodes="Depth-Distance-AverageNodes.txt";
Depth_Distance_MedianNodes="Depth-Distance-MedianNodes.txt";
Depth_Distance_TotalNodes="Depth-Distance-TotalNodes.txt";
Depth_Distance_Mistakes="Depth-Distance-Mistakes.txt";
Depth_Distance_AverageMissProbability="Depth-Distance-AverageMissProbability.txt";
Distance_MissDomainSize_AverageMissProbability="Distance-MissDomainSize-AverageMissProbability.txt";
HitDomainSize_ScatteredHitProbability="HitDomainSize-ScatteredHitProbability.txt";
MissDomainSize_ScatteredMissProbability="MissDomainSize-ScatteredMissProbability.txt";
HitDomainSize_HitProbability_Hits="HitDomainSize-HitProbability-Hits.txt";
MissDomainSize_MissProbability_Misses="MissDomainSize-MissProbability-Misses.txt";
PerfectDomainSize_PerfectPosition_Values="PerfectDomainSize-PerfectPosition-Values.txt";
PerfectDomainSize_PerfectDepth_Values="PerfectDomainSize-PerfectDepth-Values.txt";
PerfectDepth_PerfectPosition_Values="PerfectDepth-PerfectPosition-Values.txt";
FirstPerfectDomainSize_FirstPerfectPosition_Values="FirstPerfectDomainSize-FirstPerfectPosition-Values.txt";
FirstPerfectDomainSize_FirstPerfectDepth_Values="FirstPerfectDomainSize-FirstPerfectDepth-Values.txt";
FirstPerfectDepth_FirstPerfectPosition_Values="FirstPerfectDepth-FirstPerfectPosition-Values.txt";


if [ $# -ne 1 ]; then
    echo "${program}: Exactly one option required!" 1>&2;
    exit 13;
fi

if [ x"${1}" = x"-a" ]; then
    # Append more data to existing experiment.
    init;
    add_experiment;
elif [ x"${1}" = x"-c" ]; then
    # Clean up.
    init;
    clean_experiment;
elif [ x"${1}" = x"-u" ]; then
    # Unify the plots of several heuristics.
    unify_plots;
elif [ x"${1}" = x"-p" ]; then
    # Plot from scratch.
    init;
    clean_plot_data;
    generate_data;
elif [ x"${1}" = x"-r" ]; then
    # Refresh.
    init;
    generate_data;
else
    echo "${program}: Unknown option: ${1}!" 1>&2;
    exit 13;
fi
