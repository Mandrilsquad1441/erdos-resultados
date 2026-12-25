#!/bin/sh
# usage: sweep.sh H emax smax mlo mhi out
H=$1; EM=$2; SM=$3; LO=$4; HI=$5; OUT=$6
: > $OUT
m=$LO
while [ $m -le $HI ]; do
  ./psearch $m $H $EM $SM | tail -2 | tr '\n' ' ' >> $OUT
  echo >> $OUT
  m=$((m+1))
done
