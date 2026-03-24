#! /bin/sh

ROOT=~/Experiments;

function msann
{
    local type="${1}";
    local experiment="${2}";

    echo -n "Creating mistake scattered node data for ${type}/${experiment}...";

    mkdir -p "queens/20/${type}/${experiment}";

    csp_merge\
        "${ROOT}/queens/20/${type}/${experiment}/mp-actual-size.txt"\
        "${ROOT}/queens/20/${type}/${experiment}/mp-shorter-size.txt" >\
        "queens/20/${type}/${experiment}/mp-msann-scattered.txt";
    echo " done";
}

for type in unrestricted restricted randomly-restricted; do
    for experiment in\
	random\
       	max-degree\
       	min-degree\
       	min-degree-ist\
       	min-domain\
       	max-domain\
       	max-domain-ist\
       	brelaz\
       	anti-brelaz\
       	anti-brelaz-ist\
       	min-domdeg\
       	max-domdeg\
       	max-domdeg-ist\
       	min-domwdeg\
       	max-domwdeg\
       	max-domwdeg-ist; do
	msann ${type} ${experiment};
    done;
done;

echo -n "Plotting...";
gnuplot queens-20-min-domwdeg-msann.gplt > queens-20-min-domwdeg-msann.ps;
gnuplot queens-20-random-msann.gplt > queens-20-random-msann.ps;
echo -n " PS";
ps2epsi queens-20-min-domwdeg-msann.ps;
ps2epsi queens-20-random-msann.ps;
echo -n " EPSI";
epstopdf queens-20-min-domwdeg-msann.ps;
epstopdf queens-20-random-msann.ps;
echo " PDF";
