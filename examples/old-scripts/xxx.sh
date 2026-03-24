#! /bin/sh

echo "Checking...";
rngs=`bzgrep "RNG" log.txt | wc -l`;
instances=`bzgrep "End of instance" log.txt | wc -l`;
if [ $rngs -ne $instances ]; then
    echo " BAD!";
    exit 13;
else
    echo " ok";
fi;

echo "Splitting...";
bzcat log.txt.bz2 | ~/src/csp/optimized/examples/csp_split;
echo "Searching for timeouts...";
for i in raw/*/*.txt; do
    grep "No solution" $i >/dev/null;
    if [ $? -eq 0 ]; then
	echo $i;
	mv $i .;
    fi;
done;

echo "Compressing timeouts..."
cat instance* >timeout.txt 2>/dev/null;
bzip2 --best timeout.txt;

echo "Reconstructing log...";
for i in raw/*/*.txt; do
    cat $i >> l.txt;
done;

echo "Compressing log...";
bzip2 --best l.txt;

echo "Cleaning up...";
rm -rf raw;
rm -f instance*;

exit 0;
