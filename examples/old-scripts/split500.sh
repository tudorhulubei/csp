for i in *; do
	echo -n "$i: ";
        cd "$i" >/dev/null 2>&1;
        mkdir soluble insoluble >/dev/null 2>&1;
        for j in *.txt; do
	        grep "No sol" $j >/dev/null 2>&1;
	        if [ $? -eq 0 ]; then
		        mv $j insoluble;
	        else
		        mv $j soluble;
	        fi;
        done;
        nInsoluble=`ls insoluble/*.txt 2>/dev/null | wc -l`;
        nSoluble=`ls soluble/*.txt 2>/dev/null | wc -l`;
        printf "%04d/%04d" $nSoluble $nInsoluble;
	if [ $nSoluble -ge 500 -a $nInsoluble -ge 500 ]; then
		if [ $nSoluble -ge $nInsoluble ]; then
			mv soluble/* .;
		else
			mv insoluble/* .;
		fi;
	else
        	if [ $nSoluble -ge 500 ]; then
	        	mv soluble/* .;
		else
			if [ $nInsoluble -ge 500 ]; then
				mv insoluble/* .;
			else
				echo -n " INCOMPLETE!!!";
			fi;
        	fi;
	fi;
	echo;
	rmdir soluble 2>/dev/null;
	rmdir insoluble 2> /dev/null;
        cd - >/dev/null 2>&1;
done;
