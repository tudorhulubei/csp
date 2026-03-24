#! /bin/sh

zegrep 'Original proof' *-raw.txt.gz > original.txt;
cut -d: -f6- original.txt | cut -d/ -f2 > nodes.txt;
cut -d: -f6- original.txt | cut -d/ -f4 > depth.txt;
~/src/csp/optimized/examples/csp_merge depth.txt nodes.txt |
    sort -n -k 1,1 -k 2,2 |
    ~/src/csp/optimized/examples/csp_average -2 > dn.txt;
rm -f original.txt depth.txt nodes.txt;

