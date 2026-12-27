#!/bin/sh
# Table 2: dependence on the window start X.   usage: sh run_t2.sh census1 outfile
# output columns: c, X, need(X), K*, t_{K*+1}, number of maximal chains (a_1 = 1)
prog=$1; out=$2; : > $out
for c in "140 100 100" "135 100 100" "130 100 100" "125 100 100" "120 100 100" "115 100 100" "110 100 60" "113 100 100"; do
  set -- $c
  X=2
  while [ $X -le $3 ]; do
    ./$prog $1 $2 $X > tmp_$prog.txt
    need=$(head -1 tmp_$prog.txt | sed 's/.*need(X)=\([0-9]*\).*/\1/')
    ks=$(tail -1 tmp_$prog.txt | sed 's/Kstar=\([0-9]*\) next_deadline=\([0-9]*\).*/\1 \2/')
    cnt=$(tail -2 tmp_$prog.txt | head -1 | awk '{print $NF}')
    echo "$1/$2 $X $need $ks $cnt" >> $out
    X=$((X+1))
  done
done
