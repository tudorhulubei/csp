mkdir duplicates; zgrep MD5 *.gz | cut -d: -f7 | sort > x; zgrep MD5 *.gz | cut -d: -f7 | sort | uniq > y; diff x y| grep "<" | sed "s/<  //g" | while read n; do zgrep -l $n *.txt.gz; done | tee z | while read n; do mv $n duplicates; done;
rm x y;
cd duplicates;
mkdir extra;
cat ../z | while read n; do
            m=`zgrep MD5 $n | cut -d: -f6 | sed 's/ //g'`;
            gzcat extra/*.txt.gz | grep $m > /dev/null;
            if [ $? -ne 0 ]; then
		    mv $n extra;
	    fi;
done;
rm -f ../z;
