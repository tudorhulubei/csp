#! /bin/sh

for i in */*/*; do
    cd $i;
    optimal=`bzgrep "Overall shortest refutation is optimal" log.txt.bz2 2>/dev/null | wc -l`;
    instances=`cat instances-summary.txt | cut -d' ' -f4`;
    echo "${instances}/${optimal}";
    cd - > /dev/null;
done;
