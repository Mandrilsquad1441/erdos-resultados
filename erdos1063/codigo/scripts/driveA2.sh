#!/bin/zsh
# usage: driveA2.sh k:lx0:step ...  ; search X = 2^lx0, 2^(lx0+step), ... until a solution is found (cap 2^104)
for tok in "$@"; do
  k=${tok%%:*}; rest=${tok#*:}; lx=${rest%%:*}; st=${rest#*:}
  while (( lx <= 104 )); do
    nice -n 15 ./nk2 $k $lx 20 > runs/A_${k}.out 2> runs/A_${k}.err
    if grep -q "^MIN" runs/A_${k}.out; then echo "$(date +%H:%M:%S) $(grep '^MIN' runs/A_${k}.out)" >> runs/A_summary.txt; break; fi
    grep -q "^WARN" runs/A_${k}.out && echo "WARN in k=$k lx=$lx" >> runs/A_summary.txt
    echo "$(date +%H:%M:%S) none k=$k below 2^$lx" >> runs/A_progress.txt
    lx=$((lx+st))
  done
done
echo "$(date +%H:%M:%S) driver done" >> runs/A_summary.txt
