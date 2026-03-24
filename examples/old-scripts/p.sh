#! /bin/sh

program=`basename "${0}"`;

ls log-*.txt >/dev/null 2>&1;
if [ $? -ne 0 ]; then
    echo "${program}: No files to process" 1>&2;
    exit 13;
fi

function start_gplt
{
    gplt="${1}";
    > "${gplt}";
    echo "set grid" >> "${gplt}";
    echo "set size 1,1" >> "${gplt}";
    echo "set terminal postscript color" >> "${gplt}";
    echo "set title \"Random Problems\"" >> "${gplt}";
    echo "set xlabel \"Optimal Proof Size\"" >> "${gplt}";
    echo "set ylabel \"Proof Improvement Ratio\"" >> "${gplt}";
    echo "plot [] []\\" >> "${gplt}";
}

g_gplt="gplt-all.gplt";
start_gplt "${g_gplt}";
last=`ls log-*.txt | tail -n 1`;
for file in log-*.txt; do
    echo -n "Processing ${file}... ";
    data=`echo ${file} | sed 's/^log-//g' | sed 's/\.txt$//g'`;
    gplt="gplt-${data}.gplt";
    start_gplt "${gplt}";
    if [ x"${file}" = x"${last}" ]; then eol=""; else eol=",\\"; fi
    echo "    'data-${data}.txt' title '${data}' with dots" >> "${gplt}";
    echo "    'data-${data}.txt' title '${data}' with dots${eol}" >> "${g_gplt}";
    if [ "data-${data}.txt" -nt "${file}" ]; then
	gnuplot "${gplt}" > "fractal-${data}.ps"
	echo "up to date";
	continue;
    fi;
    sed 's/Newest/Proof/g' "${file}" > "newest.txt";
    mv "newest.txt" "${file}";
    grep Original "${file}" | cut -d: -f6 | cut -d/ -f2 > "nodes.txt";
    grep Proof "${file}" | cut -d: -f6 | cut -d/ -f2 > "inverse.txt";
    cat "inverse.txt" | (while read n; do echo "1 / ${n}"; done) | sed 's/e/*10^/' | bc -l > "ratio.txt";
    ~/src/csp/optimized/examples/csp_merge "nodes.txt" "ratio.txt" | sort -n | uniq > "data-${data}.txt";
    rm -f "newest.txt" "nodes.txt" "inverse.txt" "ratio.txt";
    gnuplot "${gplt}" > "fractal-${data}.ps"
    echo "done";
done

gnuplot "${g_gplt}" > "fractal-all.ps"
