#! /bin/sh

zegrep 'Newest|Proof im' *-raw.txt.gz | cut -d: -f5- | tac | uniq -w 10 | grep Newest | tac | cut -d: -f2 > tutu;
cut -d/ -f1 tutu | sort -n > size;
cut -d/ -f4 tutu | sort -n > depth;
~/src/csp/optimized/examples/csp_merge depth size | sort -n -k 1,1 -k 2,2 | ~/src/csp/optimized/examples/csp_average -2 > sd.txt;
rm -f tutu depth size;
