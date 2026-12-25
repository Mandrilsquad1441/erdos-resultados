#!/bin/sh
# Controles: programas A (dts_enum) y B (ord_sweep), D = 3..7, y A con D = 8.
# Ejecutar desde codigo/; escribe en ../datos/.  Un solo hilo, nice 10.
set -e
O=../datos
for a in "3 7" "4 13" "5 22" "5 23" "6 34" "6 36" "7 51" "7 52"; do
  set -- $a; nice -n 10 ./dts_enum $1 $2 > $O/A_D$1_S$2.txt; tail -1 $O/A_D$1_S$2.txt
done
for a in "3 6" "3 7" "4 12" "4 13" "5 22" "5 23" "6 35" "6 36" "7 51" "7 52"; do
  set -- $a; nice -n 10 ./ord_sweep $1 $2 100000 > $O/B_D$1_s$2.txt; tail -1 $O/B_D$1_s$2.txt
done
for a in "3 7" "4 13" "5 23" "6 36" "7 52"; do
  set -- $a; python3 -I compare.py $O/A_D$1_S$2.txt $O/B_D$1_s$2.txt $2
done
