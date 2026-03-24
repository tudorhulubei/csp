#! /bin/sh

ROOT=~/Experiments;

function compute
{
    local type="${1}";
    local experiment="${2}";

    bzcat ${ROOT}/spheres/${type}/${experiment}/log.txt.bz2 |
        egrep "RNG|Mistake |Leftover " |
        cut -d: -f5- |
        cut -d, -f1 |
	(count=0;
	 read line;
	 while read line; do
	    echo $line | grep RNG >/dev/null;
	    if [ $? -eq 0 ]; then
	        echo $count;
		count=0;
	    else
	        count=$((count+1));
	    fi;
	    done;
	    echo $count) >\
        "spheres/${type}/${experiment}/mistakes.txt";
    cat "spheres/${type}/${experiment}/mistakes.txt" |
        sort -g |
	csp_cdf > "spheres/${type}/${experiment}/mistakes-ccdf.txt";
}


for type in unrestricted restricted; do
    for experiment in brelaz max-degree min-domdeg min-domwdeg; do
	compute ${type} ${experiment};
    done;
done;

echo -n "Plotting...";
echo -n " PS";
gnuplot spheres-mistakes.gplt > spheres-mistakes.ps;
echo -n " EPSI";
ps2epsi spheres-mistakes.ps;
echo -n " PDF";
epstopdf spheres-mistakes.ps;
echo;
