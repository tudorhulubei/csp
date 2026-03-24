#! /bin/sh

echo -n "Cleaning up...";
rm -f tmp.txt;
rm -f result.txt;
rm -rf raw;
echo " done";

echo -n "Splitting...";
cat log.txt | ~/src/csp/optimized/examples/csp_split;
echo " done";

echo -n "Filtering...";
for i in raw/*/*; do
    grep "Total heuristic mistakes: 0" $i >/dev/null;
    if [ $? -eq 0 ]; then
        continue;
    fi;
    mistakes=`grep "Mistake " $i | wc -l`;
    failures=`grep "Propagation failed" $i | wc -l`;
    if [ ${mistakes} -eq ${failures} ]; then
        continue;
    fi;
    cat $i >> result.txt;
    echo "$i: ok";
done;
echo " done";
