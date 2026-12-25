#!/bin/zsh
# $1 = parity (0/1)
for n in 18 19 20 21 22 23 24 25 26 27 28 29 30 17; do
 if (( n % 2 == $1 )); then
  for D in 2 6 4 12; do
    ./sa $n 16 16 $D 20000000 4 $((n*1000+D+7)) | tail -1
  done
 fi
done
