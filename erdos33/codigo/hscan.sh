#!/bin/zsh
# for each k, largest N for which the heuristic finds a k-witness (several seeds)
k=$1; N=$2
while true; do
  found=0
  for s in 1 2 3 4 5 6; do
    out=$(./q33h $N $k 300000 $s)
    if [[ $out == FOUND* ]]; then found=1; last=$out; break; fi
  done
  if [[ $found == 0 ]]; then echo "k=$k heuristic_max=$((N-1)) $last"; break; fi
  N=$((N+1))
done
