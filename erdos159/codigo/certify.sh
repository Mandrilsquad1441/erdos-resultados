#!/bin/sh
# Build every witness from ER_q and its kept-vertex list, then certify it with both checkers.
# usage: sh certify.sh OUTDIR [PYMAX]   (run in the folder with the programs, er9.txt, er11.txt and keep files)
OUT=$1; mkdir -p $OUT/testigos $OUT/registros
cc -O3 -march=native -o checkA checkA.c
cc -O3 -march=native -o checkB checkB.c
PYMAX=${2:-0}   # also run the Python checker on witnesses with at most PYMAX vertices
: > $OUT/registros/certificacion.txt
while read m q keep k3; do
  n=$(head -1 er$q.txt | cut -d' ' -f1)
  if [ "$keep" = FULL ]; then seq 0 $((n-1)) | tr '\n' ' ' > keep_full$q.txt; keep=keep_full$q.txt; fi
  N=$(( $(wc -w < $keep) + 3*k3 ))
  w=$OUT/testigos/C4_K${m}_N${N}.txt
  python3 -I mkwit.py er$q.txt $keep $w > /dev/null
  if [ $k3 -gt 0 ]; then python3 -I mkunion.py $w $k3 $w > /dev/null; fi
  python3 -I -c "
import sys
q=$q; keep=set(map(int,open('$keep').read().split())); n=q*q+q+1
pts=[(1,x,y) for x in range(q) for y in range(q)]+[(0,1,y) for y in range(q)]+[(0,0,1)]
print('=== m=$m: induced subgraph of ER_$q, kept=%d, plus $k3 disjoint triangle(s); deleted ids:'%len(keep),sorted(set(range(n))-keep))
print('   deleted points:',' '.join(str(pts[i]).replace(' ','') for i in sorted(set(range(n))-keep)))" >> $OUT/registros/certificacion.txt
  ./checkA $w $m >> $OUT/registros/certificacion.txt
  ./checkB $w $((m-1)) >> $OUT/registros/certificacion.txt || echo "B FAILED m=$m" >> $OUT/registros/certificacion.txt
  if [ $N -le $PYMAX ]; then python3 -I verify_py.py $w $((m-1)) | sed 's/^/B(Python): /' >> $OUT/registros/certificacion.txt; fi
  # negative control: with m-1 both checkers must reject (alpha = m-1 exactly)
  if ./checkA $w $((m-1)) > /dev/null; then echo "NEGATIVE CONTROL FAILED (A) m=$m" >> $OUT/registros/certificacion.txt; else echo "negative control A ok: rejected for K$((m-1))" >> $OUT/registros/certificacion.txt; fi
  if ./checkB $w $((m-2)) > /dev/null 2>&1; then echo "NEGATIVE CONTROL FAILED (B) m=$m" >> $OUT/registros/certificacion.txt; else echo "negative control B ok: independent $((m-1))-set found" >> $OUT/registros/certificacion.txt; fi
  shasum -a 256 $w | sed "s#$OUT/##" >> $OUT/registros/certificacion.txt
done < entries.txt
