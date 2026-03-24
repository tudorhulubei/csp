#! /bin/sh

# $1=he -> heuristic & easy
# $1=ae -> anti-heuristic & easy
# $1=hh -> heuristic & hard
# $1=ah -> anti-heuristic & hard

if [ x"${1}" = x"he" -o x"${1}" = x"hh" ]; then
    # Heuristic.
    heuristic="min-domain/degree-variable";
else
    # Anti-heuristic.
    heuristic="max-domain/degree-variable";
fi;

if [ x"${1}" = x"he" -o x"${1}" = x"ae" ]; then
    # Easy.
    density=0.45;
    tightness=0.4;
else
    # Hard.
    density=0.90;
    tightness=0.23;
fi;

output="output.txt";
rm -f ${output};

echo "Gathering Data for 20x10 density=${density} tightness=${tightness} w/ ${heuristic}...";
i=0;
while [ $i -lt 250 ]; do
    ./csp_random -d k-way -f ac3 -v 20 -S 10 -s -D${density} -T${tightness}\
	-h ${heuristic} -h random-variable\
	-h random-value\
	--average-domain-size\
	--average-uninstantiated-variables\
        --average-variable-degree\
	>>${output} 2>&1;
    i=`expr $i + 1`;
done 
cp ${output} output-${1}.txt;

echo -n "Average Domain Size: ";
grep "Average domain size" ${output} | cut -d: -f6 > ${output}2;
rm -f ${output}3;
for i in 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20; do
    cut -d' ' -f`expr $i + 1` ${output}2 > twos;
    cat ${output}2 | sed 's/.*/1/g' > ones;
    ~/src/csp/optimized/examples/csp_merge ones twos |
        ~/src/csp/optimized/examples/csp_average -2 |
	cut -d' ' -f2 >> ${output}3;
done
cat ${output}3 | xargs;
mv ${output}3 ads-${1}.txt

echo -n "Average Minimum Domain Size: ";
grep "Average minimum domain size" ${output} | cut -d: -f6 > ${output}2;
rm -f ${output}3;
for i in 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20; do
    cut -d' ' -f`expr $i + 1` ${output}2 > twos;
    cat ${output}2 | sed 's/.*/1/g' > ones;
    ~/src/csp/optimized/examples/csp_merge ones twos |
        ~/src/csp/optimized/examples/csp_average -2 |
	cut -d' ' -f2 >> ${output}3;
done
cat ${output}3 | xargs;
mv ${output}3 amds-${1}.txt

echo -n "Average Maximum Domain Size: ";
grep "Average maximum domain size" ${output} | cut -d: -f6 > ${output}2;
rm -f ${output}3;
for i in 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20; do
    cut -d' ' -f`expr $i + 1` ${output}2 > twos;
    cat ${output}2 | sed 's/.*/1/g' > ones;
    ~/src/csp/optimized/examples/csp_merge ones twos |
        ~/src/csp/optimized/examples/csp_average -2 |
	cut -d' ' -f2 >> ${output}3;
done
cat ${output}3 | xargs;
mv ${output}3 aMds-${1}.txt

echo -n "Average Variable Degree: ";
grep "Average variable degree" ${output} | cut -d: -f6 > ${output}2;
rm -f ${output}3;
for i in 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20; do
    cut -d' ' -f`expr $i + 1` ${output}2 > twos;
    cat ${output}2 | sed 's/.*/1/g' > ones;
    ~/src/csp/optimized/examples/csp_merge ones twos |
        ~/src/csp/optimized/examples/csp_average -2 |
	cut -d' ' -f2 >> ${output}3;
done
cat ${output}3 | xargs;
mv ${output}3 adeg-${1}.txt

echo -n "Average Uninstantiated Variables: ";
grep "Average uninstantiated variables" ${output} | cut -d: -f6 > ${output}2;
rm -f ${output}3;
for i in 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20; do
    cut -d' ' -f`expr $i + 1` ${output}2 > twos;
    cat ${output}2 | sed 's/.*/1/g' > ones;
    ~/src/csp/optimized/examples/csp_merge ones twos |
        ~/src/csp/optimized/examples/csp_average -2 |
	cut -d' ' -f2 >> ${output}3;
done
cat ${output}3 | xargs;
mv ${output}3 auv-${1}.txt

rm -f ${output} ${output}2 ${output}3;
