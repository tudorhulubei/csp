#! /bin/sh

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

log="log.txt.gz";
timeout="timeout.txt.gz";
timeout_early="timeout-early.txt.gz";
tmp="tmp.txt";

rm -f ${tmp};

if [ -f "experiment.conf" ]; then
    . experiment.conf;
else
    echo "csp_experiment.sh: experiment.conf not found; aborted" 1>&2;
    exit 13;
fi;

if [ x"${SEED}" != x"" ]; then
    same_seed="on";
else
    same_seed="off";
fi;

run=`${ZCAT_EXE} ${log} ${timeout} 2>/dev/null | grep RNG | wc -l`;
bad=`${ZCAT_EXE} ${timeout} 2>/dev/null | grep "No solution" | wc -l`;
run=`expr ${run} - ${bad}`;
while true; do
    rm -f ${tmp};
    run=`expr ${run} + 1`;
    if [ ${run} -gt ${RUNS} ]; then break; fi;
    echo -n "${run}: ";
    if [ x${same_seed} = x"off" ]; then
        SEED=`(date +%H%M%S%N && hostname)|md5sum|cut -d' ' -f1|cut -c 1-8|tr [:lower:] [:upper:]|(echo "ibase=16"; cat)|bc`;
    else
        ENGINE_SEED=`(date +%H%M%S%N && hostname)|md5sum|cut -d' ' -f1|cut -c 1-8|tr [:lower:] [:upper:]|(echo "ibase=16"; cat)|bc`;
        OPTIONS="${OPTIONS} --engine-seed=${ENGINE_SEED}";
    fi;
    ${EXE} ${OPTIONS} -s${SEED} > ${tmp} 2>&1;
    grep "No solutions" ${tmp} > /dev/null;
    if [ $? -eq 0 ]; then
        run=`expr ${run} - 1`;
        echo -n "no solutions";
        grep "timed out" ${tmp} >/dev/null;
        if [ $? -eq 0 ]; then
            cat ${tmp} | grep -v 'hecksums do not match' | grep -v 'Computed:' | grep -v 'Expected:' | gzip --best >> ${timeout_early};
            echo " (timed out)";
        else
            echo;
        fi;
        continue;
    fi;
    grep "timed out" ${tmp} >/dev/null;
    if [ $? -eq 0 ]; then
        grep -v '/ETC:' ${tmp} | grep -v 'hecksums do not match' | grep -v 'Computed:' | grep -v 'Expected:' | gzip --best >> ${timeout};
        echo "timed out";
        continue;
    fi;
    grep "Total heuristic mistakes: 0" ${tmp} >/dev/null;
    if [ $? -eq 0 ]; then
        echo "trivial";
    else
        echo "ok";
    fi;
    grep -v '/ETC:' ${tmp} | grep -v 'hecksums do not match' | grep -v 'Computed:' | grep -v 'Expected:' | gzip --best >> ${log};
done;
