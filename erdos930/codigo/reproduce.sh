#!/bin/zsh
# Reproduce los registros de datos/ (1 hilo; unos 6 minutos en total). Uso: ./reproduce.sh
cc -O3 -o rachas rachas.c; cc -O3 -o rachas_tipos rachas_tipos.c; cc -O3 -o tres tres.c; cc -O3 -o dfs dfs.c
B=100000000000
{
echo "# C1 r=3, d>=8, max<=2000: tres.c"; ./tres 2000 8 | sort
echo "# C1 r=3, d>=8, max<=2000: rachas.c"; ./rachas 16 2000 8 3 $B 1000000 0
echo "# C2 r=5, d>=11, max<=600: rachas.c (numero de soluciones)"; ./rachas 22 600 11 5 $B 1000000 0 | wc -l
echo "# C2 r=5, d>=11, max<=600, longitudes<=60: dfs.c (numero de soluciones distintas)"; ./dfs 600 11 60 5 | sort -u | wc -l
echo "# C3 <=4 rachas, d>=9, max<=1000: rachas.c"; ./rachas 18 1000 9 4 $B 1000000 0
echo "# C3 r=4, d>=9, max<=1000, longitudes<=60: dfs.c"; ./dfs 1000 9 60 4 | sort -u
echo "# N1 <=4 rachas, d>=10, max<=1500: rachas.c"; ./rachas 20 1500 10 4 $B 1000000 0
echo "# N2 <=5 rachas, d>=12, max<=1200: rachas.c"; ./rachas 24 1200 12 5 $B 1000000 0
echo "# N2 r=5, d>=12, max<=1200, longitudes<=50: dfs.c"; ./dfs 1200 12 50 5
echo "# N3 <=7 rachas, d>=12, max<=1200"; ./rachas 24 1200 12 7 $B 1000000 0
echo "# N4 <=7 rachas, d>=14, max<=1500"; ./rachas 28 1500 14 7 $B 1000000 0
echo "# P1 <=8 rachas, d>=14, max<=1500 (un ejemplo por tipo)"; ./rachas_tipos 28 1500 14 8 $B 1000000 0
echo "# N5 <=16 rachas, d>=15, max en [1328,1360]"; ./rachas 1328 1360 15 16 $B 1000000 0
echo "# N6 <=8 rachas, d>=15, max en [1638,1656]"; ./rachas 1638 1656 15 8 $B 1000000 0
echo "# P2 <=11 rachas, d>=15, max en [1638,1656] (un ejemplo por tipo)"; ./rachas_tipos 1638 1656 15 11 $B 1000000 0
echo "# N7 <=16 rachas, d>=16, max en [1638,1656]"; ./rachas 1638 1656 16 16 $B 1000000 0
echo "# N8 <=7 rachas, d>=13, max<=1500"; ./rachas 26 1500 13 7 $B 1000000 0
} 2>&1
