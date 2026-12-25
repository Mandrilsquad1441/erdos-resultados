#!/bin/sh
# pipeline (solver + verifier) for every n in [$1,$2]; prints "n G(n)" or "n FAIL"
cd "$(dirname "$0")"
n=$1
while [ $n -le $2 ]; do
  ./solve879 $n 1500 ./tmp_c879_$$.txt 2>/dev/null
  r=$(./verify879 ./tmp_c879_$$.txt | grep CERTIFIED | grep -v NOT | sed 's/.*=0*//')
  if [ -z "$r" ]; then echo "$n FAIL"; else echo "$n $r"; fi
  n=$((n+1))
done
rm -f ./tmp_c879_$$.txt
