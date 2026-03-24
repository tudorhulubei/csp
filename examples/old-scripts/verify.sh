#! /bin/sh

# Check that all instances are of the same type!

for i in *-*; do
    echo -n "$i: ";
    n=`zgrep "Random(" "${i}"/*.txt.gz |
       cut -d: -f6- |
       cut -d, -f1-4 |
       uniq |
       wc -l`;
    if [ $n -ne 1 ]; then
        echo "BAD!";
    fi;
    m=`zgrep "Random(" "${i}"/*.txt.gz |
       wc -l`;
    if [ $m -ne 500 ]; then
	echo "INVALID NUMBER OF EXPERIMENTS: $m";
    fi;
    m=`zgrep MD5 "${i}"/*.txt.gz |
       cut -d: -f7 |
       sed 's/ //g' |
       sort |
       uniq |
       wc -l`;
    if [ $m -ne 500 ]; then
	echo "INVALID NUMBER OF MD5 SUMS: $m";
    fi;
    echo "ok";
done;
