# Erdős #531: $F(4)\ge407$ y $F(5)\ge1519$ con 2-coloraciones explícitas

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos531 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional: dos cotas inferiores finitas, cada una con un certificado explícito. Mejoran las mejores cotas publicadas, $F(4)\ge399$ (David Balsa, envío ubp7et, 23-12-2026) y $F(5)\ge1514$ (Atakan Akbaba, envío 8a7svk, 28-10-2026). **No** dicen nada del valor exacto de $F(4)$ o $F(5)$, ni del crecimiento de $F(k)$, que es lo que pregunta el problema.

## 1. Enunciado y notación

Para un conjunto finito $A$ de enteros positivos, $\mathrm{FS}(A)=\{\sum_{b\in B}b:\ \emptyset\ne B\subseteq A\}$ (incluye los propios elementos). $F(k)$ es el menor $N$ tal que toda 2-coloración de $[N]=\{1,\dots,N\}$ contiene un conjunto $A$ de $k$ enteros positivos **distintos** con $\mathrm{FS}(A)\subseteq[N]$ (equivalentemente, $\sum A\le N$) y $\mathrm{FS}(A)$ monocromático. Es la convención de Erdős y Spencer (1989, «$P(S)\subset[n]$»), la del informe de este sitio y la de los tres envíos verificados sobre #531. Llamo **propia** a una coloración de $[N]$ sin tal $A$. Una coloración propia de $[N]$ prueba $F(k)\ge N+1$.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Envío `xr533y` de este sitio** (backlands420, VERIFIED el 26-12-2026; lo vi a las 23:37 CET): $F(6)\ge24001$ con una coloración explícita. Trata $k=6$; este envío trata $k=4$ y $k=5$ y no se solapa.
- **Informe del sitio** (/report/531, 26-07-2026): $F(1)=1$, $F(2)=9$, $F(3)=54$ (con refutación LRAT comprobada) y $F(4)\ge201$; en general, $2^{2^{k-1}/k}\le F(k)\le$ torre (Balogh–Eberhard–Narayanan–Treglown–Wagner 2017; Taylor 1981).
- **Envíos verificados:** u2udx4 (Akbaba, 22-10-2026): $F(4)\ge397$, coloración de $[396]$. 8a7svk (Akbaba, 28-10-2026): $F(5)\ge1514$, coloración de $[1513]$; según la revisión, en $1514$ cada color crea exactamente un 5-conjunto monocromático y la cadena de Akbaba se paró ahí. ubp7et (Balsa, 23-12-2026): $F(4)\ge399$, coloración de $[398]$ (repositorio `davidbp87-droid/erdos-531-f4-lower-bound`); su registro dice que el intento en $N=399$ se paró con 1 conjunto monocromático y no reclama una coloración de $[399]$.
- **GitHub** (repositorios «erdos 531» y «folkman», y lectura de los que tienen datos; búsqueda de código de «F(5)» con 1514 y de «F(4)» con 399): `nakata-app/erdos-531-folkman` (testigos hasta `w396` y `k5_w1513`, último commit 18-11-2026), `xiao98/erdos531-folkman` ($F(4)\ge276$), `davidbp87-droid/erdos-531-f4-lower-bound` (`w397`, `w398`, 23-12-2026). Los demás son formalizaciones en Lean de las cotas generales o un preprint asintótico. El issue #628 de `teorth/erdosproblems` (01-12-2026) recoge $F(4)\ge397$ y $F(5)\ge1514$. En plasma-ai/erdos el #531 está abierto y sin reclamaciones; en MathMining hay tres filas para #531, que son los tres envíos de arriba; el repositorio de verificación del sitio solo tiene `reader-f4-397` y `reader-f5-1514`.
- **No encontré** ninguna coloración propia para $k=4$ con $N\ge399$ ni para $k=5$ con $N\ge1514$.

**Lo nuevo es** lo siguiente: las dos coloraciones explícitas de la sección 3, es decir, $F(4)\ge407$ (antes, $F(4)\ge399$) y $F(5)\ge1519$ (antes, $F(5)\ge1514$), junto con las coloraciones propias intermedias de $[399],\dots,[405]$ y $[1514],\dots,[1517]$. **Ya era público** todo lo demás: la definición y la convención, $F(1)=1$, $F(2)=9$, $F(3)=54$ (que aquí solo recalculo como control), los testigos de partida `w398` (Balsa) y `k5_w1513` (Akbaba), de los que salen mis coloraciones por búsqueda local, las cotas generales y el método de extender un testigo de uno en uno, que ya usaron Akbaba y Balsa. Mis coloraciones son por tanto modificaciones de esos testigos públicos (difieren de ellos en 89 y 35 posiciones), no construcciones independientes. El problema de Erdős (el crecimiento de $F(k)$) sigue abierto y este envío no lo toca.

## 3. Resultados

### Resultado 1 (d): coloración propia de $[406]$ para $k=4$

El carácter $i$ es el color de $i$; líneas de 50 (la última, de 6):

```
10100110111111100010000000000000111100111111110011
11111100111111110001010100000000001010101101111000
10101010101011111110111111111111111111111101010101
01010101010101010111110100000000000000100010000000
00000100001000000000000000000000000000100010101010
10101010101010101010101011111111111111111101111111
11010001010101010001111001010101000000000010100010
11111111101111111101111111111111000000000000000000
111111
```

206 unos. SHA-256 de `datos/w406.txt` (406 caracteres y salto de línea): `15f6dfe6f9f01e7913cffeaa70dab384d77aca36e52be06eb957f43f6cc3fc23`. Ningún $\{a<b<c<d\}$ con $a+b+c+d\le406$ tiene sus 15 sumas del mismo color. Por tanto $F(4)\ge407$. Difiere de `w398` (Balsa) en 89 de las 398 primeras posiciones.

### Resultado 2 (d): coloración propia de $[1518]$ para $k=5$

Fichero `datos/k5_w1518.txt` (1518 caracteres y salto de línea, 759 unos), SHA-256 `7771e6de11dce19af83d326a11fd2c9b32fabb00a220e5d0863d2fdc7fb340b0`. Ningún 5-conjunto $A$ con $\sum A\le1518$ tiene sus 31 sumas del mismo color, luego $F(5)\ge1519$. Difiere del testigo público `k5_w1513` de Akbaba en 35 posiciones de $[1513]$: 1, 47, 74, 78, 1117, 1204, 1227, 1237, 1244, 1270, 1290, 1305, 1320, 1327, 1328, 1329, 1342, 1351, 1352, 1356, 1371, 1377, 1378, 1384, 1390, 1395, 1397, 1421, 1445, 1462, 1464, 1484, 1489, 1495, 1498; las posiciones 1514 a 1518 son `10111`. Así, `k5_w1518` se reconstruye desde `k5_w1513` con esta lista.

### Resultado 3 (d): las cadenas intermedias

Guardo una coloración propia de $[N]$ para cada $N=399,\dots,406$ ($k=4$, `datos/cadena_k4/`) y $N=1514,\dots,1518$ ($k=5$, `datos/cadena_k5/`), todas comprobadas con los dos verificadores. No hacen falta (lema 1), pero documentan la búsqueda.

### Control (d, no nuevo): $F(2)=9$ y $F(3)=54$

Con el mismo generador de conjuntos: de las $2^8$ coloraciones de $[8]$ hay 2 propias, y ninguna de las $2^9$ de $[9]$ (enumeración literal). Una búsqueda completa con retroceso y propagación (DPLL sin aprendizaje, sin resolvedores SAT externos) halla una coloración propia de $[53]$ y demuestra que no hay ninguna de $[54]$ (716 050 nodos, unos 4 s). Coincide con el informe: $F(2)=9$, $F(3)=54$, y 3572 y 3789 conjuntos elegibles en $N=53$ y $54$.

## 4. Lemas (a)

**Lema 1.** Si $\chi$ es propia en $[N]$ y $n\le N$, $\chi|_{[n]}$ es propia en $[n]$. *Prueba.* Un $A$ con $\sum A\le n$ cumple $\sum A\le N$, y $\mathrm{FS}(A)\subseteq[n]$ tiene los mismos colores. $\square$

**Lema 2 (verificador directo).** Recorre $a_1<\dots<a_k$ y admite $a_j=x$ solo si $s+x+(x+1)+\dots+(x+k-j)\le N$, con $s=a_1+\dots+a_{j-1}$. Esa condición equivale a que exista una compleción con suma $\le N$ (la mínima es $x,x+1,\dots$), así que visita cada conjunto elegible exactamente una vez. En el modo con poda (usado para $k=5$) abandona un prefijo $P$ en cuanto $\mathrm{FS}(P)$ no es monocromático, lo que es correcto porque $\mathrm{FS}(P)\subseteq\mathrm{FS}(A)$ para todo $A\supseteq P$. $\square$

**Lema 3 (crecimiento por clases de color).** Sea $C$ una clase de color y $\mathrm{FS}(A)\subseteq C$. Para $x>\max A$, $\mathrm{FS}(A\cup\{x\})\subseteq C$ si y solo si $x\in C$ y $x+s\in C$ para todo $s\in\mathrm{FS}(A)$, porque $\mathrm{FS}(A\cup\{x\})=\mathrm{FS}(A)\cup\{x\}\cup(x+\mathrm{FS}(A))$. Como $C\subseteq[N]$, esto ya implica $\sum A+x\le N$. Extender siempre por el máximo genera cada conjunto monocromático exactamente una vez. $\square$

**Lema 4 (solo para la búsqueda).** Sea $M(x)$ el número de conjuntos monocromáticos con $x\in\mathrm{FS}(A)$, y $D(x)$ el de conjuntos cuyas sumas distintas son todas de un color salvo exactamente una, igual a $x$. Cambiar el color de $x$ cambia el número de conjuntos monocromáticos en exactamente $D(x)-M(x)$. *Prueba.* Solo cambian los $A$ con $x\in\mathrm{FS}(A)$: dejan de ser monocromáticos los $M(x)$ que lo eran, pasan a serlo exactamente los que tenían a $x$ como único valor discrepante, y los que tenían dos o más siguen teniendo alguno. $\square$ Los resultados no dependen de este lema: los certificados se comprueban aparte.

## 5. Método y comprobaciones

**Búsqueda** (`codigo/fsk_search.c`, C, 1 hilo; no forma parte del certificado). Búsqueda local con pesos en las restricciones (tipo «breakout»/PAWS). En cada paso cambia el color de un valor de algún conjunto monocromático si baja el número ponderado de conjuntos monocromáticos (ganancia exacta del lema 4, recalculada tras cada cambio con una DFS sobre conjuntos con a lo sumo un valor discrepante, con máscaras de bits); si ninguno lo baja, suma 1 al peso de cada conjunto monocromático, y cada 20 subidas resta 1 a los pesos mayores que 1. Para $k=4$ partí de `w398` de Balsa con un color añadido y extendí de uno en uno: $N=399$ salió en 95 s, $401$ en 262 s, $403$ en 215 s y $405$ en 208 s (con otra semilla, tras un intento de 900 s que se quedó en 1 conjunto); los $N$ pares salieron en 0 a 2 pasos. Para $k=5$ partí de `k5_w1513` de Akbaba: $N=1514$ salió en 87 s (201 pasos, unos 0,43 s por paso) y $1515$ a $1518$ en 0 a 2 pasos. Me paré en $N=407$ ($k=4$; 12 intentos de 300 s desde `w406` o desde variantes suyas, con y sin cambios aleatorios previos; el mejor dejó 1 conjunto monocromático) y en $N=1519$ ($k=5$; dos intentos de 900 s, el mejor con 1 conjunto monocromático).

**Verificadores** (escritos aparte, sin código común con la búsqueda):
- **A** `verify_direct.c`: bucles anidados en orden lexicográfico creciente (lema 2); calcula las $2^k-1$ sumas por máscara de bits. Para $k=4$ sin poda alguna; para $k=5$ con la poda del lema 2 (los $5{,}5\cdot10^{11}$ conjuntos no se pueden recorrer uno a uno).
- **B** `verify_grow.py`: Python con enteros grandes como conjuntos de bits; crece los conjuntos monocromáticos por niveles (lema 3) y cuenta los de cada tamaño.

Comprobaciones:
1. $k=4$, $[406]$: A recorre 45 110 539 conjuntos elegibles y encuentra 0 monocromáticos; B cuenta 406, 9993, 24 193 y 0 conjuntos monocromáticos de tamaño 1, 2, 3 y 4.
2. $k=5$, $[1518]$: A no deja vivo ningún prefijo de longitud 5 (0 monocromáticos); B cuenta 1518, 143 494, 1 482 741, 499 193 y 0. Hay 546 954 188 707 conjuntos elegibles.
3. Un conteo de conjuntos elegibles por programación dinámica (`partcount.py`) da los mismos números que A para todo $N=399,\dots,406$ (y 45 561 650 para $N=407$), y reproduce los publicados: 40 781 268 ($k=4$, $N=396$), 41 621 052 ($N=398$), 2 535 064 ($N=200$), 537 964 268 950 ($k=5$, $N=1513$).
4. A y B reproducen los recuentos publicados de los testigos anteriores: `w396` 40 781 268 / 0 y 396, 9503, 22 488, 0; `w398` 41 621 052 / 0 y 398, 9621, 22 998, 0; `k5_w1513` 1513, 142 566, 1 468 919, 493 377, 0 (las sumas por colores de la revisión de 8a7svk). Los SHA-256 de esos tres ficheros coinciden con los publicados.
5. Todas las coloraciones de las dos cadenas dan 0 en A y en B.
6. Controles (`controls.py`; salidas en `datos/controles_k4.txt` y `datos/controles_k5.txt`): coloraciones todo-cero (A cuenta todos los conjuntos elegibles como monocromáticos, y B y el conteo dinámico dan el mismo número: para $k=5$, 2602 en $[40]$ y 142 704 en $[80]$); 12 coloraciones aleatorias por cada $k$ (A y B coinciden en todas); cambios de un bit repartidos por el testigo (40 para $k=4$, y los 40 crean algún conjunto monocromático; 20 para $k=5$, de los que 19 crean algún conjunto monocromático; A y B coinciden en todos); y las dos extensiones de cada testigo: $[406]$ más un color crea 102 conjuntos monocromáticos con color 0 y 201 con color 1, y $[1518]$ más un color crea 6 con cualquiera de los dos colores (A y B coinciden).
7. El buscador reproduce los datos de los envíos anteriores: `w396`+0/+1 dan 35/140 conjuntos monocromáticos en $N=397$, `w398`+0/+1 dan 12/120 en $N=399$, y `k5_w1513` en $N=1514$ da exactamente $\{82,285,348,372,427\}$ con color 0 y $\{182,187,206,376,563\}$ con color 1, los dos conjuntos que cita la revisión de 8a7svk.
8. $F(2)=9$ y $F(3)=54$ (sección 3) con `smallF.c`; su DPLL coincide con la enumeración literal en el número de coloraciones propias para $k=2$, $n=8,9$ y $k=3$, $n=12,16,20,22$.

## 6. Qué queda abierto

Los valores exactos de $F(4)$ y $F(5)$ (no doy cotas superiores: el problema SAT en $N\approx407$ ya tiene unos $4{,}6\cdot10^7$ hiperaristas) y, sobre todo, el crecimiento de $F(k)$. Las búsquedas se pararon en $N=407$ y $N=1519$ por tiempo; no demuestran que no haya coloraciones propias de $[407]$ o $[1519]$.

## 7. Reproducir

```
cc -O2 -o verify_direct verify_direct.c
./verify_direct 4 w406.txt                  # tested=45110539 mono=0
./verify_direct 5 k5_w1518.txt prune         # reached=0 mono=0
python3 -I verify_grow.py 4 w406.txt
python3 -I verify_grow.py 5 k5_w1518.txt
python3 -I partcount.py 4 406
python3 -I controls.py 4 w406.txt salida 40
cc -O2 -o smallF smallF.c && ./smallF naive 2 9 && ./smallF dpll 3 53 && ./smallF dpll 3 54
cc -O3 -DK=4 -o fsk4 fsk_search.c && ./fsk4 399 w398.txt w399.txt 1 900 3 0 150 20
```

La búsqueda es aleatoria y depende del tiempo; los certificados no. El verificador A completo:

```c
/* verify_direct.c -- independent checker #1 (does not share code with the search).
 * Reads a 0/1 string (character i = colour of i, i = 1..N; whitespace ignored).
 * Enumerates EVERY set a1<a2<...<ak of positive integers with a1+...+ak <= N in
 * ascending lexicographic order (k nested levels), and for each one evaluates
 * all 2^k-1 nonempty subset sums explicitly by bitmask, testing whether they all
 * have the same colour.  Prints the number of eligible sets and of monochromatic ones.
 * Default: no pruning by colour, every eligible set is visited (counts are exact).
 * With a third argument "prune" (needed for k=5): after choosing a_j it tests the sums that
 * contain a_j (a_j + every subset sum of a_1..a_{j-1}, and a_j itself) against the colour of a_1
 * and abandons the prefix at the first mismatch.  This is sound: if FS(prefix) is not
 * monochromatic, no superset is.  In this mode 'tested' counts prefixes of full length k reached.
 * Compile: cc -O2 -o verify_direct verify_direct.c ; run: ./verify_direct k file [prune]
 */
#include <stdio.h>
#include <stdlib.h>
static int k, N;
static unsigned char c[1 << 16];
static int a[8];
static unsigned long long tested, mono;
static int prune;
static void rec(int depth, int prev, int sum) {
  if (depth == k) {
    tested++;
    int first = -1, ok = 1;
    for (int m = 1; m < (1 << k) && ok; m++) {
      int s = 0;
      for (int i = 0; i < k; i++) if (m & (1 << i)) s += a[i];
      if (s < 1 || s > N) { fprintf(stderr, "bad sum\n"); exit(3); }
      if (first < 0) first = c[s]; else if (c[s] != first) ok = 0;
    }
    if (ok) {
      mono++;
      if (mono <= 5) { printf("MONO:"); for (int i = 0; i < k; i++) printf(" %d", a[i]); printf("\n"); }
    }
    return;
  }
  /* remaining elements a[depth..k-1] are all > prev and distinct: the smallest
     possible completion is (prev+1)+(prev+2)+... ; loop while it fits */
  for (int x = prev + 1;; x++) {
    int r = k - depth, minrest = 0;
    for (int i = 0; i < r; i++) minrest += x + i;
    if (sum + minrest > N) break;
    a[depth] = x;
    if (prune) {
      /* sums containing a[depth]: x + (sum over a subset of a[0..depth-1]) */
      int bad = 0;
      for (int m = 0; m < (1 << depth) && !bad; m++) {
        int s = x;
        for (int i = 0; i < depth; i++) if (m & (1 << i)) s += a[i];
        if (c[s] != c[a[0]]) bad = 1;
      }
      if (bad) continue;
    }
    rec(depth + 1, x, sum + x);
  }
}
int main(int argc, char **argv) {
  if (argc != 3 && argc != 4) { fprintf(stderr, "usage: %s k file [prune]\n", argv[0]); return 1; }
  prune = (argc == 4);
  k = atoi(argv[1]);
  FILE *f = fopen(argv[2], "r");
  if (!f) { perror("open"); return 1; }
  int ch; N = 0;
  while ((ch = fgetc(f)) != EOF) {
    if (ch == '0' || ch == '1') c[++N] = (unsigned char)(ch - '0');
    else if (ch != '\n' && ch != '\r' && ch != ' ') { fprintf(stderr, "bad char %d\n", ch); return 1; }
  }
  fclose(f);
  rec(0, 0, 0);
  printf("k=%d N=%d %s=%llu mono=%llu\n", k, N, prune ? "reached" : "tested", tested, mono);
  return mono ? 2 : 0;
}
```

`verify_grow.py`, `partcount.py`, `controls.py`, `smallF.c`, el buscador y los guiones de las cadenas están en `codigo/`.
