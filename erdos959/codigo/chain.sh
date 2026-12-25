#!/bin/zsh
# Cadena de extensiones (lema 6). Uso: zsh chain.sh [nmax]   (nmax <= 11; para n=12 ver step12.sh)
# NAUTY = carpeta con geng y labelg (nauty 2.8.9). Escribe cand_N.g6 y feas_N.txt en la carpeta actual.
NAUTY=${NAUTY:-<scratch>/tools/nauty2_8_9}
C=${0:A:h}
$NAUTY/geng -q 4 | python3 -I $C/scan.py -1 > feas_4.txt
$NAUTY/geng -q 5 | python3 -I $C/scan.py -1 > feas_5.txt
typeset -A TH; TH=(6 6 7 8 8 10 9 13 10 16 11 19)
for n in 6 7 8 9 10 11; do
  [[ -n "$1" && $n -gt $1 ]] && break
  grep "^F" feas_$((n-1)).txt | python3 -I $C/ext.py ${TH[$n]} 99 | $NAUTY/labelg -q | sort -u > cand_$n.g6
  python3 -I $C/scan.py -1 < cand_$n.g6 > feas_$n.txt
  echo "n=$n candidatos $(wc -l < cand_$n.g6) $(tail -1 feas_$n.txt)"
done
