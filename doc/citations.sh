#! /bin/sh

latex="${1}"
bibtex="${2}";

tmp_referenced="/tmp/citations-$USER-$$-$RANDOM-$RANDOM-referenced.txt";
tmp_unreferenced="/tmp/citations-$USER-$$-$RANDOM-$RANDOM-unreferenced.txt"
cat "${bibtex}" | egrep '@| title' > "${tmp_referenced}";
echo "Bibliography: `egrep '^@' ${tmp_referenced} | wc -l | sed 's/[^0-9]*//g'` documents";
echo;
echo "Unreferenced: ";
echo;

rm -f "${tmp_unreferenced}";
cat "${tmp_referenced}" |
    grep -v " title" |
    sed 's/@.*{//g' |
    sed 's/,//g' |
    while read name; do
        egrep "[{,]${name}[,}]" "${latex}" >/dev/null;
        if [ $? -ne 0 ]; then
            title=`egrep --after-context=1 "{${name}," ${tmp_referenced} | tail -n 1`;
	    echo -n "${name}";
	    echo " ->"`echo "${title}" | sed 's/[{}]//g' | sed 's/title = //' | sed 's/,$//'`;
	    echo "${name}" >> "${tmp_unreferenced}";
	fi;
    done;

unreferenced=`cat "${tmp_unreferenced}" | grep -v " title" | wc -l | sed 's/[^0-9]*//g'`;
echo;
echo "Unreferenced: ${unreferenced} documents";

rm -f "${tmp_referenced}" "${tmp_unreferenced}";
