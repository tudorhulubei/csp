#! /bin/sh

ROOT=~/Experiments;

function compute
{
    local type="${1}";
    local experiment="${2}";

    echo -n "Creating mistake scattered node data for ${type}/${experiment}...";

    mkdir -p "rlfap/refutation-analysis/${type}/${experiment}";
    csp_merge\
        "${ROOT}/rlfap/refutation-analysis/${type}/${experiment}/mp-shorter-size.txt"\
        "${ROOT}/rlfap/refutation-analysis/${type}/${experiment}/mp-actual-size.txt" >\
        "rlfap/refutation-analysis/${type}/${experiment}/msann-scattered.txt";
    echo " done";
}

for type in unrestricted restricted randomly-restricted; do
    for experiment in random max-degree min-domain brelaz min-domdeg min-domwdeg; do
	compute ${type} ${experiment};
    done;
done;

echo -n "Plotting...";
echo -n " PS";
gnuplot rlfap-min-domwdeg-msann.gplt > rlfap-min-domwdeg-msann.ps;
gnuplot rlfap-random-msann.gplt > rlfap-random-msann.ps;
echo -n " EPSI";
ps2epsi rlfap-min-domwdeg-msann.ps;
ps2epsi rlfap-random-msann.ps;
echo -n " PDF";
epstopdf rlfap-min-domwdeg-msann.ps;
epstopdf rlfap-random-msann.ps;
echo;
