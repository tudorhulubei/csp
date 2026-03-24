#! /bin/sh

ROOT=~/Experiments;

function compute
{
    local type="${1}";
    local experiment="${2}";

    echo -n "Creating mistake scattered node data for ${type}/${experiment}...";

    mkdir -p "spheres/${type}/${experiment}";
    csp_merge\
        "${ROOT}/spheres/${type}/${experiment}/mistakes-shorter.txt"\
        "${ROOT}/spheres/${type}/${experiment}/mistakes-actual.txt" |
        uniq | sort -g -k1,1 -k2,2 >\
        "spheres/${type}/${experiment}/msann-scattered.txt";
    echo -n " done";

    echo;
}

for type in unrestricted restricted; do
    for experiment in brelaz max-degree min-domdeg min-domwdeg; do
	compute ${type} ${experiment};
    done;
done;

echo -n "Plotting...";
echo -n " PS";
gnuplot spheres-msann.gplt > spheres-msann.ps;
echo -n " EPSI";
ps2epsi spheres-msann.ps;
echo -n " PDF";
epstopdf spheres-msann.ps;
echo;
