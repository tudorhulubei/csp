#! /bin/sh

for i in *.txt; do
	line=`head -n6 "$i" | grep "Random("`;
	density=`echo "$line" | cut -d, -f3`;
	tightness=`echo "$line" | cut -d, -f4`;
	dt=`printf %8f-%8f ${density} ${tightness}`;
	#mkdir "${dt}" 2>/dev/null;
	mv "${i}" "${dt}";
done;
