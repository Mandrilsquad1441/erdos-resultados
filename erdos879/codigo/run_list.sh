#!/bin/sh
# pipeline (solver + full-sieve verifier) for the n listed as arguments; prints "n G(n)" or "n FAIL"
cd "$(dirname "$0")"
for n in "$@"; do
  ./solve879 $n 1500 ./tmp_l879_$$.txt 2>/dev/null
  r=$(./verify879 ./tmp_l879_$$.txt | grep CERTIFIED | grep -v NOT | sed 's/.*=0*//')
  echo "$n ${r:-FAIL}"
done
rm -f ./tmp_l879_$$.txt
