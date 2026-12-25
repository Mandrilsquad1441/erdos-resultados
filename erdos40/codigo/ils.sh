#!/bin/zsh
# iterated restarts: keep a random-length prefix of the current best, re-randomise the tail
cur=$1; n=$(wc -l < $cur | tr -d ' ')
for it in $(seq 1 $2); do
  k0=$(( 250 + RANDOM % (n - 255) ))
  out=$(nice -n 10 ./rgreedy2 $k0 0.01 300 $it $cur 2>/dev/null)
  b=$(echo $out | sed 's/.*best=//')
  if [ "$b" -gt "$n" ]; then cp ils_${k0}_0.01_${it}.txt cur_best.txt; cur=cur_best.txt; n=$b; echo "it $it k0 $k0 -> $n"; fi
  rm -f ils_${k0}_0.01_${it}.txt
done
echo final $n
