#! /bin/sh

ROOT=~/Experiments;

function compute
{
    local type="${1}";
    local experiment="${2}";

    echo -n "Computing data for ${type}/${experiment}...";

    mkdir -p "queens/20/${type}/${experiment}";
    ls\
        "${ROOT}/queens/20/${type}/${experiment}/log.txt.bz2"\
        "${ROOT}/queens/20/${type}/${experiment}/timeout.txt.bz2"\
        2>/dev/null |
	xargs bzcat |
        grep "Initial refutation's variables" |
        cut -d: -f5 |
	cut -d'(' -f2 |
	cut -d')' -f1 > "queens/20/${type}/${experiment}/nirv.txt";
    ls\
        "${ROOT}/queens/20/${type}/${experiment}/log.txt.bz2"\
        "${ROOT}/queens/20/${type}/${experiment}/timeout.txt.bz2"\
       	2>/dev/null |
	xargs bzcat |
        grep "Shortest refutation's variables" |
        cut -d: -f5 |
	cut -d'(' -f2 |
	cut -d')' -f1 > "queens/20/${type}/${experiment}/nsrv.txt";
    csp_merge\
        "queens/20/${type}/${experiment}/nsrv.txt"\
        "queens/20/${type}/${experiment}/nirv.txt" |
        sort -g -k1,1 -k2,2 | csp_heatmap -c -l 20 >\
       	"queens/20/${type}/${experiment}/nsirv-heatmap.txt";
    rm -f "queens/20/${type}/${experiment}/nisrv-heatmap.txt";
	
    ls\
        "${ROOT}/queens/20/${type}/${experiment}/log.txt.bz2"\
        "${ROOT}/queens/20/${type}/${experiment}/timeout.txt.bz2"\
       	2>/dev/null |
	xargs bzcat |
	grep "estricting" |
        cut -d: -f5- |
            sed 's/^.* to //g' |
            sed 's/ .*out of//g' |
        cut -d' ' -f1,2 > "queens/20/${type}/${experiment}/variables-scattered.txt";
    sort -g -k1,1 -k2,2 "queens/20/${type}/${experiment}/variables-scattered.txt" |
        csp_heatmap -c -l 20 >\
            "queens/20/${type}/${experiment}/variables-heatmap.txt";

    echo " done";
}

for type in restricted randomly-restricted; do
    for experiment in\
	   random\
	   brelaz\
	   anti-brelaz\
	   anti-brelaz-ist\
	   max-degree\
	   min-degree\
	   min-degree-ist\
	   min-domain\
	   max-domain\
	   max-domain-ist\
	   min-domdeg\
	   max-domdeg\
	   max-domdeg-ist\
	   min-domwdeg\
	   max-domwdeg\
	   max-domwdeg-ist; do
	compute ${type} ${experiment};
    done;
done;

echo -n "Plotting...";
echo -n " PS";
gnuplot queens-20-restricted-variables-heatmap.gplt > queens-20-restricted-variables-heatmap.ps;
gnuplot queens-20-randomly-restricted-variables-heatmap.gplt > queens-20-randomly-restricted-variables-heatmap.ps;
gnuplot queens-20-participating-variables-heatmap.gplt > queens-20-participating-variables-heatmap.ps;
echo -n " EPSI";
ps2epsi queens-20-restricted-variables-heatmap.ps;
ps2epsi queens-20-randomly-restricted-variables-heatmap.ps;
ps2epsi queens-20-participating-variables-heatmap.ps;
echo -n " PDF";
epstopdf queens-20-restricted-variables-heatmap.ps;
epstopdf queens-20-randomly-restricted-variables-heatmap.ps;
epstopdf queens-20-participating-variables-heatmap.ps;
echo;
