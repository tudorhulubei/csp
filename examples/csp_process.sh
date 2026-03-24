#! /bin/sh

EXE_PATH=~/src/csp/optimized/examples;
MERGE_EXE=${EXE_PATH}/csp_merge;
SPLIT_EXE=${EXE_PATH}/csp_split;
CDF_EXE=${EXE_PATH}/csp_cdf;
PDF_EXE=${EXE_PATH}/csp_pdf;
SUM_EXE=${EXE_PATH}/csp_sum;
AVERAGE_EXE=${EXE_PATH}/csp_average;
MEDIAN_EXE=${EXE_PATH}/csp_median;
HEATMAP_EXE=${EXE_PATH}/csp_heatmap;

if [ `uname -s` = "Darwin" ]; then
    head --help 2>/dev/null | grep gnu >/dev/null 2>&1;
    if [ $? -ne 0 ]; then fail="true"; fi;
    tail --help 2>/dev/null | grep gnu >/dev/null 2>&1;
    if [ $? -ne 0 ]; then fail="true"; fi;
    uniq --help 2>/dev/null | grep gnu >/dev/null 2>&1;
    if [ $? -ne 0 ]; then fail="true"; fi;
    stat --help 2>/dev/null | grep gnu >/dev/null 2>&1;
    if [ $? -ne 0 ]; then fail="true"; fi;
    tac --help 2>/dev/null | grep gnu >/dev/null 2>&1;
    if [ $? -ne 0 ]; then fail="true"; fi;
    sed --help 2>/dev/null | grep gnu >/dev/null 2>&1;
    if [ $? -ne 0 ]; then fail="true"; fi;

    if [ x${fail} = x"true" ]; then
         echo -n "On Mac OS X, you need to install the GNU versions of the " 1>&2;
         echo "following utilities:" 1>&2;
         echo "head, tail, uniq, tac, sed, and stat" 1>&2;
         exit 13;
    fi;
fi;

if [ -f "experiment.conf" ]; then
    . experiment.conf;
fi;

log="log.txt.bz2";
timeout="timeout-easy.txt.bz2";
if [ ! -f ${timeout} ]; then
    > timeout-easy.txt;
    bzip2 --best timeout-easy.txt;
fi;

gplt_size_cdf_ps="size-cdf-ps.gplt";
gplt_size_pdf_ps="size-pdf-ps.gplt";
gplt_height_cdf_ps="height-cdf-ps.gplt";
gplt_height_pdf_ps="height-pdf-ps.gplt";
gplt_height_size_range_ps="height-size-range-ps.gplt";
gplt_height_size_average_ps="height-size-average-ps.gplt";
gplt_height_size_median_ps="height-size-median-ps.gplt";
gplt_height_size_scattered_ps="height-size-scattered-ps.gplt";
gplt_depth_cdf_ps="depth-cdf-ps.gplt";
gplt_depth_pdf_ps="depth-pdf-ps.gplt";
gplt_depth_size_count_heatmap_ps="depth-size-count-heatmap-ps.gplt";
gplt_depth_size_effort_heatmap_ps="depth-size-effort-heatmap-ps.gplt";
gplt_depth_size_range_ps="depth-size-range-ps.gplt";
gplt_depth_size_average_ps="depth-size-average-ps.gplt";
gplt_depth_size_median_ps="depth-size-median-ps.gplt";
gplt_depth_size_scattered_ps="depth-size-scattered-ps.gplt";
gplt_restricted_vs_uninstantiated_average_ps="restricted-vs-uninstantiated-average-ps.gplt";
gplt_restricted_vs_uninstantiated_median_ps="restricted-vs-uninstantiated-median-ps.gplt";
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
    echo "set size ratio -1" >> ${gplt_size_cdf_ps};
    echo "set terminal postscript color" >> ${gplt_size_cdf_ps};
    echo -n "set title \"1 - Cumulative Distribution Function (MAC with ${title})" >> ${gplt_size_cdf_ps};
    if [ x${refutation_analysis} = x"on" ]; then
        echo -n "\\nInstances: " >> ${gplt_size_cdf_ps};
        echo -n "${total_instances}" >> ${gplt_size_cdf_ps};
    fi;
    echo "\"" >> ${gplt_size_cdf_ps};
    echo "set logscale x" >> ${gplt_size_cdf_ps};
    echo "set logscale y" >> ${gplt_size_cdf_ps};
    echo "set xlabel 'Refutation Size'" >> ${gplt_size_cdf_ps};
    echo "set ylabel '1 - CDF'" >> ${gplt_size_cdf_ps};
    echo "plot [1:1000000][0.000001:1]\\" >> ${gplt_size_cdf_ps};
    echo -n "    'actual-size-cdf.txt' title 'Actual' with lines" >> ${gplt_size_cdf_ps};
    if [ x${refutation_analysis} = x"on" ]; then
        echo ",\\" >> ${gplt_size_cdf_ps};
        echo "    'shorter-size-cdf.txt' title 'Shorter' with lines,\\" >> ${gplt_size_cdf_ps};
        echo "    'lower-bound-size-cdf.txt' title 'Lower Bound' with lines" >> ${gplt_size_cdf_ps};
    else
        echo "" >> ${gplt_size_cdf_ps};
    fi;

    rm -f ${gplt_size_pdf_ps};
    echo "set grid" >> ${gplt_size_pdf_ps};
    echo "set size 1,1" >> ${gplt_size_pdf_ps};
    echo "set terminal postscript color" >> ${gplt_size_pdf_ps};
    echo -n "set title \"Probability Distribution Function (MAC with ${title})" >> ${gplt_size_pdf_ps};
    if [ x${refutation_analysis} = x"on" ]; then
        echo -n "\\nInstances: " >> ${gplt_size_pdf_ps};
        echo -n "${total_instances}" >> ${gplt_size_pdf_ps};
    fi;
    echo "\"" >> ${gplt_size_pdf_ps};
    echo "set logscale x" >> ${gplt_size_pdf_ps};
    echo "set logscale y" >> ${gplt_size_pdf_ps};
    echo "set xlabel 'Refutation Size'" >> ${gplt_size_pdf_ps};
    echo "set ylabel 'Probability(Refutation Size = x)'" >> ${gplt_size_pdf_ps};
    echo "plot [1:1000000][0.000001:1]\\" >> ${gplt_size_pdf_ps};
    echo -n "    'actual-size-pdf.txt' smooth bezier title 'Actual' with lines" >> ${gplt_size_pdf_ps};
    if [ x${refutation_analysis} = x"on" ]; then
        echo ",\\" >> ${gplt_size_pdf_ps};
        echo "    'shorter-size-pdf.txt' smooth bezier title 'Shorter' with lines,\\" >> ${gplt_size_pdf_ps};
        echo "    'lower-bound-size-pdf.txt' smooth bezier title 'Lower Bound' with lines" >> ${gplt_size_pdf_ps};
    else
        echo "" >> ${gplt_size_pdf_ps};
    fi;

    if [ x${refutation_analysis} = x"on" ]; then
        rm -f ${gplt_height_cdf_ps};
        echo "set grid" >> ${gplt_height_cdf_ps};
        echo "set size 1,1" >> ${gplt_height_cdf_ps};
        echo "set size ratio -1" >> ${gplt_height_cdf_ps};
        echo "set terminal postscript color" >> ${gplt_height_cdf_ps};
        echo "set title \"1 - Cumulative Distribution Function (MAC with ${title})\"" >> ${gplt_height_cdf_ps};
        echo "set logscale x" >> ${gplt_height_cdf_ps};
        echo "set logscale y" >> ${gplt_height_cdf_ps};
        echo "set xlabel 'Refutation Height'" >> ${gplt_height_cdf_ps};
        echo "set ylabel '1 - CDF'" >> ${gplt_height_cdf_ps};
        echo "plot\\" >> ${gplt_height_cdf_ps};
        echo "    'mp-actual-height-cdf.txt' title 'Actual' with linespoints,\\" >> ${gplt_height_cdf_ps};
        echo "    'mp-shorter-height-cdf.txt' title 'Shorter' with linespoints" >> ${gplt_height_cdf_ps};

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
        echo "    'mp-actual-height-pdf.txt' title 'Actual' with linespoints,\\" >> ${gplt_height_pdf_ps};
        echo "    'mp-shorter-height-pdf.txt' title 'Shorter' with linespoints" >> ${gplt_height_pdf_ps};

        rm -f ${gplt_height_size_range_ps};
        echo "set grid" >> ${gplt_height_size_range_ps};
        echo "set size 1,1" >> ${gplt_height_size_range_ps};
        echo "set terminal postscript color" >> ${gplt_height_size_range_ps};
        echo "set title \"Refutation Size Range vs. Refutation Height\\nMAC with ${title}\"" >> ${gplt_height_size_range_ps};
        echo "#set logscale x" >> ${gplt_height_size_range_ps};
        echo "set logscale y" >> ${gplt_height_size_range_ps};
        echo "set xlabel 'Refutation Height'" >> ${gplt_height_size_range_ps};
        echo "set ylabel 'Refutation Size Range'" >> ${gplt_height_size_range_ps};
        echo "plot\\" >> ${gplt_height_size_range_ps};
        echo "    'mp-actual-height-actual-size-range.txt' title 'Actual' with yerrorbars,\\" >> ${gplt_height_size_range_ps};
        echo "    'mp-shorter-height-shorter-size-range.txt' title 'Shorter' with yerrorbars" >> ${gplt_height_size_range_ps};

        rm -f ${gplt_height_size_average_ps};
        echo "set grid" >> ${gplt_height_size_average_ps};
        echo "set size 1,1" >> ${gplt_height_size_average_ps};
        echo "set terminal postscript color" >> ${gplt_height_size_average_ps};
        echo "set title \"Refutation Size Average vs. Refutation Height\\nMAC with ${title}\"" >> ${gplt_height_size_average_ps};
        echo "#set logscale x" >> ${gplt_height_size_average_ps};
        echo "set logscale y" >> ${gplt_height_size_average_ps};
        echo "set xlabel 'Refutation Height'" >> ${gplt_height_size_average_ps};
        echo "set ylabel 'Refutation Average Size'" >> ${gplt_height_size_average_ps};
        echo "plot\\" >> ${gplt_height_size_average_ps};
        echo "    'mp-actual-height-actual-size-average.txt' title 'Actual' with lines,\\" >> ${gplt_height_size_average_ps};
        echo "    'mp-shorter-height-shorter-size-average.txt' title 'Shorter' with lines" >> ${gplt_height_size_average_ps};

        rm -f ${gplt_height_size_median_ps};
        echo "set grid" >> ${gplt_height_size_median_ps};
        echo "set size 1,1" >> ${gplt_height_size_median_ps};
        echo "set terminal postscript color" >> ${gplt_height_size_median_ps};
        echo "set title \"Refutation Size Median vs. Refutation Height\\nMAC with ${title}\"" >> ${gplt_height_size_median_ps};
        echo "#set logscale x" >> ${gplt_height_size_median_ps};
        echo "set logscale y" >> ${gplt_height_size_median_ps};
        echo "set xlabel 'Refutation Height'" >> ${gplt_height_size_median_ps};
        echo "set ylabel 'Refutation Median Size'" >> ${gplt_height_size_median_ps};
        echo "plot\\" >> ${gplt_height_size_median_ps};
        echo "    'mp-actual-height-actual-size-median.txt' title 'Actual' with lines,\\" >> ${gplt_height_size_median_ps};
        echo "    'mp-shorter-height-shorter-size-median.txt' title 'Shorter' with lines" >> ${gplt_height_size_median_ps};

        rm -f ${gplt_height_size_scattered_ps};
        echo "set grid" >> ${gplt_height_size_scattered_ps};
        echo "set size 1,1" >> ${gplt_height_size_scattered_ps};
        echo "set terminal postscript color" >> ${gplt_height_size_scattered_ps};
        echo "set title \"Refutation Size Scattered vs. Refutation Height\\nMAC with ${title}\"" >> ${gplt_height_size_scattered_ps};
        echo "#set logscale x" >> ${gplt_height_size_scattered_ps};
        echo "set logscale y" >> ${gplt_height_size_scattered_ps};
        echo "set xlabel 'Refutation Height'" >> ${gplt_height_size_scattered_ps};
        echo "set ylabel 'Refutation Scattered Size'" >> ${gplt_height_size_scattered_ps};
        echo "plot\\" >> ${gplt_height_size_scattered_ps};
        echo "    'mp-actual-height-actual-size-scattered-unique.txt' title 'Actual' with lines,\\" >> ${gplt_height_size_scattered_ps};
        echo "    'mp-shorter-height-shorter-size-scattered-unique.txt' title 'Shorter' with lines" >> ${gplt_height_size_scattered_ps};

        rm -f ${gplt_depth_size_count_heatmap_ps};
        echo "set grid" >> ${gplt_depth_size_count_heatmap_ps};
        echo "set size 1,1" >> ${gplt_depth_size_count_heatmap_ps};
        echo "set terminal postscript color" >> ${gplt_depth_size_count_heatmap_ps};
        echo "set title \"Refutation Size x Refutation Depth (Count Heatmap)\\nMAC with ${title}\"" >> ${gplt_depth_size_count_heatmap_ps};
        echo "#set logscale x" >> ${gplt_depth_size_count_heatmap_ps};
        echo "set logscale y" >> ${gplt_depth_size_count_heatmap_ps};
        echo "set logs cb" >> ${gplt_depth_size_count_heatmap_ps};
        echo "set xlabel 'Refutation Depth'" >> ${gplt_depth_size_count_heatmap_ps};
        echo "set ylabel 'Refutation Size'" >> ${gplt_depth_size_count_heatmap_ps};
        echo "set pm3d map" >> ${gplt_depth_size_count_heatmap_ps};
        echo "set palette rgbformulae 32,31,30" >> ${gplt_depth_size_count_heatmap_ps};
        echo "set palette negative" >> ${gplt_depth_size_count_heatmap_ps};
        echo "set pm3d flush begin noftriangles corners2color c1" >> ${gplt_depth_size_count_heatmap_ps};
        echo "#set cbrange [1:]" >> ${gplt_depth_size_count_heatmap_ps};
        echo "splot\\" >> ${gplt_depth_size_count_heatmap_ps};
        echo "    'mp-depth-actual-size-count-heatmap.txt' title 'Actual' with pm3d" >> ${gplt_depth_size_count_heatmap_ps};

        rm -f ${gplt_depth_size_effort_heatmap_ps};
        echo "set grid" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "set size 1,1" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "set terminal postscript color" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "set title \"Refutation Size x Refutation Depth (Effort Heatmap)\\nMAC with ${title}\"" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "#set logscale x" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "set logscale y" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "set logs cb" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "set xlabel 'Refutation Depth'" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "set ylabel 'Refutation Size'" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "set pm3d map" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "set palette rgbformulae 32,31,30" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "set palette negative" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "set pm3d flush begin noftriangles corners2color c1" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "#set cbrange [1:]" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "splot\\" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "    'mp-depth-actual-size-effort-heatmap.txt' title 'Actual' with pm3d" >> ${gplt_depth_size_effort_heatmap_ps};

        rm -f ${gplt_depth_size_range_ps};
        echo "set grid" >> ${gplt_depth_size_range_ps};
        echo "set size 1,1" >> ${gplt_depth_size_range_ps};
        echo "set terminal postscript color" >> ${gplt_depth_size_range_ps};
        echo "set title \"Refutation Size Range vs. Refutation Depth\\nMAC with ${title}\"" >> ${gplt_depth_size_range_ps};
        echo "#set logscale x" >> ${gplt_depth_size_range_ps};
        echo "set logscale y" >> ${gplt_depth_size_range_ps};
        echo "set xlabel 'Refutation Depth'" >> ${gplt_depth_size_range_ps};
        echo "set ylabel 'Refutation Size Range'" >> ${gplt_depth_size_range_ps};
        echo "plot\\" >> ${gplt_depth_size_range_ps};
        echo "    'mp-depth-actual-size-range.txt' title 'Actual' with yerrorbars,\\" >> ${gplt_depth_size_range_ps};
        echo "    'mp-depth-shorter-size-range.txt' title 'Shorter' with yerrorbars" >> ${gplt_depth_size_range_ps};

        rm -f ${gplt_depth_size_average_ps};
        echo "set grid" >> ${gplt_depth_size_average_ps};
        echo "set size 1,1" >> ${gplt_depth_size_average_ps};
        echo "set terminal postscript color" >> ${gplt_depth_size_average_ps};
        echo "set title \"Refutation Average Size vs. Refutation Depth\\nMAC with ${title}\"" >> ${gplt_depth_size_average_ps};
        echo "#set logscale x" >> ${gplt_depth_size_average_ps};
        echo "set logscale y" >> ${gplt_depth_size_average_ps};
        echo "set xlabel 'Refutation Depth'" >> ${gplt_depth_size_average_ps};
        echo "set ylabel 'Refutation Average Size'" >> ${gplt_depth_size_average_ps};
        echo "plot\\" >> ${gplt_depth_size_average_ps};
        echo "    'mp-depth-actual-size-average.txt' title 'Actual' with lines,\\" >> ${gplt_depth_size_average_ps};
        echo "    'mp-depth-shorter-size-average.txt' title 'Shorter' with lines" >> ${gplt_depth_size_average_ps};

        rm -f ${gplt_depth_size_median_ps};
        echo "set grid" >> ${gplt_depth_size_median_ps};
        echo "set size 1,1" >> ${gplt_depth_size_median_ps};
        echo "set terminal postscript color" >> ${gplt_depth_size_median_ps};
        echo "set title \"Refutation Median Size vs. Refutation Depth\\nMAC with ${title}\"" >> ${gplt_depth_size_median_ps};
        echo "#set logscale x" >> ${gplt_depth_size_median_ps};
        echo "set logscale y" >> ${gplt_depth_size_median_ps};
        echo "set xlabel 'Refutation Depth'" >> ${gplt_depth_size_median_ps};
        echo "set ylabel 'Refutation Median Size'" >> ${gplt_depth_size_median_ps};
        echo "plot\\" >> ${gplt_depth_size_median_ps};
        echo "    'mp-depth-actual-size-median.txt' title 'Actual' with lines,\\" >> ${gplt_depth_size_median_ps};
        echo "    'mp-depth-shorter-size-median.txt' title 'Shorter' with lines" >> ${gplt_depth_size_median_ps};

        rm -f ${gplt_depth_size_scattered_ps};
        echo "set grid" >> ${gplt_depth_size_scattered_ps};
        echo "set size 1,1" >> ${gplt_depth_size_scattered_ps};
        echo "set terminal postscript color" >> ${gplt_depth_size_scattered_ps};
        echo "set title \"Refutation Scattered Size vs. Refutation Depth\\nMAC with ${title}\"" >> ${gplt_depth_size_scattered_ps};
        echo "#set logscale x" >> ${gplt_depth_size_scattered_ps};
        echo "set logscale y" >> ${gplt_depth_size_scattered_ps};
        echo "set xlabel 'Refutation Depth'" >> ${gplt_depth_size_scattered_ps};
        echo "set ylabel 'Refutation Scattered Size'" >> ${gplt_depth_size_scattered_ps};
        echo "plot\\" >> ${gplt_depth_size_scattered_ps};
        echo "    'mp-depth-actual-size-scattered-unique.txt' title 'Actual' with points,\\" >> ${gplt_depth_size_scattered_ps};
        echo "    'mp-depth-shorter-size-scattered-unique.txt' title 'Shorter' with points" >> ${gplt_depth_size_scattered_ps};

        rm -f ${gplt_restricted_vs_uninstantiated_average_ps};
        echo "set grid" >> ${gplt_restricted_vs_uninstantiated_average_ps};
        echo "set size 1,1" >> ${gplt_restricted_vs_uninstantiated_average_ps};
        echo "set terminal postscript color" >> ${gplt_restricted_vs_uninstantiated_average_ps};
        echo "set title \"Average Restricted # of variables vs. Uninstantiated\\nMAC with ${title}\"" >> ${gplt_restricted_vs_uninstantiated_average_ps};
        echo "#set logscale x" >> ${gplt_restricted_vs_uninstantiated_average_ps};
        echo "#set logscale y" >> ${gplt_restricted_vs_uninstantiated_average_ps};
        echo "set xlabel '# of Uninstantiated Variables'" >> ${gplt_restricted_vs_uninstantiated_average_ps};
        echo "set ylabel 'Average # of Restricted Variables'" >> ${gplt_restricted_vs_uninstantiated_average_ps};
        echo "plot\\" >> ${gplt_restricted_vs_uninstantiated_average_ps};
        echo "    'mp-restricted-vs-uninstantiated-average.txt' title 'Average Restricted vs. Uninstantiated' with lines" >> ${gplt_restricted_vs_uninstantiated_average_ps};

        rm -f ${gplt_restricted_vs_uninstantiated_median_ps};
        echo "set grid" >> ${gplt_restricted_vs_uninstantiated_median_ps};
        echo "set size 1,1" >> ${gplt_restricted_vs_uninstantiated_median_ps};
        echo "set terminal postscript color" >> ${gplt_restricted_vs_uninstantiated_median_ps};
        echo "set title \"Restricted # of variables vs. Uninstantiated\\nMAC with ${title}\"" >> ${gplt_restricted_vs_uninstantiated_median_ps};
        echo "#set logscale x" >> ${gplt_restricted_vs_uninstantiated_median_ps};
        echo "#set logscale y" >> ${gplt_restricted_vs_uninstantiated_median_ps};
        echo "set xlabel '# of Uninstantiated Variables'" >> ${gplt_restricted_vs_uninstantiated_median_ps};
        echo "set ylabel 'Median # of Restricted Variables'" >> ${gplt_restricted_vs_uninstantiated_median_ps};
        echo "plot\\" >> ${gplt_restricted_vs_uninstantiated_median_ps};
        echo "    'mp-restricted-vs-uninstantiated.txt' title 'Median Restricted vs. Uninstantiated' with lines" >> ${gplt_restricted_vs_uninstantiated_median_ps};
    else
        rm -f ${gplt_height_cdf_ps};
        echo "set grid" >> ${gplt_height_cdf_ps};
        echo "set size 1,1" >> ${gplt_height_cdf_ps};
        echo "set size ratio -1" >> ${gplt_height_cdf_ps};
        echo "set terminal postscript color" >> ${gplt_height_cdf_ps};
        echo "set title \"1 - Cumulative Distribution Function (MAC with ${title})\"" >> ${gplt_height_cdf_ps};
        echo "set logscale x" >> ${gplt_height_cdf_ps};
        echo "set logscale y" >> ${gplt_height_cdf_ps};
        echo "set xlabel 'Refutation Height'" >> ${gplt_height_cdf_ps};
        echo "set ylabel '1 - CDF'" >> ${gplt_height_cdf_ps};
        echo "plot\\" >> ${gplt_height_cdf_ps};
        echo "    'mp-actual-height-cdf.txt' title 'Actual' with linespoints" >> ${gplt_height_cdf_ps};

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
        echo "    'mp-actual-height-pdf.txt' title 'Actual' with linespoints" >> ${gplt_height_pdf_ps};

        rm -f ${gplt_height_size_range_ps};
        echo "set grid" >> ${gplt_height_size_range_ps};
        echo "set size 1,1" >> ${gplt_height_size_range_ps};
        echo "set terminal postscript color" >> ${gplt_height_size_range_ps};
        echo "set title \"Refutation Size Range vs. Refutation Height\\nMAC with ${title}\"" >> ${gplt_height_size_range_ps};
        echo "#set logscale x" >> ${gplt_height_size_range_ps};
        echo "set logscale y" >> ${gplt_height_size_range_ps};
        echo "set xlabel 'Refutation Height'" >> ${gplt_height_size_range_ps};
        echo "set ylabel 'Refutation Size Range'" >> ${gplt_height_size_range_ps};
        echo "plot\\" >> ${gplt_height_size_range_ps};
        echo "    'mp-actual-height-actual-size-range.txt' title 'Actual' with yerrorbars" >> ${gplt_height_size_range_ps};

        rm -f ${gplt_height_size_average_ps};
        echo "set grid" >> ${gplt_height_size_average_ps};
        echo "set size 1,1" >> ${gplt_height_size_average_ps};
        echo "set terminal postscript color" >> ${gplt_height_size_average_ps};
        echo "set title \"Refutation Size Average vs. Refutation Height\\nMAC with ${title}\"" >> ${gplt_height_size_average_ps};
        echo "#set logscale x" >> ${gplt_height_size_average_ps};
        echo "set logscale y" >> ${gplt_height_size_average_ps};
        echo "set xlabel 'Refutation Height'" >> ${gplt_height_size_average_ps};
        echo "set ylabel 'Refutation Average Size'" >> ${gplt_height_size_average_ps};
        echo "plot\\" >> ${gplt_height_size_average_ps};
        echo "    'mp-actual-height-actual-size-average.txt' title 'Actual' with lines" >> ${gplt_height_size_average_ps};

        rm -f ${gplt_height_size_median_ps};
        echo "set grid" >> ${gplt_height_size_median_ps};
        echo "set size 1,1" >> ${gplt_height_size_median_ps};
        echo "set terminal postscript color" >> ${gplt_height_size_median_ps};
        echo "set title \"Refutation Size Median vs. Refutation Height\\nMAC with ${title}\"" >> ${gplt_height_size_median_ps};
        echo "#set logscale x" >> ${gplt_height_size_median_ps};
        echo "set logscale y" >> ${gplt_height_size_median_ps};
        echo "set xlabel 'Refutation Height'" >> ${gplt_height_size_median_ps};
        echo "set ylabel 'Refutation Median Size'" >> ${gplt_height_size_median_ps};
        echo "plot\\" >> ${gplt_height_size_median_ps};
        echo "    'mp-actual-height-actual-size-median.txt' title 'Actual' with lines" >> ${gplt_height_size_median_ps};

        rm -f ${gplt_height_size_scattered_ps};
        echo "set grid" >> ${gplt_height_size_scattered_ps};
        echo "set size 1,1" >> ${gplt_height_size_scattered_ps};
        echo "set terminal postscript color" >> ${gplt_height_size_scattered_ps};
        echo "set title \"Refutation Size Scattered vs. Refutation Height\\nMAC with ${title}\"" >> ${gplt_height_size_scattered_ps};
        echo "#set logscale x" >> ${gplt_height_size_scattered_ps};
        echo "set logscale y" >> ${gplt_height_size_scattered_ps};
        echo "set xlabel 'Refutation Height'" >> ${gplt_height_size_scattered_ps};
        echo "set ylabel 'Refutation Scattered Size'" >> ${gplt_height_size_scattered_ps};
        echo "plot\\" >> ${gplt_height_size_scattered_ps};
        echo "    'mp-actual-height-actual-size-scattered-unique.txt' title 'Actual' with lines" >> ${gplt_height_size_scattered_ps};

        rm -f ${gplt_depth_size_count_heatmap_ps};
        echo "set grid" >> ${gplt_depth_size_count_heatmap_ps};
        echo "set size 1,1" >> ${gplt_depth_size_count_heatmap_ps};
        echo "set terminal postscript color" >> ${gplt_depth_size_count_heatmap_ps};
        echo "set title \"Refutation Size x Refutation Depth (Count Heatmap)\\nMAC with ${title}\"" >> ${gplt_depth_size_count_heatmap_ps};
        echo "#set logscale x" >> ${gplt_depth_size_count_heatmap_ps};
        echo "set logscale y" >> ${gplt_depth_size_count_heatmap_ps};
        echo "set logs cb" >> ${gplt_depth_size_count_heatmap_ps};
        echo "set xlabel 'Refutation Depth'" >> ${gplt_depth_size_count_heatmap_ps};
        echo "set ylabel 'Refutation Size'" >> ${gplt_depth_size_count_heatmap_ps};
        echo "set pm3d map" >> ${gplt_depth_size_count_heatmap_ps};
        echo "set palette rgbformulae 32,31,30" >> ${gplt_depth_size_count_heatmap_ps};
        echo "set palette negative" >> ${gplt_depth_size_count_heatmap_ps};
        echo "set pm3d flush begin noftriangles corners2color c1" >> ${gplt_depth_size_count_heatmap_ps};
        echo "#set cbrange [1:]" >> ${gplt_depth_size_count_heatmap_ps};
        echo "splot\\" >> ${gplt_depth_size_count_heatmap_ps};
        echo "    'mp-depth-actual-size-count-heatmap.txt' title 'Actual' with pm3d" >> ${gplt_depth_size_count_heatmap_ps};

        rm -f ${gplt_depth_size_effort_heatmap_ps};
        echo "set grid" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "set size 1,1" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "set terminal postscript color" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "set title \"Refutation Size x Refutation Depth (Effort Heatmap)\\nMAC with ${title}\"" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "#set logscale x" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "set logscale y" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "set logs cb" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "set xlabel 'Refutation Depth'" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "set ylabel 'Refutation Size'" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "set pm3d map" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "set palette rgbformulae 32,31,30" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "set palette negative" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "set pm3d flush begin noftriangles corners2color c1" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "#set cbrange [1:]" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "splot\\" >> ${gplt_depth_size_effort_heatmap_ps};
        echo "    'mp-depth-actual-size-effort-heatmap.txt' title 'Actual' with pm3d" >> ${gplt_depth_size_effort_heatmap_ps};

        rm -f ${gplt_depth_size_range_ps};
        echo "set grid" >> ${gplt_depth_size_range_ps};
        echo "set size 1,1" >> ${gplt_depth_size_range_ps};
        echo "set terminal postscript color" >> ${gplt_depth_size_range_ps};
        echo "set title \"Refutation Size Range vs. Refutation Depth\\nMAC with ${title}\"" >> ${gplt_depth_size_range_ps};
        echo "#set logscale x" >> ${gplt_depth_size_range_ps};
        echo "set logscale y" >> ${gplt_depth_size_range_ps};
        echo "set xlabel 'Refutation Depth'" >> ${gplt_depth_size_range_ps};
        echo "set ylabel 'Refutation Size Range'" >> ${gplt_depth_size_range_ps};
        echo "plot\\" >> ${gplt_depth_size_range_ps};
        echo "    'mp-depth-actual-size-range.txt' title 'Actual' with yerrorbars" >> ${gplt_depth_size_range_ps};

        rm -f ${gplt_depth_size_average_ps};
        echo "set grid" >> ${gplt_depth_size_average_ps};
        echo "set size 1,1" >> ${gplt_depth_size_average_ps};
        echo "set terminal postscript color" >> ${gplt_depth_size_average_ps};
        echo "set title \"Refutation Average Size vs. Refutation Depth\\nMAC with ${title}\"" >> ${gplt_depth_size_average_ps};
        echo "#set logscale x" >> ${gplt_depth_size_average_ps};
        echo "set logscale y" >> ${gplt_depth_size_average_ps};
        echo "set xlabel 'Refutation Depth'" >> ${gplt_depth_size_average_ps};
        echo "set ylabel 'Refutation Average Size'" >> ${gplt_depth_size_average_ps};
        echo "plot\\" >> ${gplt_depth_size_average_ps};
        echo "    'mp-depth-actual-size-average.txt' title 'Actual' with lines" >> ${gplt_depth_size_average_ps};

        rm -f ${gplt_depth_size_median_ps};
        echo "set grid" >> ${gplt_depth_size_median_ps};
        echo "set size 1,1" >> ${gplt_depth_size_median_ps};
        echo "set terminal postscript color" >> ${gplt_depth_size_median_ps};
        echo "set title \"Refutation Median Size vs. Refutation Depth\\nMAC with ${title}\"" >> ${gplt_depth_size_median_ps};
        echo "#set logscale x" >> ${gplt_depth_size_median_ps};
        echo "set logscale y" >> ${gplt_depth_size_median_ps};
        echo "set xlabel 'Refutation Depth'" >> ${gplt_depth_size_median_ps};
        echo "set ylabel 'Refutation Median Size'" >> ${gplt_depth_size_median_ps};
        echo "plot\\" >> ${gplt_depth_size_median_ps};
        echo "    'mp-depth-actual-size-median.txt' title 'Actual' with lines" >> ${gplt_depth_size_median_ps};

        rm -f ${gplt_depth_size_scattered_ps};
        echo "set grid" >> ${gplt_depth_size_scattered_ps};
        echo "set size 1,1" >> ${gplt_depth_size_scattered_ps};
        echo "set terminal postscript color" >> ${gplt_depth_size_scattered_ps};
        echo "set title \"Refutation Scattered Size vs. Refutation Depth\\nMAC with ${title}\"" >> ${gplt_depth_size_scattered_ps};
        echo "#set logscale x" >> ${gplt_depth_size_scattered_ps};
        echo "set logscale y" >> ${gplt_depth_size_scattered_ps};
        echo "set xlabel 'Refutation Depth'" >> ${gplt_depth_size_scattered_ps};
        echo "set ylabel 'Refutation Scattered Size'" >> ${gplt_depth_size_scattered_ps};
        echo "plot\\" >> ${gplt_depth_size_scattered_ps};
        echo "    'mp-depth-actual-size-scattered-unique.txt' title 'Actual' with points" >> ${gplt_depth_size_scattered_ps};
    fi;

    rm -f ${gplt_depth_cdf_ps};
    echo "set grid" >> ${gplt_depth_cdf_ps};
    echo "set size 1,1" >> ${gplt_depth_cdf_ps};
    echo "set size ratio -1" >> ${gplt_depth_cdf_ps};
    echo "set terminal postscript color" >> ${gplt_depth_cdf_ps};
    echo "set title \"1 - Cumulative Distribution Function (MAC with ${title})\"" >> ${gplt_depth_cdf_ps};
    echo "set logscale x" >> ${gplt_depth_cdf_ps};
    echo "set logscale y" >> ${gplt_depth_cdf_ps};
    echo "set xlabel 'Refutation Depth'" >> ${gplt_depth_cdf_ps};
    echo "set ylabel '1 - CDF'" >> ${gplt_depth_cdf_ps};
    echo "plot\\" >> ${gplt_depth_cdf_ps};
    echo "    'mp-depth-cdf.txt' notitle with linespoints" >> ${gplt_depth_cdf_ps};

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
    echo "    'mp-depth-pdf.txt' notitle with linespoints" >> ${gplt_depth_pdf_ps};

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
        if [ -s raw/00000000/instance-00000000.txt ]; then
            for i in raw/*/*.txt; do
                    egrep "no improvement|No solution" ${i} >/dev/null;
                    if [ ${?} -eq 0 ]; then
                        cat ${i} >> timeout-hard.txt;
                        hard=$((hard + 1));
                    else
                        cat ${i} >> timeout-easy.txt;
                    fi;
                    total=$((total + 1));
            done;
        fi;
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
        bzip2 --best timeout-easy.txt;
    fi;

    echo -n "Extracting the number of nodes in the actual refutations...";

    bzcat ${log} ${timeout} |
        grep "Total nodes:" |
        cut -d: -f6 | sed 's/ //g' > nodes.txt;

    # Obtain the exact depth where the solution was found.  The
    # maximum search depth is not really useful here, as the search
    # can reach, in the insoluble subtrees, depths that exceed that.
    bzcat ${log} ${timeout} |
        grep "Solution 1:" |
        cut -d[ -f5 |
        cut -d] -f1 | sed 's/ //g' > depth.txt;

    ns=`cat nodes.txt | wc -l`;
    ds=`cat depth.txt | wc -l`;

    total_instances=`expr ${ns}`;

    # Sanity checks.
    if [ ${ns} -ne ${ds} ]; then
        echo "unmatched" 1>&2;
        exit 13;
    else
        echo -n " (${total_instances} instances)";
    fi;

    # This is the complete number of nodes required to find the
    # solution, minus the depth of the solution.
    ${MERGE_EXE} nodes.txt depth.txt |
        while read n d; do
            echo "${n} - ${d} - 1"; # (max search depth + 1).
        done |
        bc -l > actual1-size.txt;

    # This is the sum of the number of nodes in all the mistake-point (sub)trees.
    bzcat ${log} ${timeout} |
        grep "Overall actual refutation nodes for mistakes:" |
        cut -d: -f6 |
        sed 's/ //g' > actual2-size.txt;

    cp actual1-size.txt actual-size.txt;

    # This is the number of mistake points (sub)trees encountered
    # when searching for the first solution.
    bzcat ${log} ${timeout} |
        grep "Total solution heuristic mistakes (solution 1)" |
        cut -d: -f6 |
        sed 's/ //g' > mistakes.txt;

    sort -g mistakes.txt | ${CDF_EXE} > mistakes-cdf.txt;
    sort -g mistakes.txt | ${PDF_EXE} > mistakes-pdf.txt;

    # FIXME: We're not counting the # of mistakes in
    # the very hard instances!
    echo " done";
}


function extractShorterRefutation
{
    echo -n "Extracting the shortest refutation data...";

    bzcat ${log} ${timeout} |
        grep "Overall shortest refutation nodes for mistakes:" |
        cut -d: -f6 |
        sed 's/ //g' > shorter-size.txt;

    echo " done";
}


function extractLowerBound
{
    # Compute the lower bound.
    echo -n "Extracting the lower bound data...";

    bzcat ${log} ${timeout} |
        grep "Overall refutation size lower bound:" |
        cut -d: -f6 |
        sed 's/ //g' > lower-bound-size.txt;

    echo " done";
}


function addBackHardInstances
{
    if [ ! -f hard-summary.txt ]; then
        return;
    fi;

    echo -n "Adding back extraordinarily hard instances...";

    local n=`cat hard-summary.txt | wc -l`;
    total_instances=$((total_instances + n));
    cat hard-summary.txt | cut -d' ' -f2 >> actual-size.txt;
    cat hard-summary.txt | cut -d' ' -f3 >> shorter-size.txt;
    cat hard-summary.txt | cut -d' ' -f4 >> lower-bound-size.txt;

    echo " done (${n})";
}


function computeMistake
{
    echo -n "Computing mistake statistics...";

    # Compute the average/mean/total number of mistakes.
    total_mistakes=`cat mistakes.txt | ${SUM_EXE} -1`;
    average_mistakes=`cat mistakes.txt | ${AVERAGE_EXE} -1`;
    median_mistakes=`cat mistakes.txt | ${MEDIAN_EXE} -1`;

    echo -n "${total_mistakes} " > mistakes-summary.txt;
    echo -n "${average_mistakes} " >> mistakes-summary.txt;
    echo "${median_mistakes} " >> mistakes-summary.txt;

    echo " done";
}


function computeRefutationSize
{
    echo -n "Computing refutation size statistics (per mistake point)...";

    # Compute the average/median refutation sizes.
    if [ x${refutation_analysis} = x"on" ]; then
        bzcat ${log} ${timeout} |
	    egrep "Refutation improvement ratios|Actual refutation's nodes/height:" |
            cut -d: -f5- | uniq -w10 > tmp.txt;
        grep "Actual" tmp.txt | cut -d: -f2 | cut -d/ -f1 > mp-actual-size.txt;
        grep "Refutation" tmp.txt | cut -d: -f2 | cut -d/ -f1 > mp-size-ratio.txt;
        ${MERGE_EXE} mp-actual-size.txt mp-size-ratio.txt |
            (while read s r; do echo "${s} * ${r} + 0.001"; done) |
            sed 's/[eE]-/*0.1^/g' | bc -l | cut -d. -f1 |
            sed 's/^$/0/g' > mp-shorter-size.txt;
    else
        cat nodes-per-depth-lists.txt |
            (while read nodes; do echo $nodes; done) |
            bc > mp-actual-size.txt;
    fi;

    # Add 1 to all the numbers, to account for the node at the top of
    # the mistake tree.
    cat mp-actual-size.txt |
        (while read n; do echo $((n + 1)); done) >\
        mp-actual-size-adjusted.txt;
    mv mp-actual-size-adjusted.txt mp-actual-size.txt;
    sort -g mp-actual-size.txt |
        ${PDF_EXE} > mp-actual-size-pdf.txt;
    sort -g mp-actual-size.txt |
        ${CDF_EXE} > mp-actual-size-cdf.txt;
    cat actual-size.txt | egrep -v '^0$' | sort -g > actual-size-non-zero.txt;
    cat actual-size-non-zero.txt | ${PDF_EXE} > actual-size-non-zero-pdf.txt;
    cat actual-size-non-zero.txt | ${CDF_EXE} > actual-size-non-zero-cdf.txt;

    if [ x${refutation_analysis} = x"on" ]; then
        # Same for mp-shorter-size.txt.
        cat mp-shorter-size.txt |
            (while read n; do echo $((n + 1)); done) >\
            mp-shorter-size-adjusted.txt;
	mv mp-shorter-size-adjusted.txt mp-shorter-size.txt;
        sort -g mp-shorter-size.txt |
            ${PDF_EXE} > mp-shorter-size-pdf.txt;
        sort -g mp-shorter-size.txt |
            ${CDF_EXE} > mp-shorter-size-cdf.txt;
        cat shorter-size.txt | egrep -v '^0$' | sort -g > shorter-size-non-zero.txt;
        cat shorter-size-non-zero.txt | ${PDF_EXE} > shorter-size-non-zero-pdf.txt;
        cat shorter-size-non-zero.txt | ${CDF_EXE} > shorter-size-non-zero-cdf.txt;
    fi;

    local mp_average_actual_size=`cat mp-actual-size.txt | ${AVERAGE_EXE} -1`;
    local mp_median_actual_size=`cat mp-actual-size.txt | ${MEDIAN_EXE} -1`;

    if [ x${refutation_analysis} = x"on" ]; then
        local mp_average_shorter_size=`cat mp-shorter-size.txt | ${AVERAGE_EXE} -1`;
        local mp_median_shorter_size=`cat mp-shorter-size.txt | ${MEDIAN_EXE} -1`;

        local asl=`cat mp-actual-size.txt | wc -l`;
        local ssl=`cat mp-shorter-size.txt | wc -l`;
        if [ ${asl} -ne ${ssl} ]; then
            echo "unmatched" 1>&2;
            exit 13;
        fi;

        echo -n "${mp_average_actual_size} " > refutations-summary.txt;
        echo -n "${mp_median_actual_size} " >> refutations-summary.txt;
        echo -n "${mp_average_shorter_size} " >> refutations-summary.txt;
        echo "${mp_median_shorter_size}" >> refutations-summary.txt;
    fi;

    rm -f tmp.txt mp-size-ratio.txt;

    echo " done";
}


function computeOptimality
{
    echo -n "Computing optimality statistics (per mistake point)...";

    local files="log.txt.bz2";
    if [ -f timeout.txt.bz2 ]; then
        files="timeout.txt.bz2 ${files}";
    fi;

    # The total number of optimally solved mistake points.
    optimal_refutations=`bzgrep 'Shortest refutation is optimal' ${files} | wc -l`;

    # The number of mistake points not optimally solved.
    non_optimal_refutations=`bzgrep 'Shortest refutation may be suboptimal' ${files} | wc -l`;

    if [ -f timeout.txt.bz2 ]; then
        # The number of mistake points whose analysis timed out, although
        # better refutations were found (i.e. non-quasi-optimal=shorter).
        shorter_refutations=`bzgrep 'analysis timed out!' timeout.txt.bz2 | wc -l`;

        # The number of mistake points whose optimality is unknown and no
        # improvements have been found.
        hard_refutations=`bzgrep 'no improvement' timeout.txt.bz2 | wc -l`;
    else
        shorter_refutations=0;
        hard_refutations=0;
    fi;

    quasi_optimal_refutations=$((non_optimal_refutations - shorter_refutations - hard_refutations));
    total_refutations=$((optimal_refutations + non_optimal_refutations));

    echo -n "${optimal_refutations} " > optimality-summary.txt;
    echo -n "${quasi_optimal_refutations} " >> optimality-summary.txt;
    echo -n "${shorter_refutations} " >> optimality-summary.txt;
    echo -n "${hard_refutations} " >> optimality-summary.txt;
    echo "${total_refutations}" >> optimality-summary.txt;

    echo " done";
}


function computeNodesPerDepth
{
    bzcat ${log} ${timeout} |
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
        sed 's/ *$//g' |
        (while read line; do echo "${line} " |
            (while read -d' ' nodes; do echo $nodes; done); done) |
        egrep -v '^$' |
        sed 's/^1+//g'\
        > nodes-per-depth-lists.txt;
}


function computeHeight
{
    echo -n "Computing height statistics (per mistake point)...";

    if [ x${refutation_analysis} = x"on" ]; then
        bzcat ${log} ${timeout} | egrep "Refutation improvement ratios|Actual refutation's nodes/height:" |
            cut -d: -f5- | uniq -w10 > tmp.txt;
        grep "Actual" tmp.txt | cut -d: -f2 | cut -d/ -f2 > mp-actual-height.txt;
        grep "Refutation" tmp.txt | cut -d: -f2 | cut -d/ -f2 > mp-height-ratio.txt;
        ${MERGE_EXE} mp-actual-height.txt mp-height-ratio.txt |
            (while read s r; do echo "${s} * ${r} + 0.001"; done) |
            sed 's/[eE]-/*0.1^/g' | bc -l | cut -d. -f1 |
            sed 's/^$/0/g' > mp-shorter-height.txt;

        rm -f tmp.txt mp-height-ratio.txt;

        local ahl=`cat mp-actual-height.txt | wc -l`;
        local shl=`cat mp-shorter-height.txt | wc -l`;
        if [ ${ahl} -ne ${shl} ]; then
            echo "unmatched" 1>&2;
            exit 13;
        fi;
    else
        # The wc -c counts the newline, which saves us from adding the extra +.
	# FIXME: Very slow, should use ${#variable} instead.
        cat nodes-per-depth-lists.txt |
            (while read nodes; do echo -n $nodes | sed 's/[^+]//g' | wc -c; done)\
            > mp-actual-height.txt;
    fi;

    echo " done";
}


function computeSizeRangePerHeight
{
    echo -n "Computing height-size statistics (per mistake point)...";

    local asl=`cat mp-actual-size.txt | wc -l`;
    local ahl=`cat mp-actual-height.txt | wc -l`;

    if [ ${asl} -ne ${ahl} ]; then
        echo "unmatched" 1>&2;
        exit 13;
    fi;

    rm -f mp-actual-height-actual-size-count.txt;
    ${MERGE_EXE} mp-actual-height.txt mp-actual-size.txt |
        sort -g -k1,1 -k2,2 |
        (ph=0; ps=0; n=0;
         while read h s; do
            if [ ${h} -ne ${ph} ]; then
                if [ ${ph} -ne 0 ]; then
                    echo ${ph} ${ps};
                fi;
                echo ${h} ${s};
                if [ ${ph} -ne 0 ]; then
                    echo ${ph} ${n} >> mp-actual-height-actual-size-count.txt;
                fi;
                n=0;
            fi;
            ph=${h}; ps=${s}; n=$((n + 1));
         done;
         if [ ${ph} -ne 0 ]; then
             echo ${ph} ${n} >> mp-actual-height-actual-size-count.txt;
         fi;
         echo ${ph} ${ps}) |
        (while read x1 y1; do
            read x2 y2;
            if [ ${y1} -eq 0 ]; then y1=1; fi;
            echo ${x1} ${y1} ${y1} ${y2};
         done) > mp-actual-height-actual-size-range.txt;

    if [ x${refutation_analysis} = x"on" ]; then
        local ssl=`cat mp-shorter-size.txt | wc -l`;
        local shl=`cat mp-shorter-height.txt | wc -l`;

        if [ ${ssl} -ne ${shl} ]; then
            echo "unmatched" 1>&2;
            exit 13;
        fi;

        rm -f mp-shorter-height-shorter-size-count.txt;
        ${MERGE_EXE} mp-shorter-height.txt mp-shorter-size.txt |
            sort -g -k1,1 -k2,2 |
            (ph=0; ps=0; n=0;
             while read h s; do
                if [ ${h} -ne ${ph} ]; then
                    if [ ${ph} -ne 0 ]; then
                        echo ${ph} ${ps};
                    fi;
                    echo ${h} ${s};
                    if [ ${ph} -ne 0 ]; then
                        echo ${ph} ${n} >> mp-shorter-height-shorter-size-count.txt;
                    fi;
                    n=0;
                fi;
                ph=${h}; ps=${s}; n=$((n + 1));
             done;
             if [ ${ph} -ne 0 ]; then
                 echo ${ph} ${n} >> mp-shorter-height-shorter-size-count.txt;
             fi;
             echo ${ph} ${ps}) |
            (while read x1 y1; do
                read x2 y2;
                if [ ${y1} -eq 0 ]; then y1=1; fi;
                echo ${x1} ${y1} ${y1} ${y2};
             done) > mp-shorter-height-shorter-size-range.txt;
    fi;

    echo " done";
}


function computeScatteredSizePerHeight
{
    echo -n "Compute scattered refutation size per height statistics...";

    ${MERGE_EXE} mp-actual-height.txt mp-actual-size.txt |
        sort -g -k1,1 -k2,2 > mp-actual-height-actual-size-scattered.txt;
    uniq\
        mp-actual-height-actual-size-scattered.txt >\
        mp-actual-height-actual-size-scattered-unique.txt;

    if [ x${refutation_analysis} = x"on" ]; then
        ${MERGE_EXE} mp-shorter-height.txt mp-shorter-size.txt |
            sort -g -k1,1 -k2,2  > mp-shorter-height-shorter-size-scattered.txt;
        uniq\
            mp-shorter-height-shorter-size-scattered.txt >\
            mp-shorter-height-shorter-size-scattered-unique.txt;
    fi;

    echo " done";
}


function computeAverageSizePerHeight
{
    echo -n "Computing average search effort per height statistics...";

    cat mp-actual-height-actual-size-scattered.txt |
        ${AVERAGE_EXE} -2 > mp-actual-height-actual-size-average.txt;

    if [ x${refutation_analysis} = x"on" ]; then
        cat mp-shorter-height-shorter-size-scattered.txt |
            ${AVERAGE_EXE} -2 > mp-shorter-height-shorter-size-average.txt;
    fi;

    echo " done";
}


function computeMedianSizePerHeight
{
    echo -n "Computing median search effort per height statistics...";

    cat mp-actual-height-actual-size-scattered.txt |
        ${MEDIAN_EXE} -2 > mp-actual-height-actual-size-median.txt;

    if [ x${refutation_analysis} = x"on" ]; then
        cat mp-shorter-height-shorter-size-scattered.txt |
            ${MEDIAN_EXE} -2 > mp-shorter-height-shorter-size-median.txt;
    fi;

    echo " done";
}


function computeDepth
{
    echo -n "Computing depth statistics (per mistake point)...";

    if [ x${refutation_analysis} = x"on" ]; then
        bzcat ${log} ${timeout} | egrep "Mistake" |
            cut -d: -f5- | sed 's/.*occurrence_depth=//' |
            cut -d' ' -f1 > mp-depth.txt;

        adl=`cat mp-depth.txt | wc -l`;
        asl=`cat mp-actual-size.txt | wc -l`;
        ssl=`cat mp-shorter-size.txt | wc -l`;
        if [ ${adl} -ne ${asl} -o ${adl} -ne ${ssl} ]; then
            echo "unmatched" 1>&2;
            exit 13;
        fi;
    else
        cat nodes-per-depth.txt |
            sed 's/\[[0-9]\+| 1\]//g' |
            sed 's/^ *//g' |
            sed 's/\[\([0-9]\+\)|[^]]\+\]/\1/g' |
            sed 's/ *$//g' |
            (while read line; do echo "${line} " |
                (while read -d' ' depth; do echo ${depth}; done); done) |
            egrep -v '^$'\
            > mp-depth.txt;

        adl=`cat mp-depth.txt | wc -l`;
        asl=`cat mp-actual-size.txt | wc -l`;
        if [ ${adl} -ne ${asl} ]; then
            echo "unmatched" 1>&2;
            exit 13;
        fi;
    fi;

    echo " done";
}


function computeRatios
{
    echo -n "Computing refutation ratios...";

    ${MERGE_EXE} shorter-size.txt actual-size.txt > ratios.txt;
    ${MERGE_EXE} mp-shorter-size.txt mp-actual-size.txt > mp-ratios.txt;

    cat mp-ratios.txt |
        (while read a b; do if [ $a -gt 0 ]; then echo "$b / $a"; else echo "1"; fi; done) |
        bc -l | cut -d. -f1 |
        sed 's/ //g' > mp-ratios-explicit.txt;

    sort -g mp-ratios-explicit.txt |
        ~/src/csp/optimized/examples/csp_cdf > mp-ratios-explicit-cdf.txt;

    echo " done";
}


function computeSizeRangePerDepth
{
    echo -n "Computing size range per depth statistics (per mistake point)...";

    ${MERGE_EXE} mp-depth.txt mp-actual-size.txt\
        > tmp-depth-actual-size-range.txt;

    rm -f mp-depth-actual-size-count.txt;
    cat tmp-depth-actual-size-range.txt |
        sort -g -k1,1 -k2,2 |
        (ph=0; ps=0; n=0;
         while read h s; do
            if [ ${h} -ne ${ph} ]; then
                if [ ${ph} -ne 0 ]; then
                    echo ${ph} ${ps};
                fi;
                echo ${h} ${s};
                if [ ${ph} -ne 0 ]; then
                    echo ${ph} ${n} >> mp-depth-actual-size-count.txt;
                fi;
                n=0;
            fi;
            ph=${h}; ps=${s}; n=$((n + 1));
         done;
         if [ ${ph} -ne 0 ]; then
             echo ${ph} ${n} >> mp-depth-actual-size-count.txt;
         fi;
         echo ${ph} ${ps}) |
        (while read x1 y1; do
            read x2 y2;
            if [ ${y1} -eq 0 ]; then y1=1; fi;
            echo ${x1} ${y1} ${y1} ${y2};
         done) > mp-depth-actual-size-range.txt;
    rm -f tmp-depth-actual-size-range.txt;

    if [ x${refutation_analysis} = x"on" ]; then
        ${MERGE_EXE} mp-depth.txt mp-shorter-size.txt\
            > tmp-depth-shorter-size-range.txt;

        rm -f mp-depth-shorter-size-count.txt;
        cat tmp-depth-shorter-size-range.txt |
            sort -g -k1,1 -k2,2 |
            (ph=0; ps=0; n=0;
             while read h s; do
                if [ ${h} -ne ${ph} ]; then
                    if [ ${ph} -ne 0 ]; then
                        echo ${ph} ${ps};
                    fi;
                    echo ${h} ${s};
                    if [ ${ph} -ne 0 ]; then
                        echo ${ph} ${n} >> mp-depth-shorter-size-count.txt;
                    fi;
                    n=0;
                fi;
                ph=${h}; ps=${s}; n=$((n + 1));
             done;
             if [ ${ph} -ne 0 ]; then
                 echo ${ph} ${n} >> mp-depth-shorter-size-count.txt;
             fi;
             echo ${ph} ${ps}) |
            (while read x1 y1; do
                read x2 y2;
                if [ ${y1} -eq 0 ]; then y1=1; fi;
                echo ${x1} ${y1} ${y1} ${y2};
             done) > mp-depth-shorter-size-range.txt;
        rm -f tmp-depth-shorter-size-range.txt;
    fi;

    echo " done";
}


function computeScatteredSizePerDepth
{
    echo -n "Compute scattered refutation size per depth statistics...";

    ${MERGE_EXE} mp-depth.txt mp-actual-size.txt |
        sort -g -k1,1 -k2,2 > mp-depth-actual-size-scattered.txt;
    uniq\
        mp-depth-actual-size-scattered.txt >\
        mp-depth-actual-size-scattered-unique.txt;

    if [ x${refutation_analysis} = x"on" ]; then
        ${MERGE_EXE} mp-depth.txt mp-shorter-size.txt |
            sort -g -k1,1 -k2,2  > mp-depth-shorter-size-scattered.txt;
        uniq\
            mp-depth-shorter-size-scattered.txt >\
            mp-depth-shorter-size-scattered-unique.txt;
    fi;

    echo " done";
}


function computeAverageSizePerDepth
{
    echo -n "Computing average search effort per depth statistics...";

    cat mp-depth-actual-size-scattered.txt |
        ${AVERAGE_EXE} -2 > mp-depth-actual-size-average.txt;
    > mp-depth-actual-size-average-1.txt;
    cat mp-depth-actual-size-average.txt |
        while read a b; do echo "$a $b 1" >> mp-depth-actual-size-average-1-0.txt; done;
    cat mp-depth-actual-size-average-1-0.txt |
        sed 's/ 0 / 0.00000001 /g' > mp-depth-actual-size-average-1.txt;
    rm -f mp-depth-actual-size-average-1-0.txt;

    if [ x${refutation_analysis} = x"on" ]; then
        cat mp-depth-shorter-size-scattered.txt |
            ${AVERAGE_EXE} -2 > mp-depth-shorter-size-average.txt;
        > mp-depth-shorter-size-average-1.txt;
        cat mp-depth-shorter-size-average.txt |
            while read a b; do echo "$a $b 1" >> mp-depth-shorter-size-average-1-0.txt; done;
        cat mp-depth-shorter-size-average-1-0.txt |
            sed 's/ 0 / 0.00000001 /g' > mp-depth-shorter-size-average-1.txt;
        rm -f mp-depth-shorter-size-average-1-0.txt;
    fi;

    echo " done";
}


function computeMedianSizePerDepth
{
    echo -n "Computing median search effort per depth statistics...";

    cat mp-depth-actual-size-scattered.txt |
        ${MEDIAN_EXE} -2 > mp-depth-actual-size-median.txt;

    > mp-depth-actual-size-median-1.txt;
    cat mp-depth-actual-size-median.txt |
        while read a b; do echo "$a $b 1" >> mp-depth-actual-size-median-1-0.txt; done;
    cat mp-depth-actual-size-median-1-0.txt |
        sed 's/ 0 / 0.00000001 /g' > mp-depth-actual-size-median-1.txt;
    rm -f mp-depth-actual-size-median-1-0.txt;

    if [ x${refutation_analysis} = x"on" ]; then
        cat mp-depth-shorter-size-scattered.txt |
            ${MEDIAN_EXE} -2 > mp-depth-shorter-size-median.txt;
        > mp-depth-shorter-size-median-1.txt;
        cat mp-depth-shorter-size-median.txt |
            while read a b; do echo "$a $b 1" >> mp-depth-shorter-size-median-1-0.txt; done;
        cat mp-depth-shorter-size-median-1-0.txt |
            sed 's/ 0 / 0.00000001 /g' > mp-depth-shorter-size-median-1.txt;
        rm -f mp-depth-shorter-size-median-1-0.txt;
    fi;

    echo " done";
}


function computeSizeDepthCountHeatmap
{
    echo -n "Computing count heatmap...";

    total=`cat mp-depth-actual-size-scattered.txt | wc -l`;
    cat mp-depth-actual-size-scattered.txt |
        ${HEATMAP_EXE} -c -f ${total} >\
        mp-depth-actual-size-count-heatmap.txt;

    echo " done";
}


function computeSizeDepthEffortHeatmap
{
    echo -n "Computing effort heatmap...";

    effort=`cat mp-actual-size.txt | ${SUM_EXE} -1`;
    cat mp-depth-actual-size-scattered.txt |
        ${HEATMAP_EXE} -e -f ${effort} >\
        mp-depth-actual-size-effort-heatmap.txt;

    echo " done";
}


function computeRestrictedVsUninstantiated
{
    bzgrep "estricting" log.txt.bz2 |
        sed 's/.\+to \([0-9]\+\).\+out of \([0-9]\+\).\+/\1 \2/g' |
        sort -g -k1,1 -k2,2 > mp-restricted-vs-uninstantiated.txt;

    cat mp-restricted-vs-uninstantiated.txt |
        ${AVERAGE_EXE} -2 >\
        mp-restricted-vs-uninstantiated-average.txt;

    cat mp-restricted-vs-uninstantiated.txt |
        ${MEDIAN_EXE} -2 >\
        mp-restricted-vs-uninstantiated-median.txt;

    rm -f tmp.txt;
}


function plotData
{
    echo -n "Plotting MAC with ${experiment}...";

    sort -g actual-size.txt | ${CDF_EXE} > actual-size-cdf.txt;
    if [ -s shorter-size.txt ]; then
        sort -g shorter-size.txt | ${CDF_EXE} > shorter-size-cdf.txt;
    fi;
    if [ -s lower-bound-size.txt ]; then
        sort -g lower-bound-size.txt | ${CDF_EXE} > lower-bound-size-cdf.txt;
    fi;
    gnuplot ${gplt_size_cdf_ps} > ${experiment}-size-cdf.ps;

    cat actual-size.txt | ${PDF_EXE} > actual-size-pdf.txt;
    if [ -s shorter-size.txt ]; then
        cat shorter-size.txt | ${PDF_EXE} > shorter-size-pdf.txt;
    fi;
    if [ -s lower-bound-size.txt ]; then
        cat lower-bound-size.txt | ${PDF_EXE} > lower-bound-size-pdf.txt;
    fi;
    gnuplot ${gplt_size_pdf_ps} > ${experiment}-size-pdf.ps;

    if [ -s mp-actual-height.txt ]; then
        sort -g mp-actual-height.txt | ${CDF_EXE} > mp-actual-height-cdf.txt;
        cat mp-actual-height.txt | ${PDF_EXE} > mp-actual-height-pdf.txt;

        if [ x${refutation_analysis} = x"on" ]; then
            sort -g mp-shorter-height.txt | ${CDF_EXE} > mp-shorter-height-cdf.txt;
            cat mp-shorter-height.txt | ${PDF_EXE} > mp-shorter-height-pdf.txt;
        fi;

        gnuplot ${gplt_height_cdf_ps} > ${experiment}-height-cdf.ps;
        gnuplot ${gplt_height_pdf_ps} > ${experiment}-height-pdf.ps;

        gnuplot ${gplt_height_size_range_ps} > ${experiment}-height-size-range.ps;
        gnuplot ${gplt_height_size_average_ps} > ${experiment}-height-size-average.ps;
        gnuplot ${gplt_height_size_median_ps} > ${experiment}-height-size-median.ps;
        gnuplot ${gplt_height_size_scattered_ps} > ${experiment}-height-size-scattered.ps;
    fi;

    if [ -s mp-depth.txt ]; then
        sort -g mp-depth.txt | ${CDF_EXE} > mp-depth-cdf.txt;
        cat mp-depth.txt | ${PDF_EXE} > mp-depth-pdf.txt;

        gnuplot ${gplt_depth_cdf_ps} > ${experiment}-depth-cdf.ps;
        gnuplot ${gplt_depth_pdf_ps} > ${experiment}-depth-pdf.ps;

        gnuplot ${gplt_depth_size_count_heatmap_ps} > ${experiment}-depth-size-count-heatmap.ps;
        gnuplot ${gplt_depth_size_effort_heatmap_ps} > ${experiment}-depth-size-effort-heatmap.ps;
        gnuplot ${gplt_depth_size_range_ps} > ${experiment}-depth-size-range.ps;
        gnuplot ${gplt_depth_size_average_ps} > ${experiment}-depth-size-average.ps;
        gnuplot ${gplt_depth_size_median_ps} > ${experiment}-depth-size-median.ps;
        gnuplot ${gplt_depth_size_scattered_ps} > ${experiment}-depth-size-scattered.ps;
    fi;

    if [ -s mp-restricted-vs-uninstantiated.txt ]; then
        gnuplot ${gplt_restricted_vs_uninstantiated_average_ps} >\
            ${experiment}-restricted-vs-uninstantiated-average.ps;
        gnuplot ${gplt_restricted_vs_uninstantiated_median_ps} >\
            ${experiment}-restricted-vs-uninstantiated-median.ps;
    fi;

    echo " done";
}


function createPDFs
{
    echo -n "Creating PDFs...";

    for i in *.ps; do
        ps2pdf "$i";
    done;

    echo " done";
}

grep -- '--ra' experiment.conf >/dev/null;
if [ $? -eq 0 ]; then
    refutation_analysis="on";
else
    refutation_analysis="off";
fi;

filterOutHardInstances;
extractActualData;

if [ x${refutation_analysis} = x"on" ]; then
    extractShorterRefutation;
    extractLowerBound;
    addBackHardInstances;

    # Compute various statistics.
    computeMistake;
    computeRefutationSize;
    computeOptimality;
else
    # Compute depth/height statistics for just actual.
    # Note that this is done using a completely different method,
    # i.e. by extracting data from the --nodes flag.
    computeNodesPerDepth;
    computeRefutationSize;
fi;

computeHeight;
computeSizeRangePerHeight;
computeScatteredSizePerHeight;
computeAverageSizePerHeight;
computeMedianSizePerHeight;
computeDepth;
computeRatios;
computeSizeRangePerDepth;
computeScatteredSizePerDepth;
computeAverageSizePerDepth;
computeMedianSizePerDepth;
computeSizeDepthCountHeatmap;
computeSizeDepthEffortHeatmap;
computeRestrictedVsUninstantiated;

# Plot the results.
createGPLTs;
plotData;
createPDFs;
