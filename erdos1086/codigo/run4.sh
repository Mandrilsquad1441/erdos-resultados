#!/bin/zsh
# ronda 3 (confirmacion con otras semillas): $1 = lista de n
for n in ${=1}; do
  for D in 2 24; do
    ./sa $n 20 20 $D 30000000 3 $((n*7919+D)) 2.0 0.3 | tail -1
  done
done
