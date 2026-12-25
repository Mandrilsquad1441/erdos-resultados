#!/bin/zsh
# Reproduce everything (about 1 h on one core). Run from this folder; lists go to ./listas (about 600 MB).
set -e
cc -O3 -march=native -o pa pa.c
cc -O3 -march=native -o pbq pbq.c
cc -O3 -march=native -o pbc pbc.c
mkdir -p listas
M=1000000000
# id: 1=x^2+1 2=x^2+x+1 3=x^2+2 4=x^3+2 5=x^4+1
./pa 1 $M listas/A1.bin; ./pbq 0 1 $M listas/B1.bin
./pa 2 $M listas/A2.bin; ./pbq 1 1 $M listas/B2.bin
./pa 3 $M listas/A3.bin; ./pbq 0 2 $M listas/B3.bin
./pa 4 $M listas/A4.bin; ./pbc 4 $M listas/B4.bin 2>/dev/null
./pa 5 10000000 listas/A5.bin; ./pbc 5 10000000 listas/B5.bin 2>/dev/null
for i in 1 2 3 4 5; do cmp listas/A$i.bin listas/B$i.bin && echo "id=$i A=B"; done
shasum -a 256 listas/*.bin
for i in 1 2 3 4; do python3 analyze.py $i listas/A$i.bin $M > an$i.txt; done
python3 analyze.py 5 listas/A5.bin 10000000 > an5.txt
# brute force on prefixes, windows, minimisers
python3 brute.py 1 20000 listas/br1.bin   # compare with the first 1559 entries of A1.bin, etc.
python3 check_windows.py 1 listas/A1.bin $M 20000 976
python3 verify_min.py constantes_claims.txt
