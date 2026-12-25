#!/bin/zsh
# usage: p2list.sh n logfile U D1 D2 ...   (each D separately with p2_run; U fixed)
n=$1; log=$2; U=$3; shift 3
for D in "$@"; do
  ../code/p2_run $n $D $D $U >> $log 2>&1
done
echo ALLDONE >> $log
