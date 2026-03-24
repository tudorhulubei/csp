#! /bin/bash

# Total CPUs Detection Script.

# Copyright (C) 2002 Tudor Hulubei <tudor@hulubei.net>.
#
# This program is free software; you can redistribute it and/or modify
# it under the terms of the GNU Lesser General Public License as
# published by the Free Software Foundation; either version 2, or (at
# your option) any later version.
# 
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
# 
# You should have received a copy of the GNU Lesser General Public
# License along with this program; if not, write to the Free Software
# Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.

# $Id: CPUs.sh,v 1.6 2006/08/15 12:55:14 tudor Exp $

# This script can detect the number of processors on Linux & Solaris
# systems.  For all other systems it returns 1.


function mosix_nodes
{
    nodes=0;
    for node in /proc/mosix/nodes/*; do
	status=`cat $node/status 2>/dev/null`;
	if [ x"$status" = x"3" ]; then
	    nodes=`expr $nodes + 1`;
	fi;
    done;
    echo $nodes;
}


function mosix_cpus
{
    cpus=0;
    for node in /proc/mosix/nodes/*; do
	status=`cat $node/status 2>/dev/null`;
	if [ x"$status" = x"3" ]; then
	  lcpus=`cat $node/cpus`;
	  cpus=`expr $cpus + $lcpus`;
	fi;
    done;
    echo $cpus;
}


function local_cpus_linux
{
    cat /proc/cpuinfo |\
	egrep processor\	*:\|cpu\	*: |\
	wc -l | sed 's/ //g';
}


function local_cpus_solaris
{
    CPUS=`psrinfo | grep on-line | wc -l | sed 's/ //g'`;
    if [ $CPUS -ge 1 ] 2>/dev/null; then
	echo $CPUS;
    else
	echo 1;
    fi;
}


function main
{
    if [ $CPUS ]; then
	if [ $CPUS -ge 1 ] 2>/dev/null; then
	    echo "Total CPUs: $CPUS" 1>&2;
	    echo $CPUS;
	    return;
	else
	    echo "Total CPUs: 1" 1>&2;
	    echo 1;
	    exit 0;
	fi;
    fi;

    OS=`uname -s`;
    echo "Operating System: $OS" 1>&2;

    if [ x"$OS" = x"SunOS" ]; then
	    CPUS=`local_cpus_solaris`;
	    echo "Total CPUs: $CPUS" 1>&2;
	    echo $CPUS;
	    return;
    fi;

    # We only support Intel-based MacBooks for now.
    if [ x"$OS" = x"Darwin" ]; then
	echo "Total CPUs: 2" 1>&2;
	echo 2;
	exit 0;
    fi;

    if [ x"$OS" != x"Linux" ]; then
	echo "Total CPUs: 1" 1>&2;
	echo 1;
	exit 0;
    fi;

    MOSIX_NODES=`mosix_nodes`;

    if [ x"$MOSIX_NODES" != x"0" ]; then
	echo "MOSIX cluster: $MOSIX_NODES node(s)" 1>&2;
	if [ -x /usr/bin/mmake ]; then
	    # Calculate the total number of CPUs in the MOSIX cluster.
	    MOSIX_CPUS=`mosix_cpus`;
	    CPUS=$MOSIX_CPUS;
	else
	    echo "MOSIX: warning: mmake not installed; " 1>&2;
	    echo "MOSIX: warning: process migration will be inefficient" 1>&2;
	    echo "MOSIX: warning: disable MOSIX or install \`mexec/mmake'" 1>&2;
	    LOCAL_CPUS=`local_cpus_linux`;
	    CPUS=$LOCAL_CPUS;
	fi;
    else
	# Check SMP.
	echo "MOSIX cluster: no" 1>&2;
	LOCAL_CPUS=`local_cpus_linux`;
	CPUS=$LOCAL_CPUS;
    fi;

    echo "Total CPUs: $CPUS" 1>&2;

    echo $CPUS;
}


main;
exit 0;
