#!/bin/zsh
# runB.sh r L1 L2 ... : solver B, k=18, residue r of 2
r=$1; shift
TAB="0 1 2 3 5 7 10 13 17 21 26 30 36 43 50 57 66"
for L in "$@"; do
  s=$(date +%s)
  echo $TAB | ./solveB 18 $L 2 $r > outB18_L${L}_r$r.txt
  echo "L=$L r=$r $(tail -1 outB18_L${L}_r$r.txt) secs=$(( $(date +%s)-s ))" >> logB18_r$r.txt
done
