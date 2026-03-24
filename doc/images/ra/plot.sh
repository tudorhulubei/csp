#! /bin/sh

for i in ${1}*.gplt; do
    echo -n "Plotting ${i}...";
    echo -n " PS";
    ps=`echo "${i}" | sed 's/.gplt/.ps/'`;

    gnuplot "${i}" > "${ps}" 2> log.txt;
    grep -v rotated log.txt | egrep -v '^$' > log2.txt;
    mv log2.txt log.txt;
    if [ -s log.txt ]; then
        grep -v rotated log.txt;
    fi;
    rm -f log.txt;
    #echo -n " EPSI";
    #ps2epsi "${ps}";
    echo -n " PDF";
    epstopdf "${ps}";
    echo;
done;
