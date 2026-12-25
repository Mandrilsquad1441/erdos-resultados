#!/bin/zsh
# Reproduce every number of the write-up.  Run from a new empty directory:
#   zsh /path/codigo/reproducir.sh /path/codigo
set -e
C=$1
cc -O3 -march=native -o cellsA  $C/cellsA.c
cc -O3 -march=native -o verifyB $C/verifyB.c
cc -O3 -march=native -o masksC  $C/masksC.c
cc -O3 -march=native -o greedyE $C/greedyE.c -lm
cp $C/*.py .
# 1. the 16 published cells
./cellsA 6 904 908 1108 1112 12 > rep16.txt
./masksC 8 3616 3632 4432 4448 > masks8_report.txt
# 2. the whole square [14,15)x[17,18): 64x64 cells of side 1/64, subdivision to depth 16
./cellsA 6 896 960 1088 1152 16 > Q16.txt
python3 -I tiling.py Q16.txt 6 896 960 1088 1152
./verifyB 16 < Q16.txt | tail -1
./masksC 6 896 960 1088 1152 > masks6.txt
python3 -I summ.py Q16.txt 6 | head -3
python3 -I table64.py Q16.txt table64_Q16.csv
python3 -I sampleD.py Q16.txt
# 3. explicit incomplete pairs in the 58 remaining cells
python3 -I badpoints.py Q16.txt 6 > bad58.txt
python3 -I badcheckF.py bad58.txt > badcheckF.out; tail -1 badcheckF.out
# 4. direct backtracking on the full sequence
./greedyE 200 300 1000000
./greedyE 201 314 1000000
# 5. minimum of G over the 91 integer-part classes
python3 -I survey.py . > survey.txt; grep -c NOT_EXACT survey.txt || true
# 6. (optional, Program A only) deeper subdivision to depth 20, about 45 s
./cellsA 6 896 960 1088 1152 20 > Q20.txt; python3 -I summ.py Q20.txt 6 | head -3
