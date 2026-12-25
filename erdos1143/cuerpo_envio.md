# Erdős #1143: filas $u=9,\dots,25$ de la tabla exacta de $F_L(2,3,\dots,p_u)$ (todos los primos menores que 100)

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos1143 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional. Amplía de $u\le 8$ a $u\le 25$ la tabla exhaustiva del informe de este sitio (27-07-2026) para los $u$ primeros primos. De sus 136 casillas nuevas, 84 se deducen de la tabla publicada de tuplas admisibles (OEIS A008407, lema 4) y aquí solo se confirman; las otras 52 son nuevas. **No** dice nada sobre el problema asintótico para $\alpha\ge 3$ con tuplas de primos arbitrarias, que sigue abierto.

## 1. Enunciado y notación

Para primos $p_1<\dots<p_u$ y $L\ge1$, $F_L(p_1,\dots,p_u)$ es el mínimo, sobre todos los intervalos de $L$ enteros positivos consecutivos, del número de enteros del intervalo divisibles por algún $p_i$. Erdős pide estimar $F_L$, sobre todo para $L=\alpha p_u$ con $\alpha>2$.

Aquí solo trato la tupla de los $u$ primeros primos. Escribo $P=p_u$, $M=p_1\cdots p_u$ y $C(s,L)=\#\{n\in[s,s+L):\ \gcd(n,M)>1\}$. Las ocho longitudes son las del informe del sitio: $2P+1,\ \lfloor 5P/2\rfloor,\ 3P,\ 4P,\ 5P,\ 6P,\ 8P,\ 10P$.

## 2. Qué se sabía (búsqueda del 25-12-2026)

- **Informe del sitio** (/report/1143, 27-07-2026): la cota $\lceil 2\sqrt u\rceil$ de Erdős–Selfridge para $L\ge 2P$, su optimalidad para $2<\alpha<3$ (tupla peor), certificados para $\alpha=5/2$ y $u\le16$, las cotas vía Kakeya aritmético, y la **tabla exhaustiva para los $u$ primeros primos con $u\le 8$** (última fila: 28, 35, 42, 58, 72, 89, 120, 149). El informe dice que no calculó $u=9$ ni $u=10$ (estima 0,09 y 2,5 horas de núcleo con su barrido) y que una tabla así no aporta el lema que falta.
- **No encontré** las filas $u\ge 9$ en ningún sitio. Busqué: la página del problema (0 envíos de lectores); GitHub, repositorios «erdos-1143» y «erdos1143» (solo una formalización Lean del caso $2<\alpha<3$, `FLIPPED-create/jsp-000948`) y búsquedas de código con dos filas de la tabla, la $u=8$ del informe y la $u=9$ nueva (0 resultados); los repositorios de rolottr (ninguno sobre #1143); la wiki de plasma-ai/erdos (dos fichas bibliográficas, sin tabla); issues de teorth/erdosproblems (ninguno); OEIS, con las ocho columnas y las complementarias $L-F_L$ de $3P$ y $10P$ (sin resultados); MathMining (0 envíos sobre #1143). No leí erdosproblems.com.
- **Tuplas admisibles (OEIS A008407 y A023193).** La cantidad complementaria $L-F_L$ es el máximo número de enteros coprimos con $p_u\#$ en un intervalo de longitud $L$. Su análogo para *todos* los primos es $\rho^*(L)$, el mayor tamaño de una tupla admisible contenida en $[0,L)$, que se lee en el b-file de A008407 (diámetro mínimo $s(k)$ de una $k$-tupla admisible, $k\le342$): $\rho^*(L)=\max\{k:\ s(k)\le L-1\}$. Por el lema 4, **84 de las 136 casillas nuevas se deducen de esa tabla publicada**, y aquí solo se confirman.

## 3. Resultados

**Lo nuevo es:** (i) las **52 casillas en negrita** de la tabla (la columna $5P$ en $u=10$ y $u=13$, la columna $6P$ salvo $u=24$, y las columnas $8P$ y $10P$ enteras), que no se deducen de A008407 porque en ellas $L-F_L\ge p_{u+1}$ y el lema 4 no se aplica; (ii) el hecho, comprobado en las 136 casillas, de que siempre $F_L=L-\rho^*(L)$, es decir, que exigir admisibilidad solo para los primos $\le P$ no da intervalos con más enteros libres que la admisibilidad completa; (iii) el resultado 2. **No es nuevo**: la fila $u=8$ y anteriores (informe del sitio); las otras 84 casillas, que se deducen de A008407 por el lema 4; el lema 1 (teorema chino del resto); ni la teoría del problema.

### Resultado 1 (d): tabla exacta de $F_L(2,3,\dots,P)$

| $u$ | $P$ | $2P+1$ | $\lfloor 5P/2\rfloor$ | $3P$ | $4P$ | $5P$ | $6P$ | $8P$ | $10P$ |
|---|---|---|---|---|---|---|---|---|---|
| 8 (ya en el informe) | 19 | 28 | 35 | 42 | 58 | 72 | 89 | 120 | 149 |
| 9 | 23 | 35 | 42 | 52 | 70 | 89 | **108** | **145** | **183** |
| 10 | 29 | 44 | 54 | 66 | 90 | **114** | **137** | **185** | **232** |
| 11 | 31 | 47 | 58 | 71 | 97 | 122 | **147** | **198** | **250** |
| 12 | 37 | 57 | 70 | 86 | 116 | 146 | **176** | **238** | **301** |
| 13 | 41 | 63 | 78 | 96 | 128 | **162** | **197** | **265** | **335** |
| 14 | 43 | 66 | 83 | 101 | 135 | 170 | **206** | **278** | **351** |
| 15 | 47 | 72 | 91 | 110 | 148 | 188 | **226** | **306** | **385** |
| 16 | 53 | 83 | 103 | 124 | 168 | 212 | **257** | **346** | **435** |
| 17 | 59 | 93 | 115 | 139 | 189 | 237 | **287** | **386** | **487** |
| 18 | 61 | 96 | 120 | 144 | 195 | 245 | **298** | **399** | **503** |
| 19 | 67 | 106 | 131 | 158 | 215 | 271 | **327** | **440** | **554** |
| 20 | 71 | 112 | 139 | 168 | 227 | 288 | **348** | **468** | **588** |
| 21 | 73 | 115 | 144 | 173 | 234 | 297 | **358** | **481** | **606** |
| 22 | 79 | 124 | 155 | 189 | 255 | 321 | **388** | **522** | **657** |
| 23 | 83 | 131 | 164 | 199 | 268 | 339 | **408** | **548** | **690** |
| 24 | 89 | 141 | 176 | 214 | 289 | 364 | 438 | **590** | **742** |
| 25 | 97 | 154 | 193 | 233 | 316 | 397 | **479** | **645** | **812** |

Para cada casilla, `datos/metodoB_testigos.txt` da un $s\in[0,M)$ con $C(s,L)=F_L$; si se quiere un intervalo de enteros positivos, basta tomar $s+M$. Ejemplos: $u=9$, $L=230$: $s=212\,342\,016$, $C=183$; $u=25$, $L=970$: $s=399227955015071038068683362059888240$, $C=812$.

### Resultado 2 (d): desde $u=14$ el mínimo no se alcanza entre los enteros menores que $P^2$

Sea $T^*_L$ el mínimo de $C(s,L)$ sobre los intervalos contenidos en $(-P^2,P^2)$. Ahí los únicos enteros coprimos con $M$ son $\pm1$ y $\pm q$ con $q$ primo, $q>P$, así que $T^*_L$ se calcula contando primos. Siempre $F_L\le T^*_L$. En las 136 casillas con $9\le u\le25$: $F_L<T^*_L$ en 129 y $F_L=T^*_L$ en 7 (todas con $u\le 13$). Para $14\le u\le 25$ la desigualdad es estricta en las 96 casillas, con diferencia de hasta 7 ($u=23$, $L=10P=830$: $690$ frente a $697$). Es decir, ningún intervalo óptimo cabe en $(-P^2,P^2)$: las configuraciones óptimas no son «ventanas de primos». Comentario (c): es el mismo tipo de fenómeno que en los conjuntos admisibles densos de Hensley–Richards. Los valores de $T^*_L$ están en `datos/comparacion_ventanas_primos.txt`.

## 4. Lemas

**Lema 1 (a).** $F_L(p_1,\dots,p_u)=\min_{(r_1,\dots,r_u)}\#\{0\le m<L:\ m\equiv r_i \pmod{p_i}\ \text{para algún } i\}$, donde $(r_i)$ recorre todos los vectores de residuos.
*Prueba.* $C(s,L)$ depende solo de $s$ módulo $M$, así que el mínimo sobre intervalos de enteros positivos es el mínimo sobre $s\in\mathbb Z/M$. Para $n=s+m$: $p_i\mid n$ equivale a $m\equiv -s\pmod{p_i}$. Por el teorema chino del resto, $s\mapsto(-s \bmod p_i)_i$ es una biyección de $\mathbb Z/M$ sobre los vectores de residuos. $\square$

**Lema 2 (a).** Si se fijan solo $r_1,\dots,r_j$, el número de $m\in[0,L)$ cubiertos por esas $j$ clases es una cota inferior del número cubierto por cualquier extensión $(r_1,\dots,r_u)$.
*Prueba.* Añadir clases solo añade enteros cubiertos. $\square$

**Lema 4 (a).** Sea $\rho_P(L)=L-F_L(2,3,\dots,P)$, el máximo número de enteros coprimos con $M$ en $L$ enteros consecutivos, y $\rho^*(L)$ el mayor tamaño de una tupla admisible (que omite una clase módulo todo primo) contenida en $[0,L)$. Entonces $\rho^*(L)\le\rho_P(L)$, y si $\rho_P(L)<p_{u+1}$ hay igualdad.
*Prueba.* Por el teorema chino del resto, $H\subset[0,L)$ es de la forma $\{n-s\}$ con todos los $n$ coprimos con $M$ si y solo si $H$ omite una clase módulo cada $p\le P$. Una tupla admisible lo cumple, luego $\rho^*\le\rho_P$. Recíprocamente, si $|H|<p_{u+1}$, $H$ tiene menos elementos que clases módulo cualquier primo $q>P$, así que también omite una clase módulo $q$: es admisible. $\square$

**Lema 3 (a).** $C(s,L)=C(-s-L+1,L)$, porque $\gcd(n,M)=\gcd(-n,M)$. (Solo se usa como control.)

## 5. Método y comprobaciones

- **A, barrido cíclico** (`scanA.c`): construye el indicador de $\gcd(n,M)>1$ por bloques, sumas prefijas, y toma el mínimo de $C(s,L)$ sobre **todos** los $s\in[0,M)$. Es el método del informe. Ejecutado para $u\le 11$ ($M=200\,560\,490\,130$).
- **B, búsqueda sobre residuos con máscaras de bits** (`dfsB2.c`): búsqueda en profundidad sobre $r_1,r_2,\dots$ (primos en orden creciente) usando el lema 1; por el lema 2 se abandona una rama para la ventana $j$ cuando su recuento ya es $\ge$ el mejor valor conocido. El valor inicial es (cota voraz)$+1$, así que el resultado es el mínimo exacto. Reconstruye $s$ por el teorema chino. Ejecutado para $u\le 25$.
- **C, segunda búsqueda sobre residuos** (`dfsC.c`), escrita aparte: sin máscaras (contadores por entero), una ventana cada vez, hijos ordenados por número de enteros nuevos cubiertos, valor inicial $L+1$. Ejecutado para $u\le 25$.
- **D, Python** (`check1143.py`), desde la definición.

Comprobaciones realizadas:

1. A, B y C reproducen exactamente las ocho filas $u\le 8$ del informe del sitio.
2. A, B y C coinciden en las 24 casillas nuevas de $u=9,10,11$ (A recorre todos los $s$; no usa los lemas 1 y 2).
3. B y C coinciden en las 200 casillas de $u\le 25$. Para $u\ge 12$ la cota inferior descansa solo en B y C, que comparten el principio (lemas 1 y 2) pero no código, estructura de datos, orden de exploración ni cota inicial.
4. D recalcula $u\le 6$ con `math.gcd` sobre todos los $s$ y $u\le 8$ con sumas prefijas de numpy: coincide.
5. D recuenta por división los 200 testigos $s$ de B: $C(s,L)=F_L$ en todos. Esto prueba la cota superior de cada casilla sin depender de ninguna búsqueda.
6. Control de coherencia: $F_L\le T^*_L$ en las 136 casillas con $u\ge9$, y cada columna es no decreciente en $u$ para $u\le 25$.
7. Intento de refutación: el barrido A de la cola $s\in[M-400,M)$ para $u=12$ (intervalos que contienen el 0) da valores $\ge$ los de la tabla, como debe ser.

8. **Tercer programa** (`tercero.c`, escrito aparte; primos en orden creciente, hijos por ganancia creciente): para cada una de las 136 casillas con $u\ge9$ prueba que ninguna elección de clases cubre menos de $F_L$ posiciones y que alguna cubre exactamente $F_L$. Coincide en las 136 (`datos/tercero_todas.txt`; la casilla $u=25$, $L=970$ tardó 123 s). Reproduce también la fila $u=8$ del informe.
9. **Contraste con A008407.** En las 84 casillas donde se aplica el lema 4, $L-F_L$ coincide con $\rho^*(L)$ leído del b-file; en las 52 restantes también coincide, aunque ahí no estaba garantizado.

Lo que **no** hice: un barrido completo para $u\ge 12$ ($M\ge 7{,}4\cdot10^{12}$); lo empecé para $u=12$ y lo detuve por tiempo. Tampoco verifiqué a mano los programas.

Coste: B tarda menos de 0,2 s hasta $u=15$, 6 s en $u=22$ y varios minutos en $u=25$ (7,3·10⁹ nodos); C tarda 164 s en $u=25$ (2,5·10⁸ nodos). El barrido A tarda 7,6 s en $u=10$ y varios minutos en $u=11$.

## 6. Qué queda abierto

Todo lo esencial. La pregunta de Erdős es la estimación de $F_{\alpha p_u}$ para tuplas arbitrarias y $\alpha\ge3$, donde las cotas conocidas son las que recoge el informe del sitio (por ejemplo $F_L\gg u^{6/11}$ para $L\ge 3P$, módulo Katz–Tao). La tabla trata la tupla más densa posible, donde $F_L$ es una fracción positiva de $L$ (en $u=25$: entre $0{,}79L$ y $0{,}84L$, frente a la densidad $1-\prod(1-1/p)=0{,}8797$). No aporta uniformidad en $u$ ni dice nada de la tupla peor. Tampoco doy una fórmula para las filas. Siguiente paso natural: $u>25$ con una cota inferior mejor en la búsqueda, y un segundo método que no comparta los lemas 1 y 2 para $u\ge12$.

## 7. Reproducir

```
cc -O3 -march=native -o scanA codigo/scanA.c
cc -O3 -march=native -o dfsB2 codigo/dfsB2.c
cc -O3 -march=native -o dfsC codigo/dfsC.c
for u in 1 2 3 4 5 6 7 8 9 10 11; do ./scanA $u; done        # A (u=11: varios minutos)
for u in $(seq 1 25); do ./dfsB2 $u > B_u$u.txt; done         # B (u=25: varios minutos)
for u in $(seq 1 25); do ./dfsC $u; done                      # C
python3 codigo/check1143.py B_u*.txt                          # D (o: datos/metodoB_testigos.txt)
python3 codigo/ventanas_primos.py datos/tabla.txt             # resultado 2
```

Salidas guardadas: `datos/tabla.txt`, `datos/metodoA_barrido.txt`, `datos/metodoB_testigos.txt`, `datos/metodoC.txt`, `datos/comparacion_ventanas_primos.txt`. Núcleo de C (la función recursiva completa):

```c
static void go(int d) {            /* cov[n] = nº de clases elegidas que contienen n; c = nº de n cubiertos */
    if (d == u) { if (c < best) { best = c; memcpy(sol, cur, sizeof sol); } return; }
    int p = PR[d], gain[113], ord[113];
    for (int r = 0; r < p; r++) { int g = 0; for (int n = r; n < L; n += p) g += (cov[n] == 0); gain[r] = g; ord[r] = r; }
    /* ordenar ord[] por gain creciente (inserción) */
    for (int a = 0; a < p; a++) {
        int r = ord[a];
        if (c + gain[r] >= best) break;
        for (int n = r; n < L; n += p) cov[n]++;
        c += gain[r]; cur[d] = r;
        go(d + 1);
        c -= gain[r];
        for (int n = r; n < L; n += p) cov[n]--;
    }
}
```
