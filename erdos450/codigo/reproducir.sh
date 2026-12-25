#!/bin/zsh
# Erdos #450: reproduce la tabla (1 hilo; cerca de una hora estimada con n=14, unos 15 min sin el: ./reproducir.sh sin14).  Ejecutar dentro de codigo/.
set -e
cc -O2 -o paseo450 paseo450.c
cc -O3 -o huecos450 huecos450.c
: > salida_paseo.txt
for n in 2 3 4 5 6 7 8 9 10 11 12 13; do for e in "1 2" "3 5" "2 3" "3 4"; do ./paseo450 $n ${=e} | tee -a salida_paseo.txt; done; done
for n in 2 3 4 5 6 7 8 9 10 11 13 12; do ./huecos450 $n 1024 1 2 3 5 2 3 3 4; done      # escribe perfil_n<n>.txt
python3 -I testigos450.py salida_paseo.txt
for n in 2 3 4 5; do python3 huecos450.py bruta $n 1 2; done
for n in 3 4 5 6 7 8; do python3 huecos450.py $n 1 2; done                              # necesita numpy
[ "$1" = "sin14" ] || ./paseo450 14 1 2                                                   # unos 20 min
[ "$1" = "sin14" ] || ./huecos450 14 320 1 2                                              # unos 20 min; escribe perfil_n14.txt
[ "$1" = "sin14" ] || for e in "1 2" "3 5" "2 3" "3 4"; do python3 -I umbral450.py perfil_n14.txt ${=e}; done
