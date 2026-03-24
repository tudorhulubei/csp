#! /bin/bash

###
### Copyright (C) 2003,2004 Tudor Hulubei <tudor@hulubei.net>.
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


BRANCHINGS="test k-way binary nc lc lc-mc";
FILTERS="propagate bc fp ac1 ac3 ac3d ac3x ac8 ac2000 ac2001"; #bm ac4
QUEENS="1 2 3 4 5 6 7 8";


# N-Queens tests with lexical ordering heuristics.


function short_test_one_solution
{
    for n in ${QUEENS}; do
        for f in ${FILTERS}; do
            ${SRCDIR}/queens_wrapper.sh -v ${n} -b test -f ${f}\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_test_all_solutions
{
    for n in ${QUEENS}; do
        for f in ${FILTERS}; do
            ${SRCDIR}/queens_wrapper.sh -v ${n} -a -b test -f ${f}\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_kway_one_solution
{
    for n in ${QUEENS}; do
        for f in ${FILTERS}; do
            ${SRCDIR}/queens_wrapper.sh -v ${n} -b k-way -f ${f}\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_kway_all_solutions
{
    for n in ${QUEENS}; do
        for f in ${FILTERS}; do
            ${SRCDIR}/queens_wrapper.sh -v ${n} -a -b k-way -f ${f}\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_binary_one_solution
{
    for n in ${QUEENS}; do
        for f in ${FILTERS}; do
            ${SRCDIR}/queens_wrapper.sh -v ${n} -b binary -f ${f}\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_binary_all_solutions
{
    for n in ${QUEENS}; do
        for f in ${FILTERS}; do
            ${SRCDIR}/queens_wrapper.sh -v ${n} -a -b binary -f ${f}\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_nc_one_solution
{
    for n in ${QUEENS}; do
        for f in ${FILTERS}; do
            ${SRCDIR}/queens_wrapper.sh -v ${n} -b nc -f ${f}\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_nc_all_solutions
{
    for n in ${QUEENS}; do
        for f in ${FILTERS}; do
            ${SRCDIR}/queens_wrapper.sh -v ${n} -a -b nc -f ${f}\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_lc_one_solution
{
    for n in ${QUEENS}; do
        for f in ${FILTERS}; do
            ${SRCDIR}/queens_wrapper.sh -v ${n} -b lc -f ${f}\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_lcmc_one_solution
{
    for n in ${QUEENS}; do
        for f in ${FILTERS}; do
            ${SRCDIR}/queens_wrapper.sh -v ${n} -b lc-mc -f ${f}\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_bc_one_solution
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            if [ x"${b}" = x"lc" -o x"${b}" = x"lc-mc" ]; then continue; fi;
            ${SRCDIR}/queens_wrapper.sh -v ${n} -b ${b} -f bc\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_bc_all_solutions
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            if [ x"${b}" = x"lc" -o x"${b}" = x"lc-mc" ]; then continue; fi;
            ${SRCDIR}/queens_wrapper.sh -v ${n} -a -b ${b} -f bc\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_fp_one_solution
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            ${SRCDIR}/queens_wrapper.sh -v ${n} -b ${b} -f fp\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_fp_all_solutions
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            if [ x"${b}" = x"lc" -o x"${b}" = x"lc-mc" ]; then continue; fi;
            ${SRCDIR}/queens_wrapper.sh -v ${n} -a -b ${b} -f fp\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_ac1_one_solution
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            ${SRCDIR}/queens_wrapper.sh -v ${n} -b ${b} -f ac1\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_ac1_all_solutions
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            if [ x"${b}" = x"lc" -o x"${b}" = x"lc-mc" ]; then continue; fi;
            ${SRCDIR}/queens_wrapper.sh -v ${n} -a -b ${b} -f ac1\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_ac3_one_solution
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            ${SRCDIR}/queens_wrapper.sh -v ${n} -b ${b} -f ac3\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_ac3_all_solutions
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            if [ x"${b}" = x"lc" -o x"${b}" = x"lc-mc" ]; then continue; fi;
            ${SRCDIR}/queens_wrapper.sh -v ${n} -a -b ${b} -f ac3\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_ac3d_one_solution
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            ${SRCDIR}/queens_wrapper.sh -v ${n} -b ${b} -f ac3d\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_ac3d_all_solutions
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            if [ x"${b}" = x"lc" -o x"${b}" = x"lc-mc" ]; then continue; fi;
            ${SRCDIR}/queens_wrapper.sh -v ${n} -a -b ${b} -f ac3d\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_ac3x_one_solution
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            ${SRCDIR}/queens_wrapper.sh -v ${n} -b ${b} -f ac3x\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_ac3x_all_solutions
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            if [ x"${b}" = x"lc" -o x"${b}" = x"lc-mc" ]; then continue; fi;
            ${SRCDIR}/queens_wrapper.sh -v ${n} -a -b ${b} -f ac3x\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_ac8_one_solution
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            ${SRCDIR}/queens_wrapper.sh -v ${n} -b ${b} -f ac8\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_ac8_all_solutions
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            if [ x"${b}" = x"lc" -o x"${b}" = x"lc-mc" ]; then continue; fi;
            ${SRCDIR}/queens_wrapper.sh -v ${n} -a -b ${b} -f ac8\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_ac2000_one_solution
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            ${SRCDIR}/queens_wrapper.sh -v ${n} -b ${b} -f ac2000\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_ac2000_all_solutions
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            if [ x"${b}" = x"lc" -o x"${b}" = x"lc-mc" ]; then continue; fi;
            ${SRCDIR}/queens_wrapper.sh -v ${n} -a -b ${b} -f ac2000\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_ac2001_one_solution
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            ${SRCDIR}/queens_wrapper.sh -v ${n} -b ${b} -f ac2001\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


function short_ac2001_all_solutions
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            if [ x"${b}" = x"lc" -o x"${b}" = x"lc-mc" ]; then continue; fi;
            ${SRCDIR}/queens_wrapper.sh -v ${n} -a -b ${b} -f ac2001\
		${EXTRA_ARGUMENTS} -hmin-domain-variable -hmin-value-variable -hlexical-variable -hlexical-value;
        done
    done
}


# N-Queens tests with heuristics.

function test_one_solution
{
    for n in ${QUEENS}; do
        for f in ${FILTERS}; do
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -b test -f ${f};
        done
    done
}


function test_all_solutions
{
    for n in ${QUEENS}; do
        for f in ${FILTERS}; do
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -a -b test -f ${f};
        done
    done
}


function kway_one_solution
{
    for n in ${QUEENS}; do
        for f in ${FILTERS}; do
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -b k-way -f ${f};
        done
    done
}


function kway_all_solutions
{
    for n in ${QUEENS}; do
        for f in ${FILTERS}; do
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -a -b k-way -f ${f};
        done
    done
}


function binary_one_solution
{
    for n in ${QUEENS}; do
        for f in ${FILTERS}; do
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -b binary -f ${f};
        done
    done
}


function binary_all_solutions
{
    for n in ${QUEENS}; do
        for f in ${FILTERS}; do
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -a -b binary -f ${f};
        done
    done
}


function nc_one_solution
{
    for n in ${QUEENS}; do
        for f in ${FILTERS}; do
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -b nc -f ${f};
        done
    done
}


function nc_all_solutions
{
    for n in ${QUEENS}; do
        for f in ${FILTERS}; do
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -a -b nc -f ${f};
        done
    done
}


function lc_one_solution
{
    for n in ${QUEENS}; do
        for f in ${FILTERS}; do
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -b lc -f ${f};
        done
    done
}


function lcmc_one_solution
{
    for n in ${QUEENS}; do
        for f in ${FILTERS}; do
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -b lc-mc -f ${f};
        done
    done
}


function bc_one_solution
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -b ${b} -f bc;
        done
    done
}


function bc_all_solutions
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            if [ x"${b}" = x"lc" -o x"${b}" = x"lc-mc" ]; then continue; fi;
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -a -b ${b} -f bc;
        done
    done
}


function fp_one_solution
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -b ${b} -f fp;
        done
    done
}


function fp_all_solutions
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            if [ x"${b}" = x"lc" -o x"${b}" = x"lc-mc" ]; then continue; fi;
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -a -b ${b} -f fp;
        done
    done
}


function ac1_one_solution
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -b ${b} -f ac1;
        done
    done
}


function ac1_all_solutions
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            if [ x"${b}" = x"lc" -o x"${b}" = x"lc-mc" ]; then continue; fi;
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -a -b ${b} -f ac1;
        done
    done
}


function ac3_one_solution
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -b ${b} -f ac3;
        done
    done
}


function ac3_all_solutions
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            if [ x"${b}" = x"lc" -o x"${b}" = x"lc-mc" ]; then continue; fi;
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -a -b ${b} -f ac3;
        done
    done
}


function ac3d_one_solution
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -b ${b} -f ac3d;
        done
    done
}


function ac3d_all_solutions
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            if [ x"${b}" = x"lc" -o x"${b}" = x"lc-mc" ]; then continue; fi;
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -a -b ${b} -f ac3d;
        done
    done
}


function ac3x_one_solution
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -b ${b} -f ac3x;
        done
    done
}


function ac3x_all_solutions
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            if [ x"${b}" = x"lc" -o x"${b}" = x"lc-mc" ]; then continue; fi;
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -a -b ${b} -f ac3x;
        done
    done
}


function ac8_one_solution
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -b ${b} -f ac8;
        done
    done
}


function ac8_all_solutions
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            if [ x"${b}" = x"lc" -o x"${b}" = x"lc-mc" ]; then continue; fi;
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -a -b ${b} -f ac8;
        done
    done
}


function ac2000_one_solution
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -b ${b} -f ac2000;
        done
    done
}


function ac2000_all_solutions
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            if [ x"${b}" = x"lc" -o x"${b}" = x"lc-mc" ]; then continue; fi;
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -a -b ${b} -f ac2000;
        done
    done
}


function ac2001_one_solution
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -b ${b} -f ac2001;
        done
    done
}


function ac2001_all_solutions
{
    for n in ${QUEENS}; do
        for b in ${BRANCHINGS}; do
            if [ x"${b}" = x"lc" -o x"${b}" = x"lc-mc" ]; then continue; fi;
            ${SRCDIR}/queens_test_heuristics.sh -v ${n} -a -b ${b} -f ac2001;
        done
    done
}


SRCDIR=`dirname $0`;

if [ $# -eq 0 ]; then
    # No arguments given, try to run all short tests.
    fns=`cat $0 | grep function | grep short | grep -v grep | cut -d' ' -f2`;
else
    fns="$@";
fi

for fn in ${fns}; do
    echo "${fn} n-Queens tests:";
    fn=`echo ${fn} | sed 's/-mc/mc/g' | sed 's/-way/way/g'`;
    EXTRA_ARGUMENTS="" ${fn};
    EXTRA_ARGUMENTS="--predictable" ${fn};
    EXTRA_ARGUMENTS="--compact" ${fn};
    EXTRA_ARGUMENTS="--greedy" ${fn};
    EXTRA_ARGUMENTS="--deactivate-loose-constraints" ${fn};
done
