#!/bin/zsh
# follow A's summary; for each new MIN line run program B v2 on [2k, n_A]
S=<scratch>/lanes/W15-03/a/runs/A_summary.txt
while true; do
  grep '^.* MIN ' $S | sed -E 's/.* k=([0-9]+) n=([0-9]+) .*/\1 \2/' | while read k n; do
    [[ -f runs/B2_$k.out ]] && continue
    s=$(date +%s)
    nice -n 15 ./nkb2 $k $n 20 2> runs/B2_$k.err | nice -n 15 python3 literal.py > runs/B2_$k.tmp
    mv runs/B2_$k.tmp runs/B2_$k.out
    echo "$(date +%H:%M:%S) k=$k nA=$n | $(head -1 runs/B2_$k.out) | $(cat runs/B2_$k.err) secs=$(( $(date +%s)-s ))" >> runs/B2_summary.txt
  done
  grep -q "driver done" $S && break
  sleep 20
done
echo "$(date +%H:%M:%S) B2 follower done" >> runs/B2_summary.txt
