#!/bin/zsh
# Compara programa 1 (feas_N.txt) con programa 2 (check2.py) sobre los candidatos cand_N.g6. Uso: zsh compare12.sh carpeta_datos
C=${0:A:h}; cd $1
for n in 6 7 8 9 10 11 12; do
  python3 -I $C/check2.py list < cand_$n.g6 | grep "^F" | sort > /tmp/c2_$$.txt
  grep "^F" feas_$n.txt | sort > /tmp/c1_$$.txt
  echo "n=$n candidatos=$(wc -l < cand_$n.g6) factibles prog1=$(wc -l < /tmp/c1_$$.txt) prog2=$(wc -l < /tmp/c2_$$.txt) lineas distintas=$(diff /tmp/c1_$$.txt /tmp/c2_$$.txt | wc -l)"
done
rm -f /tmp/c1_$$.txt /tmp/c2_$$.txt
