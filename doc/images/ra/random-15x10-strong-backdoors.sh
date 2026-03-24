#! /bin/sh

ROOT=~/Experiments;

function compute
{
    local type="${1}";
    local experiment="${2}";

    echo -n "Creating randomly restricted variables data for ${type}/${experiment}...";

    mkdir -p "random/15x10/D0.9/${type}/${experiment}";
    gunzip -c "${ROOT}/random/15x10/D0.9/${type}/cache/${experiment}-k-way+ac3-15-10-0.9-[0.02-0.98].txt.gz" |
        grep estricting |
        cut -d: -f5- |
            sed 's/^.* to //g' |
            sed 's/ .*out of//g' |
            cut -d' ' -f1,2 |
	    tee "random/15x10/D0.9/${type}/${experiment}/variables-scattered.txt" |
            sort -g -k1,1 -k2,2 |
            csp_heatmap -c -l 15 >\
                "random/15x10/D0.9/${type}/${experiment}/variables-heatmap.txt";
    gzcat "${ROOT}/random/15x10/D0.9/${type}/cache/${experiment}-k-way+ac3-15-10-0.9-[0.02-0.98].txt.gz" |
        grep "Initial refutation's variables" |
        cut -d: -f5 |
	cut -d'(' -f2 |
	cut -d')' -f1 > "random/15x10/D0.9/${type}/${experiment}/nirv.txt";
    gzcat "${ROOT}/random/15x10/D0.9/${type}/cache/${experiment}-k-way+ac3-15-10-0.9-[0.02-0.98].txt.gz" |
        grep "Shortest refutation's variables" |
        cut -d: -f5 |
	cut -d'(' -f2 |
	cut -d')' -f1 > "random/15x10/D0.9/${type}/${experiment}/nsrv.txt";
    csp_merge\
	"random/15x10/D0.9/${type}/${experiment}/nsrv.txt"\
        "random/15x10/D0.9/${type}/${experiment}/nirv.txt" |
        sort -g -k1,1 -k2,2 | csp_heatmap -c -l 15 >\
            "random/15x10/D0.9/${type}/${experiment}/nsirv-heatmap.txt";
    echo -n " D0.9";

    mkdir -p "random/15x10/T0.31/${type}/${experiment}";
    gunzip -c "${ROOT}/random/15x10/T0.31/${type}/cache/${experiment}-k-way+ac3-15-10-[0.02-0.98]-0.31.txt.gz" |
        grep estricting |
        cut -d: -f5- |
            sed 's/^.* to //g' |
            sed 's/ .*out of//g' |
            cut -d' ' -f1,2 |
            tee "random/15x10/T0.31/${type}/${experiment}/variables-scattered.txt" |
            sort -g -k1,1 -k2,2 |
            csp_heatmap -c -l 15 >\
                "random/15x10/T0.31/${type}/${experiment}/variables-heatmap.txt";
    gzcat "${ROOT}/random/15x10/T0.31/${type}/cache/${experiment}-k-way+ac3-15-10-[0.02-0.98]-0.31.txt.gz" |
        grep "Initial refutation's variables" |
        cut -d: -f5 |
	cut -d'(' -f2 |
	cut -d')' -f1 > "random/15x10/T0.31/${type}/${experiment}/nirv.txt";
    gzcat "${ROOT}/random/15x10/T0.31/${type}/cache/${experiment}-k-way+ac3-15-10-[0.02-0.98]-0.31.txt.gz" |
        grep "Shortest refutation's variables" |
        cut -d: -f5 |
	cut -d'(' -f2 |
	cut -d')' -f1 > "random/15x10/T0.31/${type}/${experiment}/nsrv.txt";
    csp_merge\
	"random/15x10/T0.31/${type}/${experiment}/nsrv.txt"\
        "random/15x10/T0.31/${type}/${experiment}/nirv.txt" |
        sort -g -k1,1 -k2,2 | csp_heatmap -c -l 15 >\
            "random/15x10/T0.31/${type}/${experiment}/nsirv-heatmap.txt";
    echo -n " T0.31";

    echo;
}

for type in restricted randomly-restricted; do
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
gnuplot random-15x10-D0.9-restricted-variables-heatmap.gplt > random-15x10-D0.9-restricted-variables-heatmap.ps;
gnuplot random-15x10-T0.31-restricted-variables-heatmap.gplt > random-15x10-T0.31-restricted-variables-heatmap.ps;
gnuplot random-15x10-D0.9-randomly-restricted-variables-heatmap.gplt > random-15x10-D0.9-randomly-restricted-variables-heatmap.ps;
gnuplot random-15x10-T0.31-randomly-restricted-variables-heatmap.gplt > random-15x10-T0.31-randomly-restricted-variables-heatmap.ps;
gnuplot random-15x10-D0.9-participating-variables-heatmap.gplt > random-15x10-D0.9-participating-variables-heatmap.ps;
gnuplot random-15x10-T0.31-participating-variables-heatmap.gplt > random-15x10-T0.31-participating-variables-heatmap.ps;
echo -n " EPSI";
ps2epsi random-15x10-D0.9-restricted-variables-heatmap.ps;
ps2epsi random-15x10-T0.31-restricted-variables-heatmap.ps;
ps2epsi random-15x10-D0.9-randomly-restricted-variables-heatmap.ps;
ps2epsi random-15x10-T0.31-randomly-restricted-variables-heatmap.ps;
ps2epsi random-15x10-D0.9-participating-variables-heatmap.ps;
ps2epsi random-15x10-T0.31-participating-variables-heatmap.ps;
echo -n " PDF";
epstopdf random-15x10-D0.9-restricted-variables-heatmap.ps;
epstopdf random-15x10-T0.31-restricted-variables-heatmap.ps;
epstopdf random-15x10-D0.9-randomly-restricted-variables-heatmap.ps;
epstopdf random-15x10-T0.31-randomly-restricted-variables-heatmap.ps;
epstopdf random-15x10-D0.9-participating-variables-heatmap.ps;
epstopdf random-15x10-T0.31-participating-variables-heatmap.ps;
echo;
