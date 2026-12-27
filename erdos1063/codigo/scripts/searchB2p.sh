#!/bin/zsh
# wait for the orphaned "nkb2 181 2^78" (PID $1), record or continue k=181, then primes 191 193 197 199
OPID=$1
while kill -0 $OPID 2>/dev/null; do sleep 5; done
sleep 2
lx=78; k=181
if grep -q "min=[0-9]" runs/B2s_181.out; then echo "$(date +%H:%M:%S) k=181 X=2^78 | $(head -1 runs/B2s_181.out) | $(cat runs/B2s_181.err) secs=na" >> runs/B2s_summary.txt;
else
  echo "$(date +%H:%M:%S) none k=181 below 2^78" >> runs/B2s_progress.txt
  lx=79
  while (( lx <= 90 )); do
    X=$(python3 -c "print(2**$lx)"); s=$(date +%s)
    nice -n 15 ./nkb2 181 $X 20 2> runs/B2s_181.err | nice -n 15 python3 literal.py > runs/B2s_181.out
    if grep -q "min=[0-9]" runs/B2s_181.out; then echo "$(date +%H:%M:%S) k=181 X=2^$lx | $(head -1 runs/B2s_181.out) | $(cat runs/B2s_181.err) secs=$(( $(date +%s)-s ))" >> runs/B2s_summary.txt; break; fi
    echo "$(date +%H:%M:%S) none k=181 below 2^$lx secs=$(( $(date +%s)-s ))" >> runs/B2s_progress.txt
    lx=$((lx+1))
  done
fi
for tok in 191:76:1 193:76:1 197:77:1 199:77:1; do
  k=${tok%%:*}; rest=${tok#*:}; lx=${rest%%:*}; st=${rest#*:}
  while (( lx <= 90 )); do
    X=$(python3 -c "print(2**$lx)"); s=$(date +%s)
    nice -n 15 ./nkb2 $k $X 20 2> runs/B2s_$k.err | nice -n 15 python3 literal.py > runs/B2s_$k.out
    if grep -q "min=[0-9]" runs/B2s_$k.out; then echo "$(date +%H:%M:%S) k=$k X=2^$lx | $(head -1 runs/B2s_$k.out) | $(cat runs/B2s_$k.err) secs=$(( $(date +%s)-s ))" >> runs/B2s_summary.txt; break; fi
    echo "$(date +%H:%M:%S) none k=$k below 2^$lx secs=$(( $(date +%s)-s ))" >> runs/B2s_progress.txt
    lx=$((lx+st))
  done
done
echo "$(date +%H:%M:%S) searcherP finished" >> runs/B2s_summary.txt
