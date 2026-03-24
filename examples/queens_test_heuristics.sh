#! /bin/bash

### $Id: queens_test_heuristics.sh,v 1.13 2005/11/19 14:40:45 tudor Exp $

###
### Copyright (C) 1998-1999,2003 Tudor Hulubei <tudor@hulubei.net>.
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
### This script will invoke `queens_wrapper.sh' adding to the supplied
### parameters all the possible combinations of variable and value
### ordering heuristics.  The `queens_wrapper.sh' script should be
### available in the current directory.
###

SRCDIR=`dirname $0`;

# We do have code here to generate all the possible combinations of
# heuristics, but we can't really test all of them because they are
# roughly 2*n!, with n the number of heuristics, and that is just for
# one branching/filter combination. For now, we exclude the
# unsophisticated lexical and random heuristics, to keep the total
# number down.

${SRCDIR}/queens_wrapper.sh $@ &&
${SRCDIR}/queens_wrapper.sh $@ -h lexical-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h lexical-value &&
${SRCDIR}/queens_wrapper.sh $@ -h random-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h random-value &&
${SRCDIR}/queens_wrapper.sh $@ -h min-value-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h max-domain-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h max-degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain/degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h max-domain/degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h static-min-conflicts-value &&
${SRCDIR}/queens_wrapper.sh $@ -h dynamic-max-conflicts-value &&
${SRCDIR}/queens_wrapper.sh $@ -h max-solution-probability-value &&
${SRCDIR}/queens_wrapper.sh $@ -h min-solution-probability-value &&
${SRCDIR}/queens_wrapper.sh $@ -h static-max-solution-probability-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h static-min-solution-probability-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h dynamic-max-solution-probability-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h dynamic-min-solution-probability-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h max-branching-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-branching-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h max-branching-value &&
${SRCDIR}/queens_wrapper.sh $@ -h min-branching-value &&
${SRCDIR}/queens_wrapper.sh $@ -h max-min-domain-value &&
${SRCDIR}/queens_wrapper.sh $@ -h min-min-domain-value
if [ $? -ne 0 ]; then
    exit 13;
fi

uname -a | grep Cygwin >/dev/null 2>&1;
if [ $? -eq 0 ]; then
    if [ -x Release/csp_arrangements/csp_arrangements.exe ]; then
        ARRANGEMENTS_EXE="Release/csp_arrangements/csp_arrangements";
    elif [ -x Debug/csp_arrangements/csp_arrangements.exe ]; then
        ARRANGEMENTS_EXE="Debug/csp_arrangements/csp_arrangements";
    else
        echo "$0: csp_arrangements executable not found";
        exit 13;
    fi
else
    ARRANGEMENTS_EXE="./csp_arrangements";
fi

#${ARRANGEMENTS_EXE}\
#    -h min-value-variable\
#    -h min-domain-variable\
#    -h max-degree-variable\
#    -h min-domain/degree-variable\
#    -h static-min-conflicts-value |\
#    -h dynamic-min-conflicts-value |\
#    while read a; do\
#        ${SRCDIR}/queens_wrapper.sh $@ $a;\
#	if [ $? -ne 0 ]; then\
#	    exit 13;
#	fi\
#    done
#exit 0;

# The old code.  min-*-conflicts and the random and lexical ordering
# heuristics are only tried once.
${SRCDIR}/queens_wrapper.sh $@ &&

${SRCDIR}/queens_wrapper.sh $@ -h lex-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h lex-value &&
${SRCDIR}/queens_wrapper.sh $@ -h random-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h random-value &&
${SRCDIR}/queens_wrapper.sh $@ -h min-value-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h max-domain-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h max-degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain/degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h max-domain/degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h static-min-conflicts-value &&
${SRCDIR}/queens_wrapper.sh $@ -h static-max-conflicts-value &&
${SRCDIR}/queens_wrapper.sh $@ -h dynamic-min-conflicts-value &&
${SRCDIR}/queens_wrapper.sh $@ -h dynamic-max-conflicts-value &&
${SRCDIR}/queens_wrapper.sh $@ -h static-max-solution-probability-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h static-min-solution-probability-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h dynamic-max-solution-probability-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h dynamic-min-solution-probability-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h max-solution-probability-value &&
${SRCDIR}/queens_wrapper.sh $@ -h min-solution-probability-value &&

${SRCDIR}/queens_wrapper.sh $@ -h min-value-variable -hmin-domain-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain-variable -hmin-value-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-value-variable -hmax-degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h max-degree-variable -hmin-value-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-value-variable -hmin-domain/degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain/degree-variable -hmin-value-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain-variable -hmax-degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h max-degree-variable -hmin-domain-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain-variable -hmin-domain/degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain/degree-variable -hmin-domain-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h max-degree-variable -hmin-domain/degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain/degree-variable -hmax-degree-variable &&

${SRCDIR}/queens_wrapper.sh $@ -h min-domain-variable -hmax-degree-variable -hmin-domain/degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain-variable -hmin-domain/degree-variable -hmax-degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h max-degree-variable -hmin-domain-variable -hmin-domain/degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h max-degree-variable -hmin-domain/degree-variable -hmin-domain-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain/degree-variable -hmin-domain-variable -hmax-degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain/degree-variable -hmax-degree-variable -hmin-domain-variable &&

${SRCDIR}/queens_wrapper.sh $@ -h min-value-variable -hmax-degree-variable -hmin-domain/degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-value-variable -hmin-domain/degree-variable -hmax-degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h max-degree-variable -hmin-value-variable -hmin-domain/degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h max-degree-variable -hmin-domain/degree-variable -hmin-value-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain/degree-variable -hmin-value-variable -hmax-degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain/degree-variable -hmax-degree-variable -hmin-value-variable &&

${SRCDIR}/queens_wrapper.sh $@ -h min-value-variable -hmin-domain-variable -hmin-domain/degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-value-variable -hmin-domain/degree-variable -hmin-domain-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain-variable -hmin-value-variable -hmin-domain/degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain-variable -hmin-domain/degree-variable -hmin-value-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain/degree-variable -hmin-value-variable -hmin-domain-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain/degree-variable -hmin-domain-variable -hmin-value-variable &&

${SRCDIR}/queens_wrapper.sh $@ -h min-value-variable -hmin-domain-variable -hmax-degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-value-variable -hmax-degree-variable -hmin-domain-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain-variable -hmin-value-variable -hmax-degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain-variable -hmax-degree-variable -hmin-value-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h max-degree-variable -hmin-value-variable -hmin-domain-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h max-degree-variable -hmin-domain-variable -hmin-value-variable &&

${SRCDIR}/queens_wrapper.sh $@ -h min-value-variable -hmin-domain-variable -hmax-degree-variable -hmin-domain/degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-value-variable -hmin-domain-variable -hmin-domain/degree-variable -hmax-degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-value-variable -hmax-degree-variable -hmin-domain-variable -hmin-domain/degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-value-variable -hmax-degree-variable -hmin-domain/degree-variable -hmin-domain-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-value-variable -hmin-domain/degree-variable -hmin-domain-variable -hmax-degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-value-variable -hmin-domain/degree-variable -hmax-degree-variable -hmin-domain-variable && 

${SRCDIR}/queens_wrapper.sh $@ -h min-domain-variable -hmin-value-variable -hmax-degree-variable -hmin-domain/degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain-variable -hmin-value-variable -hmin-domain/degree-variable -hmax-degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain-variable -hmax-degree-variable -hmin-value-variable -hmin-domain/degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain-variable -hmax-degree-variable -hmin-domain/degree-variable -hmin-value-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain-variable -hmin-domain/degree-variable -hmin-value-variable -hmax-degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain-variable -hmin-domain/degree-variable -hmax-degree-variable -hmin-value-variable &&

${SRCDIR}/queens_wrapper.sh $@ -h max-degree-variable -hmin-value-variable -hmin-domain-variable -hmin-domain/degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h max-degree-variable -hmin-value-variable -hmin-domain/degree-variable -hmin-domain-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h max-degree-variable -hmin-domain-variable -hmin-value-variable -hmin-domain/degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h max-degree-variable -hmin-domain-variable -hmin-domain/degree-variable -hmin-value-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h max-degree-variable -hmin-domain/degree-variable -hmin-value-variable -hmin-domain-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h max-degree-variable -hmin-domain/degree-variable -hmin-domain-variable -hmin-value-variable &&

${SRCDIR}/queens_wrapper.sh $@ -h min-domain/degree-variable -hmin-value-variable -hmin-domain-variable -hmax-degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain/degree-variable -hmin-value-variable -hmax-degree-variable -hmin-domain-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain/degree-variable -hmin-domain-variable -hmin-value-variable -hmax-degree-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain/degree-variable -hmin-domain-variable -hmax-degree-variable -hmin-value-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain/degree-variable -hmax-degree-variable -hmin-value-variable -hmin-domain-variable &&
${SRCDIR}/queens_wrapper.sh $@ -h min-domain/degree-variable -hmax-degree-variable -hmin-domain-variable -hmin-value-variable
