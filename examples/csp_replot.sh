#! /bin/sh

for gplt in *.gplt; do
    echo -n "Re-plotting ${gplt}...";
    ps=`echo "${gplt}" | sed 's/gplt/ps/g' | sed 's/-ps//g'`;
    gnuplot "${gplt}" > "${ps}";
    echo " done";
done;
