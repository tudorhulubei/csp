#! /bin/sh

ROOT=~/Experiments;

function compute
{
    local type="${1}";
    local experiment="${2}";

    echo -n "Creating randomly restricted variables data for ${type}/${experiment}...";

    mkdir -p "spheres/${type}/${experiment}";
    ls\
        "${ROOT}/spheres/${type}/${experiment}/log.txt.bz2"\
        "${ROOT}/spheres/${type}/${experiment}/timeout.txt.bz2"\
        2>/dev/null |
        xargs bzcat |
        grep "Initial refutation's variables" |
        cut -d: -f5 |
	cut -d'(' -f2 |
	cut -d')' -f1 > "spheres/${type}/${experiment}/nirv.txt";
    ls\
        "${ROOT}/spheres/${type}/${experiment}/log.txt.bz2"\
        "${ROOT}/spheres/${type}/${experiment}/timeout.txt.bz2"\
        2>/dev/null |
        xargs bzcat |
        grep "Shortest refutation's variables" |
        cut -d: -f5 |
	cut -d'(' -f2 |
	cut -d')' -f1 > "spheres/${type}/${experiment}/nsrv.txt";
    csp_merge "spheres/${type}/${experiment}/nsrv.txt" "spheres/${type}/${experiment}/nirv.txt" |
        sort -g -k1,1 -k2,2 | csp_heatmap -c -l 207 > "spheres/${type}/${experiment}/nsirv-heatmap.txt";
    rm -f "spheres/${type}/${experiment}/nisrv-heatmap.txt";
	
    ls\
        "${ROOT}/spheres/${type}/${experiment}/log.txt.bz2"\
        "${ROOT}/spheres/${type}/${experiment}/timeout.txt.bz2"\
        2>/dev/null |
        xargs bzcat |
	grep "estricting" |
        cut -d: -f5- |
            sed 's/^.* to //g' |
            sed 's/ .*out of//g' |
        cut -d' ' -f1,2 > "spheres/${type}/${experiment}/variables-scattered.txt";
    sort -g -k1,1 -k2,2 "spheres/${type}/${experiment}/variables-scattered.txt" |
        csp_heatmap -c -l 207 >\
            "spheres/${type}/${experiment}/variables-heatmap.txt";

    echo " done";
}

for type in restricted; do
    for experiment in brelaz max-degree min-domdeg min-domwdeg; do
	compute ${type} ${experiment};
    done;
done;

echo -n "Plotting...";
echo -n " PS";
gnuplot spheres-restricted-variables-heatmap.gplt > spheres-restricted-variables-heatmap.ps;
gnuplot spheres-participating-variables-heatmap.gplt > spheres-participating-variables-heatmap.ps;
echo -n " EPSI";
ps2epsi spheres-restricted-variables-heatmap.ps;
ps2epsi spheres-participating-variables-heatmap.ps;
echo -n " PDF";
epstopdf spheres-restricted-variables-heatmap.ps;
epstopdf spheres-participating-variables-heatmap.ps;
echo;
