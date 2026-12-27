#!/bin/bash
cd <scratch>/chk1063
run(){ k=$1; n=$2; lo=$3; hi=$4; f=runs/k${k}_e${lo}-${hi}.out; [ -s "$f" ] && grep -q DONE "$f" && return; s=$(date +%s); nice -n 15 ./c1063 $k $n $lo $hi > $f.tmp 2>&1; echo "secs $(( $(date +%s)-s ))" >> $f.tmp; mv $f.tmp $f; }
export -f run
xargs -P 6 -L 1 bash -c 'run $0 $1 $2 $3' < jobs.txt
echo ALLDONE
