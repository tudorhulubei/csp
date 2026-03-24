#! /bin/sh

grep qwh/10 qwh-10-restricted-variables-heatmap-min-conflicts.gplt |
    sed "s/.*'\(.*\)'.*/\1/" |
    while read f; do
	x=`sort -g -k3,3 "$f" |
       	   cut -d' ' -f3 |
       	   tail -n 1`;
       	echo "$f: $x";
    done;
