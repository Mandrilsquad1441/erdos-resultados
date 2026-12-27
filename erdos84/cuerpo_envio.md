# Erdős #84: $f(19)\ge 40\,431$ y $f(20)\ge 76\,436$, con un grafo testigo explícito para cada conjunto

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos84 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional: dos cotas inferiores certificadas por listas de grafos. **No** toca ninguna de las dos preguntas asintóticas de #84. Mejora las mejores cotas públicas que conozco, $f(19)\ge 39\,516$ y $f(20)\ge 72\,897$ (repositorio de rafarq, 27-12-2026; ver §2).

## 1. Enunciado y notación

El conjunto de ciclos de un grafo simple $G$ es $\mathcal C(G)=\{\ell:\ G$ tiene un ciclo simple de longitud $\ell\}\subseteq\{3,\dots,n\}$. $f(n)$ es el número de conjuntos distintos $\mathcal C(G)$ cuando $G$ recorre los grafos con $n$ vértices (el conjunto vacío cuenta: los bosques). Erdős pregunta si $f(n)=o(2^n)$ (lo probó Verstraëte, 2004; lo mejoró Nenadov, 2026) y si $f(n)/2^{n/2}\to\infty$ (abierto). Es la sucesión OEIS A399654.

Codifico un conjunto como una máscara: el bit $\ell$ está a 1 si y solo si $\ell\in\mathcal C(G)$. Para dos vértices $u\ne v$ de un grafo $B$, $P_B(u,v)$ es el conjunto de longitudes (en aristas) de los caminos simples de $u$ a $v$ en $B$.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Valores exactos.** $f(1),\dots,f(16)=1,1,2,4,6,11,21,40,75,133,247,467,878,1644,3152,5947$ (OEIS A399654: S. Manyama, P. Boutarin; $f(11)$ y $f(12)$ también en el issue #290 de teorth/erdosproblems). $f(17)=11\,273$ y $f(18)=21\,342$: J. Rusakiewicz, envíos jb2exp (21-12-2026) y jxdpxt (23-12-2026), con SAT. En esos envíos el árbitro del sitio recalculó todos los testigos, pero no volvió a ejecutar la parte de cota superior a orden 18.
- **$f(19)$.** David Balsa, envío 8djm0k (23-12-2026): 7 599 grafos de 19 vértices con conjuntos distintos que contienen 19, y por tanto $f(19)\ge 21\,342+7\,599=28\,941$. Lo encontró con una búsqueda heurística y no tiene ningún conjunto nuevo sin 19. Después, Aleznox (envío cs9x6z, verificado el 26-12-2026): 8 711 conjuntos que contienen 19, luego $f(19)\ge 30\,053$.
- **rafarq** (repositorio `rafarq/erdos84-cycle-spectrum-witnesses`, creado el 27-12-2026 hacia las 01:12 CET, cuando este trabajo ya estaba terminado; lo vi hacia las 01:20 CET): certificados con $f(19)\ge 39\,516$, $f(20)\ge 72\,897$, $f(21)\ge 135\,980$, $f(22)\ge 255\,276$, $f(23)\ge 478\,333$ y $f(24)\ge 897\,689$, partiendo también de los testigos de orden 18 de Rusakiewicz. Las cotas para $21\le n\le24$ son suyas; las mías para $n=19,20$ son mayores.
- **$f(20)$.** Antes del repositorio de rafarq no encontré ninguna cota.
- **Asintótica.** Botsford (Zenodo, noviembre de 2026) afirma $f(n)\ge 37{,}18\cdot2^{n/2}$ para $n\ge1024$. No es un valor para $n$ pequeño.
- **Dónde busqué:** la página /problem/84 del sitio y sus envíos (8djm0k, jb2exp, jxdpxt; revisada de nuevo el 27-12-2026 hacia las 01:20 CET, con cs9x6z); el informe /report/84 (27-07-2026: tabla hasta $n=10$ y $f(11)\ge247$); los datos de MathMining (3 filas para #84, ninguna de Juan Beltran); la wiki de plasma-ai/erdos (E0084, sin cotas para $n$ pequeño) y sus commits desde el 01-12-2026; los issues de teorth/erdosproblems (#290, el hilo de valores); GitHub (repositorios «erdos 84 cycle», y código con «A399654», «f(19)» y «f(20)»); OEIS A399654 (llega a $a(16)$); y DataCite («number of cycle sets», «problem 84» erdos, «cycle-length sets»).

**Lo nuevo es** la cota $f(19)\ge 40\,431$ (la mejor pública que conozco es $39\,516$, de rafarq; antes $30\,053$, cs9x6z, y $28\,941$, 8djm0k) y la cota $f(20)\ge 76\,436$ (la mejor pública que conozco es $72\,897$, de rafarq), cada una con un grafo testigo explícito para cada conjunto de ciclos (resultados 1 y 2). **Ya era público**: los valores exactos $f(n)$ para $n\le18$ (OEIS A399654; jb2exp y jxdpxt), que aquí solo uso como calibración del método (resultado 3); las cotas de Balsa y de Aleznox para $f(19)$; las cotas de rafarq para $19\le n\le24$ (las de $n=21$ a $24$ no las mejoro); y los resultados asintóticos citados.

## 3. Resultados

### Resultado 1 (d): $f(19)\ge 40\,431$

La lista `F19.txt` tiene 40 431 grafos. Cada uno tiene a lo sumo 19 vértices, y sus conjuntos de ciclos son distintos dos a dos.

- Las primeras 21 342 líneas son los testigos de orden $\le18$ publicados por Rusakiewicz (`data/R18_programA.txt`, commit 89c5656). Las copio sin cambios y las vuelvo a verificar con mis tres programas.
- Las 19 089 líneas siguientes son grafos nuevos sobre los vértices $0,\dots,18$. Sus conjuntos no aparecen entre los 21 342 anteriores. 10 763 de ellos contienen 19 y 8 326 no.

La mejora sobre la mejor cota pública que conozco ($39\,516$, rafarq) es de $915$ conjuntos ($11\,490$ sobre la de 8djm0k). No comparé mi lista con la de rafarq conjunto a conjunto. La lista contiene los 7 599 conjuntos de la lista de Balsa, aunque esa lista no se usó para generarla.

### Resultado 2 (d): $f(20)\ge 76\,436$

`F20.txt` consiste en las 40 431 líneas de `F19.txt` seguidas de 36 005 grafos nuevos sobre los vértices $0,\dots,19$. Sus conjuntos son distintos entre sí y distintos de los anteriores. 19 612 de ellos contienen 20 y 16 393 no.

Cocientes: $f(19)/2^{19/2}\ge 55{,}84$ y $f(20)/2^{10}\ge 74{,}64$. Las razones $40\,431/21\,342=1{,}894$ y $76\,436/40\,431=1{,}891$ siguen la pauta de los valores exactos ($f(17)/f(16)=1{,}896$ y $f(18)/f(17)=1{,}893$).

### Resultado 3 (d): calibración del método en los órdenes conocidos

Ejecuté el mismo procedimiento (sección 5) **desde cero**, partiendo solo de los dos conjuntos de orden 3 ($\varnothing$ y $\{3\}$) y usando en cada orden la lista que él mismo produjo en el orden anterior.

- Reproduce **exactamente** los valores $f(4),\dots,f(16)=4,6,11,\dots,3152,5947$ de OEIS. Para $n=13,\dots,16$ comprobé además que sus máscaras coinciden una a una con las de los ficheros `R13`–`R16_programA.txt` de Rusakiewicz.
- A orden 17 obtiene 11 271 de los 11 273 conjuntos (faltan $\{3,4,5,7,9,11,13,15\}$ y $\{3,4,7,8,9,10,11,13,15,17\}$), y a orden 18, 21 340 de los 21 342.
- Partiendo de la lista completa publicada de orden 17, encuentra 10 068 de los 10 069 conjuntos nuevos de orden 18 (falta $\{4,5,6,8,9,10,11,14,15,18\}$).
- En los órdenes 13 a 18 nunca produjo un conjunto ausente de las listas publicadas, lo cual es coherente con los valores exactos $f(17)$ y $f(18)$. Los testigos de estas listas de calibración también pasan `verify_dfs`.

(c) Esto sugiere que las cotas de los resultados 1 y 2 están muy cerca de los valores reales, pero solo son cotas inferiores. **No** afirmo que $f(19)=40\,431$ ni que $f(20)=76\,436$.

### Resultado 4 (a): la identidad que usa el generador

Ver el lema 1. Es elemental y es lo que hace barato el recorrido: solo la pasada C a orden 20 evalúa unos $1{,}8\cdot10^{10}$ pares (base, vecindad de $z$), cada uno con unas pocas operaciones OR.

## 4. Pruebas de los lemas

**Lema 1 (a).** Sea $B$ un grafo y $G=B+z$, con $z$ un vértice nuevo de vecindad $S\subseteq V(B)$. Entonces
$$\mathcal C(G)=\mathcal C(B)\ \cup\ \{\ell+2:\ \ell\in P_B(u,v),\ u\ne v\in S\}.$$
Además, $\mathcal C(B)=\bigcup_{uv\in E(B)}\{\ell+1:\ \ell\in P_B(u,v),\ \ell\ge2\}$.

*Prueba.* Un ciclo de $G$ que no pasa por $z$ es un ciclo de $B$. Un ciclo que pasa por $z$ usa exactamente dos aristas $zu$ y $zv$, con $u\ne v\in S$. Al quitar $z$ queda un camino simple de $u$ a $v$ en $B$ de longitud $(\text{longitud del ciclo})-2$. Recíprocamente, si $u\ne v\in S$, un camino simple de $u$ a $v$ en $B$ de longitud $\ell\ge1$, junto con $zu$ y $zv$, es un ciclo simple de longitud $\ell+2\ge3$, porque $z\notin V(B)$.

Para la segunda fórmula: todo ciclo contiene alguna arista $uv$, y al quitarla queda un camino simple de $u$ a $v$ de longitud $\ge2$. Recíprocamente, un camino simple de $u$ a $v$ de longitud $\ge2$ no usa la arista $uv$, así que al añadírsela da un ciclo. $\square$

**Lema 2 (a).** Si una lista de grafos con a lo sumo $n$ vértices tiene conjuntos de ciclos distintos dos a dos, entonces $f(n)$ es al menos la longitud de la lista.

*Prueba.* Se completa cada grafo hasta $n$ vértices con vértices aislados, que no cambian el conjunto de ciclos. $\square$

Los resultados 1 y 2 son el lema 2 aplicado a `F19.txt` ($n=19$) y a `F20.txt` ($n=20$). **No** dependen de que $f(18)=21\,342$ sea exacto: solo cuentan máscaras distintas, cada una con su grafo comprobado.

## 5. Método y comprobaciones

**Generador** (`ext.c`, C, un hilo). Para cada grafo base $B$ con $n-1$ vértices calcula todos los $P_B(u,v)$, enumerando los caminos simples desde cada vértice. Después aplica el lema 1 a **todas** las vecindades $S$ de 2 o 3 vértices (y en una pasada, de 4) de un vértice nuevo $z$. Cada máscara nueva se guarda con su grafo explícito. Las bases son:

- (A) cada testigo de orden $\le n-1$, completado hasta $n-1$ vértices, y cada uno de ellos menos una arista;
- (C) cada grafo nuevo de orden $n$ ya encontrado, menos un vértice, y menos un vértice y una arista. Así se «reinserta» cada vértice de todas las formas posibles. Se repite hasta que no aparece nada nuevo.

A orden 19 añadí como bases los testigos independientes de orden 18 del «programa B» de Rusakiewicz (`R18_programB.txt`), que aportaron 1 conjunto más. Si una base tenía más de $2\cdot10^7$ caminos, se saltaba: eso solo reduce la búsqueda y no afecta a la validez. Los órdenes 19 y 20 juntos tardan 4,4 minutos de CPU en un hilo.

**Comprobaciones** (todas sobre las 76 436 líneas de `F20.txt`, que incluye `F19.txt` como prefijo):

1. `verify_dfs.c` (C) lee cada línea y comprueba que todas las etiquetas están en $\{0,\dots,n-1\}$ (luego hay a lo sumo $n$ vértices) y que no hay lazos ni aristas repetidas. Después recalcula $\mathcal C(G)$ enumerando los ciclos simples desde su vértice **mínimo** y comprueba que las máscaras son distintas. Resultado: 76 436 de 76 436 correctas y distintas, y 40 431 de 40 431 con $n=19$ para `F19.txt`.
2. `verify_dp.c` (C, otro algoritmo): una programación dinámica sobre subconjuntos. Para cada raíz $s$ y cada conjunto $T$ de vértices mayores que $s$, $R[T]$ es el conjunto de extremos de caminos que salen de $s$ y usan exactamente $\{s\}\cup T$. Hay ciclo de longitud $|T|+1$ si $|T|\ge2$ y $R[T]$ toca a $N(s)$. No enumera ciclos. Resultado: 76 436 de 76 436 correctas y distintas (370 s).
3. `verify.py` (Python, solo la biblioteca estándar): búsqueda recursiva con conjuntos, desde el vértice **máximo** de cada ciclo. Resultado: 76 436 de 76 436 correctas y distintas (33 s).
4. Fuerza bruta literal (`brute.c`): todos los $2^{\binom n2}$ grafos etiquetados con $n\le7$ dan $f(1..7)=1,1,2,4,6,11,21$, como en OEIS. `brute.c` usa la misma rutina de ciclos que `verify_dfs.c`, así que esto también la pone a prueba.
5. El generador no escribe máscaras recalculadas: escribe las que da el lema 1 a partir de los $P_B$. Que los tres verificadores las confirmen en las 55 094 líneas nuevas es una prueba independiente de la implementación del lema.
6. Controles negativos: cambiar un bit de una máscara, duplicar una línea, añadir una etiqueta 19 a un grafo de `F19.txt` o repetir una arista. Los tres verificadores rechazan los cuatro casos.
7. La calibración del resultado 3.
8. `generar.sh` vuelve a generar `F19.txt` y `F20.txt` desde los ficheros públicos de orden 18. Los dos ficheros salen idénticos byte a byte a los verificados (SHA-256 en `datos/sha256.txt`). Tarda 4,4 minutos de CPU en un hilo.

## 6. Qué queda abierto

- Los valores exactos de $f(19)$ y $f(20)$. Para cerrar $f(19)$ habría que decidir una a una las $2^{17}-40\,431=90\,641$ máscaras restantes, y para $f(20)$ las $2^{18}-76\,436=185\,708$. Con el método SAT de Rusakiewicz, $f(18)$ costó unas 23 horas de CPU. La calibración sugiere (c) que casi todas esas máscaras son irrealizables, pero eso no está demostrado.
- Las dos preguntas asintóticas de #84 siguen exactamente igual. Una cota finita no dice nada sobre si $f(n)/2^{n/2}\to\infty$.

## 7. Reproducir

Ficheros en `codigo/`: `ext.c` (generador), `level.sh` (un orden completo: pasada A, bucles C, pasada de grado 4), `generar.sh`, `verify_dfs.c`, `verify_dp.c`, `verify.py` y `brute.c`. En `datos/` están `F19.txt.gz` y `F20.txt.gz` (formato por línea: `máscara nv u-v u-v ...`), sus SHA-256 y las salidas de los verificadores.

```
cd codigo
cc -O3 -march=native -o ext ext.c
cc -O3 -o verify_dfs verify_dfs.c ; cc -O3 -o verify_dp verify_dp.c ; cc -O3 -o brute brute.c
gunzip -c ../datos/F19.txt.gz > F19.txt ; gunzip -c ../datos/F20.txt.gz > F20.txt
./verify_dfs 19 F19.txt ; ./verify_dfs 20 F20.txt      # < 1 s
./verify_dp 20 F20.txt                                 # unos 6 min
python3 verify.py 20 F20.txt                           # unos 35 s
for n in 1 2 3 4 5 6 7; do ./brute $n; done
# regenerar: R/ debe contener R18_programA.txt y R18_programB.txt de
# github.com/jrusakie/erdos84-cycle-sets (commit 89c5656, carpeta data/)
zsh generar.sh R salida ; cmp salida/F19.txt F19.txt ; cmp salida/F20.txt F20.txt
zsh calibrar.sh                                        # calibración desde el orden 3
```

Núcleo del verificador 1:

```c
static void go(int s,int v,uint32_t vis,int d){        /* d = vértices del camino */
  if(d>=3 && ((adj[v]>>s)&1)) found |= 1u<<d;           /* se cierra un ciclo de longitud d */
  uint32_t c = adj[v] & ~vis & ~((2u<<s)-1);            /* solo vértices > s */
  while(c){ int w=__builtin_ctz(c); c&=c-1; go(s,w,vis|(1u<<w),d+1); } }
/* found=0; for(s=0;s<n;s++) go(s,s,1u<<s,1);  y se compara found con la máscara */
```

Núcleo del generador (lema 1, vecindades de tamaño 2 y 3):

```c
m0 = máscara de B;  Q[u][v] = P[u][v] << 2;
for a<b:   m = m0 | Q[a][b];                 /* z ~ {a,b}   */
  for c>b: m3 = m | Q[a][c] | Q[b][c];       /* z ~ {a,b,c} */
```
