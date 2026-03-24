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

# $Id: goldilocks-experiment.sh,v 1.6 2006/05/07 22:43:02 tudor Exp $


# These defaults can be overwritten by ".config".
VARIABLES=100;
DOMAIN_SIZE=5;
TIGHTNESS=0;
DENSITY=0;
TIMEOUT=5;
TOLERANCES=".05";
GRANULARITY=.001;
RANGE_BEGIN=0;
RANGE_END=1;
PAUSE=10;

. .config;

FAST_OPTIONS="-h min-domain-variable -h acceptable-weight-value -h lexical-variable -h lexical-value";
SLOW_OPTIONS="-h min-domain-variable -h lexical-variable -h lexical-value";
OPTIONS="-b binary -f ac3 --tightness=$TIGHTNESS --density=$DENSITY --valid-only\
         --non-standard-density --system-prng --flawed --model B\
         --domain-size $DOMAIN_SIZE -v $VARIABLES --seed=22 --quiet -t $TIMEOUT";
TIMES=`echo 1 / $GRANULARITY | bc`;

# Limit the memory available to 512Mb.
ulimit -v 524288;

if [ -x ./csp_random ]; then PROGRAM="./csp_random"; else
if [ -x ../csp_random ]; then PROGRAM="../csp_random"; else
if [ -x ../../csp_random ]; then PROGRAM="../../csp_random"; else
if [ -x ../../../csp_random ]; then PROGRAM="../../../csp_random"; else
if [ -x ../../../../csp_random ]; then PROGRAM="../../../../csp_random"; fi;fi;fi;fi;fi

if [ -x ./csp_time_converter ]; then TIME_CONVERTER="./csp_time_converter"; else
if [ -x ../csp_time_converter ]; then TIME_CONVERTER="../csp_time_converter"; else
if [ -x ../../csp_time_converter ]; then TIME_CONVERTER="../../csp_time_converter"; else
if [ -x ../../../csp_time_converter ]; then TIME_CONVERTER="../../../csp_time_converter"; else
if [ -x ../../../../csp_time_converter ]; then TIME_CONVERTER="../../../../csp_time_converter"; fi;fi;fi;fi;fi

for tolerance in $TOLERANCES; do
    if [ -f FAST$tolerance.out ]; then
        mv FAST$tolerance.out FAST$tolerance.out~;
    fi
    if [ -f SLOW$tolerance.out ]; then
        mv SLOW$tolerance.out SLOW$tolerance.out~;
    fi
    > FAST$tolerance.out;
    > SLOW$tolerance.out;
    center=0;
    times=`expr $TIMES + 1`;
    while [ $times -gt 0 ]; do
        echo "[$center +- $tolerance/2]";
        nice -n 20 $PROGRAM $OPTIONS $FAST_OPTIONS\
            --min-acceptable=`echo\
                '('$center - $tolerance/2')' | bc -l`\
            --max-acceptable=`echo\
                '('$center + $tolerance/2')' | bc -l`\
            >> FAST$tolerance.out 2>&1;
        nice -n 20 $PROGRAM $OPTIONS $SLOW_OPTIONS\
            --min-acceptable=`echo\
                '('$center - $tolerance/2')' | bc -l`\
            --max-acceptable=`echo\
                '('$center + $tolerance/2')' | bc -l`\
            >> SLOW$tolerance.out 2>&1;
        center=`echo $center + $GRANULARITY | bc -l`;
        times=`expr $times - 1`;
    done
done


for tolerance in $TOLERANCES; do
    if [ -f FAST$tolerance.out ]; then
        if [ ! -f FAST$tolerance.cache -o\
             FAST$tolerance.out -nt FAST$tolerance.cache ]; then
            echo -n "Processing MAC+acceptable-weight...";
            cat FAST$tolerance.out | grep User/System | cut -d/ -f6 | ${TIME_CONVERTER} |\
            (i=$RANGE_BEGIN; f=0;
            while read n; do
                echo $i $n;
                i=`echo $i + $GRANULARITY | bc -l`;
            done)\
            > FAST$tolerance.cache;
            echo "done";
        fi
    fi
    if [ -f SLOW$tolerance.out ]; then
        if [ ! -f SLOW$tolerance.cache -o\
             SLOW$tolerance.out -nt SLOW$tolerance.cache ]; then
            echo -n "Processing MAC...";
            cat SLOW$tolerance.out | grep User/System | cut -d/ -f6 | ${TIME_CONVERTER} |\
            (i=$RANGE_BEGIN; f=0;
            while read n; do
                echo $i $n;
                i=`echo $i + $GRANULARITY | bc -l`;
            done)\
            > SLOW$tolerance.cache;
            echo "done";
        fi
    fi
done


echo -n "Plotting data for $PAUSE seconds...";
for tolerance in $TOLERANCES; do
    if [ -f FAST$tolerance.out -a -f SLOW$tolerance.out ]; then
        gnuplot <<- EOF > BOTH$tolerance.ps
            #set grid
            set size 1, 0.9
            #set logscale y
            set terminal postscript eps enhanced color dashed "Helvetica" 20
            set data style lines
            set xlabel 'Solution Weight'
            set ylabel 'Time (milliseconds)'
            plot [$RANGE_BEGIN:$RANGE_END] [-100:7000]\
            'FAST$tolerance.cache' title 'MAC+acceptable-weight',\
            'SLOW$tolerance.cache' title 'MAC'
            set terminal x11
            replot
            pause $PAUSE
EOF
    fi
done

exit 0;
