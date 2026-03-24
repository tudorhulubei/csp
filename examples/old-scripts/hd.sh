#! /bin/bash


MAX_SOLUTIONS=10000;

. common-run.conf;

DENSITY_BEGIN=${RANGE_BEGIN};
DENSITY_END=${RANGE_END};
DENSITY_GRANULARITY=${GRANULARITY};
TIGHTNESS_BEGIN=${TIGHTNESS_RANGE_BEGIN};
TIGHTNESS_END=${TIGHTNESS_RANGE_END};


if [ -x ./${PROBLEM} ]; then CSP_PROBLEM="./${PROBLEM}"; else
if [ -x ../${PROBLEM} ]; then CSP_PROBLEM="../${PROBLEM}"; else
if [ -x ../../${PROBLEM} ]; then CSP_PROBLEM="../../${PROBLEM}"; else
if [ -x ../../../${PROBLEM} ]; then CSP_PROBLEM="../../../${PROBLEM}"; else
if [ -x ../../../../${PROBLEM} ]; then CSP_PROBLEM="../../../../${PROBLEM}"; fi; fi; fi; fi; fi


# The file storing the resulting heuristic quality data.
HQD="hqd.txt";
# The file storing the resulting global heuristic quality average.
GHQA="ghqa.txt";

GLOBAL_AVERAGE=0;
TOTAL_INSTANCES=0;
TIGHTNESS="${TIGHTNESS_BEGIN}";
> ${HQD};
while true; do
    gt=`echo "${TIGHTNESS} > ${TIGHTNESS_END}" | bc`;
    if [ ${gt} -eq 1 ]; then
        break;
    fi
    TIGHTNESS_STRING=`printf "%.8f" ${TIGHTNESS}`;
    if [ -d ${TIGHTNESS_STRING} ]; then
        cd "${TIGHTNESS_STRING}" >/dev/null;
        . common-run.conf;
        . k-way+ac3-run.conf;
        DENSITY_BEGIN=${RANGE_BEGIN};
        DENSITY_END=${RANGE_END};
        DENSITY_GRANULARITY=${GRANULARITY};
        TIGHTNESS_BEGIN=${TIGHTNESS_RANGE_BEGIN};
        TIGHTNESS_END=${TIGHTNESS_RANGE_END};
        DENSITY="${DENSITY_BEGIN}";
        while true; do
            gt=`echo "${DENSITY} > ${DENSITY_END}" | bc`;
            if [ ${gt} -eq 1 ]; then
                break;
            fi
            DENSITY_STRING=`printf "%.8f" ${DENSITY}`;
            AVERAGE=0;
            if [ -f "problems/${EXPERIMENT2D_NAME}/problem-${DENSITY_STRING}-${TIGHTNESS_STRING}-00000000-pd.txt.gz" ]; then
                echo -n "${TIGHTNESS_STRING}/${DENSITY_STRING}";
                INSTANCE=`printf %08d 0`;
                while true; do
                    if [ ! -f "problems/${EXPERIMENT2D_NAME}/problem-${DENSITY_STRING}-${TIGHTNESS_STRING}-${INSTANCE}-pd.txt.gz" ]; then
                        break;
                    fi
                    echo -n " ${INSTANCE}";
                    s=`zcat "solutions/${EXPERIMENT2D_NAME}/solutions-${DENSITY_STRING}-${TIGHTNESS_STRING}-${INSTANCE}-ps.txt.gz" | wc -l`;
		    if [ ${s} -eq ${MAX_SOLUTIONS} ]; then
			INSTANCE_AVERAGE=1;
		    else
                        grep Total/Real "log-${DENSITY_STRING}-${TIGHTNESS_STRING}-${INSTANCE}.txt" >/dev/null 2>&1;
                        if [ $? -ne 0 -o\
                             "log-${DENSITY_STRING}-${TIGHTNESS_STRING}-${INSTANCE}.txt" -ot\
                             "problems/${EXPERIMENT2D_NAME}/problem-${DENSITY_STRING}-${TIGHTNESS_STRING}-${INSTANCE}-pd.txt.gz" ]; then
                            gunzip -c "problems/${EXPERIMENT2D_NAME}/problem-${DENSITY_STRING}-${TIGHTNESS_STRING}-${INSTANCE}-pd.txt.gz" >\
                                      "problems/${EXPERIMENT2D_NAME}/problem-${DENSITY_STRING}-${TIGHTNESS_STRING}-${INSTANCE}-pd.txt";
                            gunzip -c "solutions/${EXPERIMENT2D_NAME}/solutions-${DENSITY_STRING}-${TIGHTNESS_STRING}-${INSTANCE}-ps.txt.gz" >\
                                      "solutions/${EXPERIMENT2D_NAME}/solutions-${DENSITY_STRING}-${TIGHTNESS_STRING}-${INSTANCE}-ps.txt";
                            ../${CSP_PROBLEM}\
                                -d mc -f ac3 -h min-domain/degree-variable -h dynamic-min-conflicts-value:1::on\
                                -h random-variable -h random-value -q\
                                --load-problem="problems/${EXPERIMENT2D_NAME}/problem-${DENSITY_STRING}-${TIGHTNESS_STRING}-${INSTANCE}"\
                                --load-solutions="solutions/${EXPERIMENT2D_NAME}/solutions-${DENSITY_STRING}-${TIGHTNESS_STRING}-${INSTANCE}"\
                                > "log-${DENSITY_STRING}-${TIGHTNESS_STRING}-${INSTANCE}.txt" 2>&1;
                            rm -f "problems/${EXPERIMENT2D_NAME}/problem-${DENSITY_STRING}-${TIGHTNESS_STRING}-${INSTANCE}-pd.txt";
                            rm -f "solutions/${EXPERIMENT2D_NAME}/solutions-${DENSITY_STRING}-${TIGHTNESS_STRING}-${INSTANCE}-ps.txt";
                        fi;
                        grep "No solutions" "log-${DENSITY_STRING}-${TIGHTNESS_STRING}-${INSTANCE}.txt" >/dev/null 2>&1;
                        if [ $? -eq 0 ]; then
                            INSTANCE_AVERAGE=0;
                        else
                            INSTANCE_AVERAGE=`grep "Global average quality:" "log-${DENSITY_STRING}-${TIGHTNESS_STRING}-${INSTANCE}.txt" | sed 's/.*quality: //'`;
                        fi;
		    fi
                    AVERAGE=`echo ${AVERAGE} + ${INSTANCE_AVERAGE} | bc -l`;
                    GLOBAL_AVERAGE=`echo ${GLOBAL_AVERAGE} + ${INSTANCE_AVERAGE} | bc -l`;
                    INSTANCE=`expr ${INSTANCE} + 1`;
                    INSTANCE=`printf %08d ${INSTANCE}`;
                    TOTAL_INSTANCES=`expr ${TOTAL_INSTANCES} + 1`;
                done
                AVERAGE=`echo ${AVERAGE} / ${INSTANCE} | bc -l`;
                echo;
            fi
            echo "${TIGHTNESS_STRING} ${DENSITY_STRING} ${AVERAGE}" >> "../${HQD}";
            DENSITY=`echo ${DENSITY} + ${DENSITY_GRANULARITY} | bc -l`;
        done
        cd -;
        echo "" >> "${HQD}";
    fi
    TIGHTNESS=`echo ${TIGHTNESS} + ${TIGHTNESS_GRANULARITY} | bc -l`;
done
GLOBAL_AVERAGE=`echo "${GLOBAL_AVERAGE} / ${TOTAL_INSTANCES}" | bc -l`;
echo "${GLOBAL_AVERAGE}" > "${GHQA}"

gnuplot quality.gplt > quality.ps;
exit 0;
