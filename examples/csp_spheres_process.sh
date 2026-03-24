#! /bin/sh

bzcat log*.txt.bz2 |
    grep "refutation's nodes" |
    cut -d: -f5- > tmp.txt;

grep "Actual" tmp.txt |
    cut -d: -f2 |
    cut -d/ -f1 |
    sort -g |
    while read n; do echo $((n + 1)); done  > mistakes-actual.txt;
grep "Shortest" tmp.txt |
    cut -d: -f2 |
    cut -d/ -f1 |
    sort -g |
    while read n; do echo $((n + 1)); done > mistakes-shorter.txt;

cat mistakes-actual.txt |
    ~/src/csp/optimized/examples/csp_cdf > mistakes-actual-cdf.txt;
cat mistakes-shorter.txt |
    ~/src/csp/optimized/examples/csp_cdf > mistakes-shorter-cdf.txt;

bzgrep "Overall actual refutation nodes:" log*.txt.bz2 |
    cut -d: -f6 |
    sort -g > overall-actual.txt;
bzgrep "Overall shortest refutation nodes:" log*.txt.bz2 |
    cut -d: -f6 |
    sort -g > overall-shorter.txt;

cat overall-actual.txt |
    ~/src/csp/optimized/examples/csp_cdf > overall-actual-cdf.txt;
cat overall-shorter.txt |
    ~/src/csp/optimized/examples/csp_cdf > overall-shorter-cdf.txt;

# Create the GNU Plot file.

echo > result.gplt;
echo "set grid" >> result.gplt;
echo "set size 1,1" >> result.gplt;
echo "set terminal postscript color" >> result.gplt;
echo "set title \"\"" >> result.gplt;
echo "set xlabel 'Refutation Size'" >> result.gplt;
echo "set ylabel '1-CDF'" >> result.gplt;
echo "set logscale x" >> result.gplt;
echo "set logscale y" >> result.gplt;
echo "plot\\" >> result.gplt;
echo "    'mistakes-actual-cdf.txt'\\" >> result.gplt;
echo "        title 'mistakes (actual)'\\" >> result.gplt;
echo "        with lines,\\" >> result.gplt;
echo "    'mistakes-shorter-cdf.txt'\\" >> result.gplt;
echo "        title 'mistakes (shorter)'\\" >> result.gplt;
echo "        with lines,\\" >> result.gplt;
echo "    'overall-actual-cdf.txt'\\" >> result.gplt;
echo "        title 'overall (actual)'\\" >> result.gplt;
echo "        with lines,\\" >> result.gplt;
echo "    'overall-shorter-cdf.txt'\\" >> result.gplt;
echo "        title 'overall (shorter)'\\" >> result.gplt;
echo "        with lines" >> result.gplt;

gnuplot result.gplt > result.ps;
pstopdf result.ps;

rm -f tmp.txt;
