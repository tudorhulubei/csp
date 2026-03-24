#! /bin/sh

ROOT=~/Experiments;

# Compute the number of mistakes per depth.

function mpd
{
    local base="${1}";
    echo -n "Parsing log.txt.bz2...";
    bzcat "${ROOT}/${base}/log.txt.bz2" |
        grep "Solution heuristic mistakes per depth" |
        cut -d: -f6 |
        sed 's/^ //g' > tmp.txt;
    local max=`cat tmp.txt | sed 's/[^ ]//g' | sed 's/ /x/g' | sort | tail -n 1 | wc -c | sed 's/ //g'`;
    echo " done (maximum depth: ${max})";

    echo -n "Computing mistakes per depth...";
    rm -f depth-mistakes.txt;
    rm -f dms.txt;
    local depth=0;
    while [ ${depth} -lt ${max} ]; do
        field=`expr ${depth} + 1`;
        sum=`cut -d' ' -f${field} tmp.txt | csp_sum -1`;
        echo "${depth} ${sum}" >> depth-mistakes.txt;
        cut -d' ' -f${field} tmp.txt |
            (while read n; do
	        if [ x"${n}" != x"" -a x"${n}" != x"0" ]; then
	            echo "${depth} ${n}" >> dms.txt;
	        fi;
             done);
        depth=${field};
    done;
    echo " done";

    echo -n "Sorting data...";
    sort -g -k1,1 -k2,2 dms.txt > depth-mistakes-scattered.txt;
    rm -f tmp.txt dms.txt;
    echo " done";

    echo -n "Computing mistakes per depth heatmaps...";
    local mistakes=`cat "${ROOT}/${base}/mistakes.txt" | csp_sum -1`;
    cat depth-mistakes-scattered.txt |
        csp_heatmap -c -f${mistakes} > depth-mistakes-heatmap.txt;
    echo " done";

    cat "depth-mistakes-scattered.txt" |
	csp_average -2 |
	while read line; do echo "${line} 1"; done >\
     	depth-mistakes-average-1.txt;

   cat "depth-mistakes-scattered.txt" | 
        csp_median -2 |
        while read line; do echo "${line} 1"; done >\
        depth-mistakes-median-1.txt;

}


BASE="random/30x10/sparse/random";
mkdir -p "${BASE}";
for i in random min-domain max-degree min-domwdeg; do
    mkdir -p "${BASE}/${i}";
    cd "${BASE}/${i}";
    mpd "${BASE}/${i}";
    cd -;
done;

echo -n "Plotting...";
echo -n " PS";
gnuplot random-30x10-sparse-depth-mistakes-heatmaps.gplt > random-30x10-sparse-depth-mistakes-heatmaps.ps;
echo -n " EPSI";
ps2epsi random-30x10-sparse-depth-mistakes-heatmaps.ps;
echo -n " PDF";
epstopdf random-30x10-sparse-depth-mistakes-heatmaps.ps;
echo;
