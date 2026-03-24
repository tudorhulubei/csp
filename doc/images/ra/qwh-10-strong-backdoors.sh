#! /bin/sh

ROOT=~/Experiments;

function compute
{
    local hybrid="${1}";
    local valoh="${2}";
    local varoh="${3}";

    echo -n "Creating randomly restricted variables data for ${hybrid}/${valoh}/${varoh}...";

    mkdir -p "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}";

    ls\
        "${ROOT}/qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/log.txt.bz2"\
        "${ROOT}/qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/timeout.txt.bz2"\
        2>/dev/null |
        xargs bzcat |
        egrep "Mistake|estricting" |
        cut -d: -f5- |
	sed 's/.*uninstantiated_variables=\([0-9]\+\).*/UVs: \1/g' |
	sed 's/.* to \([0-9]\+\).*/RVs: \1/g' |
	tee "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/tmp.txt" |
        while read line; do
            echo "$line" | grep "RVs:" >/dev/null;
    	    if [ $? -eq 0 ]; then
    	        echo "$line $pline";
    	    else
    	        pline=$line;
    	    fi;
        done |
        sed 's/[UR]Vs: //g' |
	tee "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/variables-scattered.txt" |
        sort -g -k1,1 -k2,2 |
        csp_heatmap -c -l 90 >\
            "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/variables-heatmap.txt";

    grep UVs: "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/tmp.txt" |
        cut -d' ' -f2 >\
	    "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/nuv.txt";
    rm -f "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/tmp.txt";

    rm -f "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/nsrv.txt";
    rm -f "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/nirv.txt";
    ls\
	"${ROOT}/qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/log.txt.bz2"\
	"${ROOT}/qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/timeout.txt.bz2"\
        2>/dev/null |
        xargs bzcat |
        egrep "Shorter refutation's variables|Actual refutation's variables" |
        cut -d: -f5- |
        cut -d: -f1 |
        (read actual_line; nl=$?;
         while [ $nl -eq 0 ]; do
            ns=0; shorter_line="";
            while read shorter_line; do
                echo "$shorter_line" | grep Shorter >/dev/null;
                if [ $? -eq 0 ]; then
                    s=`echo "$shorter_line" | cut -d'(' -f2 | cut -d')' -f1`;
                else
                    break;
                fi;
                ns=$((ns+1));
            done;
            if [ x"$shorter_line" = x"" ]; then nl=1; fi;
            a=`echo "$actual_line" | cut -d'(' -f2 | cut -d')' -f1`;
            if [ $ns -ne 0 ]; then
                echo "$s" >> "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/nsrv.txt";
                echo "$a" >> "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/nirv.txt";
            else
                echo "$a" >> "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/nsrv.txt";
                echo "$a" >> "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/nirv.txt";
            fi;
            actual_line="$shorter_line";
         done;)

    csp_merge\
        "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/nsrv.txt"\
	"qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/nirv.txt" |
        sort -g -k1,1 -k2,2 |
	csp_heatmap -c -l 90 >\
	    "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/nsirv-heatmap.txt";

    ls\
        "${ROOT}/qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/log.txt.bz2"\
        "${ROOT}/qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/timeout.txt.bz2"\
        2>/dev/null |
        xargs bzcat |
        egrep "Refutation improvement ratios|Actual refutation's nodes/height:" |
        cut -d: -f5- | 
	uniq -w10 >\
	    "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/tmp.txt";
    grep "Actual" "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/tmp.txt" |
        cut -d: -f2 |
        cut -d/ -f1 > "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/mp-actual-size.txt";
    grep "Refutation" "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/tmp.txt" |
        cut -d: -f2 |
	cut -d/ -f1 > "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/mp-size-ratio.txt";
    csp_merge\
        "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/mp-actual-size.txt"\
	"qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/mp-size-ratio.txt" |
        (while read s r; do echo "${s} * ${r} + 0.001"; done) |
            sed 's/[eE]-/*0.1^/g' |
	    bc -l |
	    cut -d. -f1 |
            sed 's/^$/0/g' >\
	        "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/ors.txt";
    rm -f "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/tmp.txt";
    rm -f "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/mp-size-ratio.txt";
    mv\
        "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/mp-actual-size.txt"\
        "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/ars.txt";

    csp_merge\
	"qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/nsrv.txt"\
	"qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/nuv.txt" |
        (while read a b; do if [ $a -eq $b ]; then echo 1; else echo "$a / $b"; fi; done) |
        bc -l > "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/nsrv-nuv-ratio.txt";

    csp_merge\
	"qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/ars.txt"\
	"qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/ors.txt" |
        (while read a b; do echo "$((a-b))"; done) >\
	"qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/ars-ors-diff.txt";

    csp_merge\
        "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/nsrv-nuv-ratio.txt"\
        "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/ars-ors-diff.txt" |
        sort -g -k1,1 -k2,2 |
        csp_median -2 >\
	    "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/nsrv-nuv-ratio-median-ars-ors-diff.txt";
    csp_merge\
        "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/nsrv-nuv-ratio.txt"\
        "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/ars-ors-diff.txt" |
        sort -g -k1,1 -k2,2 |
        csp_average -2 >\
	    "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/nsrv-nuv-ratio-average-ars-ors-diff.txt";

    csp_merge\
        "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/nsrv-nuv-ratio.txt"\
        "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/ors.txt" |
        sort -g -k1,1 -k2,2 |
        csp_median -2 >\
	    "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/nsrv-nuv-ratio-median-ors.txt";
    csp_merge\
        "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/nsrv-nuv-ratio.txt"\
        "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/ors.txt" |
        sort -g -k1,1 -k2,2 |
        csp_average -2 >\
	    "qwh/10/modelling/restricted/${hybrid}/${valoh}/${varoh}/nsrv-nuv-ratio-average-ors.txt";

    echo " done";
}

echo -n "This will take a while.  Are you sure? (y/n) ";
read answer;
if [ x"${answer}" = x"y" -o x"${answer}" = "Y" ]; then
    for hybrid in 0 2 4 8; do
        for valoh in max-conflicts random min-conflicts; do
            for varoh in brelaz min-domain min-domddeg min-domwdeg; do
                compute hybrid=${hybrid} ${valoh} ${varoh};
	    done;
        done;
    done;
fi;

echo -n "Plotting...";
echo -n " PS";
gnuplot qwh-10-restricted-variables-heatmap.gplt > qwh-10-restricted-variables-heatmap.ps;
gnuplot qwh-10-participating-variables-heatmap.gplt > qwh-10-participating-variables-heatmap.ps;
gnuplot qwh-10-heavy-tails-factors-average.gplt > qwh-10-heavy-tails-factors-average.ps;
gnuplot qwh-10-heavy-tails-factors-median.gplt > qwh-10-heavy-tails-factors-median.ps;
echo -n " EPSI";
ps2epsi qwh-10-restricted-variables-heatmap.ps;
ps2epsi qwh-10-participating-variables-heatmap.ps;
ps2epsi qwh-10-heavy-tails-factors-average.ps;
ps2epsi qwh-10-heavy-tails-factors-median.ps;
echo -n " PDF";
epstopdf qwh-10-restricted-variables-heatmap.ps;
epstopdf qwh-10-participating-variables-heatmap.ps;
epstopdf qwh-10-heavy-tails-factors-average.ps;
epstopdf qwh-10-heavy-tails-factors-median.ps;
echo;
