#! /bin/sh

for data in *.txt; do
    stem=`echo "${data}" | sed 's/\.txt//'`;
    if [ -f "${stem}-cdf.txt" ]; then
        echo -n "Recomputing CDF for ${data} ===> ${stem}-cdf.txt...";
	sort -g "${data}" | csp_cdf > "${stem}-cdf.txt";
	echo " done";
    fi;
done;
