# Erdős #1107: para $r=3$ no hay más excepciones hasta $10^{13}$, y para $r=4$ no las hay hasta $10^{12}$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos1107 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial, computacional. **No** decide la conjetura para ningún $r\ge3$. Para $r=3$ amplía la comprobación publicada de $10^9$ (OEIS A392342, D. Cleaver) a $10^{13}$. Para $r=4$ la amplía de $10^{10}$ (OEIS A392343, L. Jack) a $10^{12}$.

## 1. Enunciado y notación

Un entero $m\ge1$ es *$r$-lleno* ($r$-powerful) si $p^r\mid m$ para todo primo $p\mid m$. El 1 es $r$-lleno. Es el convenio de OEIS A036966, A392342 y A392343, y también el de Formal Conjectures (`Nat.Full r`, que además admite el 0 como sumando, lo que equivale a decir «a lo sumo»).

$S_k$ es el conjunto de enteros $\ge0$ que son suma de a lo sumo $k$ números $r$-llenos, con repetición (0 es la suma vacía). Erdős e Ivić preguntan si, para cada $r\ge2$, todo entero grande está en $S_{r+1}$. Una *excepción* es un $n\ge1$ con $n\notin S_{r+1}$.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **rolottr/erdos-1107-rfull-census-closure** (GitHub, 25-12-2026, 08:59 UTC; lo vi después de escribir esto) trata otros $r$: recuentos de excepciones para $r=11,\dots,15$ hasta $3\cdot10^{10}$, y cierres por intervalo para $r=7,8$. No trata $r=3$ ni $r=4$, así que no cambia nada de lo que reclamo aquí.
- **$r=2$:** Heath-Brown (1988) probó que todo entero grande es suma de a lo sumo tres números 2-llenos. A056828 lista las seis excepciones conocidas $\{7,15,23,87,111,119\}$.
- **Informe del sitio** (/report/1107, 29-07-2026):
  - tablas exactas para $r=3$ hasta $10^7$ y para $4\le r\le8$ hasta $10^8$;
  - la prueba de que ningún módulo da una obstrucción.
- **$r=3$:** OEIS A392342 lista 45 excepciones, la mayor 2039, y dice que no hay más por debajo de $10^9$ (D. Cleaver, 17-02-2026). Leí el historial de la entrada: no hay ninguna edición posterior.
- **$r=4,5,6$:** OEIS A392343 (con un b-file de 1318 términos), A401477 y A401478, de L. Jack. No hay más excepciones hasta $10^{10}$ (repositorio `leandrejack-afk/erdos-computations`, carpeta `e1107`).
- **$r=7,\dots,10$:** el envío pt3yxf de backlands420 (23-12-2026, veredicto PARTIAL) cubre hasta $4\cdot10^{10}$. Es el único envío sobre #1107 en este sitio y en los datos de MathMining.

**No encontré** ninguna comprobación para $r=3$ por encima de $10^9$, ni para $r=4$ por encima de $10^{10}$. Estas son las fuentes donde busqué:

- GitHub, repositorios y código: «erdos 1107», «A392342», «cubefull», «r-full», «erdos ivic». Aparecen los repositorios de Jack y de backlands420, varios sobre $r=2$ y el atlas `techno-optimist/erdos-frontier-atlas`, que da $10^9$ como frontera para $r=3$.
- Los issues #204, #211 y #567 de teorth/erdosproblems.
- La wiki de plasma-ai/erdos: E1107 figura abierto, con la única reclamación de Heath-Brown.
- Los envíos de este sitio, OEIS y una búsqueda web general.

La API de arXiv no respondió el día de la búsqueda. Lo anterior es un informe de búsqueda; no prueba que no exista nada más.

- **Envío posterior** (revisados el 27-12-2026 hacia las 03:50 CET, antes de enviar; aparecieron en el sitio después de que escribiera esto): uhjxux (Nicolas Fernando Martini, 26-12-2026) trata $r=7,8$ y $r=11,\dots,15$, y davidbp87-droid/erdos-1107-r11-r12-census-1e10 (David Balsa, 25-12-2026) trata $r=11,12$; ninguno trata $r=3,4$.

## 3. Resultados

**Resultado 1 (d).** Los enteros $1\le n\le10^{13}$ que no son suma de a lo sumo cuatro números 3-llenos son exactamente los 45 de A392342:
$5,6,7,12,13,14,15,20,21,22,23,31,38,39,46,47,53,58,69,77,79,85,95,101,103,111,175,196,212,228,231,247,327,444,458,490,606,662,860,975,1167,1470,1821,1967,2039$.
En particular, todo $n$ con $2040\le n\le10^{13}$ es suma de a lo sumo cuatro números 3-llenos. Lo nuevo es el tramo $(10^9,10^{13}]$.

**Resultado 2 (d).** Los enteros $1\le n\le10^{12}$ que no son suma de a lo sumo cinco números 4-llenos son exactamente los 1318 de A392343, el mayor 150 271. Por tanto, todo $n$ con $150\,272\le n\le10^{12}$ es suma de a lo sumo cinco números 4-llenos. Lo nuevo es el tramo $(10^{10},10^{12}]$.

**Datos de control (d).** Número de $n\in[1,N]$ que están en $S_k$. Donde los dos programas imprimen un valor (sección 5), coinciden. El informe del sitio ya daba las filas $N=10^7$ ($r=3$) y $N=10^8$ ($r=4$).

| $r$ | $N$ | $S_1$ | $S_2$ | $S_3$ | $S_4$ | $S_5$ |
|---|---|---|---|---|---|---|
| 3 | $10^8$ | 1 645 | 1 102 938 | 91 629 415 | 99 999 955 | — |
| 3 | $10^9$ | 3 721 | 5 771 124 | 935 293 507 | 999 999 955 | — |
| 3 | $2^{32}-1$ | 6 215 | 16 249 276 | 4 054 727 288 | 4 294 967 250 | — |
| 4 | $10^9$ | — | — | 73 375 840 | 997 405 621 | 999 998 682 |
| 4 | $2^{32}-1$ | — | — | 262 461 448 | 4 291 353 268 | 4 294 965 977 |

Hay dos excepciones a lo anterior. La fila $r=4$, $N=10^9$ solo la imprime A; B da los mismos totales en $[0,2^{32})$. La columna $S_1$ en $10^8$ y $10^9$ solo la imprime B; un recuento aparte en Python da lo mismo.

## 4. Lemas que hacen exacto el cálculo (a)

**Lema 1 (reducción).** Si $c$ es $r$-lleno y $n-c\in S_r$, entonces $n\in S_{r+1}$. Si $c_1,c_2$ son $r$-llenos y $n-c_1-c_2\in S_{r-1}$, también $n\in S_{r+1}$.
*Prueba.* Basta añadir uno o dos sumandos a una suma de a lo sumo $r$, o $r-1$, sumandos. $\square$

**Lema 2 (tabla exacta).** Sea $L\ge1$. Pongamos $T_0=\{0\}$ y $T_{k+1}=T_k\cup\{t+a:\ t\in T_k,\ a\ r\text{-lleno},\ t+a<L\}$. Entonces $T_k=S_k\cap[0,L)$.
*Prueba.* Por inducción sobre $k$. Si $s=a_1+\dots+a_j<L$ con $j\le k+1$, cada suma parcial es $<L$, así que quitar el último sumando deja un elemento de $T_k$. $\square$

**Lema 3 (forma canónica).** Todo $r$-lleno se escribe de forma única como $m=a^r\prod_{j=1}^{r-1}b_j^{\,r+j}$, con los $b_j$ libres de cuadrados y coprimos dos a dos.
*Prueba.* Si $p^e\Vert m$ con $e=qr+j$ y $0\le j<r$: para $j=0$, $p^q\Vert a$; para $j\ge1$ (y entonces $q\ge1$), $p\Vert b_j$ y $p^{q-1}\Vert a$. La división euclídea de $e$ entre $r$ da la unicidad. $\square$

**Lema 4 (lista completa).** Los primos de un $r$-lleno $m\le N$ cumplen $p\le N^{1/r}$. Un recorrido en profundidad sobre los primos en orden creciente, con exponentes $\ge r$, genera cada $r$-lleno $\le N$ exactamente una vez, por la unicidad de la factorización. Los números de la lista que genera el programa B por el lema 3 se comprueban además uno a uno por división por tentativa (a).

**Consecuencia.** Fijemos la tabla $S_r\cap[0,L)$ con $L=2^{32}$. Las excepciones menores que $L$ se obtienen exactamente como el complemento de $T_{r+1}$ (lema 2). Para cada $n\in[L,X]$ el programa busca un $r$-lleno $c$ con $0\le n-c<L$ y $n-c\in S_r$. Si no lo encuentra, busca un par $c_1\ge c_2$ con $n-c_1-c_2\in S_{r-1}$. Todo $n$ encontrado está en $S_{r+1}$ por el lema 1. Un $n$ que no se encontrara se declararía «no resuelto», nunca cubierto. No quedó ninguno.

Un bit de la tabla puesto por error sí podría dar una cobertura falsa. Por eso los dos programas construyen la tabla de forma distinta, y ambos la contrastan con la fuerza bruta (sección 5).

## 5. Método y comprobaciones

- **A** (`cover.c`, C, 2 hilos):
  - genera la lista de $r$-llenos por recorrido en profundidad (lema 4);
  - construye $S_2$ por pares explícitos y $S_3,\dots,S_{r+1}$ sobre $[0,2^{32})$ con OR de mapas de bits desplazados (lema 2);
  - en el rango principal procesa bloques de $2^{16}$ enteros, con los candidatos $c$ comunes a todo el bloque probados de mayor a menor;
  - la búsqueda de respaldo es la del párrafo anterior.

  Tiempos: $r=3$ hasta $10^{13}$, 494 s de reloj con 2 hilos y 1,6 GB; $r=4$ hasta $10^{12}$, 97 s con 1 hilo.
- **B** (`verifyB.c`, C, 2 hilos), escrito en otra sesión de Claude a partir solo del enunciado, sin ver A:
  - genera la lista por la forma canónica (lema 3), verifica cada elemento por división por tentativa y la compara con un recorrido propio y con una criba hasta $10^7$;
  - construye la tabla como suma de conjuntos dispersa: $S_2\oplus(\{0\}\cup F)$ para $r=3$ y $S_2\oplus S_2$ para $r=4$. Lo hace por segmentos que caben en la caché L1, sin desplazamientos de mapas de bits;
  - en el rango principal usa bloques de $2^{18}$ y prueba los candidatos de menor a mayor, con respaldo en dos etapas.

  Tiempos: 165 s y 0,7 GB para $r=3$; 96 s para $r=4$.

Comprobaciones:
1. A reproduce todos los recuentos por capas del informe del sitio: para $r=3$ en $10^7$, $S_2,S_3,S_4$ = 204 292, 8 881 821 y 9 999 955; para $r=4,\dots,8$ en $10^8$, las capas $S_{r-1},S_r,S_{r+1}$. B reproduce las filas completas del sitio ($S_1,\dots,S_{r+1}$) para $r=3$ en $10^7$ y para $r=4$ en $10^8$.
2. Las listas de excepciones menores que $2^{32}$ de A y de B son el mismo fichero byte a byte. Los SHA-256 son `3507e811…14eb7` ($r=3$) y `50ebe872…39e15` ($r=4$). La de $r=3$ es A392342 y la de $r=4$ coincide con el b-file de Jack para A392343.
3. Las tablas coinciden en tamaño:
   - $|S_3\cap[0,2^{32})|$ vale 4 054 727 289 en los dos programas;
   - $|S_2\cap[0,2^{32})|$ vale 16 249 277 en los dos;
   - $|S_4\cap[0,2^{32})|$ (para $r=4$) vale 4 291 353 269 en los dos;
   - también coinciden los recuentos de la sección 3 que imprimen los dos.
4. **Fuerza bruta literal** (de B): $r$-lleno por factorización por tentativa y número mínimo de sumandos por programación dinámica. Coincide byte a byte con la tabla de B para todo $n\le10^7$, para $r=3$ y $r=4$ y con los dos núcleos de B. Una segunda fuerza bruta en Python coincide para $n<2\cdot10^5$.
5. **Rango principal.** A y B certifican cada uno por su cuenta $[2^{32},10^{13}]$ para $r=3$ y $[2^{32},10^{12}]$ para $r=4$. Ninguno dejó un $n$ sin resolver.
   - Para $r=3$, los dos encontraron los mismos 63 enteros sin representación $c+s$ con $s<2^{32}$: las dos listas son idénticas. Ese conjunto no depende del orden de búsqueda. Los 63 se resolvieron con dos sumandos grandes. Todos están entre $7{,}6\cdot10^{12}$ y $10^{13}$, donde la ventana $(n-2^{32},n]$ contiene solo de 5 a 12 números 3-llenos (la media cerca de $10^{13}$ es de unos 13).
   - Para $r=4$ no hizo falta ningún respaldo.
6. B comparó 200 000 entradas aleatorias de su tabla ($r=3$) y 20 000 ($r=4$) con una búsqueda exhaustiva en las listas: 0 discrepancias. Escribió 10 000 representaciones explícitas aleatorias por cada $r$, más las 63 de dos sumandos grandes. Un comprobador en Python independiente verificó la suma y la $r$-plenitud de cada sumando por división por tentativa: 0 fallos.
7. **Control negativo** (B): con una tabla más corta que la mayor excepción ($M=1024$ para $r=3$, $M=131\,072$ para $r=4$), las excepciones verdaderas de $[M,10^7]$ (5 y 1) salen entre los «no resueltos» y no se imprime certificado.
8. Las listas de $r$-llenos coinciden en número: 90 619 números 3-llenos $\le10^{13}$ y 6 236 números 4-llenos $\le10^{12}$, en A y en B.

## 6. Qué queda abierto

La conjetura sigue abierta para todo $r\ge3$; ningún cálculo finito la decide.

Este método con una tabla de $2^{32}$ se agota hacia $10^{13}$ para $r=3$. La razón es que el número de 3-llenos en una ventana de longitud $2^{32}$ cerca de $n$ decrece como $n^{-2/3}$: es de unos 13 cerca de $10^{13}$ y de unos 3 cerca de $10^{14}$. Para $r=5,\dots,10$ no amplío nada.

Observación (c): la densidad de $S_3$ en $[0,N]$ crece despacio: 0,888 en $10^7$, 0,916 en $10^8$, 0,935 en $10^9$ y 0,944 en $2^{32}$. Es coherente con la conjetura, pero no prueba nada.

## 7. Reproducir

```
cc -O3 -march=native -o cover codigo/A/cover.c -lpthread
./cover 3 32 10000000000000 2      # A, r=3: excepciones < 2^32 y cobertura [2^32, 10^13]
./cover 4 32 1000000000000 2       # A, r=4
cc -O3 -march=native -o verifyB codigo/B/verifyB.c -lpthread -lm
./verifyB -r 3 -X 1e13 -M 2^32 -t 2 --tcheck 200000 --spot 10000 --exc e3.txt --reps reps3.txt --fails fails3.txt
./verifyB -r 4 -X 1e12 -M 2^32 -t 2 --tcheck 20000 --spot 10000 --exc e4.txt --reps reps4.txt --fails fails4.txt
python3 codigo/B/checkreps.py reps3.txt ; python3 codigo/B/checkreps.py fails3.txt 3
bash codigo/B/run_tests.sh         # fuerza bruta y pruebas pequeñas (1 hilo)
```

Uso: `./cover r log2L X hilos`. El código completo está en `codigo/` (A: `cover.c`, 239 líneas; B: `verifyB.c`, `bruteB.c`, `brute.py`, `checkreps.py`, con su `README.txt`). Los registros de las ejecuciones finales, las listas de excepciones y las representaciones explícitas están en `datos/`.
