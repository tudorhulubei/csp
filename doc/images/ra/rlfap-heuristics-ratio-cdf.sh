#! /bin/sh

ROOT=~/Experiments;

function compute
{
    local type="${1}";
    local experiment="${2}";

    echo -n "Creating CDF data for ${type}/${experiment}...";

    mkdir -p "rlfap/refutation-analysis/${type}/${experiment}";
    csp_merge\
        "${ROOT}/rlfap/refutation-analysis/${type}/${experiment}/mp-actual-size.txt"\
	"${ROOT}/rlfap/refutation-analysis/${type}/${experiment}/mp-shorter-size.txt" |
        (n=0;
        while read a s; do
	    if [ ${a} -lt ${s} ]; then echo "Error at mistake ${n}!"; exit 13; fi;
	    if [ ${a} -eq 0 ]; then
		echo 1;
	    else
		echo "${a} / ${s}";
	    fi;
	    n=$((n+1));
	done) |
	bc -l |
	cut -d. -f1 |
        sort -g |
        csp_cdf > "rlfap/refutation-analysis/${type}/${experiment}/masnn-scattered-cdf.txt";
    echo -n " done";

    echo;
}

for type in unrestricted restricted randomly-restricted; do
    for experiment in random max-degree min-domain brelaz min-domdeg min-domwdeg; do
	compute ${type} ${experiment};
    done;
done;

echo -n "Plotting...";
echo -n " PS";
gnuplot rlfap-heuristics-ratio-cdf.gplt > rlfap-heuristics-ratio-cdf.ps;
echo -n " EPSI";
ps2epsi rlfap-heuristics-ratio-cdf.ps;
echo " PDF";
epstopdf rlfap-heuristics-ratio-cdf.ps;
echo;
