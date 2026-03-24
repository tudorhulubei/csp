#! /bin/sh

. experiment.conf;
EXE_PATH=~/src/csp/optimized/examples;
rm -f log.txt;
n=0;
while [ $n -lt 1000 ]; do
    ${EXE_PATH}/csp_random -v 50 -S 10 -D 0.1 -T .47 -b k-way -f fp\
        --nodes --last-path-selections --heuristic-mistakes -s\
        ${HEURISTICS} -h random-variable -h random-value >tmp.txt 2>&1;
    grep "Total nodes:" tmp.txt;
    cat tmp.txt >> log.txt;
    n=`expr $n + 1`;
done;
rm -f tmp.txt;
