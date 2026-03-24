#! /bin/sh

ROOT=~/Experiments;


function compute
{
    local type="${1}";
    local experiment="${2}";

    bzcat ${ROOT}/spheres/${type}/${experiment}/log.txt.bz2 |
        grep -e "occurrence_depth=\|Initial refutation's nodes/height:" |
        cut -d: -f5- |
	cut -d, -f2 |
	cut -d'(' -f1 |
	sed "s/ Initial refutation's nodes\/height: /SZ=/g" |
	sed "s/ occurrence_depth/OD/g" |
	cut -d/ -f1 |
        gzip -9 >\
            "spheres/${type}/${experiment}/mistakes-with-depth.txt.gz";
    gunzip -c "spheres/${type}/${experiment}/mistakes-with-depth.txt.gz" |
        grep "OD" | cut -d= -f2 >\
            "spheres/${type}/${experiment}/mp-depth.txt";
    gunzip -c "spheres/${type}/${experiment}/mistakes-with-depth.txt.gz" |
        grep "SZ" | cut -d= -f2 >\
	    "spheres/${type}/${experiment}/mp-actual-size.txt";

    csp_merge\
	"spheres/${type}/${experiment}/mp-depth.txt"\
	"spheres/${type}/${experiment}/mp-actual-size.txt" |
        sort -g -k1,1 -k2,2 |
	gzip -9 >\
	    "spheres/${type}/${experiment}/mp-depth-actual-size-scattered.txt.gz";

    total=`gunzip -c spheres/${type}/${experiment}/mp-depth-actual-size-scattered.txt.gz | wc -l`;
    gunzip -c "spheres/${type}/${experiment}/mp-depth-actual-size-scattered.txt.gz" |
        csp_heatmap -c -f ${total} >\
	    "spheres/${type}/${experiment}/mp-depth-actual-size-count-heatmap.txt";
    effort=`cat "spheres/${type}/${experiment}/mp-actual-size.txt" | csp_sum -1`;
    gunzip -c "spheres/${type}/${experiment}/mp-depth-actual-size-scattered.txt.gz" |
        csp_heatmap -e -f ${effort} >\
    	    "spheres/${type}/${experiment}/mp-depth-actual-size-effort-heatmap.txt";
}


for type in unrestricted; do
    for experiment in brelaz max-degree min-domdeg min-domwdeg; do
	compute ${type} ${experiment};
    done;
done;

echo -n "Plotting...";
echo -n " PS";
gnuplot spheres-depth-actual-size-effort-heatmap.gplt > spheres-depth-actual-size-effort-heatmap.ps;
gnuplot spheres-depth-actual-size-count-heatmap.gplt > spheres-depth-actual-size-count-heatmap.ps;
echo -n " EPSI";
ps2epsi spheres-depth-actual-size-effort-heatmap.ps;
ps2epsi spheres-depth-actual-size-count-heatmap.ps;
echo -n " PDF";
epstopdf spheres-depth-actual-size-count-heatmap.ps;
epstopdf spheres-depth-actual-size-effort-heatmap.ps;
echo;
