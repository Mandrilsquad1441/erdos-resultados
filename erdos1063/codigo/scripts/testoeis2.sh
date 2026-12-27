#!/bin/zsh
B=<scratch>/lanes/W15-03/dl/oeis/b389360.txt
while read k n; do
  lx=$(python3 -c "import math;print(math.log2(2*$n+10))")
  out=$(nice -n 15 ./nk2 $k $lx 2>/dev/null | grep -E "MIN|NONE|WARN" | head -3)
  got=$(echo "$out" | grep MIN | sed -E 's/.* n=([0-9]+) .*/\1/')
  if [[ "$got" == "$n" ]]; then echo "k=$k OK $n"; else echo "k=$k MISMATCH got=[$out] want=$n"; fi
done < $B
