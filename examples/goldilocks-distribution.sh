#! /bin/bash

###
### Copyright (C) 1999,2004 Tudor Hulubei <tudor@hulubei.net>.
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

# $Id: goldilocks-distribution.sh,v 1.5 2006/05/07 22:43:02 tudor Exp $

# Simple: 0.055, Intermediate: 0.0598, Difficult: 0.0651

# Limit the memory available to 512Mb.
ulimit -v 524288;

if [ -x ./csp_random ]; then PROGRAM="./csp_random"; else
if [ -x ../csp_random ]; then PROGRAM="../csp_random"; else
if [ -x ../../csp_random ]; then PROGRAM="../../csp_random"; else
if [ -x ../../../csp_random ]; then PROGRAM="../../../csp_random"; else
if [ -x ../../../../csp_random ]; then PROGRAM="../../../../csp_random"; fi;fi;fi;fi;fi

VALUES=" 00 01 02 03 04 05 06 07 08 09 10 11 12 13 14 15 16 17 18 19\
         20 21 22 23 24 25 26 27 28 29 30 31 32 33 34 35 36 37 38 39\
         40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59\
         60 61 62 63 64 65 66 67 68 69 70 71 72 73 74 75 76 77 78 79\
         80 81 82 83 84 85 86 87 88 89 90 91 92 93 94 95 96 97 98 99";

echo "Gathering distribution data...";
if [ ! -f log.txt ]; then
    for i in $VALUES; do
    echo ${i};
    ${PROGRAM} -b binary -f ac3 --tightness=0 --density=0 -h lexical-variable -h lexical-value\
        --domain-size 5 -v 100 --seed=13 -t 5 -a --quiet\
        --min-acceptable=0.${i} --max-acceptable=`echo 0.${i} + 0.10|bc -l`\
        -h acceptable-weight --distribution\
            >> log.txt 2>&1;
    done
fi

PAUSE=5;

if [ ! -f distribution.txt -o distribution.txt -nt log.txt ]; then
    echo "Processing distribution data...";
    cat log.txt |\
    grep "Solutions at" |\
    sed 's/.*at[ ]//' |\
    sed 's/://' \
      > distribution.txt;
fi

echo "Plotting distribution data...";
gnuplot > distribution.ps <<EOF
set grid
#set size 1, 0.4
set logscale y
set terminal postscript eps enhanced monochrome dashed "Helvetica" 20
set data style lines
set xlabel 'Solution Weight (in % of MaxWeight(P))'
set ylabel 'Number of solutions'
plot [0.0:1.0] 'distribution.txt' title 'Solution Distribution'
set terminal x11
replot
pause ${PAUSE}
EOF

exit 0;
