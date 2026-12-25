#!/bin/zsh
# usage: runchunks.sh start chunk count
cd "$(dirname "$0")"
s=$1; c=$2; m=$3
for ((i=0;i<m;i++)); do
  lo=$((s+i*c)); hi=$((lo+c))
  f=runs/w_${lo}_${hi}.txt
  if [[ -s $f ]] && grep -q '^lo=' $f; then continue; fi
  { /usr/bin/time -p nice -n 10 ./sieve681 $lo $hi ; } > $f.tmp 2>&1 && mv $f.tmp $f
  grep -h '' $f | head -20 >> runs/progress.log
done
