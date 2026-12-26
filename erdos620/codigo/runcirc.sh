#!/bin/sh
# for each n find the least t such that some K4-free circulant on n vertices has alpha_tri<=t
for n in $(seq $1 $2); do
  t=$3
  while :; do
    r=$(./circ $n $((t+1)) 2 )
    c=$(echo "$r" | tail -1 | sed 's/.*: //')
    if [ "$c" != "0" ]; then echo "$r" >> circ_table.txt; break; fi
    echo "n=$n t=$t none" >> circ_table.txt
    t=$((t+1))
  done
done
