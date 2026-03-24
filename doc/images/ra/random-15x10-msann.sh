#! /bin/sh

ROOT=~/Experiments;

function compute
{
    local type="${1}";
    local experiment="${2}";

    echo -n "Creating mistake scattered node data for ${type}/${experiment}...";

    mkdir -p "random/15x10/D0.9/${type}/${experiment}";
    cat "${ROOT}/random/15x10/D0.9/${type}/cache/${experiment}-k-way+ac3-15-10-0.9-[0.02-0.98].masnn-scattered.txt" |
        sed 's/\([^ ]*\) \(.*\)/\2 \1/g' > "random/15x10/D0.9/${type}/${experiment}/msann-scattered.txt";
    echo -n " D0.9";

    mkdir -p "random/15x10/T0.31/${type}/${experiment}";
    cat "${ROOT}/random/15x10/T0.31/${type}/cache/${experiment}-k-way+ac3-15-10-[0.02-0.98]-0.31.masnn-scattered.txt" |
	sed 's/\([^ ]*\) \(.*\)/\2 \1/g' > "random/15x10/T0.31/${type}/${experiment}/msann-scattered.txt";
    echo -n " T0.31";

    echo;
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
	compute ${type} ${experiment};
    done;
done;

echo -n "Plotting...";
gnuplot random-15x10-random-msann.gplt > random-15x10-random-msann.ps;
gnuplot random-15x10-min-domwdeg-msann.gplt > random-15x10-min-domwdeg-msann.ps;
echo -n " PS";
ps2epsi random-15x10-random-msann.ps;
ps2epsi random-15x10-min-domwdeg-msann.ps;
echo -n " EPSI";
epstopdf random-15x10-random-msann.ps;
epstopdf random-15x10-min-domwdeg-msann.ps;
echo " PDF";
