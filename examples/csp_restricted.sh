#! /bin/sh

bzgrep -e "Mistake|Restricting|Propagation failed" log.txt.bz2 |
    cut -d: -f5- |
    sed 's/^.*\(uninstantiated_variables=[0-9]\+\).*$/\1/g' |
    sed 's/^.*Propagation.*$/__PROPAGATION_FAILED__/g' |
    sed 's/^.*to \([0-9]\+\) variable.*$/\1/g' |
    sed 's/uninstantiated_variables=//g' |
    while read a; do
	read b;
	echo "$a $b";
    done |
    grep -v "__PROPAGATION_FAILED__" |
    sort -g -k1,1 -k2,2;
