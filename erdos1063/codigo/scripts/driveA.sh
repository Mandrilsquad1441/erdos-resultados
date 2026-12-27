#!/bin/zsh
# usage: driveA.sh k1 k2 ...   ; for each k, search with X = 2^84, 2^86, ... until a solution is found
for k in "$@"; do
  lx=84
  while (( lx <= 104 )); do
    nice -n 15 ./nk2 $k $lx 20 > runs/A_${k}.out 2> runs/A_${k}.err
    if grep -q "^MIN" runs/A_${k}.out; then echo "$(date +%H:%M:%S) $(grep '^MIN' runs/A_${k}.out)" >> runs/A_summary.txt; break; fi
    grep -q "^WARN" runs/A_${k}.out && echo "WARN in k=$k lx=$lx" >> runs/A_summary.txt
    lx=$((lx+2))
  done
done
echo "$(date +%H:%M:%S) driver done" >> runs/A_summary.txt
