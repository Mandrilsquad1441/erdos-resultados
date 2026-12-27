#!/bin/zsh
# usage: searchB2.sh k:lx0:step ... ; program B v2 as a searcher: X = 2^lx0, 2^(lx0+step), ...
for tok in "$@"; do
  k=${tok%%:*}; rest=${tok#*:}; lx=${rest%%:*}; st=${rest#*:}
  while (( lx <= 104 )); do
    X=$(python3 -c "print(2**$lx)")
    s=$(date +%s)
    nice -n 15 ./nkb2 $k $X 20 2> runs/B2s_$k.err | nice -n 15 python3 literal.py > runs/B2s_$k.out
    if grep -q "min=[0-9]" runs/B2s_$k.out; then echo "$(date +%H:%M:%S) k=$k X=2^$lx | $(head -1 runs/B2s_$k.out) | $(cat runs/B2s_$k.err) secs=$(( $(date +%s)-s ))" >> runs/B2s_summary.txt; break; fi
    echo "$(date +%H:%M:%S) none k=$k below 2^$lx secs=$(( $(date +%s)-s ))" >> runs/B2s3_progress.txt
    lx=$((lx+st))
  done
done
echo "$(date +%H:%M:%S) searcher3 done" >> runs/B2s_summary.txt
