#!/bin/sh
# solver + full-sieve verifier for every n in [$1,$2]; one line per n with violations, minimum slacks and G(n)
cd "$(dirname "$0")"
n=$1
while [ $n -le $2 ]; do
  ./solve879 $n 1500 ./tmp_g879_$$.txt 2>/dev/null
  echo "$n $(./verify879 ./tmp_g879_$$.txt | grep -E 'violations|CERTIFIED' | tr '\n' ' ')"
  n=$((n+1))
done
rm -f ./tmp_g879_$$.txt
