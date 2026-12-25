#!/bin/zsh
for a in "0 1" "1 100" "1 16" "1 9" "1 4" "9 25" "2 5" "9 20" "49 100"; do
  for t in $(seq 2 22); do ./gmin $t ${=a}; done
done
