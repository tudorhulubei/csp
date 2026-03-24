#! /bin/sh

ROOT=~/Experiments;

function compute
{
    local type="${1}";
    local experiment="${2}";

    echo -n "Creating randomly restricted variables data for ${type}/${experiment}...";

    mkdir -p "rlfap/refutation-analysis/${type}/${experiment}";

    ls\
        "${ROOT}/rlfap/refutation-analysis/${type}/${experiment}/log.txt.bz2"\
        "${ROOT}/rlfap/refutation-analysis/${type}/${experiment}/timeout.txt.bz2"\
        2>/dev/null |
        xargs bzcat |
	grep "Initial refutation's variables" |
        cut -d: -f5 |
	cut -d'(' -f2 |
	cut -d')' -f1 >\
       	    "rlfap/refutation-analysis/${type}/${experiment}/nirv.txt";
    ls\
        "${ROOT}/rlfap/refutation-analysis/${type}/${experiment}/log.txt.bz2"\
        "${ROOT}/rlfap/refutation-analysis/${type}/${experiment}/timeout.txt.bz2"\
        2>/dev/null |
        xargs bzcat |
	grep "Shortest refutation's variables" |
        cut -d: -f5 |
	cut -d'(' -f2 |
	cut -d')' -f1 >\
            "rlfap/refutation-analysis/${type}/${experiment}/nsrv.txt";
    csp_merge\
        "rlfap/refutation-analysis/${type}/${experiment}/nsrv.txt"\
       	"rlfap/refutation-analysis/${type}/${experiment}/nirv.txt" |
        sort -g -k1,1 -k2,2 |
       	csp_heatmap -c -l 22 >\
       	    "rlfap/refutation-analysis/${type}/${experiment}/nsirv-heatmap.txt";

    ls\
        "${ROOT}/rlfap/refutation-analysis/${type}/${experiment}/log.txt.bz2"\
        "${ROOT}/rlfap/refutation-analysis/${type}/${experiment}/timeout.txt.bz2"\
        2>/dev/null |
        xargs bzcat |
	grep "estricting" |
        cut -d: -f5- |
            sed 's/^.* to //g' |
            sed 's/ .*out of//g' |
            cut -d' ' -f1,2 |
	    tee "rlfap/refutation-analysis/${type}/${experiment}/variables-scattered.txt" |
            sort -g -k1,1 -k2,2 |
            csp_heatmap -c -l 22 >\
                "rlfap/refutation-analysis/${type}/${experiment}/variables-heatmap.txt";

    echo " done";
}

for type in restricted randomly-restricted; do
    for experiment in random max-degree min-domain brelaz min-domdeg min-domwdeg; do
	compute ${type} ${experiment};
    done;
done;

echo -n "Plotting...";
echo -n " PS";
gnuplot rlfap-restricted-variables-heatmap.gplt > rlfap-restricted-variables-heatmap.ps;
gnuplot rlfap-randomly-restricted-variables-heatmap.gplt > rlfap-randomly-restricted-variables-heatmap.ps;
gnuplot rlfap-participating-variables-heatmap.gplt > rlfap-participating-variables-heatmap.ps;
echo -n " EPSI";
ps2epsi rlfap-restricted-variables-heatmap.ps;
ps2epsi rlfap-randomly-restricted-variables-heatmap.ps;
ps2epsi rlfap-participating-variables-heatmap.ps;
echo -n " PDF";
epstopdf rlfap-restricted-variables-heatmap.ps;
epstopdf rlfap-randomly-restricted-variables-heatmap.ps;
epstopdf rlfap-participating-variables-heatmap.ps;
echo;
