#!/bin/zsh
# one witness window per decade of N = c^2 (lane W11-01)
cd "$(dirname "$0")"   # run from codigo/, next to s932ap
for k in 13 14 15 16 17 18 19 21 22 23; do
  c0=$(python3 -I -c "import math;print(math.isqrt(10**$k)+1)")
  case $k in
    13|14|15) W=3000000 ;;
    16|17) W=30000000 ;;
    18|19) W=300000000 ;;
    21) W=3000000000 ;;
    *) W=10000000000 ;;
  esac
  ./s932ap $c0 $W 1000 40 > dec_$k.txt 2> dec_$k.err
  echo "k=$k c0=$c0 W=$W $(grep -c '^W' dec_$k.txt)"
done
