#! /bin/bash

program=`basename "${0}"`;

> all.txt
for file in *.gz; do
    zgrep -e 'Original|Newest|Proof' "${file}" >tmp;
    grep Original tmp >/dev/null;
    original=$?;
    grep Proof tmp >/dev/null;
    proof=$?;
    if [ $original -ne 0 -a $proof -ne 0 ]; then
	# Newest:
	echo "${program}: ${file}: backtrack free; ignored";
    elif [ $original -eq 0 -a $proof -eq 0 ]; then
        # Original:
        # Proof:
        # Overall:
        echo "${program}: ${file}: underconstrained; added";
        grep -v Overall tmp >tmp2
        mv tmp2 tmp;
	cat tmp >> all.txt;
    elif [ $proof -ne 0 ]; then
	# Original:
	# Overall:
        zgrep "No solutions" "${file}" >/dev/null;
        if [ $? -ne 0 ]; then
            echo "${program}: Invalid file: \`${file}'" 1>&2;
            exit 13;
        fi
        echo "${program}: ${file}: overconstrained; added";
        sed 's/Overall proof/Proof/g' tmp >tmp2;
        mv tmp2 tmp;
	cat tmp >> all.txt;
    else
	echo "${program}: ${file}: unknown case; aborting..." 1>&2;
	exit 13;
    fi
done

rm -f tmp*;
