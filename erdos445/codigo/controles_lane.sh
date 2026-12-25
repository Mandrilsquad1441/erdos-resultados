#!/bin/zsh
# Controles de #445 (unos 3 min, 1 hilo).  Requiere: cadena445, raices445 compilados; tablas publicas en ../pub (solo datos).
cd "$(dirname "$0")"   # run from the codigo/ folder
PUB=../pub
echo "== C1: m(p) exacto propio, p <= 300000, frente a tablas publicas"
nice -n 15 ./cadena445 161 200 3 300000 2 > m_propio_3e5.txt
wc -l m_propio_3e5.txt
gzip -dc $PUB/bl_m.gz | awk '$1<=300000{print $1,$2}' | cmp - m_propio_3e5.txt && echo "identico a backlands420 (p<=3e5)"
tail -n +2 $PUB/balsa_H.csv | awk -F, '{print $1,$2}' > balsa_pm.txt
awk '$1<=100000' m_propio_3e5.txt | cmp - balsa_pm.txt && echo "identico a Balsa (p<=1e5)"
echo "== C2: fuerza bruta literal p < 400"
python3 -I bruta445.py 400 > bruta_400.txt; awk '$1<400' m_propio_3e5.txt | cmp - bruta_400.txt && echo "identico a la fuerza bruta (p<400)"
echo "== C3: solidez (W = m(p)-1 no debe certificarse nunca)"
nice -n 15 ./cadena445 161 200 20000 300000 3
nice -n 15 ./raices445 161 200 3 300000 1 < m_propio_3e5.txt
echo "== C4: muestra aleatoria de 300 primos en (3e5, 2e6]: m(p) propio frente a tabla publica"
gzip -dc $PUB/bl_m.gz | awk 'BEGIN{srand(445)} $1>300000 && rand()<0.0025{print $1,$2}' > muestra_pub.txt; wc -l < muestra_pub.txt
: > muestra_propia.txt; while read p m; do ./cadena445 161 200 $p $p 2 >> muestra_propia.txt; done < muestra_pub.txt
cmp muestra_pub.txt muestra_propia.txt && echo "muestra identica"
echo "== C5: certificados de cadena de muestra y verificador independiente"
nice -n 15 ./cadena445 161 200 162140000 162149300 1 > cert_cima.txt
nice -n 15 ./cadena445 161 200 100000000 100002000 1 > cert_1e8.txt
nice -n 15 ./cadena445 161 200 20000 21000 1 > cert_2e4.txt
for f in cert_cima.txt cert_1e8.txt cert_2e4.txt; do python3 -I verifica_cadena.py $f; done
