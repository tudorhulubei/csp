#! /bin/sh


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

# $Id: csp_ffa_experiment.sh,v 1.1 2005/12/02 10:13:15 tudor Exp $


function start_gplt
{
    gplt="${1}";
    > "${gplt}";
    echo "set grid" >> "${gplt}";
    echo "set size 1,1" >> "${gplt}";
    echo "set terminal postscript color" >> "${gplt}";
    echo "set title \"${experiment}\"" >> "${gplt}";
    echo "set xlabel \"Optimal Refutation Size (# of nodes)\"" >> "${gplt}";
}


function start_gplt_2d
{
    start_gplt "${1}";
    echo "set ylabel \"${2}\"" >> "${gplt}";
    echo "plot '${3}.txt' notitle with points" >> "${gplt}";
}


function start_gplt_3d
{
    start_gplt "${1}";
    echo "set ylabel \"Refutation Improvement Ratio\"" >> "${gplt}";
    echo "set zlabel \"Depth\"" >> "${gplt}";
    echo "splot\\" >> "${gplt}";
}


program=`basename "${0}"`;
directory=`pwd`;
experiment=`basename "${directory}"`;

scale_stem="scale";
nodes_stem="nodes";
ratio_stem="ratio";
depth_stem="depth";
nodes2d_stem="nodes-2d";
ratio2d_stem="ratio-2d";
depth2d_stem="depth-2d";
all3d_stem="all-3d";

rm -f "${nodes_stem}"*.txt;
rm -f "${ratio_stem}"*.txt;
rm -f "${depth_stem}"*.txt;
rm -f "${nodes2d_stem}"*.txt;
rm -f "${ratio2d_stem}"*.txt;
rm -f "${depth2d_stem}"*.txt;
rm -f "${all3d_stem}"*.txt;
rm -f tmp;
for file in data/*.txt.gz; do
    echo -n "Analyzing file ${file}... ";
    zgrep -e Original\|Newest "${file}" | tac |
    while read line; do
	nodes=`echo "${line}" | cut -d: -f6 | cut -d/ -f2`;
	depth=`echo "${line}" | cut -d: -f6 | cut -d/ -f4`;

	if [ ${nodes} -eq 0 ]; then
	    # This can only be a line containing "Original".
	    continue;
	fi

	echo "${nodes}" >> "${nodes_stem}".txt;
	echo "${depth}" >> "${depth_stem}".txt;
	echo "${nodes}" >> tmp;
	    
        echo "${line}" | grep Original >/dev/null;
        if [ $? -eq 0 ]; then
            optimal_nodes=`sort -n tmp | head -n 1`;
            cat tmp |\
                while read nodes; do
                    ratio=`echo ${nodes} / ${optimal_nodes} | bc -l`;
                    echo "${optimal_nodes}" >> "${scale_stem}".txt;
                    echo "${ratio}" >> "${ratio_stem}".txt;
                    echo "${optimal_nodes} ${nodes}" >> "${nodes2d_stem}".txt;
                    echo "${optimal_nodes} ${ratio}" >> "${ratio2d_stem}".txt;
                    echo "${optimal_nodes} ${depth}" >> "${depth2d_stem}".txt;
                    echo "${optimal_nodes} ${ratio} ${depth}" >> "${all3d_stem}".txt;
                done;
	    rm -f tmp;
        fi

#	if [ x"${optimal_line}" = x"" ]; then
#            optimal_line="${line}";
#            optimal_nodes=`echo "${optimal_line}" | cut -d: -f6 | cut -d/ -f2`;
#        else
#            nodes=`echo "${line}" | cut -d: -f6 | cut -d/ -f2`;
#            ratio=`echo ${nodes} / ${optimal_nodes} | bc -l`;
#            depth=`echo "${line}" | cut -d: -f6 | cut -d/ -f4`;
#            echo "${optimal_nodes}" >> "${scale_stem}".txt;
#            echo "${nodes}" >> "${nodes_stem}".txt;
#            echo "${ratio}" >> "${ratio_stem}".txt;
#            echo "${depth}" >> "${depth_stem}".txt;
#            echo "${optimal_nodes} ${nodes}" >> "${nodes2d_stem}".txt;
#            echo "${optimal_nodes} ${ratio}" >> "${ratio2d_stem}".txt;
#            echo "${optimal_nodes} ${depth}" >> "${depth2d_stem}".txt;
#            echo "${optimal_nodes} ${ratio} ${depth}" >> "${all3d_stem}".txt;
#        fi
#
#        echo "${line}" | grep Original >/dev/null;
#        if [ $? -eq 0 ]; then
#            optimal_line="";
#        fi
    done
    echo "done";
done

sort -n "${nodes2d_stem}".txt | uniq > tmp; mv tmp "${nodes2d_stem}".txt;
sort -n "${ratio2d_stem}".txt | uniq > tmp; mv tmp "${ratio2d_stem}".txt;
sort -n "${depth2d_stem}".txt | uniq > tmp; mv tmp "${depth2d_stem}".txt;

cat "${all3d_stem}".txt |
    while read line; do
        depth=`echo "${line}" | cut -d' ' -f3`;
        echo "${line}" >> "${all3d_stem}"-"${depth}".txt;
    done;
for file in "${all3d_stem}"-*.txt; do
    sort -n "${file}" | uniq > tmp; mv tmp "${file}";
done

start_gplt_2d "gplt-${depth2d_stem}".gplt "Depth" "${depth2d_stem}";
start_gplt_2d "gplt-${nodes2d_stem}".gplt "Refutation Size (# of nodes)" "${nodes2d_stem}";
start_gplt_2d "gplt-${ratio2d_stem}".gplt "Refutation Improvement Ratio" "${ratio2d_stem}";
start_gplt_3d "gplt-${all3d_stem}".gplt;

for file in "${all3d_stem}"-*.txt; do
    depth=`echo "${file}" | sed 's/^.*-//g' | sed 's/\.txt//g'`;
    echo "    '${file}' title 'depth ${depth}' with dots,\\" >> "gplt-${all3d_stem}".gplt;
done
echo "    0 notitle with dots" >> "gplt-${all3d_stem}".gplt;

gnuplot "gplt-${nodes2d_stem}".gplt > "${nodes2d_stem}".ps;
gnuplot "gplt-${depth2d_stem}".gplt > "${depth2d_stem}".ps;
gnuplot "gplt-${ratio2d_stem}".gplt > "${ratio2d_stem}".ps;
gnuplot "gplt-${all3d_stem}".gplt > "${all3d_stem}".ps;

rm -f tmp;
