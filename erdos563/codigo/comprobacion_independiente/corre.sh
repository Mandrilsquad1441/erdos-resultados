#!/bin/zsh
# Comprobación independiente (Claude Opus 5.5).
# 1) c563 y c563v2 en 35 celdas de control; 2) c563v2 en las tres celdas (d), repartido en P procesos por sucesión de grados;
# 3) fuerza bruta sobre todos los testigos que imprimen y sobre los testigos del envío.
# Uso: ./corre.sh [P]   (P por defecto 4; las celdas (d) piden unas 6 h de CPU con c563v2; c563 es unas 20 veces más lento)
# Para c563 en una celda: ./c563 n m t [parte partes]
cd ${0:A:h}
P=${1:-4}
cc -O3 -march=native -o c563 c563.c && cc -O3 -march=native -o c563v2 c563v2.c || exit 1
mkdir -p salida/v1 salida/v2
for c in "10 6 5" "10 6 6" "11 7 8" "11 7 9" "12 9 16" "12 9 17" "13 10 21" "13 10 22" "13 11 27" "13 11 28" "14 9 15" "14 9 16" \
         "14 12 32" "14 12 33" "14 13 38" "14 13 39" "15 13 38" "15 13 39" "15 14 45" "15 14 46" "16 14 44" "16 14 45" "16 15 52" "16 15 53" \
         "14 11 25" "14 11 26" "14 10 20" "14 10 21" "15 12 31" "15 12 32" "15 11 25" "15 11 26" "18 16 59" "18 16 60" "18 15 50"; do
  ./c563 ${=c} > salida/v1/out_${c// /_}.txt; ./c563v2 ${=c} > salida/v2/out_${c// /_}.txt
  echo "$(grep CELL salida/v1/out_${c// /_}.txt | sed 's/ part.*//') v1=$(grep -o 'UNSAT\|SAT' salida/v1/out_${c// /_}.txt | tail -1) v2=$(grep -o 'UNSAT\|SAT' salida/v2/out_${c// /_}.txt | tail -1)"
done
for c in "15 10 20" "16 12 31" "16 11 25"; do
  for ((k=0;k<P;k++)); do ./c563v2 ${=c} $k $P > salida/v2/tgt_${c// /_}_p$k.txt & done; wait
  grep -h CELL salida/v2/tgt_${c// /_}_p*.txt
done
python3 -I checkwit.py salida/v1; python3 -I checkwit.py salida/v2
python3 -I w563.py ../../datos/testigos.txt
