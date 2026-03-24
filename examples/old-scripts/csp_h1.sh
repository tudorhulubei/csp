#! /bin/sh

rm -rf dh.txt;
cat h.txt | sed 's/\[//g' | sed 's/\]//g' > tmp.txt;
cut -d'|' -f1 tmp.txt > tmp-depth.txt;
cut -d'|' -f2 tmp.txt > tmp-height.txt;
cat tmp-height.txt |
while read line; do
    height=`echo "${line}" | wc -w`;
    echo "${height}" >> height.txt
done;
rm -f tmp.txt;
