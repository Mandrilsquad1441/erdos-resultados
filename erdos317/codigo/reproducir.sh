#!/bin/sh
# Reproduce every table in datos/ on one core. Measured: about 4.5 min for n <= 142,
# plus about 17 min for E (143 <= n <= 172) and 33 min for D on that range.
# Peak RAM: about 0.9 GB (E at n >= 163 holds 3^16 classes of 16 bytes).
set -e
cc -O3 -o b317a b317a.c -lm
cc -O3 -o b317c b317c.c -lm
cc -O3 -o b317e b317e.c -lm
for n in $(seq 4 120); do ./b317a $n; done > A_4_120.txt          # method A
for n in $(seq 49 142); do ./b317c $n; done > C_49_142.txt         # method C (A generalised)
for n in $(seq 143 172); do ./b317e $n; done > E_143_172.txt       # method E (C + branch on d_143)
sed 's/n=\([0-9]*\) B=\([0-9]*\).*/\1 \2/' A_4_120.txt > pares_A.txt
sed 's/n=\([0-9]*\) B=\([0-9]*\).*/\1 \2/' C_49_142.txt | awk '$1>120' > pares_C.txt
sed 's/n=\([0-9]*\) B=\([0-9]*\).*/\1 \2/' E_143_172.txt > pares_E.txt
python3 -I b317b.py < pares_A.txt > B_4_120.txt                                # method B (exact, Python)
printf "1 1\n2 1\n3 1\n" | cat - pares_A.txt pares_C.txt pares_E.txt | python3 -I b317d.py > D_1_172.txt   # method D
python3 -I brute317.py 18 > brute_1_18.txt                                     # literal check, n <= 18
cat A_4_120.txt > testigos.txt; awk -F'[= ]' '$2>120' C_49_142.txt >> testigos.txt; cat E_143_172.txt >> testigos.txt
python3 -I verify_witness.py testigos.txt                                      # exact Fraction check of witnesses
grep -c EXACT D_1_172.txt                                                      # expected: 172
