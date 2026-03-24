#for i in *.txt; do mv "$i" `cat "$i" |md5sum | sed "s/[^0-9a-z]//g"`.txt; done;

find . -name '*.txt' -maxdepth 1 -print | while read n; do mv "$n" `cat "${n}" | md5sum | sed "s/[^0-9a-z]//g"`.txt; done;
