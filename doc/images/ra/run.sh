#! /bin/sh

for script in *.sh; do
    if [ ${script} != "run.sh" ]; then
	echo "=======> Running ${script}...";
        ./${script};
	echo;
    fi;
done;       
