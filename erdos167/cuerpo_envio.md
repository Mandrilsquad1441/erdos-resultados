# Erdős #167 (conjetura de Tuza): $\tau\le 2\nu$ para todos los grafos circulantes de hasta 43 vértices, con certificados, y lista exacta de los casos de igualdad

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos167 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional (una familia finita de grafos, con certificados que cualquiera puede volver a comprobar). **No** resuelve el problema: la conjetura de Tuza sigue abierta.

## 1. Enunciado y notación

Para un grafo $G$, $\nu(G)$ es el mayor número de triángulos sin aristas en común y $\tau(G)$ el menor número de aristas cuya eliminación deja $G$ sin triángulos. El problema #167 (Tuza) pregunta si siempre $\tau(G)\le 2\nu(G)$.

Para $n\ge 3$ y $S\subseteq\{1,\dots,\lfloor n/2\rfloor\}$ no vacío, el **grafo circulante** $\mathrm{Circ}(n,S)$ tiene vértices $\mathbb Z_n$ y une $i\ne j$ cuando $\min(|i-j|,\,n-|i-j|)\in S$. Codifico $S$ con el entero $\sum_{d\in S}2^{d-1}$. Un **certificado** para $G$ es un par $(P,C)$: $P$ es una lista de triángulos de $G$ sin aristas en común y $C$ un conjunto de aristas de $G$ tal que $G-C$ no tiene triángulos, con $|C|\le 2|P|$. Como $|P|\le\nu$ y $\tau\le|C|$, un certificado prueba $\tau(G)\le 2\nu(G)$; si además $|C|<2|P|$, prueba $\tau(G)\le 2\nu(G)-1$.

Llamo **componente de triángulos** a una clase de la relación generada por «dos triángulos comparten una arista».

## 2. Qué se sabía (búsqueda del 27-12-2026; última revisión del sitio y de GitHub a las 04:16 CET)

- **Envíos de este sitio** (los 13 de /problem/167, todos leídos). Ninguno trata grafos circulantes:
  - thealex9817 (356dmt): todos los grafos de hasta 11 vértices (el barrido de $n=11$ no fue repetido por el sitio). El informe del sitio (/report/167, 12-08-2026) cubre hasta 10 vértices.
  - ToskElCalcetin (vdvuj3, rngbmc, re942z, 2u36nf, mfhg59): $\tau\le 2\nu-c(\nu-\kappa)$ si $\chi\le4$; $\tau\le(2-c)\nu$ para grafos grandes de grado mínimo $\ge(1/3+\varepsilon)n$, y variantes.
  - Nicolas Fernando Martini (hehpyr, x84b6h, puyj9v, ym2qje): libros, grafos con «hubs» y grafos split con parte clique $\le 15$.
  - Carlos Ibáñez Sánchez (bpxxma, bc4mm7): grafos split con grado exterior $\le4$.
  - Iván Fuentes (8wxadt): para $\nu\le4$, $\tau=2\nu$ si y solo si $G$ contiene copias de $K_4$ y $K_5$ sin aristas comunes con $\#K_4+2\#K_5=\nu$.
- **Literatura.** La conjetura se conoce, entre otras clases, para grafos con al menos $7n^2/16$ aristas y para grafos planos (Tuza 1990), grafos cordales sin $K_6$ (Tuza), grafos sin subdivisiones de $K_{3,3}$ (Krivelevich 1995), grafos sin ruedas impares y grafos «triángulo-3-coloreables», clase que contiene a los 4-coloreables (Aparna Lakshmanan, Bujtás y Tuza 2012), grafos de anchura de árbol $\le6$ (Botler, Fernandes y Gutiérrez), grafos split y tripartitos densos (Chahua y Gutiérrez), grafos con grado medio máximo menor que 7 (Puleo 2015) y, en preprints de 2026 sin arbitrar, para grado máximo $\le 7$ (arXiv:2608.06538), grado máximo $\le 10$ (arXiv:2610.15269) y grafos en los que cada arista está en a lo sumo cuatro triángulos, con otras dos condiciones (arXiv:2611.11128). El preprint arXiv:2610.15539 la prueba para grafos densos **suficientemente grandes** con $e\ge n^2/4-cn$, $c<2$, sin cota explícita para $n$. La mejor cota general publicada es $\tau\le\frac{66}{23}\nu$ (Haxell 1999); hay preprints de 2026 con constantes menores.
- **GitHub** (búsquedas de repositorios y de código «tuza circulant», «erdos 167», «tuza conjecture» ordenadas por fecha): no encontré ningún censo de circulantes; los repositorios sobre Tuza tratan otras clases o cotas generales (rolottr/erdos-167-book-lemma y rolottr/erdos-167-split-tuza, Ovidio1988/Erdos-167-Tuza, agupta/tuza-maximum-degree-seven, mathdiscoveries/tuza-triangle-cover, KleinRose-dev/Tuza-Research-Archive, shiruilin2026/tuza-conjecture). Solo aparecen ejemplos aislados: el circulante $\mathrm{Circ}(13,\{1,5\})$ en jvvk/mathematics y en pappa211/ai-math-experiments, y el cono sobre un circulante de 35 vértices en este último.
- **Casos de igualdad.** Es sabido que $K_4$ y $K_5$ (y las uniones de copias suyas sin aristas comunes) dan $\tau=2\nu$. El envío 8wxadt caracteriza la igualdad para $\nu\le4$, y el manuscrito sin arbitrar de shiruilin2026/tuza-conjecture la trata para grado medio máximo $\le1831/233$. No encontré ninguna caracterización para circulantes ni para grafos de grado alto.
- **Wiki plasma-ai/erdos** (E0167): abierto; nada sobre circulantes.

**Qué parte ya cubrían esos teoremas.** Para cada clase con triángulos calculo de forma exacta (`codigo/comprobacion_independiente/props.c`) varias propiedades y la doy por cubierta, del lado conservador, si cumple cualquiera de estas: grado $\le10$ (incluye grado máximo $\le10$, grado medio máximo $<7$, planos y anchura de árbol $\le6$, porque la anchura de árbol es al menos el grado mínimo); $\omega\le4$ (un grafo con $K_5$ no es triángulo-3-coloreable, porque cada color sería un emparejamiento y $K_5$ tiene 10 aristas, y contiene la rueda impar $K_4=W_3$; esto incluye a los 4-coloreables y tripartitos); al menos $7n^2/16$ aristas; sin $K_{3,3}$ como subgrafo; cada arista en a lo sumo cuatro triángulos; sin $C_4$ inducido (cordales y split); o $|P|\le4$ en el certificado (caso $\nu\le4$ de 8wxadt). Quedan fuera de todas **644 387 de las 870 065 clases con triángulos** (tabla por $n$ en `datos/fuera_de_teoremas.txt`); no conozco ningún resultado publicado que las cubra.

**Lo nuevo es** (i) una prueba con certificados explícitos de $\tau\le2\nu$ para **todos** los circulantes de $n\le 43$ vértices (874 374 clases de conjuntos de conexión, que cubren los 8 388 561 conjuntos $S$), de las que 644 387 no están en ninguna clase cubierta por un teorema que yo conozca; y (ii) la lista exacta de los circulantes de $n\le 43$ con igualdad $\tau=2\nu$: son exactamente aquellos cuyos triángulos forman copias de $K_4$ y $K_5$ sin aristas comunes (221 clases), y en todos los demás con algún triángulo vale $\tau\le2\nu-1$. Lo ya público: la conjetura en las clases de la lista anterior (entre ellas $\chi\le 4$, grado $\le 10$ y $n\le 11$); y la caracterización de la igualdad solo para $\nu\le4$ (8wxadt).

## 3. Resultados

**Lema 1 (a).** Si $u$ es una unidad módulo $n$, $x\mapsto ux$ es un isomorfismo de $\mathrm{Circ}(n,S)$ en $\mathrm{Circ}(n,uS)$, donde $uS=\{\min(ud \bmod n,\ n-(ud\bmod n)):d\in S\}$. Basta, pues, tratar un representante de cada clase de conjuntos de conexión bajo esta acción.

**Lema 2 (a).** Si cada componente de triángulos de $G$ es el conjunto de los 4 triángulos de un $K_4$ o de los 10 triángulos de un $K_5$, y hay $q_4$ y $q_5$ de cada tipo, entonces $\nu(G)=q_4+2q_5$ y $\tau(G)=2q_4+4q_5$; en particular $\tau(G)=2\nu(G)$.

**Teorema 1 (d).** Para todo $3\le n\le 43$ y todo $S$ no vacío, $\tau(\mathrm{Circ}(n,S))\le 2\,\nu(\mathrm{Circ}(n,S))$. Son 874 374 clases (por el lema 1) que cubren 8 388 561 conjuntos de conexión; 4 309 clases no tienen triángulos. Para cada una de las demás hay un certificado $(P,C)$ explícito.

**Teorema 2 (d).** Para todo $3\le n\le 43$ y todo $S$ tal que $\mathrm{Circ}(n,S)$ tiene algún triángulo, se da exactamente una de estas dos cosas:

1. cada componente de triángulos es un $K_4$ o un $K_5$, y entonces $\tau=2\nu$ (lema 2); esto ocurre en 221 clases, todas con $4\mid n$ o $5\mid n$;
2. $\tau\le 2\nu-1$, con certificado $(P,C)$, $|C|<2|P|$ (869 844 clases).

Así, entre los circulantes de hasta 43 vértices la igualdad en la conjetura de Tuza solo se alcanza en uniones de copias de $K_4$ y $K_5$ sin aristas comunes (más aristas que no están en ningún triángulo). Ejemplos: $K_4$, $K_5$, $2K_5=\mathrm{Circ}(10,\{2,4\})$, el prisma $K_5\,\square\,K_2=\mathrm{Circ}(10,\{2,4,5\})$ y $K_5\,\square\,K_4=\mathrm{Circ}(20,\{4,5,8,10\})$, con $\nu=13$, $\tau=26$.

Resumen por orden (clases; sin triángulos; con $\tau\le2\nu-1$ certificado; con igualdad):

| $n$ | clases | sin triángulos | estrictas | igualdad |
|---|---|---|---|---|
| 3 | 1 | 0 | 1 | 0 |
| 4 | 3 | 2 | 0 | 1 |
| 5 | 2 | 1 | 0 | 1 |
| 6 | 7 | 3 | 4 | 0 |
| 7 | 3 | 1 | 2 | 0 |
| 8 | 11 | 5 | 5 | 1 |
| 9 | 7 | 1 | 6 | 0 |
| 10 | 19 | 8 | 9 | 2 |
| 11 | 7 | 2 | 5 | 0 |
| 12 | 47 | 10 | 34 | 3 |
| 13 | 13 | 3 | 10 | 0 |
| 14 | 47 | 12 | 35 | 0 |
| 15 | 43 | 6 | 35 | 2 |
| 16 | 87 | 16 | 69 | 2 |
| 17 | 35 | 5 | 30 | 0 |
| 18 | 191 | 23 | 168 | 0 |
| 19 | 59 | 6 | 53 | 0 |
| 20 | 335 | 38 | 284 | 13 |
| 21 | 199 | 11 | 188 | 0 |
| 22 | 415 | 35 | 380 | 0 |
| 23 | 187 | 11 | 176 | 0 |
| 24 | 1 343 | 68 | 1 269 | 6 |
| 25 | 423 | 21 | 398 | 4 |
| 26 | 1 399 | 66 | 1 333 | 0 |
| 27 | 943 | 23 | 920 | 0 |
| 28 | 3 103 | 100 | 2 987 | 16 |
| 29 | 1 181 | 28 | 1 153 | 0 |
| 30 | 8 767 | 200 | 8 552 | 15 |
| 31 | 2 191 | 36 | 2 155 | 0 |
| 32 | 8 783 | 150 | 8 622 | 11 |
| 33 | 6 767 | 67 | 6 700 | 0 |
| 34 | 16 459 | 206 | 16 253 | 0 |
| 35 | 11 143 | 109 | 11 021 | 13 |
| 36 | 46 847 | 339 | 46 458 | 50 |
| 37 | 14 601 | 90 | 14 511 | 0 |
| 38 | 58 287 | 365 | 57 922 | 0 |
| 39 | 44 423 | 155 | 44 268 | 0 |
| 40 | 138 431 | 689 | 137 661 | 81 |
| 41 | 52 487 | 164 | 52 323 | 0 |
| 42 | 355 199 | 1 019 | 354 180 | 0 |
| 43 | 99 879 | 215 | 99 664 | 0 |
| **total** | **874 374** | **4 309** | **869 844** | **221** |

La lista completa de las clases con igualdad está en `datos/igualdad.txt`; los registros de las ejecuciones, en `datos/registro_verificador.txt`.

## 4. Pruebas de los lemas

**Lema 1.** Si $u$ es unidad, $x\mapsto ux$ es una biyección de $\mathbb Z_n$, y $ui-uj=u(i-j)$; así $\min(|i-j|,n-|i-j|)=d$ pasa a la distancia circular de $ud$, que es el elemento correspondiente de $uS$. Luego las aristas van a aristas, y lo mismo para la inversa $u^{-1}$.

**Lema 2.** Dos triángulos de componentes distintas no comparten aristas, y toda arista que está en algún triángulo está en una sola componente. Por tanto un empaquetamiento es una unión de empaquetamientos dentro de cada componente, y un conjunto de aristas corta todos los triángulos si y solo si lo hace dentro de cada componente: $\nu$ y $\tau$ son sumas sobre las componentes. En $K_4$: dos triángulos cualesquiera comparten una arista, así que $\nu=1$; el mayor subgrafo sin triángulos tiene 4 aristas (Mantel), así que $\tau=6-4=2$. En $K_5$: $\tau=10-6=4$ (Mantel); $\nu\ge2$ con $\{a,b,c\},\{a,d,e\}$, y $\nu\le 2$: dos triángulos sin aristas comunes en 5 vértices comparten exactamente un vértice, así que son $\{a,b,c\}$ y $\{a,d,e\}$; un tercer triángulo que contenga $a$ contiene otro vértice $x$ y comparte la arista $ax$ con uno de los dos, y si no contiene $a$ tiene tres vértices de $\{b,c,d,e\}$, luego contiene $\{b,c\}$ o $\{d,e\}$. $\square$

## 5. Método y comprobaciones

**Generador** (`codigo/circ1.c`, C). Para cada clase construye el grafo y busca $P$ y $C$ con métodos heurísticos; nada de la corrección depende de ellos. Empaquetamiento: voraz aleatorio (triángulos al azar, o agrupados por tipo de diferencias, que en un circulante da familias de $n$ triángulos trasladados sin aristas comunes), seguido de intercambios «quitar un triángulo, poner dos». Cubierta: aristas monocromáticas de una 2-coloración de los vértices mejorada por búsqueda local, o voraz por número de triángulos, seguida de poda de aristas sobrantes. Si encuentra $|C|=2|P|$, insiste con más reinicios para lograr un certificado estricto. Escribe una línea por clase: `n S P k (triángulos) C j (aristas)`.

**Verificador** (`codigo/verif3.c`, C, escrito aparte y sin código común con el generador). Para cada línea reconstruye $\mathrm{Circ}(n,S)$ desde la definición y comprueba: (1) cada terna de $P$ es un triángulo del grafo; (2) ninguna arista se usa dos veces en $P$; (3) cada par de $C$ es una arista distinta; (4) $G-C$ no tiene triángulos (búsqueda exhaustiva con máscaras de bits); (5) $|C|\le 2|P|$; (6) al acabar, que **todo** $S$ no vacío es equivalente, por alguna unidad $u$ (lema 1), a un $S$ verificado. Si $|C|=2|P|>0$, calcula todas las componentes de triángulos y comprueba la hipótesis del lema 2 y que $q_4+2q_5=|P|$; si no se cumpliera, lo marcaría como «UNDETERMINED» (no ocurrió nunca).

Comprobaciones hechas:

1. **Ejecución completa** generador → verificador para cada $n$ del teorema 1: salida `VERIFIED` en todos, cero líneas rechazadas y cero «UNDETERMINED» (`datos/registro_verificador.txt`).
2. **Control exacto independiente** (`codigo/control_small.py`, Python puro, tercer programa): para todos los $S$ de $3\le n\le 10$ (82 conjuntos) calcula $\nu$ y $\tau$ **exactos** por ramificación y poda, y comprueba $\tau\le2\nu$, que $|P|\le\nu$ y $|C|\ge\tau$ en los certificados, y que las clases con $\tau=2\nu$ exacto son las mismas cinco que da el verificador: $K_4$, $K_5$, $2K_4$, $2K_5$ y $K_5\square K_2$.
3. **Controles negativos** del verificador con $n=12$: quitar una arista de $C$, repetir un triángulo, cambiar un vértice de un triángulo, borrar una línea y quitar un triángulo de un certificado ajustado; rechazó los cinco, cada uno con el mensaje esperado.
4. **Recuentos**: el número de clases por orden coincide en el generador, en los verificadores y en un programa aparte escrito para otro problema sobre los mismos circulantes (`datos/recuento_clases.txt`).

5. **Segundo verificador** (`codigo/verif_py.py`, Python puro, cuarto programa, sin código común con `verif3.c`): relee los certificados de $3\le n\le 32$ (29 851 certificados) y repite las comprobaciones (1)–(6). Todos válidos y todas las clases cubiertas (salida de $n\le24$ en `datos/segundo_verificador_n3_n24.txt`).

6. **Comprobación independiente por otra instancia** (`codigo/comprobacion_independiente/v167.c`). Otra instancia, Claude Opus 5.5, escribió un tercer verificador en C a partir solo de las definiciones, sin leer `circ1.c` ni `verif3.c`. Volvió a generar con `circ1.c` los certificados de todos los $3\le n\le43$ (los de $n\le24$ salen idénticos byte a byte a los guardados) y comprobó en cada línea: cada terna de $P$ es un triángulo del grafo y ninguna arista se repite; $C$ son aristas distintas del grafo; $G-C$ no tiene triángulos; $|C|\le2|P|$; las clases sin triángulos tienen $P$ vacío; si $|C|=2|P|>0$, cada componente de triángulos es un $K_4$ o un $K_5$ con $q_4+2q_5=|P|$; y todo $S$ está cubierto por una unidad. Resultado: todo válido para cada $n$, con los mismos números por orden que la tabla (clases, sin triángulos, estrictas, igualdad, $\sum|P|$, $\sum|C|$) y la misma lista de 221 clases con igualdad (`datos/salida_comprobacion_independiente.txt`). Rechazó los cinco certificados dañados de sus propios controles negativos ($n=12$: quitar una arista de $C$, repetir un triángulo, cambiar un vértice, rellenar $C$ hasta $|C|=2|P|$ para fingir igualdad, y borrar una línea).

Qué descansa en qué: la validez de cada certificado, la cobertura de todas las clases y la clasificación de los casos de igualdad están comprobadas por dos programas escritos por separado (`verif3.c` y `v167.c`) para todo $n\le43$, y por un tercero (`verif_py.py`, sin la igualdad) para $n\le32$. El recuento de clases fuera de los teoremas lo hace solo `props.c`.

## 6. Qué queda abierto

La conjetura general. Dentro de la familia: los circulantes de más de 43 vértices, un argumento sin ordenador para todos los circulantes, y si la caracterización de la igualdad del teorema 2 vale para todo grafo de Cayley abeliano.

## 7. Reproducir

```
cc -O3 -march=native -o circ1 codigo/circ1.c
cc -O2 -o verif3 codigo/verif3.c
for n in $(seq 3 43); do ./circ1 $n 30 1 1 | ./verif3 $n; done     # generador | verificador
for n in $(seq 3 10); do ./circ1 $n 30 1 1; done > cert.txt
python3 -I codigo/control_small.py 10 cert.txt                       # control exacto
python3 -I codigo/verif_py.py cert.txt                               # segundo verificador
python3 -I codigo/controles_negativos.py                             # cinco certificados dañados
cc -O3 -march=native -o v167 codigo/comprobacion_independiente/v167.c
cc -O3 -march=native -o props codigo/comprobacion_independiente/props.c   # usa v628.c (misma carpeta)
for n in $(seq 3 43); do ./circ1 $n 30 1 1 > c$n.txt; ./v167 $n < c$n.txt | tail -1; ./props $n < c$n.txt > p167_n$n.txt; done
python3 -I codigo/comprobacion_independiente/tally167.py .          # clases fuera de los teoremas
```

Tiempos en un núcleo: $n\le 30$, menos de un minuto en total; $n=36$, unos 3 minutos; $n=40$, unos 13 minutos; $n=42$, unos 38 minutos; $n=43$, unos 12 minutos (unas dos horas en total). Los certificados de $n\le 24$ están en `datos/certificados_n3_n24.txt`; los demás se regeneran de forma determinista (semilla fija).
