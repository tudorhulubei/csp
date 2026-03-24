#! /bin/sh

for i in *-*; do
	cd $i;
	n=`ls *.txt | wc -l`;
	if [ $n -lt 500 ]; then
		echo "$i: INCOMPLETE!!!";
	else
		mkdir extra;
		x=0;
		for k in *.txt; do
			if [ $x -ge 500 ]; then
				mv "$k" extra;
			fi;
			x=`expr $x + 1`;
		done;
	fi;
	cd -;
done;
