#! /bin/sh

for i in */*/*; do
    cd $i;
    timeouts_easy=`bzgrep RNG timeout-easy.txt.bz2 2>/dev/null | wc -l`;
    timeouts_hard=`bzgrep RNG timeout-hard.txt.bz2 2>/dev/null | wc -l`;
    instances=`cat instances-summary.txt | cut -d' ' -f4`;
    echo "${instances}/${timeouts_easy}/${timeouts_hard}";
    cd - > /dev/null;
done;
