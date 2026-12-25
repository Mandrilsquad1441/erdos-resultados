#!/bin/sh
# Reproduces every search used in the write-up.  B = eqs2 (main), A = eqs (cross-check).
# Output: datos/B_j_k_X_d.txt and datos/A_j_k_X_d.txt
mkdir -p datos
for a in "2 4 1e12 0" "3 4 1e12 0" "3 4 1e12 1" "4 5 1e15 0" "4 5 1e15 1" "5 6 1e16 0" "5 6 1e16 1" "6 7 1e17 0" "4 6 1e18 0" "2 2 1e7 0" "3 3 1e9 0" "4 4 1e12 1"; do
  set -- $a
  ./eqs2 $1 $2 $3 $4 60000000 > datos/B_$1_$2_$3_$4.txt
  ./eqs  $1 $2 $3 $4 60000000 > datos/A_$1_$2_$3_$4.txt
done
for a in "2 5 1e15 0" "3 5 1e16 0" "3 6 1e20 0" "5 7 1e19 0" "6 7 1e18 0" "6 7 1e19 1" "7 8 1e21 0"; do
  set -- $a
  ./eqs2 $1 $2 $3 $4 60000000 > datos/B_$1_$2_$3_$4.txt
done
