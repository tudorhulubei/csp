#! /bin/sh

#for i in cuc*; do cd $i/0; ~/src/csp/examples/csp_now.sh; cd -; cd $i/1; ~/src/csp/examples/csp_now.sh; cd -; done
cat log.txt | ~/src/csp/optimized/examples/csp_split;
rm -f rng-timeout.txt rng-ok.txt log-good.txt log-timeout.txt;

for i in raw/00000000/*.txt; do
    rng=`grep RNG $i | cut -d: -f6 | cut -d' ' -f2`;
    grep "${rng}" ../../rng-master.txt >/dev/null;
    if [ $? -ne 0 ]; then
	echo "${rng} in `pwd`/${i}: not found!";
	continue;
    fi;
    grep "timed out" $i >/dev/null;
    if [ $? -eq 0 ]; then
	 echo "${rng}" >> rng-timeout.txt;
	cat $i >> log-timeout.txt;
    else
	echo "${rng}" >> rng-ok.txt;
	cat $i >> log-good.txt;
    fi;
done;

rm -rf raw;
