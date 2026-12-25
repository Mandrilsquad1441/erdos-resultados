#!/bin/zsh
# Control: exact.c must reproduce every published value a(N) = f(N), N = 6..74 (OEIS A390394):
# a witness of size a(N) and no relation-free set of size a(N)+1.
set -e
cd "$(dirname "$0")"
cc -O3 -march=native -o exact exact.c
a=(1 2 3 4 5 5 6 7 8 9 10 10 11 12 12 13 14 15 16 16 17 18 19 19 20 21 22 22 23 23 24 25 26 27 27 27 28 29 30 30 31 32 33 34 34 35 36 36 37 38 39 40 41 41 41 41 42 43 44 44 45 46 46 47 48 48 49 50 51 51 52 53 54 55)
T=$(mktemp -d)
prev=/dev/null
for N in $(seq 6 74); do
  w=$(./exact $N ${a[$N]} $prev $T/p$N.txt 2>/dev/null | cut -c1-7)
  u=$(./exact $N $((a[$N]+1)) $T/p$N.txt $T/p$N.txt 2>/dev/null | cut -c1-5)
  echo "N=$N a(N)=${a[$N]}  size a(N): $w   size a(N)+1: $u"
  prev=$T/p$N.txt
done
