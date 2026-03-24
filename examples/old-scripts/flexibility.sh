#! /bin/sh

bzcat timeout.txt.bz2 |
    egrep "Setting|Shorter|Newest|Mistake" |
    grep -v " variables (" > tmp.txt;
wc -l tmp.txt;
cat tmp.txt |
    cut -d: -f5- |
    cut -d= -f1 |
    sed 's/, occurrence_depth//g' |
    sed 's/:Decomposition\]\[0\]://g' |
    (setting=0;
     shorter=0;
     warning=0;
     found=0;
     mistake=0;
     n=1;
     while read line; do
	echo "$line" | grep "Mistake" >/dev/null;
	if [ $? -eq 0 ]; then
	    if [ $found -eq 1 ]; then
	        echo "  Max depth: ${setting}";
		echo "  Useless  : +`expr ${setting} - ${firstShorterDepth}`";
	    fi;
	    setting=0;
	    shorter=0;
	    warning=0;
	    found=0;
	    firstShorterLine="";
	    firstShorterDepth=0;
	    mistake=`expr $mistake + 1`;
	fi;
	#if [ $found -eq 1 ]; then continue; fi;
	echo "$line" | grep "Setting" >/dev/null;
	if [ $? -eq 0 ]; then
	    if [ $shorter -eq 1 ]; then
		warning=1;
	    fi;
	    setting=`expr $setting + 1`;
	fi;
	echo "$line" | egrep "Shorter|Newest" >/dev/null;
	if [ $? -eq 0 ]; then
	    shorter=1;
	    if [ $warning -eq 1 ]; then
		echo "==========> PROBLEM @ line ${n}";
		echo "  From     : ${firstShorterLine}";
		echo "  To       : ${line}";
		found=1;
	    fi;
	    if [ x"${firstShorterLine}" = x"" ]; then
		firstShorterLine="${line}";
		firstShorterDepth=$setting;
	    fi;
	fi;
	n=`expr $n + 1`;
    done;);
rm -f tmp.txt;
