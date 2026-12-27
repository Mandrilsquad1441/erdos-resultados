#!/bin/zsh
# 1) wait for the running "nk2 179 75" (PID given as $1) and finish k=179 by doubling;
# 2) then confirm mode for k=180..200: run A with the exact bound X = n found by program B's searcher.
OPID=$1; WAITLX=$2
while kill -0 $OPID 2>/dev/null; do sleep 10; done
k=179; lx=$WAITLX
if grep -q "^MIN" runs/A_179.out; then echo "$(date +%H:%M:%S) $(grep '^MIN' runs/A_179.out)" >> runs/A_summary.txt;
else
  echo "$(date +%H:%M:%S) none k=179 below 2^$lx" >> runs/A_progress.txt
  lx=$((lx+1))
  while (( lx <= 90 )); do
    nice -n 15 ./nk2x 179 $lx 20 > runs/A_179.out 2> runs/A_179.err
    if grep -q "^MIN" runs/A_179.out; then echo "$(date +%H:%M:%S) $(grep '^MIN' runs/A_179.out)" >> runs/A_summary.txt; break; fi
    echo "$(date +%H:%M:%S) none k=179 below 2^$lx" >> runs/A_progress.txt
    lx=$((lx+1))
  done
fi
S=<scratch>/lanes/W15-03/b/runs/B2s_summary.txt
for k in $(seq 180 200); do
  while ! grep -q " k=$k X=" $S 2>/dev/null; do
    grep -q "searcher done" $S 2>/dev/null && break 2
    sleep 15
  done
  n=$(grep " k=$k X=" $S | sed -E 's/.*min=([0-9]+).*/\1/')
  nice -n 15 ./nk2x $k n$n 20 > runs/A_${k}.out 2> runs/A_${k}.err
  if grep -q "^MIN" runs/A_${k}.out; then echo "$(date +%H:%M:%S) $(grep '^MIN' runs/A_${k}.out) [confirm X=n_B]" >> runs/A_summary.txt; else echo "$(date +%H:%M:%S) NOSOL k=$k at X=n_B=$n" >> runs/A_summary.txt; fi
done
echo "$(date +%H:%M:%S) driver3 done" >> runs/A_summary.txt
