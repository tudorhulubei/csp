#! /bin/sh


function compute
{
    for heuristic in random min-domwdeg; do
        for i in "${ROOT}/random/17x8/heavy-tails/cache/k-way+bc+${heuristic}-17-8-0.84-[0.015625-0.25]-instances/"*; do
            plane=`echo "$i" | sed 's/.\+\/\(.\+\)/\1/g'`;
            echo -n "${heuristic}/${plane}";
            mkdir -p "random/17x8/heavy-tails/${heuristic}/${plane}";
    
    	    find "${i}" -name "*.gz" -print | xargs ${ZCAT_EXE} |
                grep "Total nodes:" |
                cut -d: -f6 |
                sed 's/ //g' > "random/17x8/heavy-tails/${heuristic}/${plane}/nodes.txt";
    
            # Obtain the exact depth where the solution was found.  The
            # maximum search depth is not really useful here, as the search
            # can reach, in the insoluble subtrees, depths that exceed that.
    	    find "${i}" -name "*.gz" -print | xargs ${ZCAT_EXE} |
                grep "Total nodes (solution 1):" |
                cut -d[ -f5 |
                cut -d] -f1 |
                sed 's/ //g' > "random/17x8/heavy-tails/${heuristic}/${plane}/depth.txt";
    
            ns=`cat "random/17x8/heavy-tails/${heuristic}/${plane}/nodes.txt" | wc -l`;
            ds=`cat "random/17x8/heavy-tails/${heuristic}/${plane}/depth.txt" | wc -l`;
    
            total_instances=`expr ${ns}`;
    
            # Sanity checks.
            if [ ${ns} -ne ${ds} ]; then
                echo " unmatched" 1>&2;
                exit 13;
            else
                echo -n " (${total_instances} instances)";
            fi;
    
            # This is the complete number of nodes required to find the
            # solution, minus the depth of the solution.
            csp_merge\
                "random/17x8/heavy-tails/${heuristic}/${plane}/nodes.txt"\
                "random/17x8/heavy-tails/${heuristic}/${plane}/depth.txt" |
                while read n d; do
                    echo "${n} - ${d} - 1"; # (max search depth + 1).
                done |
                bc -l > "random/17x8/heavy-tails/${heuristic}/${plane}/actual-size.txt";
    
            sort -g "random/17x8/heavy-tails/${heuristic}/${plane}/actual-size.txt" |
                csp_cdf > "random/17x8/heavy-tails/${heuristic}/${plane}/actual-size-cdf.txt";
    	echo " done";
        done;
    done;
}


ROOT="~/Experiments";
OS=`uname -s`;
if [ $OS = "Darwin" ]; then
    # Just in case...
    which gzcat > /dev/null;
    if [ $? -ne 0 ]; then
        ZCAT_EXE="zcat";
    else
        ZCAT_EXE="gzcat";
    fi;
else
    ZCAT_EXE="zcat";
fi;

echo -n "This will take a while.  Are you sure? (y/n) ";
read answer;
if [ x"${answer}" = x"y" -o x"${answer}" = "Y" ]; then
    compute;
fi;

echo -n "Plotting...";
echo -n " PS";
gnuplot random-17x8-random-nodes-cdf.gplt > random-17x8-random-nodes-cdf.ps;
gnuplot random-17x8-min-domwdeg-nodes-cdf.gplt > random-17x8-min-domwdeg-nodes-cdf.ps;
echo -n " EPSI";
ps2epsi random-17x8-random-nodes-cdf.ps;
ps2epsi random-17x8-min-domwdeg-nodes-cdf.ps;
echo -n " PDF";
epstopdf random-17x8-random-nodes-cdf.ps;
epstopdf random-17x8-min-domwdeg-nodes-cdf.ps;
echo;
