# Erdős #934: cotas inferiores nuevas cuando $\Delta-1$ no es potencia de primo: $h_3(7)\ge 287$, $h_4(7)\ge 1117$, $h_3(11)\ge 1067$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos934 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial, constructivo (grafos explícitos + dos lemas elementales). **No** determina ningún $h_t(\Delta)$ ni resuelve el problema. Mejora las cotas inferiores públicas en los grados $\Delta=7$ y $\Delta=11$, donde no hay polígono generalizado de orden $\Delta-1$.

## 1. Enunciado y notación

$h_t(\Delta)$ es el menor $m$ tal que todo grafo con al menos $m$ aristas y grado máximo $\le\Delta$ tiene dos aristas a distancia $\ge t$, donde la distancia entre dos aristas es la mínima distancia entre sus extremos (convención del enunciado formal del sitio, de CCJK22 y de KMP26). Llamo **$t$-admisible** a un grafo simple finito en el que todo par de aristas $e,f$ cumple $\min_{x\in e,\,y\in f} d(x,y)\le t-1$. Entonces
$$h_t(\Delta)-1=\max\{|E(G)|:\ \Delta(G)\le\Delta,\ G\ t\text{-admisible}\},$$
y un grafo $t$-admisible con grado máximo $\le\Delta$ y $M$ aristas certifica $h_t(\Delta)\ge M+1$.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Envío c89k9u de Alexandre Martínez Olmos** (25-12-2026, VERIFIED; lo vi después de escribir esto): $h_8(3)\ge469$, $h_7(3)\ge271$ y $h_5(4)\ge337$. Son otros pares $(t,\Delta)$, así que no toca $h_3(7)$, $h_4(7)$ ni $h_3(11)$.
- **Envío `8dk66s` de este sitio** (N. F. Martini, 25-12-2026, VERIFIED; revisado después de escribir esto): $h_4(d)$ y $h_6(d)$ cuando $d-1$ es potencia de primo, borrando aristas en cuadrángulos y hexágonos generalizados. No cubre $\Delta=7$ ni $\Delta=11$ ($6$ y $10$ no son potencias de primo), que son los casos de este envío.
- **CCJK22** (arXiv:2103.11898): $h_t(\Delta)\le\frac32\Delta^t+1$; para $\Delta-1=q$ potencia de primo, los grafos de incidencia del plano proyectivo, del cuadrángulo $W(q)$ y del hexágono $H(q)$ (con una arista subdividida) dan las cotas inferiores clásicas para $t=3,4,6$.
- **KMP26** (arXiv:2607.02698): $h_3(4)\ge71$ ($O_4$), $h_3(15)\ge3796$, $\liminf h_3(\Delta)/\Delta^3\ge253/225$. **CvBK26** (arXiv:2608.03965): $h_t(\Delta)\ge(1-o(1))\Delta^t$, asintótico, con $q$ potencia de primo.
- **Josepho** (envío 89xnh8 de este sitio, VERIFIED): para $\Delta=q+1$, $h_3(\Delta)\ge\Delta^3-\Delta^2+\Delta+\lfloor\Delta/2\rfloor+1$ (borrar $\lfloor\Delta/2\rfloor$ banderas del plano y añadir un vértice).
- **Repositorio `Asaka-Astronage/erdos-934-786`** (28-11 a 03-12-2026): $h_4(3)=47$; la misma cirugía de un vértice en polígonos generalizados; cirugías con varios vértices; tablas de las mejores cotas inferiores: para $t=3$, $h_3(6)\ge193$, $h_3(10)\ge921$, $h_3(12)\ge1609$; para $t=4$, $h_4(6)\ge940$, $h_4(10)\ge8209$, $h_4(12)\ge17577$; para $t=6$, $h_6(6)\ge23440$. En las filas $\Delta=7,11,13$ de su tabla de $t=3$ el valor es el del grado anterior (193, 921, 1609: solo monotonía). Cotas superiores comprobadas en Lean: $h_3(7)\le414$, $h_4(7)\le2528$.
- **Repositorio `rolottr/erdos-934-h4-h6-generalized-polygons`** (24-12-2026): la cirugía de un vértice para $t=4,6$ y $\Delta-1$ potencia de primo ($h_4(4)\ge163$, $h_4(5)\ge428$, $h_4(6)\ge940$, $h_4(8)\ge3205$…). **`davidbp87-droid/erdos-934-h4-3-lower-bound`**: $h_4(3)\ge46$.
- Todas esas construcciones exigen $\Delta-1$ potencia de primo. Para $\Delta=7$ (primer grado en que no lo es) y $\Delta=11$, lo mejor público que encontré es lo que da la monotonía en $\Delta$: $h_3(7)\ge193$, $h_4(7)\ge940$, $h_6(7)\ge23440$, $h_3(11)\ge921$, $h_4(11)\ge8209$.
- Dónde busqué: la página y el informe del sitio y su único envío; MathMining (una fila sobre #934); GitHub (repositorios «erdos-934» / «erdos 934», leídos los README de los cuatro repositorios citados y la nota `extremal-graph-note/NOTE.md`; búsqueda de código «h_3(7)» y «h_4(7)»: sin resultados pertinentes); la wiki de plasma-ai/erdos (E0934); los textos de CCJK22, KMP26 y CvBK26. No leí erdosproblems.com. Es una búsqueda acotada: no prueba que no exista otra fuente.

**Lo nuevo es** (i) los tres grafos explícitos que dan $h_3(7)\ge287$, $h_4(7)\ge1117$ y $h_3(11)\ge1067$, frente a 193, 940 y 921 públicos; (ii) el lema 2 (un «recubrimiento por diferencias» $D^{-1}D=G$ en un grupo da un grafo 3-admisible), con el ejemplo de orden 40 en $\mathbb Z_5\rtimes\mathbb Z_8$ y el de orden 96 en $\mathbb Z_{16}\rtimes\mathbb Z_6$; (iii) el lema 1, que es elemental y no encontré enunciado, pero puede ser folclore: no baso el envío en él. **No es nuevo:** las cotas para $\Delta-1$ potencia de primo, la idea de borrar incidencias y añadir vértices nuevos (Josepho, Asaka-Astronage, rolottr; aquí solo la aplico por búsqueda a grafos distintos), ni las cotas superiores.

## 3. Resultados

| $(t,\Delta)$ | mejor cota pública (monotonía) | lema 1 solo | **este envío** | cota superior pública |
|---|---|---|---|---|
| $(3,7)$ | 193 | 218 | **$h_3(7)\ge287$** | 414 |
| $(4,7)$ | 940 | 1093 | **$h_4(7)\ge1117$** | 2528 |
| $(3,11)$ | 921 | 1002 | **$h_3(11)\ge1067$** | — |

**Resultado 1 (d).** `datos/G286_d7_t3.txt` es un grafo simple con 82 vértices, 286 aristas, grados $7^{80}6^2$, y 3-admisible. Por tanto $h_3(7)\ge287$.

**Resultado 2 (d).** `datos/G1116_d7_t4.txt`: 320 vértices, 1116 aristas, grados $7^{312}6^8$, 4-admisible. Por tanto $h_4(7)\ge1117$.

**Resultado 3 (d).** `datos/G1066_d11_t3.txt`: 194 vértices, 1066 aristas, grados $11^{192}10^2$, 3-admisible. Por tanto $h_3(11)\ge1067$.

**Lema 1 (a).** Sea $B$ un grafo bipartito conexo con clases $P,L$ y diámetro $\le n$. Si se añade a $B$ cualquier conjunto de aristas nuevas entre $P$ y $L$, el grafo resultante es $n$-admisible.

**Corolario 1 (b: usa la existencia de los polígonos generalizados clásicos).** Sea $q$ potencia de primo, $n\in\{3,4,6\}$, $N$ el número de puntos del $n$-gono generalizado clásico de orden $(q,q)$ ($N=q^2+q+1$, $(q+1)(q^2+1)$, $(q+1)(q^4+q^2+1)$). Para $0\le j\le N-q-1$,
$$h_n(q+1+j)\ \ge\ (q+1+j)\,N+1 .$$
Con $j=1$: $h_3(7)\ge218$, $h_4(7)\ge1093$, $h_6(7)\ge27343$ (público: 23440), $h_3(11)\ge1002$, $h_4(11)\ge9021$ (público: 8209), $h_3(13)\ge1730$ (público: 1609), $h_4(13)\ge19033$ (público: 17577). De estos solo he construido y comprobado por ordenador el caso $(4,7)$ (`datos/G1092_d7_t4_base.txt`); los demás son (b).

**Lema 2 (a).** Sea $G$ un grupo finito y $D\subseteq G$ con $|D|=\Delta$ y $D^{-1}D=\{d^{-1}d':d,d'\in D\}=G$. El grafo bipartito $\Gamma(G,D)$ con puntos $g\in G$, rectas $h\in G$ y $g\sim h\iff h^{-1}g\in D$ es $\Delta$-regular, tiene $\Delta|G|$ aristas y es 3-admisible. Luego $h_3(\Delta)\ge\Delta|G|+1$. (Siempre $|G|\le\Delta^2-\Delta+1$, con igualdad si y solo si $D$ es un conjunto de diferencias perfecto.)

**Ejemplos (d).**
- $\Delta=7$, $G=\mathbb Z_5\rtimes\mathbb Z_8$ con $(x,y)(x',y')=(x+2^yx',\,y+y')$, $|G|=40$,
 $D=\{(0,0),(0,1),(0,4),(1,1),(1,3),(2,5),(3,3)\}$. Da 280 aristas (`datos/G280_d7_t3_base.txt`), $h_3(7)\ge281$.
- $\Delta=11$, $G=\mathbb Z_{16}\rtimes\mathbb Z_6$ con $(x,y)(x',y')=(x+9^yx',\,y+y')$, $|G|=96$,
 $D=\{(0,0),(13,5),(15,3),(0,2),(13,0),(5,0),(1,5),(8,4),(9,2),(15,0),(5,5)\}$. Da 1056 aristas (`datos/G1056_d11_t3_base.txt`), $h_3(11)\ge1057$.

**Observación (d), búsqueda exhaustiva.** Para $\Delta=7$: en $\mathbb Z_{40},\mathbb Z_{41},\mathbb Z_{42},\mathbb Z_{43}$ no hay ningún $D$ de 7 elementos con $D-D=G$ (en $\mathbb Z_{39}$ sí, p. ej. $\{0,1,2,4,13,18,33\}$); tampoco en ningún producto semidirecto $\mathbb Z_a\rtimes_r\mathbb Z_b$ con $ab\in\{41,42,43\}$ (todos los $a,b,r$ con $r^b\equiv1 \bmod a$; esa familia contiene los seis grupos de orden 42 y los únicos de orden 41 y 43). En el grupo de orden 40 de arriba hay exactamente 560 conjuntos $D$ que contienen al neutro. Así que, para $\Delta=7$, el lema 2 no puede dar más de 280 aristas con grupos de orden $\ge41$; no he explorado todos los grupos de orden 40 ni las configuraciones sin grupo regular.

**Cirugías (d).** Los testigos de los resultados 1–3 salen de las bases anteriores así (lo que certifica las cotas son los ficheros, no esta descripción):
- Resultado 1: en la base de 280 aristas (punto $(x,y)\mapsto 8x+y$, recta $(x,y)\mapsto 40+8x+y$) se borran las 6 aristas del hexágono $66,5,64,24,71,27$ y se añaden dos vértices nuevos (80 y 81) unidos cada uno a esos 6 vértices: $280-6+12=286$.
- Resultado 3: en la base de 1056 aristas (punto $(x,y)\mapsto 6x+y$, recta $\mapsto 96+6x+y$) se borran las 10 aristas del ciclo $72,186,92,110,44,146,31,145,57,172$ y se añaden dos vértices unidos a esos 10: $1056-10+20=1066$.
- Resultado 2: en $W(5)$ más un emparejamiento perfecto de pares punto–recta no incidentes (1092 aristas, 7-regular) se aplica 8 veces «borrar 3 aristas disjuntas y unir sus 6 extremos a un vértice nuevo» (vértices 312–319): $1092-24+48=1116$.

## 4. Pruebas de los lemas

**Lema 1.** Sea $B'$ el grafo ampliado; $d_{B'}\le d_B$. Toda arista de $B'$ une un punto con una recta. Sean $e=pL$ y $f=p'L'$ dos aristas de $B'$ ($p,p'\in P$; $L,L'\in L$). En $B$, que es bipartito y conexo, $d_B(p,p')$ es par y $d_B(p,L')$ es impar, y ambas son $\le n$. Una de las dos tiene paridad distinta de la de $n$, así que es $\le n-1$. Por tanto $\min_{x\in e,y\in f}d_{B'}(x,y)\le n-1$. $\square$

**Corolario 1.** El grafo de incidencia $B$ de un $n$-gono generalizado de orden $(q,q)$ es bipartito, $(q+1)$-regular, de diámetro $n$, con $N$ puntos y $N$ rectas. Su complemento bipartito es $(N-q-1)$-regular, luego (König) se descompone en $N-q-1$ emparejamientos perfectos; añadiendo $j$ de ellos queda un grafo simple $(q+1+j)$-regular con $(q+1+j)N$ aristas, $n$-admisible por el lema 1. $\square$

**Lema 2.** El punto $g$ es adyacente a las rectas $gd^{-1}$ ($d\in D$) y la recta $h$ a los puntos $hd$: grado $\Delta$, sin aristas múltiples. Dados dos puntos $g\ne g'$, elijo $d,d'\in D$ con $d^{-1}d'=g^{-1}g'$ y pongo $h=gd^{-1}$; entonces $hd=g$ y $hd'=gd^{-1}d'=g'$, así que $g$ y $g'$ tienen una recta vecina común y $d(g,g')\le2$. Dos aristas cualesquiera $gh$ y $g'h'$ tienen sus extremos-punto a distancia $\le2$. Recuento: los $\Delta(\Delta-1)$ productos $d^{-1}d'$ con $d\ne d'$ deben cubrir $G\setminus\{1\}$, luego $|G|\le\Delta^2-\Delta+1$. $\square$

## 5. Método y comprobaciones

1. **Dos verificadores independientes** sobre cada fichero de `datos/` (formato: «n m» y una arista por línea): `check_bfs.py` (Python, BFS literal desde cada vértice y recorrido de **todos** los pares de aristas; comprueba además que el grafo es simple y el grado máximo) y `check_fw.c` (C, Floyd–Warshall sobre matriz explícita, mismo recorrido de pares). Coinciden en los histogramas de distancias mínimas entre extremos:
 - G286 ($t=3$): 0: 1710, 1: 10086, 2: 28959 (máximo 2).
 - G1116 ($t=4$): 0: 6672, 1: 39568, 2: 208485, 3: 367445 (máximo 3).
 - G1066 ($t=3$): 0: 10650, 1: 104592, 2: 452403 (máximo 2).
 - Bases: G280 (máx. 2), G1056 (máx. 2), G1092 (máx. 3).
 Un tercer cálculo distinto (bolas con máscaras de bits, `surg.py`/`apex.c`) se usó durante la búsqueda y da lo mismo.
2. **Controles negativos:** el verificador rechaza G286 con $t=2$, con cota de grado 6, y tras quitarle una arista de un vértice nuevo (aparece un par a distancia 3). También rechazó un «casi» testigo de la búsqueda para $t=4$ (ver punto 5).
3. **Reproducción de las bases:** `mkcay.py` (lema 2) y `mkgq.py` ($W(q)$, $q$ primo, forma simpléctica $x_0y_1-x_1y_0+x_2y_3-x_3y_2$, más $j$ emparejamientos) regeneran byte a byte los tres ficheros base. Como control, `mkgq.py 2 0` da el grafo de Tutte–Coxeter (30 vértices, 45 aristas, máximo 3).
4. **Búsqueda de $D$:** `dcov.c` (exhaustiva, con $1\in D$ sin pérdida de generalidad porque $(gD)^{-1}(gD)=D^{-1}D$, y poda por número de productos repetidos) para $\Delta=7$; `dd2.c` (recocido simulado) para $\Delta=11$, que encontró soluciones en grupos $\mathbb Z_a\rtimes\mathbb Z_b$ de órdenes 92, 93 y 96 y ninguna en los de órdenes 94, 95, 97, 98 y 99 con el esfuerzo empleado (esto último no es una prueba de inexistencia; el límite teórico es 111).
5. **Lo que no funcionó** (para que nadie lo repita a ciegas): recocido sobre levantamientos cíclicos aleatorios para $(t,\Delta)=(3,5)$ con 44–50 vértices y $(4,4)$ con 82 vértices (sin testigos); la condición análoga $DD^{-1}D=G$ para $t=4$, $\Delta=7$ en grupos de orden 157–230 (metacíclicos, $PSL(2,7)$, $A\Gamma L(1,8)$, etc.): el mejor intento deja 2 elementos sin cubrir en orden 168 y el grafo correspondiente **no** es 4-admisible; una segunda cirugía de hexágono o un vértice extra sobre G286 (no encontrados).

## 6. Qué queda abierto

- No afirmo optimalidad de nada. Quedan $287\le h_3(7)\le414$ y $1117\le h_4(7)\le2528$ (cotas superiores del repositorio Asaka-Astronage, que no he recomprobado).
- La mejora del resultado 2 sobre el lema 1 es pequeña (+24). Para $t=4$ no tengo un análogo eficaz del lema 2.
- Para $\Delta=7$, $t=3$: un grafo bipartito 7-regular de cintura 6 y 3-admisible tiene a lo sumo 42+42 vértices (no existe plano de orden 6); no sé si existen ejemplos con 41 o 42 puntos, ni grafos no bipartitos mejores.
- El lema 2 debería mejorar también $\Delta=13,19,21,\dots$; no lo he calculado.

## 7. Reproducir

```
cd codigo
./verificar.sh        # compila check_fw.c, regenera las 3 bases y pasa los 2 verificadores a los 6 ficheros (unos segundos)
python3 -I check_bfs.py ../datos/G286_d7_t3.txt 7 3      # fichero, grado máximo, t
./check_fw ../datos/G1116_d7_t4.txt 7 4
cc -O3 -o dcov dcov.c && ./dcov 5 8 2 7 100000 | tail -1   # 560 soluciones en Z5 x| Z8
./dcov 42 1 1 7                                           # 0 soluciones en Z42 (a b r k)
python3 -I cyc.py ../datos/G280_d7_t3_base.txt 7 3 3 1 salida.txt 200   # busca la cirugía de hexágono
```
La salida de `verificar.sh` está en `datos/salida_verificar.txt`. Solo se usa la biblioteca estándar de Python 3 y un compilador de C.
