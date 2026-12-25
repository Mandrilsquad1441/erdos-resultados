#!/bin/zsh
cd "$(dirname "$0")"; mkdir -p big
for H in 20000 50000 100000 200000 500000 1000000 2000000 5000000 10000000; do
  /usr/bin/time -l ./m1 $H 2 >> big/m1.txt 2>> big/m1.time
done
for H in 20000 50000 100000 200000 500000 1000000 2000000 5000000 10000000; do
  /usr/bin/time -l ./m2 $H cand >> big/m2cand.txt 2>> big/m2cand.time
done
for H in 20000 50000 100000 200000 500000 1000000 2000000; do
  /usr/bin/time -l ./m2 $H all >> big/m2all.txt 2>> big/m2all.time
done
/usr/bin/time -l ./m2 5000000 all >> big/m2all.txt 2>> big/m2all.time
echo DONE >> big/m2all.txt
