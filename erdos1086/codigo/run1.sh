#!/bin/zsh
# $1 = parity (0/1)
for n in 12 13 14 15 16 17 18 19 20 21 22 23 24; do
 if (( n % 2 == $1 )); then
  for D in 2 4 6 1 3 8 12; do
    ./sa $n 14 14 $D 10000000 6 $((n*100+D)) | tail -1
  done
 fi
done
