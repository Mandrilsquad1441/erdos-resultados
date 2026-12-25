#!/bin/zsh
# n=12, niveles e>=24, a partir de los grafos factibles de 11 vertices con e>=20 (24 - floor(48/12) = 20).
NAUTY=${NAUTY:-<scratch>/tools/nauty2_8_9}
C=${0:A:h}
grep "^F" feas_11.txt | awk '$3>=20' | python3 -I $C/ext.py 24 99 | $NAUTY/labelg -q | sort -u > cand_12.g6
python3 -I $C/scan.py -1 < cand_12.g6 > feas_12.txt
echo "n=12 candidatos $(wc -l < cand_12.g6) $(tail -1 feas_12.txt)"
