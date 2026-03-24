#! /bin/bash

###
### Copyright (C) 2004-2005 Tudor Hulubei <tudor@hulubei.net>.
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

program=`basename "${0}"`;
directory=`pwd`;
name=`basename ${directory}`;
bin_directory=`dirname "${0}"`;
refutation_data="no";

if [ ! -x ${bin_directory}/csp_random ]; then
    bin_directory=~/src/csp/optimized/examples;
fi;


function check_refutation_data
{
    echo "Checking whether refutation data has been collected...";
    for file in data*/*.gz; do
        zgrep 'Refutation' "${file}" >/dev/null 2>&1;
        if [ $? -eq 0 ]; then refutation_data="yes"; fi;
        break;
    done;
}


function compute_refutation_data
{
    echo "Computing refutation data...";
    rm -f "actual-nodes.txt" "optimal-nodes.txt";
    for file in data*/*.gz; do
        echo -n "Processing ${file}...";
        zegrep 'Original|Shorter|Refutation improvement' "${file}" |
            cut -d: -f5- |
            tac |
            uniq -w 20 |
            tac |
            while read line; do
            echo "${line}" | grep 'Original' >/dev/null;
            if [ $? -eq 0 ]; then
                actual_nodes=`echo "${line}" | cut -d: -f2 | cut -d/ -f1`;
            else
                echo "${line}" | grep 'Shorter' >/dev/null;
                if [ $? -eq 0 ]; then
                    echo "${actual_nodes}" >> "actual-nodes.txt";
                    echo "${line}" | cut -d: -f2 | cut -d/ -f1 >>\
                        "optimal-nodes.txt";
                fi;
            fi;
        done;
        echo " done";
    done;
    echo "Done";
}


function plot_refutation_data
{
    echo -n "Plotting refutation data...";
    ${bin_directory}/csp_merge\
        "optimal-nodes.txt" "actual-nodes.txt" > "data.txt";

    sort -n -k1,1 -k2,2 "data.txt" | uniq > "data-unique.txt";

    rm -f "data.gplt";
    echo "set grid" >> "data.gplt";
    echo "set size 1,1" >> "data.gplt";
    echo "set terminal postscript color" >> "data.gplt";
    echo "set title '${name}'" >> "data.gplt";
    echo "#set logscale y" >> "data.gplt";
    echo "set xlabel \"Optimal Refutation\"" >> "data.gplt";
    echo "set ylabel \"Actual Refutation\"" >> "data.gplt";
    echo "plot 'data-unique.txt' notitle with points" >> "data.gplt";
    gnuplot "data.gplt" > "data.ps";
    echo " done";
}


function compute_time_data
{
    echo "Computing time data...";
    rm -f "data.txt" "actual-time.txt";
    for file in data*/*.gz; do
        echo -n "Processing ${file}...";
        zgrep "User/System/Total/Real" "${file}" |
            cut -d/ -f8 |
            ${bin_directory}/csp_filter >>\
            "data.txt";
        echo " done";
    done;
    sort -n "data.txt" > "actual-time.txt";
    echo "Done";
}


function plot_time_pdf
{
    echo -n "Plotting time probability distribution function (Power-Law)...";
    cat "actual-time.txt" |
        ${bin_directory}/csp_pdf >\
        "time-pdf.txt";

    rm -f "time-pdf.gplt";
    echo "set grid" >> "time-pdf.gplt";
    echo "set size 1,1" >> "time-pdf.gplt";
    echo "set terminal postscript color" >> "time-pdf.gplt";
    echo "set title 'Probability Distribution Function (${name})'" >> "time-pdf.gplt";
    echo "set logscale x" >> "time-pdf.gplt";
    echo "set logscale y" >> "time-pdf.gplt";
    echo "set xlabel \"Time\"" >> "time-pdf.gplt";
    echo "set ylabel \"Probability of time = this\"" >> "time-pdf.gplt";
    echo "plot 'time-pdf.txt' title 'actual' with linespoints,\\" >> "time-pdf.gplt";
    echo "     'time-pdf.txt' smooth bezier title 'bezier' with linespoints" >> "time-pdf.gplt";
    gnuplot "time-pdf.gplt" > "time-pdf.ps";
    echo " done";
}


function plot_time_cdf
{
    echo -n "Plotting time cumulative distribution function (Pareto-Levy)...";
    sort -n "actual-time.txt" |
        ${bin_directory}/csp_cdf >\
        "time-cdf.txt";

    rm -f "time-cdf.gplt";
    echo "set grid" >> "time-cdf.gplt";
    echo "set size 1,1" >> "time-cdf.gplt";
    echo "set terminal postscript color" >> "time-cdf.gplt";
    echo "set title '1 - Cumulative Distribution Function (${name})'" >> "time-cdf.gplt";
    echo "set logscale x" >> "time-cdf.gplt";
    echo "set logscale y" >> "time-cdf.gplt";
    echo "set xlabel \"Time\"" >> "time-cdf.gplt";
    echo "set ylabel \"Probability of time > this\"" >> "time-cdf.gplt";
    echo "plot 'time-cdf.txt' title 'actual' with linespoints,\\" >> "time-cdf.gplt";
    echo "     'time-cdf.txt' smooth bezier title 'bezier' with linespoints" >> "time-cdf.gplt";
    gnuplot "time-cdf.gplt" > "time-cdf.ps";
    echo " done";
}


function compute_backtracks_data
{
    echo "Computing backtracks data...";
    rm -f "data.txt" "actual-backtracks.txt";
    for file in data*/*.gz; do
        echo -n "Processing ${file}...";
        zgrep "Total backtracks:" "${file}" |
            sed "s/.*Total backtracks: //g" >>\
            "data.txt";
        echo " done";
    done;
    sort -n "data.txt" > "actual-backtracks.txt";
    echo "Done";
}


function plot_backtracks_pdf
{
    echo -n "Plotting backtracks probability distribution function (Power-Law)...";
    cat "actual-backtracks.txt" |
        ${bin_directory}/csp_pdf >\
        "backtracks-pdf.txt";

    rm -f "backtracks-pdf.gplt";
    echo "set grid" >> "backtracks-pdf.gplt";
    echo "set size 1,1" >> "backtracks-pdf.gplt";
    echo "set terminal postscript color" >> "backtracks-pdf.gplt";
    echo "set title 'Probability Distribution Function (${name})'" >> "backtracks-pdf.gplt";
    echo "set logscale x" >> "backtracks-pdf.gplt";
    echo "set logscale y" >> "backtracks-pdf.gplt";
    echo "set xlabel \"Backtracks\"" >> "backtracks-pdf.gplt";
    echo "set ylabel \"Probability of backtracks = this\"" >> "backtracks-pdf.gplt";
    echo "plot 'backtracks-pdf.txt' title 'actual' with linespoints,\\" >> "backtracks-pdf.gplt";
    echo "     'backtracks-pdf.txt' smooth bezier title 'bezier' with linespoints" >> "backtracks-pdf.gplt";
    gnuplot "backtracks-pdf.gplt" > "backtracks-pdf.ps";
    echo " done";
}


function plot_backtracks_cdf
{
    echo -n "Plotting backtracks cumulative distribution function (Pareto-Levy)...";
    sort -n "actual-backtracks.txt" |
        ${bin_directory}/csp_cdf >\
        "backtracks-cdf.txt";

    rm -f "backtracks-cdf.gplt";
    echo "set grid" >> "backtracks-cdf.gplt";
    echo "set size 1,1" >> "backtracks-cdf.gplt";
    echo "set terminal postscript color" >> "backtracks-cdf.gplt";
    echo "set title '1 - Cumulative Distribution Function (${name})'" >> "backtracks-cdf.gplt";
    echo "set logscale x" >> "backtracks-cdf.gplt";
    echo "set logscale y" >> "backtracks-cdf.gplt";
    echo "set xlabel \"Backtracks\"" >> "backtracks-cdf.gplt";
    echo "set ylabel \"Probability of backtracks > this\"" >> "backtracks-cdf.gplt";
    echo "plot 'backtracks-cdf.txt' title 'actual' with linespoints,\\" >> "backtracks-cdf.gplt";
    echo "     'backtracks-cdf.txt' smooth bezier title 'bezier' with linespoints" >> "backtracks-cdf.gplt";
    gnuplot "backtracks-cdf.gplt" > "backtracks-cdf.ps";
    echo " done";
}


function compute_maximum
{
    echo -n "Computing maximum refutation ratio...";
    cat "data-unique.txt" |
        while read o a; do echo "$a / $o" | bc -l; done |
        sort -n |
        tail -n 1 > "data-maximum.txt";
    echo " done";
}


function plot_optimal_pdf
{
    echo -n "Plotting optimal probability distribution function (Power-Law)...";
    cat "optimal-nodes.txt" |
        ${bin_directory}/csp_average -1 > "data-average.txt";
    cat "optimal-nodes.txt" |
        ${bin_directory}/csp_median -1 > "data-median.txt";
    cat "optimal-nodes.txt" |\
        ${bin_directory}/csp_pdf > "optimal-pdf.txt";
    rm -f "optimal-pdf.gplt";
    echo "set grid" >> "optimal-pdf.gplt";
    echo "set size 1,1" >> "optimal-pdf.gplt";
    echo "set terminal postscript color" >> "optimal-pdf.gplt";
    echo "set logscale x" >> "optimal-pdf.gplt";
    echo "set logscale y" >> "optimal-pdf.gplt";
    echo "set xlabel 'Optimal Refutation Size'" >> "optimal-pdf.gplt";
    echo "set ylabel 'Probability of Instances = this'" >> "optimal-pdf.gplt";
    echo "plot 'optimal-pdf.txt' notitle with linespoints,\\" >> "optimal-pdf.gplt";
    echo "     'optimal-pdf.txt' smooth bezier notitle with linespoints" >> "optimal-pdf.gplt";
    gnuplot "optimal-pdf.gplt" > "optimal-pdf.ps";
    echo " done";
}

function plot_actual_pdf
{
    echo -n "Plotting actual probability distribution function (Power-Law)...";
    cat "actual-nodes.txt" |
        ${bin_directory}/csp_average -1 > "data-average.txt";
    cat "actual-nodes.txt" |
        ${bin_directory}/csp_median -1 > "data-median.txt";
    cat "actual-nodes.txt" |\
        ${bin_directory}/csp_pdf > "actual-pdf.txt";
    rm -f "actual-pdf.gplt";
    echo "set grid" >> "actual-pdf.gplt";
    echo "set size 1,1" >> "actual-pdf.gplt";
    echo "set terminal postscript color" >> "actual-pdf.gplt";
    echo "set logscale x" >> "actual-pdf.gplt";
    echo "set logscale y" >> "actual-pdf.gplt";
    echo "set xlabel 'Actual Refutation Size'" >> "actual-pdf.gplt";
    echo "set ylabel 'Probability of Instances = this'" >> "actual-pdf.gplt";
    echo "plot 'actual-pdf.txt' notitle with linespoints,\\" >> "actual-pdf.gplt";
    echo "     'actual-pdf.txt' smooth bezier notitle with linespoints" >> "actual-pdf.gplt";
    gnuplot "actual-pdf.gplt" > "actual-pdf.ps";
    echo " done";
}

function plot_ratio_pdf
{
    echo -n "Plotting probability distribution function (Power-Law) ratio...";
    cat "data.txt" |
        while read o a; do echo "$a / $o" | bc -l; done |
        sort -n > "data-ratios.txt";
    cat "data-ratios.txt" |
        ${bin_directory}/csp_average -1 > "data-average.txt";
    cat "data-ratios.txt" |
        ${bin_directory}/csp_median -1 > "data-median.txt";
    cat "data-ratios.txt" |\
        ${bin_directory}/csp_pdf > "ratio-pdf.txt";
    rm -f "ratio-pdf.gplt";
    echo "set grid" >> "ratio-pdf.gplt";
    echo "set size 1,1" >> "ratio-pdf.gplt";
    echo "set terminal postscript color" >> "ratio-pdf.gplt";
    echo "set logscale x" >> "ratio-pdf.gplt";
    echo "set logscale y" >> "ratio-pdf.gplt";
    echo "set xlabel 'Ratio'" >> "ratio-pdf.gplt";
    echo "set ylabel 'Probability of Instances = this'" >> "ratio-pdf.gplt";
    echo "plot 'ratio-pdf.txt' notitle with linespoints,\\" >> "ratio-pdf.gplt";
    echo "     'ratio-pdf.txt' smooth bezier notitle with linespoints" >> "ratio-pdf.gplt";
    gnuplot "ratio-pdf.gplt" > "ratio-pdf.ps";
    echo " done";
}


function plot_optimal_cdf
{
    echo -n "Plotting optimal cumulative distribution function (Pareto-Levy)...";
    cat "optimal-nodes.txt" |
        ${bin_directory}/csp_average -1 > "data-average.txt";
    cat "optimal-nodes.txt" |
        ${bin_directory}/csp_median -1 > "data-median.txt";
    sort -n "optimal-nodes.txt" |\
        ${bin_directory}/csp_cdf > "optimal-cdf.txt";
    rm -f "optimal-cdf.gplt";
    echo "set grid" >> "optimal-cdf.gplt";
    echo "set size 1,1" >> "optimal-cdf.gplt";
    echo "set terminal postscript color" >> "optimal-cdf.gplt";
    echo "set logscale x" >> "optimal-cdf.gplt";
    echo "set logscale y" >> "optimal-cdf.gplt";
    echo "set xlabel 'Optimal Refutation Size'" >> "optimal-cdf.gplt";
    echo "set ylabel 'Probability(optimal refutation with more nodes than this)'" >> "optimal-cdf.gplt";
    echo "plot 'optimal-cdf.txt' notitle with linespoints,\\" >> "optimal-cdf.gplt";
    echo "     'optimal-cdf.txt' smooth bezier notitle with linespoints" >> "optimal-cdf.gplt";
    gnuplot "optimal-cdf.gplt" > "optimal-cdf.ps";
    echo " done";
}

function plot_actual_cdf
{
    echo -n "Plotting actual probability distribution function (Pareto-Levy)...";
    cat "actual-nodes.txt" |
        ${bin_directory}/csp_average -1 > "data-average.txt";
    cat "actual-nodes.txt" |
        ${bin_directory}/csp_median -1 > "data-median.txt";
    sort -n "actual-nodes.txt" |\
        ${bin_directory}/csp_cdf > "actual-cdf.txt";
    rm -f "actual-cdf.gplt";
    echo "set grid" >> "actual-cdf.gplt";
    echo "set size 1,1" >> "actual-cdf.gplt";
    echo "set terminal postscript color" >> "actual-cdf.gplt";
    echo "set logscale x" >> "actual-cdf.gplt";
    echo "set logscale y" >> "actual-cdf.gplt";
    echo "set xlabel 'Actual Refutation Size'" >> "actual-cdf.gplt";
    echo "set ylabel 'Probability(optimal refutation with more nodes than this)'" >> "actual-cdf.gplt";
    echo "plot 'actual-cdf.txt' notitle with linespoints,\\" >> "actual-cdf.gplt";
    echo "     'actual-cdf.txt' smooth bezier notitle with linespoints" >> "actual-cdf.gplt";
    gnuplot "actual-cdf.gplt" > "actual-cdf.ps";
    echo " done";
}

function plot_ratio_cdf
{
    echo -n "Plotting probability distribution function (Pareto-Levy) ratio...";
    cat "data.txt" |
        while read o a; do echo "$a / $o" | bc -l; done |
        sort -n > "data-ratios.txt";
    cat "data-ratios.txt" |
        ${bin_directory}/csp_average -1 > "data-average.txt";
    cat "data-ratios.txt" |
        ${bin_directory}/csp_median -1 > "data-median.txt";
    sort -n "data-ratios.txt" |\
        ${bin_directory}/csp_cdf > "ratio-cdf.txt";
    rm -f "ratio-cdf.gplt";
    echo "set grid" >> "ratio-cdf.gplt";
    echo "set size 1,1" >> "ratio-cdf.gplt";
    echo "set terminal postscript color" >> "ratio-cdf.gplt";
    echo "set logscale x" >> "ratio-cdf.gplt";
    echo "set logscale y" >> "ratio-cdf.gplt";
    echo "set xlabel 'Ratio'" >> "ratio-cdf.gplt";
    echo "set ylabel 'Probability(optimal refutation with more nodes than this)'" >> "ratio-cdf.gplt";
    echo "plot 'ratio-cdf.txt' notitle with linespoints,\\" >> "ratio-cdf.gplt";
    echo "     'ratio-cdf.txt' smooth bezier notitle with linespoints" >> "ratio-cdf.gplt";
    gnuplot "ratio-cdf.gplt" > "ratio-cdf.ps";
    echo " done";
}


check_refutation_data;

if [ x"${refutation_data}" = x"yes" ]; then
    compute_refutation_data;
    plot_refutation_data;
    compute_maximum;
fi;

compute_time_data;
plot_time_pdf;
plot_time_cdf;

compute_backtracks_data;
plot_backtracks_pdf;
plot_backtracks_cdf;

if [ x"${refutation_data}" = x"yes" ]; then
    plot_optimal_pdf;
    plot_actual_pdf;
    plot_ratio_pdf;
    plot_optimal_cdf;
    plot_actual_cdf;
    plot_ratio_cdf;
fi;

rm -f "data.txt" "data-ratios.txt" "data-average.txt" "data-median.txt";

exit 0;
