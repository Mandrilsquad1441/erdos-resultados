#!/bin/zsh
# Barrido por bloques de 1e8 con las dos implementaciones.
# Uso:  cc -O3 -march=native -o ptrack ptrack.c && cc -O3 -march=native -o cshrink cshrink.c
#       ALIST="7 8" BMAX=2000000000 ./run_scan.sh      (salida en ./scan)
#       python3 -I merge.py scan 7 ; python3 -I merge.py scan 8
D=$(cd "$(dirname "$0")" && pwd)
OUT=${OUT:-$D/scan}
BMAX=${BMAX:-2000000000}
CH=100000000
mkdir -p $OUT
for A in ${=ALIST}; do
  lo0=$(( A==3 ? 5 : (A==4 ? 7 : (A==7 ? 11 : 13)) ))   # primer b con 3A < 2b
  k=0
  while (( k*CH < BMAX )); do
    lo=$(( k*CH + 1 )); (( lo < lo0 )) && lo=$lo0
    hi=$(( (k+1)*CH )); (( hi > BMAX )) && hi=$BMAX
    tag=A${A}_c$(printf %03d $k)
    $D/ptrack $A $lo $hi $OUT/pt_$tag.hard > $OUT/pt_$tag.out
    $D/cshrink $A $lo $hi $OUT/cs_$tag.hard > $OUT/cs_$tag.out
    python3 -I $D/cert_big.py $A $OUT/cs_$tag.hard > $OUT/cb_$tag.out
    echo DONE >> $OUT/cb_$tag.out
    echo "$(date +%H:%M:%S) $tag" >> $OUT/progress.log
    k=$(( k+1 ))
  done
done
echo "ALLDONE $ALIST" >> $OUT/progress.log
