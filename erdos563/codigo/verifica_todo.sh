#!/bin/zsh
# verifica_todo.sh [rapido|n1718] : ejecuta los programas A y B sobre las celdas de control (valores publicos) y las nuevas.
# Cada linea "n m t": existe una coloracion de K_n con >= t aristas de cada color en todo m-conjunto?  (SAT / UNSAT)
# Con el argumento "rapido" se omite la celda lenta 16 11 25 (ver datos/A_16_11_25.log y datos/B_16_11_25.log).
# Cada programa tiene un limite de LIM segundos por celda (por defecto 1200); si lo supera se escribe LIMITE.
# (El programa B es lento para ENCONTRAR algunos testigos; las celdas SAT nuevas se comprueban ademas con perfil.py.)
cd ${0:A:h}
cc -O3 -march=native -o progA progA.c && cc -O3 -march=native -o progB progB.c || exit 1
LIM=${LIM:-1200}
export LIM
corre() {  # escribe SAT / UNSAT / LIMITE
  local r=$("$@" 2>/dev/null | grep "CELL" | sed 's/.*: \([A-Z]*\) .*/\1/'); [[ "$r" == INCOMPLETE ]] && r=LIMITE; echo ${r:-LIMITE}
}
controles=("8 6 6" "8 6 7" "10 6 5" "10 6 6" "10 7 9" "10 7 10" "11 7 8" "11 7 9" "11 8 12" "11 8 13" "12 8 12" "12 8 13" "12 9 16" "12 9 17" "12 10 21" "12 10 22" "13 8 12" "13 8 13" "13 9 16" "13 9 17" "13 10 21" "13 10 22" "13 11 27" "13 11 28" "14 9 15" "14 9 16" "14 12 32" "14 12 33" "14 13 38" "14 13 39" "15 13 38" "15 13 39" "15 14 45" "15 14 46" "16 14 44" "16 14 45" "16 15 52" "16 15 53")
nuevas=("14 10 20" "14 10 21" "14 11 25" "14 11 26" "15 12 31" "15 12 32" "15 11 25" "15 11 26" "15 10 20" "16 13 37" "16 13 38" "16 12 31" "16 12 30" "16 11 24" "15 10 19")
[[ "$1" == "rapido" ]] || nuevas+=("16 11 25")
n1718=("17 13 37" "17 13 38" "18 16 59" "18 16 60" "18 15 50" "18 15 51")
lista=($controles $nuevas $n1718)
[[ "$1" == "n1718" ]] && lista=($n1718)   # solo las celdas de n=17 y n=18
for c in $lista; do
  a=$(corre ./celda.sh ${=c}); b=$(corre perl -e 'alarm shift; exec @ARGV' $LIM nice -n 15 ./progB ${=c})
  if [[ "$a" == "$b" ]]; then ok=coinciden; elif [[ "$a" == LIMITE || "$b" == LIMITE ]]; then ok="(sin comparar)"; else ok=DISCREPANCIA; fi
  echo "celda n m t = $c : A=$a B=$b $ok"
done
