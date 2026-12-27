#!/bin/sh
# Erdős #149: reproduce all computations (run from the erdos149 folder).
set -e
cc -O3 -march=native -o sei1 codigo/sei1.c
cc -O3 -march=native -o seiv codigo/seiv.c
cc -O3 -march=native -o recuento codigo/recuento.c
for n in $(seq 3 55); do ./sei1 $n | ./seiv $n; done
for n in $(seq 3 55); do ./recuento $n; done
for n in $(seq 3 20); do ./sei1 $n; done > cert.txt
python3 -I codigo/control_small.py 13 cert.txt   # control exacto
python3 -I codigo/controles_negativos.py 16
python3 -I codigo/check_types.py 56 3000 400   # lemas, circulantes
python3 -I codigo/check_types_abel.py all 48   # lemas, grupos abelianos
python3 -I codigo/abel_gen.py > abel.txt && python3 -I codigo/abel_ver.py abel.txt   # teorema D
python3 -I codigo/abel_controles.py abel.txt
cc -O3 -o sq149 codigo/comprobacion_independiente/sq149.c && for n in $(seq 3 55); do ./sq149 $n; done   # censo independiente
python3 -I codigo/comprobacion_independiente/abel_chk.py   # teorema D, independiente
