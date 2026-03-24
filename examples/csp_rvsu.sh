#! /bin/sh

cat mp-restricted-vs-uninstantiated.txt | ~/src/csp/optimized/examples/csp_average -2 > mp-restricted-vs-uninstantiated-average.txt;
cat mp-restricted-vs-uninstantiated.txt | ~/src/csp/optimized/examples/csp_median -2 > mp-restricted-vs-uninstantiated-median.txt;
