# Erdős #600: $e(13,3)=40$, con los cinco grafos extremales (uno es el grafo de Paley de orden 13)

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos600 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial: un valor exacto nuevo de $e(n,r)$ para $n$ pequeño. La cota inferior es elemental. La superior es computacional: la obtuve con dos programas distintos y la confirmé con una tercera búsqueda que no usa la reducción. **No** toca la pregunta asintótica de #600.

## 1. Enunciado y notación

$e(n,r)$ es el menor $e$ tal que todo grafo con $n$ vértices y al menos $e$ aristas, en el que toda arista está en algún triángulo, tiene una arista en al menos $r$ triángulos. Erdős pregunta si $e(n,r+1)-e(n,r)\to\infty$ para cada $r\ge2$.

Para una arista $uv$, $t(uv)=|N(u)\cap N(v)|$ es el número de triángulos que la contienen. Llamo **admisible** a un grafo con $1\le t(uv)\le 2$ para toda arista, y $M(n)$ al máximo número de aristas de un grafo admisible con $n$ vértices. Entonces $e(n,3)=M(n)+1$ (a). Es la traducción $e(n,r)=M_{r-1}(n)+1$ que usan el fichero de Albayrak y el envío me24gk. $\mathcal B$ es la clase de los grafos con $t(uv)\le2$ para toda arista, sin cota inferior.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Fila $r=3$ hasta $n=12$.** $e(n,3)=4,7,9,13,16,19,22,27,31,37$ para $n=3,\dots,12$. Está en el diccionario `EXACT_E_R3` de `erdos_600_r3_r4_small_values.py`, en el repositorio alpalbayrak91-boop/erdos-kucuk-degerler de A. Albayrak (HEAD 696bd16, 24-12-2026; ese fichero cambió por última vez el 05-12-2026). El sitio verificó la fila $n=12$, con $M(12)=36$, en el envío me24gk de David Balsa (24-12-2026), con SAT y drat-trim. El informe del sitio (/report/600, 28-07-2026) llega a $n=10$.
- **Otras filas.** El mismo fichero da $r=4$ hasta $n=13$ (con $e(13,4)=46$) y filas más largas para $r\ge5$. La fila $r=2$ se deduce de OEIS A400028, que da $T(n)$ con $e(n,2)=3T(n)+1$.
- **Fila $n=13$, otras columnas.** rolottr publicó el 25-12-2026 (github.com/rolottr/erdos-600-high-book-closed-forms, después de escribir esta nota) fórmulas cerradas para $r=n-1-s$ con $s=3,4,5$ y las celdas exactas $M_6(13),\dots,M_{11}(13)$, es decir $e(13,r)$ para $7\le r\le12$. No da $M_2(13)$ ni $e(13,3)$.
- **$e(13,3)$.** No encontré ningún valor ni ninguna cota publicada.
- **Dónde busqué:**
  - la página /problem/600 y sus tres envíos: grz42y y xnx5kb, sobre la asintótica, y me24gk, sobre la fila $n=12$;
  - el informe /report/600;
  - los datos de MathMining: 3 filas para #600, ninguna de Juan Beltran;
  - todos los ficheros del repositorio de Albayrak que contienen «600» (`e600/`, `betikler/e600_ucgen_paketleme.py`, `tools/`);
  - davidbp87-droid/erdos-600-booksize-n12 (HEAD 0a9385a), que solo trata $n=12$;
  - los repositorios de GitHub que da la búsqueda «erdos 600»: juanfran/erdos-600-triangle-thresholds, max-otc/crx-erdos-600 y vibemathing;
  - la wiki de plasma-ai/erdos (E0600, último cambio el 11-10-2026);
  - el issue #629 de teorth/erdosproblems;
  - OEIS, con las filas $3,6,8,12,15,18,21,26,30,36$ y $4,7,9,13,16,19,22,27,31,37$, sin resultados (una consulta de control sí devuelve A399654).

**Lo nuevo es** el valor exacto $e(13,3)=40$, es decir $M(13)=39$ (la cota superior $M(13)\le39$ es la parte nueva; el testigo es el grafo de Paley), junto con la lista completa de los 5 grafos extremales con 13 vértices y los recuentos con 38 y 37 aristas. **Ya era público**: la fila $r=3$ hasta $n=12$ (Albayrak; me24gk para $n=12$), las demás filas citadas, las celdas de rolottr con $r\ge7$ y el hecho clásico de que en $P_{13}$ cada arista está en exactamente 2 triángulos.

## 3. Resultados

### Resultado 1 (a): $M(13)\ge39$

Sea $P_{13}$ el grafo de Paley de orden 13. Sus vértices son $\mathbb Z/13$, y $x\sim y$ si $x-y\in Q=\{\pm1,\pm3,\pm4\}$, los cuadrados no nulos módulo 13. Es 6-regular, con $13\cdot6/2=39$ aristas, y toda arista está en exactamente 2 triángulos (lema 1). Por tanto es admisible.

### Resultado 2 (d): $M(13)\le39$, y por tanto $e(13,3)=40$

Ningún grafo con 13 vértices y al menos 40 aristas es admisible. Junto con el resultado 1, $M(13)=39$ y $e(13,3)=40$.

### Resultado 3 (d): los grafos extremales

Salvo isomorfismo hay exactamente **5** grafos admisibles con 13 vértices y 39 aristas. También hay 103 con 38 aristas y 2 576 con 37. Las listas completas están en `datos/`.

| | graph6 canónico (labelg) | grados | aristas con $t=1$ / $t=2$ |
|---|---|---|---|
| $G_1$ | `LCdHakmwEVum^c` | $5^3\,6^7\,7^3$ | 0 / 39 |
| $G_2$ | `L_KpdTVebKzhzK` | $5^2\,6^9\,7^2$ | 6 / 33 |
| $G_3$ | `L_KpdUVUbKzhzK` | $5^2\,6^9\,7^2$ | 0 / 39 |
| $G_4$ | ``LoCqQknT`[~H}K`` | $4\,6^{10}\,7^2$ | 0 / 39 |
| $G_5=P_{13}$ | `L}akqXXWomdULJ` | $6^{13}$ | 0 / 39 |

Con esto la fila es $M(n)=3,6,8,12,15,18,21,26,30,36,39$ para $n=3,\dots,13$. (b) Con el valor $e(13,4)=46$ de Albayrak, que no he comprobado, $e(13,4)-e(13,3)=6$.

## 4. Pruebas de los lemas

**Lema 1 (a).** En $P_{13}$ toda arista está en exactamente 2 triángulos.

*Prueba.* Las traslaciones $x\mapsto x+c$ son automorfismos. Por tanto toda arista es trasladada de una arista $\{0,a\}$ con $a\in\{1,3,4\}$: la arista $\{0,-a\}$ es la trasladada de $\{a,0\}$. Los vecindarios son $N(0)=\{1,3,4,9,10,12\}$, $N(1)=\{0,2,4,5,10,11\}$, $N(3)=\{0,2,4,6,7,12\}$ y $N(4)=\{0,1,3,5,7,8\}$. Así $N(0)\cap N(1)=\{4,10\}$, $N(0)\cap N(3)=\{4,12\}$ y $N(0)\cap N(4)=\{1,3\}$, y las tres intersecciones tienen 2 elementos. $\square$

**Lema 2 (a).** $\mathcal B$ es hereditaria: todo subgrafo inducido de un grafo de $\mathcal B$ está en $\mathcal B$, porque sus triángulos son triángulos del grafo. La clase de los admisibles **no** es hereditaria: si se quita un vértice de un triángulo, la arista que queda no está en ningún triángulo.

**Lema 3 (a).** Sea $G$ admisible con $n$ vértices.
- (i) Si $e(G)>M(n-1)$, entonces $\delta(G)\ge2$.
- (ii) Para toda arista $uv$ se cumple $d(u)+d(v)\le n+2$, así que $\delta(G)\le\lfloor(n+2)/2\rfloor$.
- (iii) Si $n=13$ y el grado máximo $\Delta$ es al menos 11, entonces $e(G)\le\Delta(14-\Delta)\le33$.

*Prueba.* (i) Si $v$ fuera un vértice aislado, $G-v$ sería admisible, con $n-1$ vértices y más de $M(n-1)$ aristas. Un vértice de grado 1 tendría una arista sin triángulos. (ii) $d(u)+d(v)=|N(u)\cup N(v)|+|N(u)\cap N(v)|\le n+2$. (iii) Sea $v$ de grado $\Delta$. Por (ii) sus vecinos tienen grado a lo sumo $15-\Delta$, y los demás vértices a lo sumo $\Delta$. Entonces $2e\le\Delta+\Delta(15-\Delta)+(12-\Delta)\Delta=2\Delta(14-\Delta)$. $\square$

**Lema 4 (a): la reducción.** Sea $G$ admisible con 13 vértices y $e\ge37$ aristas, y sea $z$ un vértice de grado mínimo $d$. Entonces:
- $2\le d\le7$;
- $H=G-z$ está en $\mathcal B$;
- $\delta(H)\ge d-1$ y $e(H)=e-d\ge37-d$.

Además, si $S=N(z)$, entonces $t_G(zs)=|N_H(s)\cap S|$ para cada $s\in S$, y $t_G(uv)=t_H(uv)+[u,v\in S]$ para cada arista $uv$ de $H$. Por tanto $G$ es admisible si y solo si se cumplen tres condiciones:
- cada $s\in S$ tiene 1 o 2 vecinos de $H$ dentro de $S$;
- toda arista de $H$ con $t_H=0$ tiene sus dos extremos en $S$;
- ninguna arista de $H$ con $t_H=2$ tiene sus dos extremos en $S$.

*Prueba.* Como $37>36=M(12)$ (valor publicado, que además recalculé con los tres métodos de la sección 5), el lema 3 da $2\le d\le\lfloor15/2\rfloor=7$. $H\in\mathcal B$ por el lema 2. Cada vértice de $H$ pierde a lo sumo una arista, luego $\delta(H)\ge d-1$. Un triángulo de $G$ que no está en $H$ contiene a $z$, y $zuv$ es un triángulo si y solo si $u,v\in S$ y $uv\in E(H)$. $\square$

Por tanto basta tomar, para cada $d=2,\dots,7$, un representante de cada clase de isomorfía de los $H$ con 12 vértices que están en $\mathcal B$, con $\delta(H)\ge d-1$ y al menos $37-d$ aristas, y probar todos los $S$ de tamaño $d$. Así aparece una copia de todo grafo admisible con 13 vértices y al menos 37 aristas.

**Lema 5 (b): los filtros de geng.** geng (nauty 2.8.9, B. McKay) construye cada grafo añadiendo los vértices $0,1,2,\dots$ en orden. En cada orden intermedio llama a la función PRUNE, y un grafo rechazado no se extiende (documentación de geng, apartado «PRUNE feature»). Como $\mathcal B$ es hereditaria (lema 2), rechazar un grafo en cuanto tiene una arista con 3 triángulos no pierde ningún grafo de $\mathcal B$. Esto vale módulo la corrección de geng. (a) En el filtro incremental, al añadir el vértice $v$ solo cambian $t(va)$, que son aristas nuevas, y $t(ab)$ con $a,b\in N(v)$. El filtro comprueba exactamente esas aristas.

## 5. Método y comprobaciones

Dos métodos para el resultado 2, cada uno con su propio filtro y su propio programa de extensión:

- **Método 1** (`geng_b3nf` + `ext600.py`). Para cada $d$, `geng -d(d-1) 12 (37-d):66` con el filtro incremental `b3prune.c` genera los $H$ del lema 4. La extensión está en Python. Aplica las condiciones del lema 4 (vértices forzados y aristas prohibidas) y no vuelve a comprobar el grafo entero.
- **Método 2** (`geng_b2full` + `ext600.c`). El mismo geng, con otro filtro, `b2full.c`, que recomprueba todas las aristas en cada orden. La extensión está en C, prueba los $\binom{12}{d}$ conjuntos $S$ y recalcula $t$ en todas las aristas de $G$. Lleva su propio decodificador de graph6.

Cada método tarda unos 6 minutos en un hilo. Comprobaciones:

1. Los dos métodos producen los mismos números de grafos $H$ para $d=2,\dots,7$ (11, 92, 2 542, 70 694, 25 953 y 4) y las mismas 8 988 extensiones admisibles. Coinciden como multiconjuntos de conjuntos de aristas. El máximo es 39, y ninguna extensión tiene 40 aristas o más.
2. Las formas canónicas, calculadas con labelg de nauty, dan 2 576, 103 y 5 clases con 37, 38 y 39 aristas. Coinciden en los dos métodos.
3. `p600.py` (Python, con su propio decodificador de graph6) comprueba que las 2 684 clases son admisibles y tienen el número de aristas indicado. Como control negativo, rechaza $K_5$ y un triángulo con una arista colgante, y acepta $K_4$. También rechaza, con $r=3$, la salida del filtro para $r=4$.
4. **Método directo, sin reducción.** Es geng sobre $n$ vértices con el filtro que además exige $t\ge1$ en el orden final. Reproduce $M(n)$ para $n=3,\dots,12$, los valores de Albayrak. A $n=12$ encuentra un único grafo extremal, isomorfo a $K_3\times K_4$. Para $n=9,\dots,12$ da exactamente las mismas clases que los métodos 1 y 2, tanto en el máximo como con umbrales más bajos: 1 813 clases con al menos 22 aristas a $n=10$, 2 633 con al menos 27 a $n=11$ y 2 481 con al menos 32 a $n=12$.
   A $n=13$, `geng_b3 -d2 -D10 13 40:78` no produce ningún grafo (28 min de CPU). Las cotas de grado $\delta\ge2$ y $\Delta\le10$ salen del lema 3 (i) y (iii). Es una tercera comprobación de $M(13)\le39$, y esta no usa el lema 4.
5. Fuerza bruta literal (`brute600.c`) sobre los $2^{\binom n2}$ grafos etiquetados con $n\le8$. Da $M(n)=3,6,8,12,15,18$, y los valores de $e(n,2)$ y $e(n,4)$ que salen coinciden con A400028 y con Albayrak.
6. Los dos filtros definen la misma clase $\mathcal B$: 605, 4 771 y 58 564 grafos para $n=7,8,9$.
7. Con 4 en lugar de 3, el filtro reproduce $e(n,4)$ para $n=5,\dots,10$.
8. $P_{13}$ está comprobado a mano (lema 1) y por programa. Es $G_5$.

Los dos métodos comparten geng como generador y el lema 4. Su independencia está en los filtros y en los programas de extensión, y el método directo (comprobación 4) confirma la cota a $n=13$ sin la reducción.

## 6. Qué queda abierto

- $e(14,3)$. (c) Con este método, pasar de $n=12$ a $n=13$ multiplicó el tiempo por unas 150 (de 3 s a 6,5 min en el método 2), así que $n=14$ costaría del orden de horas en un hilo. No lo he intentado.
- La pregunta de #600 sigue exactamente igual. Un valor finito no dice nada sobre si $e(n,r+1)-e(n,r)\to\infty$.

## 7. Reproducir

Hace falta nauty 2.8.9 configurado y compilado. El fichero `geng.c` se usa sin cambios, con el mecanismo PRUNE documentado.

```
cd codigo
zsh compilar.sh /ruta/a/nauty2_8_9
zsh run_m1_n13.sh ; zsh run_m2_n13.sh       # unos 6 min cada uno
cat m1_n13.log m2_n13.log                    # máximo 39 aristas en todos los d
zsh comparar.sh /ruta/a/nauty2_8_9           # 2576 / 103 / 5 clases, idénticas
zsh run_directo_n13.sh                       # unos 30 min; 0 grafos
python3 p600.py 3 ../datos/n13_aristas39.g6 ../datos/n13_aristas38.g6 ../datos/n13_aristas37.g6
for n in 3 4 5 6 7 8; do ./brute600 $n; done
```

Núcleo del filtro incremental (`b3prune.c`; $v=n-1$ es el vértice recién añadido):

```c
setword nv = g[v], x = nv;
while (x) { int a = FIRSTBITNZ(x); x ^= bit[a];
  if (POPCOUNT(g[a] & nv) >= 3) return 1;               /* arista va */
  setword y = x & g[a];                                  /* b > a, b ~ v, b ~ a */
  while (y) { int b = FIRSTBITNZ(y); y ^= bit[b];
    if (POPCOUNT(g[a] & g[b]) >= 3) return 1; } }       /* arista ab, gana v */
```

Núcleo de la extensión del método 1 (`ext600.py`): `forced` contiene los vértices de grado $d-1$ y los extremos de las aristas con $t_H=0$, y `T2[s]` los vecinos $u$ de $s$ con $t_H(su)=2$.

```python
for T in combinations(rest, need):           # S = forzados + T, |S| = d
    S = forced
    for v in T: S |= 1 << v
    ok = True; y = S
    while y:
        s = (y & -y).bit_length() - 1; y &= y - 1
        k = pc(nb[s] & S)                    # triángulos de la arista zs
        if k < 1 or k > 2 or (T2[s] & S): ok = False; break
```
