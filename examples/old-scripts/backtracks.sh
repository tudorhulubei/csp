#! /bin/sh


total_backtracks=`cat "${1}" | grep "Total backtracks (solution 1):" | cut -d: -f6 | sed 's/ //g'`;
if [ x"${total_backtracks}" = x"0" ]; then
    echo "$0: Nothing to do" 1>&2;
    exit 13;
fi

stem="backtracks-"`echo "${1}" | sed 's/\.txt$//'`;
echo "Stem: ${stem}";

> "${stem}.plot";

echo "set grid" >> "${stem}.plot";
echo "set size 1,1" >> "${stem}.plot";
echo "set terminal postscript color" >> "${stem}.plot";
echo "set title 'Bells of backtracks'" >> "${stem}.plot";
echo "set xlabel 'Depth'" >> "${stem}.plot";
echo "set ylabel 'Mistake Point Backtracks'" >> "${stem}.plot";
echo "set data style lines" >> "${stem}.plot";
echo "#set logscale y" >> "${stem}.plot";

cat "${1}" |
  grep "Backtracks per depth (solution 1):" |
  (read line;
   btpd=`echo "${line}" | cut -d: -f6 | sed 's/^ //'`;
   echo "Total: ${btpd}";
   di=0;
   > "${stem}-total.txt";
   for cd in ${btpd}; do
       if [ ${cd} -eq 0 ]; then cd=0.1; fi;
       echo "${di} ${cd}" >> "${stem}-total.txt";
       di=`expr ${di} + 1`;
   done;
   echo -n "plot [0:] [0.1:] '${stem}-total.txt' title 'total'" >> "${stem}.plot";
  )
   
cat "${1}" |\
  grep "Backtracks per depth for mistake points" |
  cut -d: -f6 |\
  (while read line; do
     f=0;
     i=1;
     while true; do
         x=`echo "${line}" | cut -d] -f${i} | sed 's/^ *\[//g'`;
         if [ x"${x}" = x"" ]; then break; fi;
         depth=`echo "${x}" | cut -d\| -f1`;
         btpd=`echo "${x}" | cut -d\| -f2 | sed 's/^ //'`;
         echo "${depth}: ${btpd}";
         di=${depth};
         > "${stem}-${depth}-${f}.txt";
         echo -n ", '${stem}-${depth}-${f}.txt' title ''" >> "${stem}.plot";
         for cd in ${btpd}; do
     	   if [ ${cd} -eq 0 ]; then cd=0.1; fi;
     	   echo "${di} ${cd}" >> "${stem}-${depth}-${f}.txt";
             di=`expr ${di} + 1`;
         done;
         i=`expr ${i} + 1`;
         f=`expr ${f} + 1`;
     done;
   done;
  )

echo " with linespoints" >> "${stem}.plot";
echo "#set terminal x11" >> "${stem}.plot";
echo "#set data style linespoints" >> "${stem}.plot";
echo "#set size 1,1" >> "${stem}.plot";
echo "#replot" >> "${stem}.plot";
echo "#pause 0" >> "${stem}.plot";

rm -f "${stem}.ps";
gnuplot "${stem}.plot" > "${stem}.ps";
rm -f "${stem}"-*.txt;
rm -f "${stem}"*.plot;
if [ ! -f "${stem}.ps" ]; then exit 13; fi
if [ ! -s "${stem}.ps" ]; then exit 13; fi
#kghostview "${stem}.ps" &
