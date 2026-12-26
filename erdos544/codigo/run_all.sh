#!/bin/sh
# runs every check of section 6; writes logs to ../datos/
set -e
cd "$(dirname "$0")"
cc -O3 -o verify2 verify2.c
cc -O3 -o alpha64 alpha64.c
python3 comprobar.py | tee ../datos/check_A.txt
python3 comprobar.py --json X1 ../datos/cert_X1.json | tee -a ../datos/check_A.txt
python3 comprobar.py --json X2 ../datos/cert_X2.json | tee -a ../datos/check_A.txt
( python3 comprobar.py --v2 X1 | ./verify2 ; python3 comprobar.py --v2 X2 | ./verify2 ) | tee ../datos/check_B.txt
python3 verify_gadget.py ../datos/cert_X1.json | tee ../datos/check_json.txt
python3 verify_gadget.py ../datos/cert_X2.json | tee -a ../datos/check_json.txt
python3 verify_gadget.py ../datos/control_txena_t3.json | tee -a ../datos/check_json.txt
( printf 'altered control, must be rejected: '; python3 verify_gadget.py ../datos/control_txena_t3_alterado.json 2>&1 | tail -1 ) | tee -a ../datos/check_json.txt
{
python3 e2e.py ../datos/cert_X1.json wagner 3
python3 e2e.py ../datos/cert_X1.json circ:13:1,5 3
python3 e2e.py ../datos/cert_X1.json circ:35:1,7,11,16 1
for s in 1 2 3 4 5 6; do python3 e2e.py ../datos/cert_X1.json randmtf:30:$s 2; done
for s in 7 8 9; do python3 e2e.py ../datos/cert_X1.json randmtf:36:$s 1; done
for s in 1 2 3 4 5; do python3 e2e.py ../datos/cert_X2.json twin:28:$s 1; done
} | tee ../datos/check_e2e.txt
for f in ../datos/H32_3-9.rows ../datos/H37_3-10.rows; do python3 comprobar.py --grafo $f; (wc -l < $f; awk '{print NF, $0}' $f) | ./alpha64; done | tee ../datos/check_H.txt
for f in ../datos/extra_X2_t2.json ../datos/extra_X2_t3.json ../datos/extra_X2_t4.json ../datos/extra_X2_t5_gain25.json; do python3 verify_gadget.py $f; python3 tov2.py $f | ./verify2; done | tee ../datos/check_extra.txt
echo "e2e cases: $(grep -c ' OK$' ../datos/check_e2e.txt) OK, $(grep -c FAIL ../datos/check_e2e.txt) FAIL"
