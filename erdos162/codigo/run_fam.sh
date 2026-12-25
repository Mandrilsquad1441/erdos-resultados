#!/bin/zsh
for a in "0 1" "1 1000" "1 100" "1 25" "1 16" "1 9" "1 5" "1 4" "9 25" "3 10" "1 3" "2 5" "9 20" "12 25" "49 100" "499 1000"; do
  for t in $(seq 2 26); do ./famcheck $t ${=a} | tail -1; done
done
