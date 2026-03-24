for i in 2; do
       	cd "$i";
       	for j in *.gz; do
	       	gunzip -c "$j" | grep -v 'Depth/%/ETC' | csp_split 100000;
	       	mv raw/00000000 "$j-raw";
		rmdir raw;
		cd "$j-raw";
		~/i2m.sh;
		cd ..;
       	done;
       	cd -;
done;
