# Erdős #596, par $(C_4,P_4)$: testigos explícitos para cualquier número de colores, orden $\Theta(r^2)$, y $17\le N_3\le 19$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos596 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial (versión cuantitativa y explícita de la mitad «finitos colores» del problema para el par $(C_4,P_4)$; dos lemas con demostración completa a mano y una búsqueda exhaustiva por ordenador con certificados). **No** clasifica los pares $(G_1,G_2)$ del problema.

## 1. Enunciado y notación

El problema 596 pregunta para qué pares $(G_1,G_2)$ ocurre que (1) para todo $r$ hay un grafo sin $G_1$ tal que toda coloración de sus aristas con $r$ colores contiene un $G_2$ monocromático y (2) todo grafo sin $G_1$ admite una coloración con $\aleph_0$ colores sin $G_2$ monocromático. $P_4$ es el camino de 3 aristas (4 vértices). Escribo $H\to(P_4)_r$ si toda $r$-coloración de las aristas de $H$ contiene un $P_4$ monocromático (como subgrafo), y

$$N_r=\min\{|V(H)|:\ H \text{ sin } C_4,\ H\to(P_4)_r\}.$$

Una clase de color sin $P_4$ es una unión disjunta de estrellas y triángulos; si $H$ no tiene triángulos, es un bosque de estrellas. Por tanto, para $H$ sin triángulos, $H\to(P_4)_r$ equivale a que la *arboricidad en estrellas* de $H$ sea mayor que $r$.

## 2. Qué se sabía (búsqueda del 25-12-2026)

- **Informe del sitio** (erdosproblemaday.com/report/596): clasifica la fila $G_1=C_4$: $(C_4,F)$ tiene las dos propiedades si y solo si $F$ no contiene $C_3$ ni $C_4$ y contiene $P_4$; en particular $(C_4,P_4)$ las tiene. Para la propiedad (1) con $r>2$ colores usa el teorema de Nešetřil–Rödl (1992) iterado, que **no da grafos explícitos ni tamaños**. Para $r=2$ da el valor exacto $N_2=9$ (10 grafos, mínimo 11 aristas) por enumeración completa hasta 9 vértices. No dice nada de $N_3$.
- **Envíos públicos al problema** (siete, todos de ToskElCalcetin, leídos): tratan otros pares y construcciones generales; ninguno contiene datos de $P_4$ con 3 o más colores.
- **Arboricidad en estrellas de grafos regulares.** M. Truszczyński, *Decomposing graphs into forests of stars*, Congr. Numer. 54 (1986) 73–86, según lo citan Karisani–Mahmoodian–Sobhani (arXiv:1312.5698, Teorema B y Lema 2): un grafo $d$-regular tiene arboricidad en estrellas $\ge\lceil d/2\rceil+1$, y si $d$ es par y $d/2+1$ no divide a $|V|$ (o $\chi>d/2+1$), entonces es $\ge d/2+2$. **El Teorema C de abajo es ese lema** (lo redemuestro en cuatro líneas porque solo he visto la cita, no el artículo original); el Teorema B es la variante no regular, igual de elemental. No reclamo novedad para ellos como resultados sobre arboricidad en estrellas.
- GitHub (búsquedas de repositorios «erdos 596», «erdos596»; lista de repositorios de rolottr; issues de teorth/erdosproblems): un único repositorio sobre el 596 (plantilla sin resultados). Una búsqueda web sobre el grafo de Robertson y arboricidad en estrellas / $P_4$ monocromático no devolvió nada.

## 3. Resultados

**Teorema B.** Sea $H$ sin triángulos, con grado mínimo $\ge r+1$ y $|E(H)|>(r-1)|V(H)|$. Entonces $H\to(P_4)_r$.

*Demostración.* Supongamos una $r$-coloración sin $P_4$ monocromático. Cada clase es un bosque de estrellas. Oriento cada arista de la hoja al centro de su estrella (en una estrella de una sola arista, en cualquier sentido). Si un vértice $v$ tiene dos o más aristas de un color $c$, es el centro de su estrella de color $c$ y no sale de él ninguna arista de color $c$; si tiene una sola, sale a lo sumo una. Así el grado de salida de $v$ es a lo sumo el número de colores con exactamente una arista en $v$; si fuera $r$, $v$ tendría grado exactamente $r$. Como todos los grados son $\ge r+1$, todo grado de salida es $\le r-1$, y sumando, $|E|\le (r-1)|V|$. $\square$

**Teorema C** (Truszczyński, redemostrado). Sea $r\ge 3$ y $H$ sin triángulos, $(2r-2)$-regular, con $r\nmid |V(H)|$. Entonces $H\to(P_4)_r$.

*Demostración.* Como arriba, todo grado de salida es $\le r-1$ y $|E|=(r-1)|V|$, luego todos valen exactamente $r-1$: cada $v$ es hoja en $r-1$ colores y las $r-1\ge 2$ aristas restantes son del color restante $f(v)$, entrantes. Para un color $c$, cada vértice de $V_c=f^{-1}(c)$ es centro de una estrella con $r-1$ hojas y todo vértice fuera de $V_c$ es hoja de exactamente una: $(r-1)|V_c|=|V|-|V_c|$, o sea $|V_c|=|V|/r$. $\square$

**Corolario 1 (testigos explícitos para todo $r$; $N_r=\Theta(r^2)$).** Sea $q\ge 2r-2$ potencia de primo. El grafo de incidencia punto–recta del plano proyectivo $PG(2,q)$ (bipartito, sin $C_4$, $(q+1)$-regular, $2(q^2+q+1)$ vértices) cumple las hipótesis del Teorema B, así que
$$\frac{r^2+3}{4}\ \le\ N_r\ \le\ 2(q^2+q+1)\ <\ 32r^2 .$$
(La última desigualdad usa un primo $q$ con $2r-2\le q<4r-4$, postulado de Bertrand.) *Cota inferior:* por la cota de Reiman, todo subgrafo sin $C_4$ con $k\le n$ vértices tiene un vértice de grado $\le D=(1+\sqrt{4n-3})/2$, luego $H$ es $d$-degenerado con $d=\lfloor D\rfloor$; ordenando los vértices, repartiendo las $\le d$ aristas «hacia atrás» de cada vértice en $d$ bosques y partiendo cada bosque en dos bosques de estrellas según la paridad de la profundidad del padre, las aristas se cubren con $2d$ bosques de estrellas. Si $H\to(P_4)_r$ entonces $r\le 2d-1$, de donde $\sqrt{4n-3}\ge r$.

Esto sustituye, para $F=P_4$, el paso no constructivo (Nešetřil–Rödl iterado) del informe del sitio por una familia explícita de tamaño cuadrático en $r$, que es el orden de magnitud correcto.

**Corolario 2 (casos pequeños).**
- $r=3$: el **grafo de Robertson** (la jaula $(4,5)$: 19 vértices, 38 aristas, 4-regular, cintura 5) cumple el Teorema C porque $3\nmid 19$. Luego $N_3\le 19$.
- $r=4$: sea $H_{42}$ el grafo de Hoffman–Singleton menos un vértice y sus 7 vecinos: 42 vértices, 126 aristas, 6-regular, sin triángulos ni $C_4$ (comprobado por programa para las 50 elecciones del vértice), y $4\nmid 42$. Luego $N_4\le 42$.

Grafo de Robertson usado (graph6 ``R???C@_E?KI_I`bGCi?f?ocAoGAQO?``), aristas:
0-7 0-13 0-16 0-17 1-8 1-11 1-16 1-18 2-8 2-12 2-14 2-17 3-9 3-11 3-15 3-17 4-9 4-12 4-13 4-18 5-10 5-11 5-13 5-14 6-10 6-12 6-15 6-16 7-14 7-15 7-18 8-13 8-15 9-14 9-16 10-17 10-18 11-12.

**Teorema D (cálculo exhaustivo, con certificados).**
1. Ningún grafo sin $C_4$ con a lo sumo **16** vértices cumple $H\to(P_4)_3$. Por tanto
$$\boxed{\,17\le N_3\le 19\,}$$
2. Ningún grafo sin triángulos ni $C_4$ con a lo sumo 17 vértices cumple $H\to(P_4)_3$.
3. El grafo de Robertson es minimal: al quitarle cualquier arista (38 casos) o cualquier vértice (19 casos) deja de cumplir $H\to(P_4)_3$ (se da una 3-coloración explícita en cada caso).
4. Para $r=2$ y cintura $\ge 5$: no hay ningún grafo con $\le 9$ vértices y hay exactamente 10 conexos con 10 vértices (entre ellos el de Petersen), frente a $N_2=9$ del informe del sitio, cuyos 10 grafos de orden 9 reproduzco.

**Lo nuevo es**: (i) la observación de que, para el par $(C_4,P_4)$ ya clasificado en el informe del sitio, la propiedad de «finitos colores» tiene testigos **explícitos** para todo $r$ con $\Theta(r^2)$ vértices (Corolario 1), en lugar de la existencia no constructiva vía Nešetřil–Rödl; (ii) el primer dato para tres colores: $17\le N_3\le 19$, con el grafo de Robertson como testigo minimal y la exclusión exhaustiva hasta 16 vértices (17 si además no hay triángulos); (iii) $N_4\le 42$. Lo que **no** es nuevo: el Teorema C (Truszczyński 1986) y la técnica de orientación hoja→centro; el valor $N_2=9$ (informe del sitio). No se decide si $N_3$ es 17, 18 o 19.

## 4. Cómo se obtuvo el Teorema D

*Reducción.* «No cumplir $H\to(P_4)_r$» se hereda a subgrafos. Un grafo disconexo cumple la propiedad solo si la cumple una componente. Todo grafo conexo sin $C_4$ con $n$ vértices es subgrafo generador de un grafo conexo sin $C_4$ **maximal por aristas** con $n$ vértices. Basta entonces dar, para cada grafo conexo maximal sin $C_4$ con $n\le 16$ vértices, una 3-coloración sin $P_4$ monocromático. Lo mismo vale dentro de la clase sin $C_3$ ni $C_4$.

*Enumeración.* `geng -f -c n` (nauty 2.8.9) genera todos los grafos conexos sin $C_4$; `geng -tf -c n` los de cintura $\ge5$. El filtro `maxc4.c` conserva los maximales.

| $n$ | conexos sin $C_4$ | maximales | con $H\to(P_4)_3$ |
|---|---|---|---|
| 9, 10, 11, 12 | 740; 3 389; 18 502; 120 221 | (se probaron todos) | 0 |
| 13 | 932 260 | 3 012 | 0 |
| 14 | 8 596 844 | 14 150 | 0 |
| 15 | 93 762 704 | 79 240 | 0 |
| 16 | 1 201 732 437 | 522 613 | 0 |

Cintura $\ge5$: se probaron **todos** los conexos para $n=13,\dots,16$ (43 645; 275 480; 2 045 279; 17 772 647) y los 117 194 maximales de los 179 593 823 de $n=17$: ninguno. Los recuentos de `geng` coinciden término a término con OEIS A077269 (conexos sin $C_4$, $n=9..16$) y A126757 (conexos de cintura $\ge5$, $n=13..17$), lo que confirma que las enumeraciones están completas.

*Certificados.* Para cada grafo maximal de $n=12,\dots,16$, cada maximal de cintura 5 de $n=17$ y cada uno de los 57 subgrafos del de Robertson, `ramc.c` escribe una 3-coloración concreta (`datos/certificados3_*.txt`), y `certcheck.py` —escrito aparte, sin código común— comprueba literalmente que ninguna clase de color contiene un camino $a$–$b$–$c$–$d$ y que el conjunto de grafos certificados coincide con la lista de maximales. Con esto la cota inferior solo depende de: la completitud de `geng`, el filtro de maximalidad y el verificador literal.

## 5. Comprobaciones

1. **Tres programas de decisión independientes**: `ram.c` (búsqueda con máscaras de bits y ruptura de simetría de colores), `ram2.c` (otro orden de aristas, sin ruptura de simetría, criterio por grados) y `lit.c` (fuerza bruta literal sobre las $r^m$ coloraciones buscando caminos). Coinciden grafo a grafo en: todos los grafos (no solo sin $C_4$) con $\le 7$ vértices y $\le 14$ aristas para $r=2$ (620 de 963 con 7 vértices cumplen la propiedad); todos los grafos de 5 y 6 vértices para $r=3$ (0 y 2); `ram` y `ram2` coinciden además en los 1 044 y 12 346 grafos de 7 y 8 vértices para $r=3$ (47 y 1 367).
2. `ram` y `ram2` dan ambos 0 en todos los maximales de $n=12..16$ y en los de cintura 5 hasta $n=17$.
3. **Reproducción del informe del sitio** ($r=2$): 0 grafos sin $C_4$ con $\le 8$ vértices y exactamente 10 con 9 vértices, el primero ``H?`DBRQ`` (el testigo del informe).
4. **Filtro de maximalidad**: `maxcheck.py` (Python, búsqueda explícita de ciclos) da las mismas listas que `maxc4.c` para $n=9,10,11$ en ambos modos (34/84/231 y 18/33/64 grafos; se comparan los hash de las listas).
5. **Teoremas B y C contra el ordenador** (`thmcheck.py`): en todos los grafos conexos sin triángulos de grado mínimo $\ge3$ con 6–12 vértices ($r=2$; 38 517 grafos), de grado mínimo $\ge4$ con 8–13 vértices ($r=3$; 4 952 grafos) y de grado mínimo $\ge 5$ con 10–13 vértices ($r=4$), cada grafo cubierto por B o C aparece como positivo en `ram`: 0 violaciones. Con 12 vértices y $r=3$ hay 2 grafos 4-regulares sin triángulos que **no** cumplen la propiedad ($3\mid 12$), así que la condición de divisibilidad no sobra.
6. **Robertson**: `geng -c -t -f -d4 -D4 19 38:38` devuelve un único grafo; `ram` agota la búsqueda (32,8 millones de nodos) sin encontrar coloración; `rob_check.py` (Python, otro método: enumera las 3-coloraciones propias de vértices y comprueba la condición de componentes unicíclicas equivalente para grafos 4-regulares sin triángulos) da también 0.
7. `hs_check.py` construye Hoffman–Singleton (pentágonos y pentagramas de Robertson), comprueba que es 7-regular sin $C_3$ ni $C_4$ y que, para cada uno de los 50 vértices, quitar su entorno cerrado deja un grafo conexo 6-regular de 42 vértices sin $C_3$ ni $C_4$.

8. **Comprobación independiente** (Claude Opus 5.5, programas propios escritos sin leer los anteriores; `codigo/comprobacion_independiente*.c|py`, salida en `datos/comprobacion_independiente.txt`):
   - Los 737 035 certificados (maximales de $n=12..16$, cintura 5 con $n=17$, 57 subgrafos de Robertson) son válidos: cada grafo es conexo y sin $C_4$ (los de $n\le16$, además, maximales) y ninguna clase de color contiene un camino de 4 vértices distintos.
   - Regeneré los grafos con `geng -f -c` (y `geng -t -f -c` para cintura 5) y un filtro de maximalidad propio, y comparé en forma canónica (`labelg`): para $n=12,\dots,16$ y para cintura 5 con $n=17$ salen **exactamente** los conjuntos certificados (769; 3 012; 14 150; 79 240; 522 613; 117 194). Como añadir una arista entre dos componentes no crea ningún $C_4$, todo grafo maximal es conexo, y la lista de $n=16$ cubre todos los grafos sin $C_4$ con $\le16$ vértices.
   - Una búsqueda propia con retroceso confirma que el grafo de Robertson (4-regular, cintura 5) no admite ninguna 3-coloración sin $P_4$ monocromático (438 millones de nodos) y sí una con 4 colores (control).
   - Construí Hoffman–Singleton: es fuertemente regular $(50,7,0,1)$, y para los 50 vértices $H_{42}$ tiene 42 vértices y 126 aristas, es 6-regular y tiene cintura 5.
   - Releí las pruebas de los teoremas B y C y del corolario 1, incluida la cota inferior por degeneración.

**Sin comprobar / límites.** (a) El Teorema D depende de `geng`; no se ha repetido la enumeración con otro generador, aunque los recuentos coinciden con OEIS. (b) $n=17$ y $18$ sin restricción de cintura quedan fuera de alcance por fuerza bruta en esta sesión ($1{,}8\cdot10^{10}$ y $3{,}1\cdot10^{11}$ grafos conexos según A077269; $n=17$ serían unas 7 horas de un núcleo con estos programas); un recocido simulado sobre grafos sin $C_4$ de 17 y 18 vértices y las compleciones maximales de Robertson menos un vértice no encontraron testigos, lo que no prueba nada. (c) $N_4\le 42$ se apoya solo en la demostración a mano del Teorema C y en la comprobación de las hipótesis; 42 vértices excede lo que resuelven los programas. (d) El artículo de Truszczyński no se ha leído directamente, solo su cita en arXiv:1312.5698.

## 6. Reproducción

```
cc -O3 -o ram codigo/ram.c; cc -O3 -o ram2 codigo/ram2.c; cc -O3 -o lit codigo/lit.c
cc -O3 -o ramc codigo/ramc.c; cc -O3 -o maxc4 codigo/maxc4.c
geng -f -c -q 9 | ./ram 2                 # 10 grafos (informe del sitio)
./ram 3 < datos/robertson.g6              # lo imprime: cumple la propiedad
geng -f -c -q 15 | ./maxc4 f | ./ramc 3 > c15.txt
python3 codigo/certcheck.py 3 c15.txt     # 79240 certificados verificados
python3 codigo/certcheck.py 3 datos/certificados3_maximales_n16.txt
python3 codigo/rob_check.py datos/robertson.g6; python3 codigo/hs_check.py
```
Tiempos (un núcleo): $n\le 15$, unos 4 minutos; $n=16$, unos 26 minutos; cintura 5 con $n=17$, unos 8 minutos.

## 7. Preguntas abiertas

¿Es $N_3=19$? Bastaría excluir los grafos sin $C_4$ **con triángulos** de 17 y 18 vértices (los de cintura $\ge5$ con 17 ya están excluidos). ¿Cuál es la constante en $N_r=\Theta(r^2)$ (entre $1/4$ y $8$ con lo de arriba)?
