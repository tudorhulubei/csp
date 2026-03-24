#! /bin/sh

MERGE_EXE=~/src/csp/optimized/examples/csp_merge;
SPLIT_EXE=~/src/csp/optimized/examples/csp_split;
CDF_EXE=~/src/csp/optimized/examples/csp_pareto_levy;
PDF_EXE=~/src/csp/optimized/examples/csp_power_law;
SUM_EXE=~/src/csp/optimized/examples/csp_sum;
AVERAGE_EXE=~/src/csp/optimized/examples/csp_average;
MEDIAN_EXE=~/src/csp/optimized/examples/csp_median;

if [ -f "experiment.conf" ]; then
    . experiment.conf;
fi;

log="log.txt.bz2";
timeout="timeout-easy.txt.bz2";
gplt_size_cdf_ps="size-cdf-ps.gplt";
gplt_size_pdf_ps="size-pdf-ps.gplt";
gplt_height_cdf_ps="height-cdf-ps.gplt";
gplt_height_pdf_ps="height-pdf-ps.gplt";
gplt_height_size_ps="height-size-ps.gplt";
gplt_depth_cdf_ps="depth-cdf-ps.gplt";
gplt_depth_pdf_ps="depth-pdf-ps.gplt";
where=`pwd`;
parent=`dirname ${where}`;
experiment="`basename ${where}`+`basename ${parent}`";


function createGPLTs
{
    echo -n "Creating GNU Plot files...";

    local title=`echo ${HEURISTICS} |
        sed 's/-h//g' |
        sed 's/^ *//g' |
        sed 's/ *$//g' |
        sed 's/-variable//g' |
        sed 's/-value//g' |
        sed 's/dynamic-//g' |
        sed 's/ \+/+/g'`;

    rm -f ${gplt_size_cdf_ps};
    echo "set grid" >> ${gplt_size_cdf_ps};
    echo "set size 1,1" >> ${gplt_size_cdf_ps};
    echo "set terminal postscript color" >> ${gplt_size_cdf_ps};
    echo -n "set title \"1 - Cumulative Distribution Function (MAC with ${title})" >> ${gplt_size_cdf_ps};
    echo -n "\\nInstances (non-trivial/semi-trivial/trivial): " >> ${gplt_size_cdf_ps};
    echo "${non_trivial_instances}/${semi_trivial_instances}/${trivial_instances}\"" >> ${gplt_size_cdf_ps};
    echo "set logscale x" >> ${gplt_size_cdf_ps};
    echo "set logscale y" >> ${gplt_size_cdf_ps};
    echo "set xlabel 'Refutation Size'" >> ${gplt_size_cdf_ps};
    echo "set ylabel '1 - CDF'" >> ${gplt_size_cdf_ps};
    echo "plot [1:1000000][0.000001:1]\\" >> ${gplt_size_cdf_ps};
    echo "    'actual-size-cdf.txt' title 'Actual' with lines,\\" >> ${gplt_size_cdf_ps};
    echo "    'shorter-size-cdf.txt' title 'Shorter' with lines,\\" >> ${gplt_size_cdf_ps};
    echo "    'lower-bound-size-cdf.txt' title 'Lower Bound' with lines" >> ${gplt_size_cdf_ps};

    rm -f ${gplt_size_pdf_ps};
    echo "set grid" >> ${gplt_size_pdf_ps};
    echo "set size 1,1" >> ${gplt_size_pdf_ps};
    echo "set terminal postscript color" >> ${gplt_size_pdf_ps};
    echo -n "set title \"Probability Distribution Function (MAC with ${title})" >> ${gplt_size_pdf_ps};
    echo -n "\\nInstances (non-trivial/semi-trivial/trivial): " >> ${gplt_size_pdf_ps};
    echo "${non_trivial_instances}/${semi_trivial_instances}/${trivial_instances}\"" >> ${gplt_size_pdf_ps};
    echo "set logscale x" >> ${gplt_size_pdf_ps};
    echo "set logscale y" >> ${gplt_size_pdf_ps};
    echo "set xlabel 'Refutation Size'" >> ${gplt_size_pdf_ps};
    echo "set ylabel 'Probability(Refutation Size = x)'" >> ${gplt_size_pdf_ps};
    echo "plot [1:1000000][0.000001:1]\\" >> ${gplt_size_pdf_ps};
    echo "    'actual-size-pdf.txt' smooth bezier title 'Actual' with lines,\\" >> ${gplt_size_pdf_ps};
    echo "    'shorter-size-pdf.txt' smooth bezier title 'Shorter' with lines,\\" >> ${gplt_size_pdf_ps};
    echo "    'lower-bound-size-pdf.txt' smooth bezier title 'Lower Bound' with lines" >> ${gplt_size_pdf_ps};

    rm -f ${gplt_height_cdf_ps};
    echo "set grid" >> ${gplt_height_cdf_ps};
    echo "set size 1,1" >> ${gplt_height_cdf_ps};
    echo "set terminal postscript color" >> ${gplt_height_cdf_ps};
    echo "set title \"1 - Cumulative Distribution Function (MAC with ${title})\"" >> ${gplt_height_cdf_ps};
    echo "set logscale x" >> ${gplt_height_cdf_ps};
    echo "set logscale y" >> ${gplt_height_cdf_ps};
    echo "set xlabel 'Refutation Height'" >> ${gplt_height_cdf_ps};
    echo "set ylabel '1 - CDF'" >> ${gplt_height_cdf_ps};
    echo "plot\\" >> ${gplt_height_cdf_ps};
    echo "    'actual-height-cdf.txt' title 'Actual' with linespoints,\\" >> ${gplt_height_cdf_ps};
    echo "    'shorter-height-cdf.txt' title 'Shorter' with linespoints" >> ${gplt_height_cdf_ps};

    rm -f ${gplt_height_pdf_ps};
    echo "set grid" >> ${gplt_height_pdf_ps};
    echo "set size 1,1" >> ${gplt_height_pdf_ps};
    echo "set terminal postscript color" >> ${gplt_height_pdf_ps};
    echo "set title \"Probability Distribution Function (MAC with ${title})\"" >> ${gplt_height_pdf_ps};
    echo "#set logscale x" >> ${gplt_height_pdf_ps};
    echo "#set logscale y" >> ${gplt_height_pdf_ps};
    echo "set xlabel 'Refutation Height'" >> ${gplt_height_pdf_ps};
    echo "set ylabel 'Probability(Refutation Height = x)'" >> ${gplt_height_pdf_ps};
    echo "plot\\" >> ${gplt_height_pdf_ps};
    echo "    'actual-height-pdf.txt' title 'Actual' with linespoints,\\" >> ${gplt_height_pdf_ps};
    echo "    'shorter-height-pdf.txt' title 'Shorter' with linespoints" >> ${gplt_height_pdf_ps};

    rm -f ${gplt_height_size_ps};
    echo "set grid" >> ${gplt_height_size_ps};
    echo "set size 1,1" >> ${gplt_height_size_ps};
    echo "set terminal postscript color" >> ${gplt_height_size_ps};
    echo "set title \"Refutation Size Range vs. Refutation Height\\nMAC with ${title}\"" >> ${gplt_height_size_ps};
    echo "#set logscale x" >> ${gplt_height_size_ps};
    echo "set logscale y" >> ${gplt_height_size_ps};
    echo "set xlabel 'Refutation Height'" >> ${gplt_height_size_ps};
    echo "set ylabel 'Refutation Size Range'" >> ${gplt_height_size_ps};
    echo "plot\\" >> ${gplt_height_size_ps};
    echo "    'actual-height-size.txt' title 'Actual' with yerrorbars,\\" >> ${gplt_height_size_ps};
    echo "    'shorter-height-size.txt' title 'Shorter' with yerrorbars" >> ${gplt_height_size_ps};

    rm -f ${gplt_depth_cdf_ps};
    echo "set grid" >> ${gplt_depth_cdf_ps};
    echo "set size 1,1" >> ${gplt_depth_cdf_ps};
    echo "set terminal postscript color" >> ${gplt_depth_cdf_ps};
    echo "set title \"1 - Cumulative Distribution Function (MAC with ${title})\"" >> ${gplt_depth_cdf_ps};
    echo "set logscale x" >> ${gplt_depth_cdf_ps};
    echo "set logscale y" >> ${gplt_depth_cdf_ps};
    echo "set xlabel 'Refutation Depth'" >> ${gplt_depth_cdf_ps};
    echo "set ylabel '1 - CDF'" >> ${gplt_depth_cdf_ps};
    echo "plot\\" >> ${gplt_depth_cdf_ps};
    echo "    'actual-depth-cdf.txt' notitle with linespoints" >> ${gplt_depth_cdf_ps};

    rm -f ${gplt_depth_pdf_ps};
    echo "set grid" >> ${gplt_depth_pdf_ps};
    echo "set size 1,1" >> ${gplt_depth_pdf_ps};
    echo "set terminal postscript color" >> ${gplt_depth_pdf_ps};
    echo "set title \"Probability Distribution Function (MAC with ${title})\"" >> ${gplt_depth_pdf_ps};
    echo "#set logscale x" >> ${gplt_depth_pdf_ps};
    echo "#set logscale y" >> ${gplt_depth_pdf_ps};
    echo "set xlabel 'Refutation Depth'" >> ${gplt_depth_pdf_ps};
    echo "set ylabel 'Probability(Refutation Depth = x)'" >> ${gplt_depth_pdf_ps};
    echo "plot\\" >> ${gplt_depth_pdf_ps};
    echo "    'actual-depth-pdf.txt' notitle with linespoints" >> ${gplt_depth_pdf_ps};

    echo " done";
}


function filterOutHardInstances
{
    echo -n "Filtering out extraordinarily hard timed-out instances...";
    rm -rf raw;
    local hard=0;
    local total=0;
    rm -f timeout-easy.txt timeout-easy.txt.bz2;
    rm -f timeout-hard.txt timeout-hard.txt.bz2;
    if [ -f timeout.txt.bz2 ]; then
        bzcat timeout.txt.bz2 | ${SPLIT_EXE};
        for i in raw/*/*.txt; do
                grep "no improvement" ${i} >/dev/null;
                if [ ${?} -eq 0 ]; then
                    cat ${i} >> timeout-hard.txt;
                    hard=`expr ${hard} + 1`;
                else
                    cat ${i} >> timeout-easy.txt;
                fi;
                total=`expr ${total} + 1`;
        done;
        rm -rf raw;
    fi;
    if [ -f timeout-easy.txt ]; then bzip2 --best timeout-easy.txt; fi;
    if [ -f timeout-hard.txt ]; then bzip2 --best timeout-hard.txt; fi;
    echo " done (${hard}/${total})";
}


function extractActualData
{
    if [ ! -f ${timeout} ]; then
        > timeout-easy.txt;
        bzip2 --best ${timeout};
    fi;

    echo -n "Extracting the number of nodes in the actual refutations...";
    bzcat ${log} ${timeout} |
        grep "Total nodes:" |
        cut -d: -f6 > nodes.txt;

    # Obtain the exact depth where the solution was found.  The
    # maximum search depth is not really useful here, as the search
    # can reach, in the insoluble subtrees, depths that exceed that.
    bzcat ${log} ${timeout} |
        grep "Solution 1:" |
        cut -d[ -f5 |
        cut -d] -f1 > depth.txt;

    ns=`cat nodes.txt | wc -l`;
    ds=`cat depth.txt | wc -l`;

    # Sanity checks.
    if [ ${ns} -ne ${ds} ]; then
        echo "unmached" 1>&2;
        exit 13;
    else
        echo -n " (${ns} instances)";
    fi;

    total_instances=${ns};

    # This is the complete number of nodes required to find the
    # solution, minus the depth.
    ${MERGE_EXE} nodes.txt depth.txt |
        while read n d; do
            echo "${n} - ${d} - 1"; # (max search depth + 1).
        done |
        bc -l > actual1-size.txt;

    # This is the sum of the number of nodes in all the non-trivial
    # mistake points (sub)trees.
    bzcat ${log} ${timeout} |
        grep "Overall original refutation's nodes:" |
        cut -d: -f6 |
        sed 's/ //g' > actual2-size.txt;

    # Add the not-counted trivial instances.
    cp actual1-size.txt actual-size.txt;
    i=0;
    while [ $i -lt ${trivial_instances} ]; do
        i=`expr $i + 1`;
        echo 0 >> actual-size.txt;
    done;

    # This is the number of mistake points (sub)trees.
    bzcat ${log} ${timeout} |
        grep "Total solution heuristic mistakes" |
        cut -d: -f6 |
        sed 's/ //g' > mistakes.txt;
    echo " done";
}


function extractTrivialMistakes
{

    # The difference between them gives us the number of trivial
    # mistakes, i.e. those mistakes that can be resolved with
    # propagation only.
    echo -n "Extracting the number of trivial mistakes...";
    ${MERGE_EXE} actual1-size.txt actual2-size.txt |
        while read a1 a2; do
            echo "${a1} - ${a2}";
        done |
        bc -l > trivial-mistakes.txt;

    # Make sure trivial-mistakes.txt does not contain negative
    # numbers.
    grep - trivial-mistakes.txt;
    if [ ${?} -eq 0 ]; then
        echo "trivial-mistakes.txt contains negative numbers" 1>&2;
        exit 13;
    fi;
    echo " done";
}


function countTrivialInstances
{
    # nti=new trivial instances (other than those already counted in
    # trivial_instances).
    # sti=semi-trivial instances (trivially solved mistake points).
    ${MERGE_EXE} mistakes.txt trivial-mistakes.txt |
        (nti=0; sti=0;
         while read n1 n2; do
             if [ ${n1} -eq ${n2} ]; then
                 if [ ${n1} -eq 0 ]; then
                     nti=`expr ${nti} + 1`;
                 else
                     sti=`expr ${sti} + 1`;
                 fi;
             fi;
         done;
         echo "${nti}" > new-trivial-instances.txt;
         echo "${sti}" > semi-trivial-instances.txt);
}


function extractShorterRefutation
{
    # Note that this doesn't include the nodes corresponding to
    # trivial mistakes.  We'll add them in the next step.
    echo -n "Extracting the shortest refutation data...";
    bzcat ${log} ${timeout} |
        grep "Overall shortest refutation's nodes:" |
        cut -d: -f6 |
        sed 's/ //g' > pre-shorter-size.txt;

    # Add the nodes corresponding to trivial mistakes.
    ${MERGE_EXE} pre-shorter-size.txt trivial-mistakes.txt |
        while read ps mt; do
            echo "${ps} + ${mt}";
        done |
        bc -l > shorter-size.txt;

    # Add the not-counted trivial instances.
    i=0;
    while [ $i -lt ${trivial_instances} ]; do
        i=`expr $i + 1`;
        echo 0 >> shorter-size.txt;
    done;
    echo " done";
}


function extractLowerBound
{
    # Compute the lower bound.
    echo -n "Extracting the lower bound data...";
    bzcat ${log} ${timeout} |
        grep "Overall refutation size lower bound:" |
        cut -d: -f6 |
        sed 's/ //g' > pre-lower-bound-size.txt;

    # Add the nodes corresponding to trivial mistakes.
    ${MERGE_EXE} pre-lower-bound-size.txt trivial-mistakes.txt |
        while read plb mt; do
            echo "${plb} + ${mt}";
        done |
        bc -l > lower-bound-size.txt;

    # Add the not-counted trivial instances.
    i=0;
    while [ $i -lt ${trivial_instances} ]; do
        i=`expr $i + 1`;
        echo 0 >> lower-bound-size.txt;
    done;
    echo " done";
}


function addBackHardInstances
{
    if [ ! -f hard-summary.txt ]; then
        return;
    fi;

    echo -n "Adding back extraordinarily hard instances...";

    local n=`cat hard-summary.txt | wc -l`;
    total_instances=`expr ${total_instances} + ${n}`;
    cat hard-summary.txt | cut -d' ' -f2 >> actual-size.txt;
    cat hard-summary.txt | cut -d' ' -f3 >> shorter-size.txt;
    cat hard-summary.txt | cut -d' ' -f4 >> lower-bound-size.txt;

    echo " done (${n})";
}


function computeInstanceStatistics
{
    # New trivial instances can be found in the log files.
    new_trivial_instances=`cat new-trivial-instances.txt`;
    semi_trivial_instances=`cat semi-trivial-instances.txt`;
    total_instances=`expr ${total_instances} + ${trivial_instances}`;
    trivial_instances=`expr ${trivial_instances} + ${new_trivial_instances}`;
    non_trivial_instances=`expr ${total_instances} - ${semi_trivial_instances} - ${trivial_instances}`;

    echo -n "${non_trivial_instances} " > instances-summary.txt;
    echo -n "${semi_trivial_instances} " >> instances-summary.txt;
    echo -n "${trivial_instances} " >> instances-summary.txt;
    echo "${total_instances}" >> instances-summary.txt;
}


function computeMistakeStatistics
{
    # Compute the average/mean/total number of mistakes.
    ${MERGE_EXE} mistakes.txt trivial-mistakes.txt |
        (rm -f non-trivial-mistakes.txt;
         while read m tm; do expr ${m} - ${tm} >> non-trivial-mistakes.txt; done);
    egrep -v ^0$ non-trivial-mistakes.txt > ntm.txt;
    mv ntm.txt non-trivial-mistakes.txt;

    trivial_mistakes=`cat trivial-mistakes.txt | ${SUM_EXE} -1`;
    total_mistakes=`cat mistakes.txt | ${SUM_EXE} -1`;
    average_mistakes=`cat mistakes.txt | ${AVERAGE_EXE} -1`;
    median_mistakes=`cat mistakes.txt | ${MEDIAN_EXE} -1`;
    average_trivial_mistakes=`cat trivial-mistakes.txt | ${AVERAGE_EXE} -1`;
    median_trivial_mistakes=`cat trivial-mistakes.txt | ${MEDIAN_EXE} -1`;
    average_non_trivial_mistakes=`cat non-trivial-mistakes.txt | ${AVERAGE_EXE} -1`;
    median_non_trivial_mistakes=`cat non-trivial-mistakes.txt | ${MEDIAN_EXE} -1`;

    echo -n "${trivial_mistakes} ${total_mistakes} " > mistakes-summary.txt;
    echo -n "${average_mistakes} ${median_mistakes} " >> mistakes-summary.txt;
    echo -n "${average_trivial_mistakes} ${median_trivial_mistakes} " >> mistakes-summary.txt;
    echo "${average_non_trivial_mistakes} ${median_non_trivial_mistakes}" >> mistakes-summary.txt;
}


function computeRefutationSizeStatistics
{
    # Compute the average/median refutation sizes.
    bzcat ${log} ${timeout} | egrep 'Shorter|Original refutation' |
        cut -d: -f5- | tac | uniq -w10 | grep -v "depth: 0/0" > tmp.txt;
    grep Original tmp.txt | cut -d: -f2 | cut -d/ -f1 > mistake-point-actual-size.txt;
    grep Shorter tmp.txt | cut -d: -f2 | cut -d/ -f1 > mistake-point-shorter-size.txt;
    rm -f tmp.txt;
    average_actual_refutation_size=`cat mistake-point-actual-size.txt | ${AVERAGE_EXE} -1`;
    median_actual_refutation_size=`cat mistake-point-actual-size.txt | ${MEDIAN_EXE} -1`;
    average_shortest_refutation_size=`cat mistake-point-shorter-size.txt | ${AVERAGE_EXE} -1`;
    median_shortest_refutation_size=`cat mistake-point-shorter-size.txt | ${MEDIAN_EXE} -1`;

    echo -n "${average_actual_refutation_size} " > refutations-summary.txt;
    echo -n "${median_actual_refutation_size} " >> refutations-summary.txt;
    echo -n "${average_shortest_refutation_size} " >> refutations-summary.txt;
    echo "${median_shortest_refutation_size}" >> refutations-summary.txt;
}


function computeOptimalityStatistics
{
    # The total number of optimally solved mistake points.
    optimal_refutations=`bzgrep 'Shortest refutation is optimal' timeout.txt.bz2 log.txt.bz2 | wc -l`;

    # The number of mistake points not optimally solved.
    non_optimal_refutations=`bzgrep 'Shortest refutation may be suboptimal' timeout.txt.bz2 log.txt.bz2 | wc -l`;

    # The number of mistake points whose analysis timed out, although
    # better refutations were found (i.e. non-quasi-optimal=shorter).
    shorter_refutations=`bzgrep 'analysis timed out!' timeout.txt.bz2 | wc -l`;

    # The number of mistake points whose optimality is unknown and no
    # improvements have been found.
    hard_refutations=`bzgrep 'no improvement' timeout.txt.bz2 | wc -l`;

    quasi_optimal_refutations=`expr ${non_optimal_refutations} - ${shorter_refutations} - ${hard_refutations}`;
    total_refutations=`expr ${optimal_refutations} + ${non_optimal_refutations}`;

    echo -n "${optimal_refutations} " > optimality-summary.txt;
    echo -n "${quasi_optimal_refutations} " >> optimality-summary.txt;
    echo -n "${shorter_refutations} " >> optimality-summary.txt;
    echo -n "${hard_refutations} " >> optimality-summary.txt;
    echo "${total_refutations}" >> optimality-summary.txt;
}


function computeHeightStatistics
{
    bzcat ${log} ${timeout} | egrep 'Shorter|Original refutation' |
        cut -d: -f5- | tac | uniq -w10 | grep -v "depth: 0/0" > tmp.txt;
    cat tmp.txt | grep Original | sed 's/.*: //' | cut -d/ -f2 > actual-height.txt;
    cat tmp.txt | grep Shorter | sed 's/.*: //' | cut -d/ -f2 > shorter-height.txt;
    rm -f tmp.txt;
}


function computeHeightSizeStatistics
{
    bzcat ${log} ${timeout} | egrep 'Shorter|Original refutation' |
        cut -d: -f5- | tac | uniq -w10 | grep -v "depth: 0/0" > tmp.txt;

    rm -f actual-height-size-count.txt;
    cat tmp.txt | grep Original | sed 's/.*: //' | sed 's/\// /' |
        (while read s h; do echo ${h} ${s}; done) |
        sort -n -k1,1 -k2,2 |
        (ph=0; ps=0; n=0;
         while read h s; do
            if [ ${h} -ne ${ph} ]; then
                if [ ${ph} -ne 0 ]; then
                    echo ${ph} ${ps};
                fi;
                echo ${h} ${s};
                if [ ${ph} -ne 0 ]; then
                    echo ${ph} ${n} >> actual-height-size-count.txt;
                fi;
                n=0;
            fi;
            ph=${h}; ps=${s}; n=`expr ${n} + 1`;
         done;
         if [ ${ph} -ne 0 ]; then
             echo ${ph} ${n} >> actual-height-size-count.txt;
         fi;
         echo ${ph} ${ps}) |
        (while read x1 y1; do
            read x2 y2;
            echo ${x1} ${y1} ${y1} ${y2};
         done) > actual-height-size.txt;

    rm -f shorter-height-size-count.txt;
    cat tmp.txt | grep Shorter | sed 's/.*: //' | sed 's/\// /g' |
        (while read s h l; do echo ${h} ${s}; done) |
        sort -n -k1,1 -k2,2 |
        (ph=0; ps=0; n=0;
         while read h s; do
            if [ ${h} -ne ${ph} ]; then
                if [ ${ph} -ne 0 ]; then
                    echo ${ph} ${ps};
                fi;
                echo ${h} ${s};
                if [ ${ph} -ne 0 ]; then
                    echo ${ph} ${n} >> shorter-height-size-count.txt;
                fi;
                n=0;
            fi;
            ph=${h}; ps=${s}; n=`expr ${n} + 1`;
         done;
         if [ ${ph} -ne 0 ]; then
             echo ${ph} ${n} >> shorter-height-size-count.txt;
         fi;
         echo ${ph} ${ps}) |
        (while read x1 y1; do
            read x2 y2;
            echo ${x1} ${y1} ${y1} ${y2};
         done) > shorter-height-size.txt;

    rm -f tmp.txt;
}


function computeDepthStatistics
{
    bzcat ${log} ${timeout} | egrep 'Mistake|Shorter|Original refutation' |
        cut -d: -f5- | tac | grep -v "depth: 0/0" | uniq -w6 | tac > tmp.txt;
    tail -n 1 tmp.txt | grep "Mistake" >/dev/null;
    if [ $? -eq 0 ]; then
	head -n -1 tmp.txt > tmp2.txt;
	mv tmp2.txt tmp.txt;
    fi;
    cat tmp.txt | grep Mistake | sed 's/.*occurrence_depth=//' | cut -d' ' -f1 > actual-depth.txt;
    cat tmp.txt | grep Original | sed 's/.*: //' | cut -d/ -f1 > actual-size-x.txt;
    cat tmp.txt | grep Shorter | sed 's/.*: //' | cut -d/ -f1 > shorter-size-x.txt;
    rm -f tmp.txt;
}


function plotData
{
    echo -n "Plotting MAC with ${experiment}...";

    # Just in case we want to only plot actual (debugging only).
    if [ ! -s shorter-size.txt ]; then echo -e "1\n2" > shorter-size.txt; fi;
    if [ ! -s lower-bound-size.txt ]; then echo -e "1\n2" > lower-bound-size.txt; fi;

    cat actual-size.txt | ${CDF_EXE} > actual-size-cdf.txt;
    cat shorter-size.txt | ${CDF_EXE} > shorter-size-cdf.txt;
    cat lower-bound-size.txt | ${CDF_EXE} > lower-bound-size-cdf.txt;
    gnuplot ${gplt_size_cdf_ps} > ${experiment}-size-cdf.ps;

    cat actual-size.txt | ${PDF_EXE} > actual-size-pdf.txt;
    cat shorter-size.txt | ${PDF_EXE} > shorter-size-pdf.txt;
    cat lower-bound-size.txt | ${PDF_EXE} > lower-bound-size-pdf.txt;
    gnuplot ${gplt_size_pdf_ps} > ${experiment}-size-pdf.ps;

    cat actual-height.txt | ${CDF_EXE} > actual-height-cdf.txt;
    cat shorter-height.txt | ${CDF_EXE} > shorter-height-cdf.txt;
    cat actual-height.txt | ${PDF_EXE} > actual-height-pdf.txt;
    cat shorter-height.txt | ${PDF_EXE} > shorter-height-pdf.txt;

    gnuplot ${gplt_height_cdf_ps} > ${experiment}-height-cdf.ps;
    gnuplot ${gplt_height_pdf_ps} > ${experiment}-height-pdf.ps;

    gnuplot ${gplt_height_size_ps} > ${experiment}-height-size.ps;

    cat actual-depth.txt | ${CDF_EXE} > actual-depth-cdf.txt;
    cat actual-depth.txt | ${PDF_EXE} > actual-depth-pdf.txt;

    gnuplot ${gplt_depth_cdf_ps} > ${experiment}-depth-cdf.ps;
    gnuplot ${gplt_depth_pdf_ps} > ${experiment}-depth-pdf.ps;

    echo " done";
}


# The following code deals with some ugliness caused by the fact that
# the experiments were started before the scripts were ready.  Some
# experiments had trivial instances in the log, others filtered them
# out, so the only way to tell how many where there is by looking at
# the compressed output.txt file.

# If the output.txt file contains the word "trivial", it means trivial
# instances (i.e. no mistakes) were filtered out.  We count them here
# and manually add them to the data later on.

trivial_instances=`bzgrep "trivial" output.txt.bz2 2>/dev/null | wc -l`;

filterOutHardInstances;
extractActualData;
extractTrivialMistakes;
countTrivialInstances;
extractShorterRefutation;
extractLowerBound;
addBackHardInstances;

# Compute various statistics.
computeInstanceStatistics;
computeMistakeStatistics;
computeRefutationSizeStatistics;
computeOptimalityStatistics;
computeHeightStatistics;
computeHeightSizeStatistics;
computeDepthStatistics;

# Plot the results.
createGPLTs;
plotData;
