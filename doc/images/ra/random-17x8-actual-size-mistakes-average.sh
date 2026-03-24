#! /bin/sh


ROOT=~/Experiments;

mkdir -p "random/17x8/heatmaps/random/0.840000-0.093750";
csp_merge \
    "${ROOT}/random/17x8/heatmaps/random/0.840000-0.093750/actual-size.txt"\
    "${ROOT}/random/17x8/heatmaps/random/0.840000-0.093750/mistakes.txt" |
    sort -g -k1,1 -k2,2 |
    csp_average -2 >\
    "random/17x8/heatmaps/random/0.840000-0.093750/actual-size-mistakes-average.txt";

mkdir -p "random/17x8/heatmaps/random/0.840000-0.250000";
csp_merge \
    "${ROOT}/random/17x8/heatmaps/random/0.840000-0.250000/actual-size.txt"\
    "${ROOT}/random/17x8/heatmaps/random/0.840000-0.250000/mistakes.txt" |
    sort -g -k1,1 -k2,2 |
    csp_average -2 >\
    "random/17x8/heatmaps/random/0.840000-0.250000/actual-size-mistakes-average.txt";

mkdir -p "random/17x8/heatmaps/min-domwdeg/0.840000-0.093750";
csp_merge \
    "${ROOT}/random/17x8/heatmaps/min-domwdeg/0.840000-0.093750/actual-size.txt"\
    "${ROOT}/random/17x8/heatmaps/min-domwdeg/0.840000-0.093750/mistakes.txt" |
    sort -g -k1,1 -k2,2 |
    csp_average -2 >\
    "random/17x8/heatmaps/min-domwdeg/0.840000-0.093750/actual-size-mistakes-average.txt";

mkdir -p "random/17x8/heatmaps/min-domwdeg/0.840000-0.250000";
csp_merge \
    "${ROOT}/random/17x8/heatmaps/min-domwdeg/0.840000-0.250000/actual-size.txt"\
    "${ROOT}/random/17x8/heatmaps/min-domwdeg/0.840000-0.250000/mistakes.txt" |
    sort -g -k1,1 -k2,2 | 
    csp_average -2 >\
    "random/17x8/heatmaps/min-domwdeg/0.840000-0.250000/actual-size-mistakes-average.txt";
					
echo -n "Plotting...";
echo -n " PS";
gnuplot random-17x8-actual-size-mistakes-average.gplt > random-17x8-actual-size-mistakes-average.ps;
echo -n " EPSI";
ps2epsi random-17x8-actual-size-mistakes-average.ps;
echo -n " PDF";
epstopdf random-17x8-actual-size-mistakes-average.ps;
echo;
