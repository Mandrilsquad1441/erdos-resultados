#!/bin/zsh
# run18.sh r : k=18, split residue r of 2, L = 67.. until stop file exists
r=$1
TAB="0 1 2 3 5 7 10 13 17 21 26 30 36 43 50 57 66"
for L in 67 68 69 70 71 72 73 74 75 76 77 78; do
  [[ -f stop18 ]] && break
  s=$(date +%s)
  echo $TAB | ./solveA 18 $L 2 $r > out18_L${L}_r$r.txt
  echo "L=$L r=$r $(tail -1 out18_L${L}_r$r.txt) secs=$(( $(date +%s)-s ))" >> log18_r$r.txt
  grep -q "^SOL" out18_L${L}_r$r.txt && touch found18_L$L
done
