#!/bin/sh
# usage: sweep_r.sh H emax smax mlo mhi out   (robust sets only: gcd(S,m)=1)
H=$1; EM=$2; SM=$3; LO=$4; HI=$5; OUT=$6
: > $OUT
m=$LO
while [ $m -le $HI ]; do
  ./psearch_r $m $H $EM $SM 1 | tail -2 | tr '\n' ' ' >> $OUT
  echo >> $OUT
  m=$((m+1))
done
