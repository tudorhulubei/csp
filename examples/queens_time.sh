#! /bin/sh

rm -f ql.txt;
q=4;
while [ $q -lt 100 ]; do
    r=0;
    while [ $r -lt 10 ]; do
	SEED=`(date +%H%M%S%N && hostname)|md5sum|cut -d' ' -f1|cut -c 1-8|tr [:lower:] [:upper:]|(echo "ibase=16"; cat)|bc`;
	echo "$q ($r, $SEED)";
	./csp_queens -s${SEED} -v $q -b 2-way -f ac3 -h min-domain/degree-variable -h random-variable -h random-value --greedy --heuristic-mistakes --backtracks --nodes --leaves --last-path-selections -l --compact >> ql.txt 2>&1;
	r=`expr $r + 1`;
    done;
    q=`expr $q + 1`;
done
