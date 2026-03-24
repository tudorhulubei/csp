#! /bin/sh


function addColumn
{
    local file="${1}";
    local content="${2}";
    local count="${3}";

    local cache_size=1000;
    local n=${cache_size};

    rm -f "cache.txt";
    while [ ${n} -gt 0 ]; do
        echo "${content}" >> "cache.txt";
        n=`expr ${n} - 1`;
    done;
    
    while [ ${count} -gt ${cache_size} ]; do
        cat "cache.txt" >> "${file}";
        count=`expr ${count} - ${cache_size}`;
    done;

    rm -f "cache.txt";

    while [ ${count} -gt 0 ]; do
        echo "${content}" >> "${file}";
        count=`expr ${count} - 1`;
    done;
}


function compute
{
    local base="${1}";
    cd "${base}";
    local am=`cat "${ROOT}/${base}/mistakes.txt" | csp_sum -1 | sed 's/\.0*//g'`;
    local ntm=`cat "${ROOT}/${base}/mp-actual-size.txt" | wc -l | sed 's/ //g'`;
    local trivial_mistakes=`echo ${am} - ${ntm} | bc`;
    echo "Total mistakes: ${am}";
    echo "Non-trivial mistakes: ${ntm}";
    echo "Trivial mistakes: ${trivial_mistakes}";

    # Add 1 for each trivial mistake to mp-actual-size.txt.
    rm -f "mp-actual-size-complete.txt";
    addColumn "mp-actual-size-complete.txt" "1" ${trivial_mistakes};
    cat "${ROOT}/${base}/mp-actual-size.txt" >> mp-actual-size-complete.txt;
    sort -g mp-actual-size-complete.txt |
        csp_pdf > mp-actual-size-complete-pdf.txt;
    sort -g mp-actual-size-complete.txt |
        csp_cdf > mp-actual-size-complete-cdf.txt;

    cat "${ROOT}/${base}/actual-size.txt" | egrep -v '^0$' | sort -g > actual-size-non-zero.txt;
    cat actual-size-non-zero.txt | csp_pdf > actual-size-non-zero-pdf.txt;
    cat actual-size-non-zero.txt | csp_cdf > actual-size-non-zero-cdf.txt;
    cd -;
}

ROOT=~/Experiments;
mkdir -p "random/17x8/heatmaps/random/0.840000-0.093750";
mkdir -p "random/17x8/heatmaps/random/0.840000-0.250000";
compute "random/17x8/heatmaps/random/0.840000-0.093750";
compute "random/17x8/heatmaps/random/0.840000-0.250000";

# The QWH-10 is already computed in the old data.

echo -n "Plotting...";
echo -n " PS";
gnuplot random-17x8-qwh-10-cdf-comparison.gplt > random-17x8-qwh-10-cdf-comparison.ps;
echo -n " EPSI";
ps2epsi random-17x8-qwh-10-cdf-comparison.ps;
echo -n " PDF";
epstopdf random-17x8-qwh-10-cdf-comparison.ps;
echo;
