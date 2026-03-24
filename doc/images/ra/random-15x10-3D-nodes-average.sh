#! /bin/sh

echo -n "Plotting...";
echo -n " PS";
gnuplot random-15x10-3D-nodes-average.gplt > random-15x10-3D-nodes-average.ps 2> log.txt;
grep -v rotated log.txt | egrep -v '^$' > log2.txt;
mv log2.txt log.txt;
if [ -s log.txt ]; then
    grep -v rotated log.txt;
fi;
rm -f log.txt;
echo -n " EPSI";
ps2epsi random-15x10-3D-nodes-average.ps;
echo -n " PDF";
epstopdf random-15x10-3D-nodes-average.ps;
echo;
