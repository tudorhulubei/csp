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
        --ffa --ffa-depth-limit=0\
	>>${output} 2>&1;
    i=`expr $i + 1`;
done 
cp ${output} output-${1}.txt;

# FIXME: This is bogus, it's an average of averages!
echo -n "Average Domain Size: ";
grep "Mistake " ${output} | sed 's/.*depth //g' | cut -d' ' -f1 > depth.txt;
grep "Mistake " ${output} | sed 's/.*average_domain_size=//g' | cut -d, -f1 > average_domain_size.txt;
~/src/csp/optimized/examples/csp_merge depth.txt average_domain_size.txt |
    sort -n -k 1,1 -k 2,2 |
    ~/src/csp/optimized/examples/csp_average -2 |
    cut -d' ' -f2 > ads-${1}.txt;
cat ads-${1}.txt | xargs;

echo -n "Average Minimum Domain Size: ";
grep "Mistake " ${output} | sed 's/.*depth //g' | cut -d' ' -f1 > depth.txt;
grep "Mistake " ${output} | sed 's/.*minimum_domain_size=//g' | cut -d, -f1 > minimum_domain_size.txt;
~/src/csp/optimized/examples/csp_merge depth.txt minimum_domain_size.txt |
    sort -n -k 1,1 -k 2,2 |
    ~/src/csp/optimized/examples/csp_average -2 |
    cut -d' ' -f2 > amds-${1}.txt;
cat amds-${1}.txt | xargs;

echo -n "Average Maximum Domain Size: ";
grep "Mistake " ${output} | sed 's/.*depth //g' | cut -d' ' -f1 > depth.txt;
grep "Mistake " ${output} | sed 's/.*maximum_domain_size=//g' | cut -d, -f1 > maximum_domain_size.txt;
~/src/csp/optimized/examples/csp_merge depth.txt maximum_domain_size.txt |
    sort -n -k 1,1 -k 2,2 |
    ~/src/csp/optimized/examples/csp_average -2 |
    cut -d' ' -f2 > aMds-${1}.txt
cat aMds-${1}.txt | xargs;

# FIXME: This is bogus, it's an average of averages!
echo -n "Average Degree: ";
grep "Mistake " ${output} | sed 's/.*depth //g' | cut -d' ' -f1 > depth.txt;
grep "Mistake " ${output} | sed 's/.*average_degree=//g' | cut -d, -f1 > average_degree.txt;
~/src/csp/optimized/examples/csp_merge depth.txt average_degree.txt |
    sort -n -k 1,1 -k 2,2 |
    ~/src/csp/optimized/examples/csp_average -2 |
    cut -d' ' -f2 > adeg-${1}.txt
cat adeg-${1}.txt | xargs;

echo -n "Average Uninstantiated Variables: ";
grep "Mistake " ${output} | sed 's/.*depth //g' | cut -d' ' -f1 > depth.txt;
grep "Mistake " ${output} | sed 's/.*uninstantiated_variables=//g' | cut -d, -f1 > uninstantiated_variables.txt;
~/src/csp/optimized/examples/csp_merge depth.txt uninstantiated_variables.txt |
    sort -n -k 1,1 -k 2,2 |
    ~/src/csp/optimized/examples/csp_average -2 |
    cut -d' ' -f2 > auv-${1}.txt
cat auv-${1}.txt | xargs;

rm -f ${output} depth.txt average_domain_size.txt min_domain_size.txt max_domain_size.txt;
