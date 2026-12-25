#!/bin/zsh
# Erdos #301: recompute f(N) for N = 75..100 from scratch and check every answer.
# Needs: cc (clang), python3 (standard library only).  About 10 minutes on one core.
set -e
cd "$(dirname "$0")"
cc -O3 -march=native -o exact exact.c
cc -O3 -march=native -o hs2 hs2.c
OUT=../datos; mkdir -p $OUT
: > $OUT/resumen.txt
# start: an exact run at N=74 builds a first pool of relations (f(74)=55, OEIS A390394)
./exact 74 56 /dev/null $OUT/pool_74.txt > $OUT/ex_74_56.txt 2>/dev/null
f=55; prev=74
for N in $(seq 75 100); do
  K=$((f+1))
  ./exact $N $K $OUT/pool_$prev.txt $OUT/pool_$N.txt > $OUT/ex_${N}_$K.txt 2>/dev/null
  if grep -q WITNESS $OUT/ex_${N}_$K.txt; then
    f=$K
    # independent exact check of the witness (Python, Fraction)
    python3 -I verify_witness.py $N "$(sed 's/.*://' $OUT/ex_${N}_$K.txt)" > $OUT/check_witness_$N.txt
    tail -1 $OUT/check_witness_$N.txt | grep -q "RELATION-FREE" || { echo "witness check FAILED at N=$N"; exit 1; }
    echo "N=$N f(N)=$f  witness of size $K, Python check: relation-free" >> $OUT/resumen.txt
  else
    # UNSAT: the pool is the certificate. Check (1) every pool line is a genuine
    # relation (Python, Fraction) and (2) no hitting set of size N-K (hs2.c).
    python3 -I verify_pool.py $N $OUT/pool_$N.txt > $OUT/check_pool_$N.txt
    grep -q "bad=0" $OUT/check_pool_$N.txt || { echo "pool check FAILED at N=$N"; exit 1; }
    ./hs2 $N $((N-K)) < $OUT/pool_$N.txt > $OUT/check_hs2_$N.txt
    grep -q "NO HITTING SET" $OUT/check_hs2_$N.txt || { echo "hs2 disagrees at N=$N"; exit 1; }
    echo "N=$N f(N)=$f  no relation-free set of size $K: $(cat $OUT/check_pool_$N.txt); $(cat $OUT/check_hs2_$N.txt)" >> $OUT/resumen.txt
  fi
  prev=$N
done
cat $OUT/resumen.txt
