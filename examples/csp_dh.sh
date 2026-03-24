#! /bin/sh

bzcat log.txt.bz2 |
    grep "Nodes per depth for mistake points (solution 1):" |
    cut -d: -f6-\
    > nodes-per-depth.txt;
    
cat nodes-per-depth.txt |
    sed 's/\[[0-9]\+| 1\]//g' |
    sed 's/^ *//g' |
    sed 's/\[[0-9]\+| \([^]]\+\)\]/[\1]/g' |
    sed 's/ /+/g' |
    sed 's/++\+/+/g' |
    sed 's/\]+\[/ /g' |
    sed 's/^\[\|\]+//g' |
    xargs |
    (while read -d' ' nodes; do echo $nodes; done)\
    > nodes-per-depth-lists.txt;
    
cat nodes-per-depth.txt |
    sed 's/\[[0-9]\+| 1\]//g' |
    sed 's/^ *//g' |
    sed 's/\[\([0-9]\+\)|[^]]\+\]/\1/g' |
    xargs |
    (while read -d' ' depth; do echo ${depth}; done)\
    > mp-depth.txt;

cat nodes-per-depth-lists.txt |
    (while read nodes; do echo $nodes | bc; done)\
    > mp-actual-size.txt;
cat nodes-per-depth-lists.txt |
    (while read nodes; do echo -n $nodes | sed 's/[^+]//g' | wc -c; done)\
    > mp-actual-height.txt;
