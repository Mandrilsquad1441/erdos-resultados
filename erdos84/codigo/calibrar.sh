#!/bin/zsh
# calibrar.sh -- runs the same procedure from scratch (order 3) up to order 18,
# each order using only the list produced at the previous order.  usage: zsh calibrar.sh
printf '0 0\n8 3 0-1 1-2 0-2\n' > scratch_F3.txt
for n in 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18; do ./level.sh $n scratch_F$((n-1)).txt scratch_F$n.txt; done
