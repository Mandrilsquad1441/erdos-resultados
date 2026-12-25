#!/bin/zsh
# usage: runlist2.sh n logfile U D1 D2 ...   (each D run separately with p1_run, mode 0;
# before each D, U is lowered to the best S found so far in any n<n>v3_*.log)
n=$1; log=$2; U=$3; shift 3
for D in "$@"; do
  b=$(cat n${n}v3_*.log 2>/dev/null | grep -o "new best S=[0-9]*" | sed 's/.*=//' | sort -n | head -1)
  if [[ -n "$b" && $b -lt $U ]]; then U=$b; fi
  echo "START D=$D U=$U" >> $log
  ../code/p1_run $n $D $D $U 0 >> $log 2>&1
done
echo ALLDONE >> $log
