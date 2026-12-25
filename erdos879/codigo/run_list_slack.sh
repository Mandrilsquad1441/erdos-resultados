#!/bin/sh
# as run_list.sh, but prints the verifier's line with violations and minimum slacks
cd "$(dirname "$0")"
for n in "$@"; do
  ./solve879 $n 1500 ./tmp_s879_$$.txt 2>/dev/null
  echo "$n $(./verify879 ./tmp_s879_$$.txt | grep -E 'violations|CERTIFIED' | tr '\n' ' ')"
done
rm -f ./tmp_s879_$$.txt
