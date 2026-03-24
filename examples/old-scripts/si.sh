#! /bin/sh
mkdir insoluble;
mkdir soluble;
for i in *.txt; do
	grep "No solution" $i > /dev/null;
	if [ $? -eq 0 ]; then
		mv $i insoluble;
	else
		mv $i soluble;
	fi;
done;
echo -n "Insoluble: ";
ls insoluble/*|wc -l;
echo -n "Soluble: ";
ls soluble/*|wc -l;
