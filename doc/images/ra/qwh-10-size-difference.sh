#! /bin/sh

ROOT=~/Experiments;

function compute
{
    local path="${1}";
    local valoh="${2}";
    local varoh="${3}";

    echo -n "Creating size difference data for ${path}/${valoh}/${varoh}...";

    mkdir -p "qwh/10/${path}/${valoh}/${varoh}";
    nas=`cat "${ROOT}/qwh/10/${path}/${valoh}/${varoh}/actual-size.txt" | wc -l`;
    nss=`cat "${ROOT}/qwh/10/${path}/${valoh}/${varoh}/shorter-size.txt" | wc -l`;
    if [ ${nas} -ne ${nss} ]; then
	echo "Invalid data!";
	exit 13;
    fi;
    rm -f "qwh/10/${path}/${valoh}/${varoh}/size-difference.txt";
    csp_merge\
        "${ROOT}/qwh/10/${path}/${valoh}/${varoh}/actual-size.txt"\
        "${ROOT}/qwh/10/${path}/${valoh}/${varoh}/shorter-size.txt" |
        (while read a s; do echo $((a-s)); done) |
	tee "qwh/10/${path}/${valoh}/${varoh}/size-difference.txt" |
        sort -g |
        csp_cdf > "qwh/10/${path}/${valoh}/${varoh}/size-difference-cdf.txt";
    echo " done";
}

for hybrid in 0 2 4 8; do
    for valoh in max-conflicts random min-conflicts; do
	for varoh in brelaz min-domain min-domddeg min-domwdeg; do
            compute modelling/restricted/hybrid=${hybrid} ${valoh} ${varoh};
        done;
    done;
done;

for valoh in max-conflicts random min-conflicts; do
    for varoh in brelaz min-domain min-domdeg min-domwdeg; do
        compute heavy-tails ${valoh} ${varoh};
    done;
done;

echo -n "Plotting...";
echo -n " PS";
gnuplot qwh-10-size-difference-cdf.gplt > qwh-10-size-difference-cdf.ps;
echo -n " EPSI";
ps2epsi qwh-10-size-difference-cdf.ps;
echo -n " PDF";
epstopdf qwh-10-size-difference-cdf.ps;
echo;
