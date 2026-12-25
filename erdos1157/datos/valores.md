# Valores y órdenes (Erdős #1157)

Formato de las órdenes: `gen1157 r k s N M` (programa A) y `second1157 r k s N M` (programa B).
Cada una lista, salvo isomorfismo, todas las r-gráficas buenas con al menos M aristas en N vértices.
"max=v" en la última línea con M=v prueba f = v (no hay ninguna con más aristas) y da el número de extremales.
Los registros de A y B están en `logs/A_*.log` y `logs/B_*.log`; `compare.sh` comprueba que coinciden nivel a nivel.

## r = 4 (cierre de los intervalos de rolottr)

| valor | intervalo público | orden (M=v) | extremales | orden (M=v+1) |
|---|---|---|---|---|
| f4(10;6,3)=22 | [22,23] | 4 6 3 10 22 | 3 | 4 6 3 10 23 -> 0 |
| f4(11;6,3)=32 | [32,36] | 4 6 3 11 32 | 33 | 4 6 3 11 33 -> 0 |
| f4(11;7,3)=12 | [12,15] | 4 7 3 11 12 | 1 | 4 7 3 11 13 -> 0 |
| f4(10;7,4)=15 | [15,16] | 4 7 4 10 15 | 6 | 4 7 4 10 16 -> 0 |
| f4(12;8,4)=15 | [15,18] | 4 8 4 12 15 | 2 | 4 8 4 12 16 -> 0 |
| f4(11;8,5)=16 | [15,17] | 4 8 5 11 16 | 1 | 4 8 5 11 17 -> 0 |
| f4(12;8,5)=21 | [21,25] | (testigo de rolottr, comprobado) | no calculado | 4 8 5 12 22 -> 0 |

## r = 4 (valores nuevos)

| valor | orden (M=v) | extremales | orden (M=v+1) |
|---|---|---|---|
| f4(12;6,3)=48 | 4 6 3 12 48 | 1 | 4 6 3 12 49 -> 0 |
| f4(12;7,3)=15 | 4 7 3 12 15 (también 4 7 3 12 13: 4753 clases, max 15) | 1 | 4 7 3 12 16 -> 0 |
| f4(11;7,4)=21 | 4 7 4 11 21 | 14 | 4 7 4 11 22 -> 0 |
| f4(14;8,3)=14 | 4 8 3 14 14 | 1 | 4 8 3 14 15 -> 0 |
| f4(13;8,4)=19 | 4 8 4 13 19 | 3 | 4 8 4 13 20 -> 0 |

## r = 3, familias (9,7) y (10,8)

| valor | orden | extremales |
|---|---|---|
| f3(10;9,7)=8 | 3 9 7 10 8 | 4598 |
| f3(11;9,7)=11 | 3 9 7 11 11 | 31 |
| f3(12;9,7)=13 | 3 9 7 12 13 | 387 |
| f3(13;9,7)=16 | 3 9 7 13 16 | 8 |
| f3(14;9,7)=20 | 3 9 7 14 20 | 1 |
| f3(15;9,7)=22 | 3 9 7 15 22 | 6 |
| f3(11;10,8)=9 | 3 10 8 11 9 | 68367 |
| f3(12;10,8)=12 | 3 10 8 12 12 | 229 |
| f3(13;10,8)=14 | 3 10 8 13 14 | 3312 |

En cada fila r=3 el valor se obtuvo con A bajando M desde la cota de promedio floor(n f(n-1)/(n-3)): las órdenes con M mayor dieron lista vacía (registros `logs/Afam_*`). La orden con M=v ya basta (lista todo lo que tiene >= v aristas y su máximo es v); A y B coinciden en ella nivel a nivel para todas las filas (`logs/compare_r3_nuevos.txt`). Para r=4: `logs/compare_r4_nuevos.txt` y `logs/A_*`, `logs/B_*`.

## Testigos

`extremales/ext_r{r}_k{k}_s{s}_n{n}_m{m}.txt`: todos los sistemas extremales (uno por línea; vértices en hexadecimal).
`python3 check_all_extremal.py extremales` los comprueba sobre todos los k-conjuntos.
