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

# $Id: csp_cluster_experiment.sh,v 1.12 2006/09/28 23:28:44 tudor Exp $

unset DISPLAY;

program=`basename ${0}`;
user="tudor";
cwd=`pwd`;
directory="~/src/csp/examples/ffa/`basename ${cwd}`";
hosts="localhost"
cpus="0 1";
host_prefix="cuc";
host_suffix="";
host_begin="100";
host_end="149";
host_increment="1";


function compute_hosts
{
    hosts="";
    hi=${host_begin};
    while [ ${hi} -le ${host_end} ]; do
        hosts="${hosts} ${host_prefix}${hi}${host_suffix}";
        hi=`expr ${hi} + ${host_increment}`;
    done
}


function start_experiment
{
    for host in ${hosts}; do
        for cpu in ${cpus}; do
            echo "${program}: Copying experiment configuration files to ${host}/cpu${cpu}...";
            ssh -l "${user}" "${host}" mkdir -p "${directory}/${host}/${cpu}";
            if [ $? -ne 0 ]; then continue; fi
            scp *.conf "${user}@${host}:${directory}/${host}/${cpu}" >/dev/null;
            if [ $? -ne 0 ]; then continue; fi
            echo "${program}: Starting experiment on ${host}/cpu${cpu}...";
            ssh -x -l "${user}" "${host}" "cd ${directory}/${host}/${cpu} && ~/src/csp/examples/csp_experiment2d.sh >cluster-log.txt 2>&1"&
            if [ $? -ne 0 ]; then continue; fi
        done
    done
}


function stop_experiment
{
    for host in ${hosts}; do
        echo "${program}: Stopping experiments on ${host}...";
        ssh -x -l "${user}" "${host}" "killall lt-csp_random csp_random lt-csp_rlfap csp_rlfap lt-csp_quasi_group csp_quasi_group lt-csp_spheres csp_spheres csp_experiment.sh 2>/dev/null && killall -9 lt-csp_random csp_random lt-csp_rlfap csp_rlfap lt-csp_quasi_group csp_quasi_group lt-csp_spher csp_spheres csp_experiment.sh 2>/dev/null";
    done
}


function restart_experiment
{
    for host in ${hosts}; do
        for cpu in ${cpus}; do
            echo "${program}: Restarting experiment on ${host}/cpu${cpu}...";
            ssh -x -l "${user}" "${host}" "cd ${directory}/${host}/${cpu} && ~/src/csp/examples/csp_experiment2d.sh >cluster-log.txt 2>&1"&
            if [ $? -ne 0 ]; then exit 13; fi
        done
    done
}


function host_status
{
    for host in ${hosts}; do
        echo "${program}: Getting host status on ${host}...";
        ssh -x -l "${user}" "${host}" "w | head -n1 && COLUMNS=1000 ps -elf | grep ${user} | grep -v grep | grep -v 'ps -elf' | grep -v sshd | grep -v '\[bash\]'";
    done
}


function host_load
{
    for host in ${hosts}; do
        echo -n "${program}: Load for ${host}: ";
        ssh -x -l "${user}" "${host}" "w|head -n 1|sed 's/^.*average: //g'";
    done
}


function concatenate_experiments
{
    . "${host_prefix}${host_begin}/0/common-run.conf";

    for conf in "${host_prefix}${host_begin}/0/"*-run.conf; do
	conf=`basename ${conf}`;
	if [ x"${conf}" = x"common-run.conf" ]; then
	    continue;
	fi;
	local prefix=`echo ${conf} | sed 's/-run\.conf$//'`;
        local file="${prefix}.txt";
        d=`printf %08f ${DENSITY}`;
        tightness=${RANGE_BEGIN};
        echo "Experiment: ${prefix}";
        local le=`echo "${tightness} <= ${RANGE_END}" | bc`;
        while [ ${le} -eq 1 ]; do
            t=`printf %08f ${tightness}`;
    	    tmp="${t}.txt";
    	    rm -f "${tmp}";
            echo -n "${t}: ";
            for host in ${hosts}; do
                for cpu in ${cpus}; do
                     zcat "${host}/${cpu}/cache/${prefix}"*instances/"instance-${d}-${t}-"*".txt.gz" >> "${tmp}";
                done
            done
    	    grep "No solutions" "${tmp}" | wc -l;
    	    cat "${tmp}" >> "${file}";
    	    rm -f "${tmp}";
            tightness=`echo "${tightness} + ${GRANULARITY}" | bc -l`;
            le=`echo "${tightness} <= ${RANGE_END}" | bc`;
        done
    
        echo >> "${file}";
        echo "EXPERIMENT_COMPLETE" >> "${file}";
        gzip -9 "${file}";
    done;
}


compute_hosts;

if [ $# -eq 1 -a x"${1}" = x"-k" ]; then
    stop_experiment;
elif [ $# -eq 1 -a x"${1}" = x"-r" ]; then
    restart_experiment;
elif [ $# -eq 1 -a x"${1}" = x"-s" ]; then
    host_status;
elif [ $# -eq 1 -a x"${1}" = x"-l" ]; then
    host_load;
elif [ $# -eq 1 -a x"${1}" = x"-c" ]; then
    concatenate_experiments;
else
    start_experiment;
fi
