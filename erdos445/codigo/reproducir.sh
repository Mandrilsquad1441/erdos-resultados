#!/bin/zsh
# Erdos #445: reproduce todo (1 hilo; unos 15 min en un Apple M-series).  Ejecutar dentro de codigo/.
set -e
cc -O2 -o cadena445 cadena445.c -lm
cc -O2 -o raices445 raices445.c -lm
# 0) umbral analitico P(0,805): menor entero con (p^c-1)(p^c-5) >= 8 p^(3/2)
python3 -I -c "
from decimal import Decimal as D, getcontext
getcontext().prec=60
G=lambda p:(D(p)**D('0.805')-1)*(D(p)**D('0.805')-5)/(8*D(p)**D('1.5'))
lo,hi=10**8,10**9
while hi-lo>1:
    m=(lo+hi)//2
    if G(m)>=1: hi=m
    else: lo=m
print('P(0.805) =',hi,' G(P) =',G(hi),' G(P-1) =',G(hi-1))"
# 1) programa 1 (cadena voraz con inversos por lotes) y 2) programa 2 (raices de x^2+dx-1), rango [3, 162200000]
for prog in cadena445 raices445; do
  lo=3
  while [ $lo -le 162200000 ]; do
    hi=$((lo+19999999 - (lo==3?3:0))); [ $hi -gt 162200000 ] && hi=162200000
    ./$prog 161 200 $lo $hi | grep -v "SIN CERTIFICAR"
    lo=$((hi+1))
  done
done
# 3) m(p) exacto, p <= 3e5; fuerza bruta literal p < 400; solidez; certificados de muestra
./cadena445 161 200 3 300000 2 > m_propio_3e5.txt
python3 -I bruta445.py 400 > bruta_400.txt
awk '$1<400' m_propio_3e5.txt | cmp - bruta_400.txt && echo "m(p) exacto = fuerza bruta (p<400)"
./cadena445 161 200 20000 300000 3
./raices445 161 200 3 300000 1 < m_propio_3e5.txt
./cadena445 161 200 162140000 162149300 1 > cert_cima.txt
python3 -I verifica_cadena.py cert_cima.txt
