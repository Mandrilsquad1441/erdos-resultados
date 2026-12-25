#!/bin/zsh
# Independent re-check of the published table M(14..26) (itsfinidi, z8dwud):
# window length t = M-1 must have no deficient window, t = M-2 must have some.
cd "$(dirname "$0")"; mkdir -p tabla

for row in "14 27 360360" "15 29 360360" "16 31 720720" "17 34 12252240" "18 35 12252240" \
           "19 40 232792560" "20 43 232792560" "21 43 232792560" "22 49 232792560" \
           "23 52 5354228880" "24 52 5354228880" "25 58 26771144400" "26 61 26771144400"; do
  set -- ${=row}
  n=$1; M=$2; L=$3
  for t in $((M-1)) $((M-2)); do
    nice -n 10 ./sweep_a $n $t 0 $L > tabla/A_n${n}_t${t}.txt
  done
  echo "n=$n M=$M: $(grep -o 'deficient=[0-9]*' tabla/A_n${n}_t$((M-1)).txt) at t=M-1, $(grep -o 'deficient=[0-9]*' tabla/A_n${n}_t$((M-2)).txt) at t=M-2" >> tabla/resumen.txt
done

