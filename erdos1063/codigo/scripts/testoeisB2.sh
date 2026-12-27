#!/bin/zsh
B=<scratch>/lanes/W15-03/dl/oeis/b389360.txt
while read k n; do
  got=$(nice -n 15 ./nkb2 $k $((2*n+10)) 2>/dev/null | python3 literal.py | head -1 | sed -E 's/.*min=([0-9]+|None).*/\1/')
  if [[ "$got" == "$n" ]]; then echo "k=$k OK $n"; else echo "k=$k MISMATCH got=$got want=$n"; fi
done < $B
