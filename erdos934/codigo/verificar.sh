#!/bin/zsh
# Reproduce las bases y comprueba todos los testigos con los dos verificadores independientes.
cd "$(dirname "$0")"; D=../datos
cc -O2 -o check_fw check_fw.c || exit 1
python3 -I mkcay.py 5 8 2 "0,0 0,1 0,4 1,1 1,3 2,5 3,3" | cmp - $D/G280_d7_t3_base.txt && echo "base 280 reproducida"
python3 -I mkcay.py 16 6 9 "0,0 13,5 15,3 0,2 13,0 5,0 1,5 8,4 9,2 15,0 5,5" | cmp - $D/G1056_d11_t3_base.txt && echo "base 1056 reproducida"
python3 -I mkgq.py 5 1 | cmp - $D/G1092_d7_t4_base.txt && echo "base 1092 reproducida"
for x in "G280_d7_t3_base 7 3" "G286_d7_t3 7 3" "G1056_d11_t3_base 11 3" "G1066_d11_t3 11 3" "G1092_d7_t4_base 7 4" "G1116_d7_t4 7 4"; do
  set -- ${=x}
  python3 -I check_bfs.py $D/$1.txt $2 $3 | cut -c1-150
  ./check_fw $D/$1.txt $2 $3 | cut -c1-110
done
echo "--- controles negativos (deben decir FAIL) ---"
python3 -I check_bfs.py $D/G286_d7_t3.txt 7 2 | cut -c1-80
python3 -I check_bfs.py $D/G286_d7_t3.txt 6 3 2>&1 | tail -1 | cut -c1-80
grep -v '^81 27$' $D/G286_d7_t3.txt | sed '1s/.*/82 285/' > /tmp/ctrl934.txt; python3 -I check_bfs.py /tmp/ctrl934.txt 7 3 | cut -c1-110; ./check_fw /tmp/ctrl934.txt 7 3 | cut -c1-80; rm -f /tmp/ctrl934.txt
