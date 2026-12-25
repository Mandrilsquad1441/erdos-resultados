#!/bin/zsh
# usage: ./compare.sh "r k s N M" ...   runs A (./gen1157) and B (./second1157) and compares
# the number of classes per level and per number of edges.
mkdir -p logs
for t in "$@"; do
  tag=${t// /_}
  ( /usr/bin/time -p ./gen1157 ${=t} ) > logs/A_$tag.log 2>&1
  ( /usr/bin/time -p ./second1157 ${=t} ) > logs/B_$tag.log 2>&1
  a=$(grep '^n=' logs/A_$tag.log | sed -E 's/ \((leaves|children) [0-9]+\)//')
  b=$(grep '^n=' logs/B_$tag.log | sed -E 's/ \((leaves|children) [0-9]+\)//')
  last=$(echo "$a" | tail -1)
  if [ "$a" = "$b" ]; then echo "AGREE  [$t] | $last"; else echo "DIFFER [$t]"; fi
done
