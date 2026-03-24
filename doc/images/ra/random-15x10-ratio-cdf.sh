#! /bin/sh

ROOT=~/Experiments;

function compute
{
    local type="${1}";
    local experiment="${2}";

    echo -n "Creating CDF data for ${type}/${experiment}...";

    mkdir -p "random/15x10/D0.9/${type}/${experiment}";
    cat "${ROOT}/random/15x10/D0.9/${type}/cache/${experiment}-k-way+ac3-15-10-0.9-[0.02-0.98].masnn-scattered.txt" |
        (n=0;
        while read a s; do
	    # This is not always true for -ist heuristics, so I've disabled it.
	    #if [ ${a} -lt ${s} ]; then echo "Error at mistake ${n}!"; exit 13; fi;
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
        csp_cdf > "random/15x10/D0.9/${type}/${experiment}/masnn-ratio-ccdf.txt";
    echo -n " D0.9";

    mkdir -p "random/15x10/T0.31/${type}/${experiment}";
    cat "${ROOT}/random/15x10/T0.31/${type}/cache/${experiment}-k-way+ac3-15-10-[0.02-0.98]-0.31.masnn-scattered.txt" |
        (n=0;
	while read a s; do
	    # This is not always true for -ist heuristics, so I've disabled it.
	    #if [ ${a} -lt ${s} ]; then echo "Error at mistake ${n}!"; exit 13; fi;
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
        csp_cdf > "random/15x10/T0.31/${type}/${experiment}/masnn-ratio-ccdf.txt";
    echo -n " T0.31";

    echo;
}

for type in unrestricted restricted randomly-restricted; do
    for experiment in\
        random\
        max-degree\
	min-degree\
	min-degree-ist\
	min-domain\
	max-domain\
	max-domain-ist\
	brelaz\
	anti-brelaz\
	anti-brelaz-ist\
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
gnuplot random-15x10-D0.9-heuristics-ratio-cdf.gplt > random-15x10-D0.9-heuristics-ratio-cdf.ps;
gnuplot random-15x10-D0.9-anti-heuristics-ratio-cdf.gplt > random-15x10-D0.9-anti-heuristics-ratio-cdf.ps;
gnuplot random-15x10-D0.9-anti-heuristics-ist-ratio-cdf.gplt > random-15x10-D0.9-anti-heuristics-ist-ratio-cdf.ps;
echo -n " EPSI";
ps2epsi random-15x10-D0.9-heuristics-ratio-cdf.ps;
ps2epsi random-15x10-D0.9-anti-heuristics-ratio-cdf.ps;
ps2epsi random-15x10-D0.9-anti-heuristics-ist-ratio-cdf.ps;
echo -n " PDF";
epstopdf random-15x10-D0.9-heuristics-ratio-cdf.ps;
epstopdf random-15x10-D0.9-anti-heuristics-ratio-cdf.ps;
epstopdf random-15x10-D0.9-anti-heuristics-ist-ratio-cdf.ps;
echo;
