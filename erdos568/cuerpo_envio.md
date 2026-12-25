# Erdős #568: censo de órdenes 6 y 7 y los menores casos en que la hipótesis está probada

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos568 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial (clasificación finita). No resuelve el problema. Etiquetas: (a) elemental, (b) módulo un teorema citado, (d) computacional.

## 1. Enunciado y notación

$R(G,H)$ es el menor $N$ tal que toda coloración rojo/azul de las aristas de $K_N$ contiene un $G$ rojo o un $H$ azul. $G$ es *lineal Ramsey en tamaño* (abreviado RSL) si $R(G,H)\le C_G\,e(H)$ para todo $H$ sin vértices aislados. El problema 568 pregunta: si $R(G,T_n)\ll n$ para todo árbol $T_n$ y $R(G,K_n)\ll n^2$, ¿es $G$ RSL?

Un grafo es *elegible* si todo subgrafo con $k\ge 3$ vértices tiene a lo sumo $2k-3$ aristas (es decir, $m_2(G)\le 2$). $\mathrm{tw}$ es la anchura arbórea; $\mathrm{tw}(G)\le 2$ equivale a que $G$ no tenga menor $K_4$. $K_4^*$ es $K_4$ con una arista subdividida una vez.

## 2. Qué se sabía

Búsqueda hecha el 25 de diciembre de 2026, 15:22 CET: página y report de #568 y #567 en erdosproblemaday.com y sus envíos (jf96b6, achffr, 5a6c9v); filas de MathMining; wiki de plasma-ai/erdos (#566, #567, #568); GitHub (repositorios "erdos 568", "erdos-568", "ramsey size linear"; código); arXiv ("Ramsey size linear").

- Erdős, Faudree, Rousseau y Schelp (1993), tal como los resume Balister–Schelp–Simonovits (2002, p. 1): (P1) todo grafo conexo con $e\le v+1$ es RSL; (P2) si $e\ge 2v-2$ no lo es; (P3) $K_1+T$ con $T$ bosque es RSL; (P4) todo bipartito con $\mathrm{ex}(n,G)=O(n^{3/2})$ es RSL; (P5) identificar un vértice de dos grafos RSL da un grafo RSL. Los subgrafos de un RSL son RSL.
- Balister–Schelp–Simonovits, Corolario 2: si $G$ es RSL, añadir un camino de longitud $r\ge d_G(x,y)+3$ entre $x\ne y$ conserva la propiedad.
- Bradač–Gishboliner–Sudakov (arXiv:2202.10388): toda subdivisión de $K_4$ con al menos 6 vértices es RSL (su teorema sobre subdivisiones de $K_4$); $R(H,K_n)=O(n^{\mathrm{tw}(H)})$ (su proposición sobre anchura arbórea); $K_4^*$ sigue abierto.
- Füredi (1991): un bipartito con todos los grados de un lado $\le 2$ tiene $\mathrm{ex}=O(n^{3/2})$.
- El report del sitio para #568 (27 jul 2026) clasifica los grafos conexos de orden $\le 5$ usando solo P1 y P3: 16 elegibles de 21 en orden 5, y $K_4^*$ es el único no certificado. Observa que para $K_4^*$ solo se conoce $R(K_4^*,K_n)=O(n^3)$, así que no se sabe si cumple la hipótesis de #568.
- Javi Lopez (jf96b6, VERIFIED): si $R(G,K_t)\le t^{4/3+o(1)}$ entonces $G$ es RSL (exponente 1,3869 para bipartitos). No afecta a los órdenes $\le 7$ (Lema 3).
- Howe, Huffman, Kohlmeyer y Kruer (nov. 2026, registro de plasma para #566): existe un grafo elegible que no es RSL. Por eso "elegible" es aquí solo una condición necesaria.
- No encontré ningún censo de orden 6 o 7.

**Lo nuevo es** la clasificación completa de los grafos conexos de orden 6 y 7 (el sitio llega a orden 5) con todos los criterios publicados citados arriba, y esta consecuencia para #568: los menores grafos que cumplen de forma probada la hipótesis del problema y que esos criterios no certifican tienen orden 6 y son exactamente tres (Teorema 2). No son nuevos los criterios, ni la clasificación de orden $\le 5$, ni el caso $K_4^*$. No demuestro que ningún grafo nuevo sea RSL, y no afirmo que los grafos de las listas estén abiertos en toda la literatura: solo que no los certifican los criterios R1–R5.

## 3. Resultados

Criterios aplicados a cada bloque $B$ (subgrafo 2-conexo maximal o arista) de $G$:

- R1: $e(B)\le v(B)+1$ (P1).
- R2: $B-x$ es un bosque para algún $x$ (P3 y subgrafos).
- R3: $B$ es subdivisión de $K_4$ con $v(B)\ge 6$ (BGS).
- R4: $B$ es bipartito con un lado de grados $\le 2$ (Füredi y P4).
- R5: $B=B_0+$ camino de longitud $r\ge d_{B_0}(x,y)+3$ con $B_0$ certificado (BSS).

$G$ conexo queda *certificado* si todos sus bloques cumplen alguna regla; entonces es RSL por P5.

**Teorema 1** ((b)+(d)). Sea $G$ conexo con $v(G)\le 7$.
1. Si $G$ no es elegible, no es RSL y $R(G,K_n)$ no es $O(n^2)$, así que no cumple la hipótesis de #568.
2. Si $G$ es elegible, es RSL salvo quizá cuando algún bloque suyo es uno de estos grafos 2-conexos: $K_4^*$ (orden 5), los 11 grafos de orden 6 de la tabla, o los 105 de orden 7 de `datos/no_certificados_2conexos.txt`.
3. Recuentos de grafos conexos no isomorfos:

| orden | conexos | elegibles | certificados | no certificados | de ellos 2-conexos | 2-conexos minimales |
|---|---|---|---|---|---|---|
| 5 | 21 | 16 | 15 | 1 | 1 | 1 |
| 6 | 112 | 70 | 56 | 14 | 11 | 4 |
| 7 | 853 | 386 | 231 | 155 | 105 | 21 |

"Minimal" significa que al quitar cualquier arista el grafo queda certificado. Por tanto todo contraejemplo de #568 con a lo sumo 7 vértices contiene como bloque uno de esos $1+11+105$ grafos.

Los 11 de orden 6 (graph6, aristas, anchura arbórea; M = minimal):

| graph6 | aristas | $e$ | tw | nota |
|---|---|---|---|---|
| EQzO | 02 13 04 14 24 05 15 35 | 8 | 2 | M; $C_4$ (0,4,1,5) con un triángulo sobre dos aristas opuestas |
| EElw | 03 13 04 24 34 15 25 35 45 | 9 | 2 | M; 3-sol (grafo de Hajós) |
| EQzW | 02 13 04 14 24 05 15 35 45 | 9 | 2 | EQzO más la arista 45 |
| EFz_ | 03 13 23 04 14 24 05 15 25 | 9 | 3 | M; $K_{3,3}$ (problema #567) |
| EUZo | 02 03 13 14 24 05 15 25 35 | 9 | 3 | M; rueda $W_5$ menos un radio |
| EC~o | 03 04 14 24 34 05 15 25 35 | 9 | 3 | contiene $K_4^*$ |
| EEzo | 03 13 04 14 24 05 15 25 35 | 9 | 3 | contiene $K_4^*$ |
| EEzg | 03 13 04 14 24 05 15 25 45 | 9 | 3 | contiene $K_4^*$ |
| EEno | 03 13 04 24 34 05 15 25 35 | 9 | 3 | contiene $K_4^*$ |
| EQzo | 02 13 04 14 24 05 15 25 35 | 9 | 3 | contiene $K_4^*$ |
| EUxo | 02 03 13 04 14 24 15 25 35 | 9 | 3 | prisma $K_3\square K_2$ |

(Seis de los once no contienen $K_4^*$: EQzO, EElw, EQzW, EFz_, EUZo, EUxo.)

**Lema 2** ((b)). Todo grafo $G$ con $\mathrm{tw}(G)\le 2$ cumple las dos hipótesis de #568.

**Teorema 2** ((b)+(d)). Entre los grafos 2-conexos con $\mathrm{tw}\le 2$, que por el Lema 2 cumplen la hipótesis de #568, los no certificados por R1–R5 son: ninguno de orden $\le 5$; exactamente tres de orden 6 (EQzO, EElw, EQzW; minimales EQzO y EElw); exactamente 18 de orden 7, de los que 5 son minimales (F?zPw, FCZco, FCZV?, FCZTO, FCZHw). Así, el menor caso en que #568 afirma algo que esos criterios no dan es EQzO, con 6 vértices y 8 aristas. $K_4^*$, el único caso que deja el report del sitio, tiene $\mathrm{tw}=3$ y no se sabe si cumple la hipótesis.

**Lema 3** ((b)). El criterio de jf96b6 no certifica ningún grafo de orden $\le 7$ que R1 no certifique.

## 4. Pruebas de los lemas

**Teorema 1, punto 1.** Si $G$ no es elegible, tiene un subgrafo $F$ con $e(F)\ge 2v(F)-2$. Por P2, $F$ no es RSL, y $G$ tampoco, porque $R(F,H)\le R(G,H)$. Además Spencer (1977) da $R(F,K_n)\ge c\,(n/\log n)^{(e(F)-1)/(v(F)-2)}$ con exponente mayor que 2, y $R(G,K_n)\ge R(F,K_n)$.

**Teorema 1, punto 2.** Si todos los bloques de $G$ cumplen una regla, cada bloque es RSL por el teorema citado en la regla. Un grafo conexo se obtiene de sus bloques identificando un vértice cada vez (árbol de bloques), y P5 da que $G$ es RSL. Los puntos 2 y 3 son entonces el resultado del cómputo (sección 5).

**Lema 2.** $R(G,T_n)\le R(K_g,T_n)=(g-1)(n-1)+1$ con $g=v(G)$ (Chvátal 1977), que es lineal en $n$. Y $R(G,K_n)=O(n^{\mathrm{tw}(G)})=O(n^2)$ por la proposición de BGS sobre anchura arbórea.

**Lema 3.** Si $R(G,K_t)\le t^{\rho+o(1)}$, la cota de Spencer obliga a $m_2(G)\le\rho$. Un bloque $B$ con $e(B)\ge v(B)+1$ tiene $m_2(B)\ge (e-1)/(v-2)\ge v/(v-2)\ge 7/5$ si $v\le 7$, y $7/5>1{,}3869>4/3$. Luego todos los bloques tienen $e\le v$ y R1 los certifica.

## 5. Método y comprobaciones

Programa A (`codigo/censoA.py`, Python): lee los grafos conexos en graph6 (generados con `geng -c n` de nauty 2.8.9; las listas están en `datos/g6_n.txt`), calcula bloques con el algoritmo de puntos bajos y aplica R1–R5. Programa B (`codigo/censoB.c`, C), escrito aparte: recorre los $2^{\binom n2}$ grafos etiquetados sin usar geng ni formas canónicas, obtiene los bloques por fuerza bruta (subconjuntos conexos sin vértice de corte maximales) y aplica R1–R4 con otro código (contracción de vértices de grado 2 para R3, todas las biparticiones para R4, eliminación exhaustiva para tw).

1. A y B coinciden, para $n=3,\dots,7$, en el número de grafos etiquetados conexos, elegibles, no certificados, no certificados 2-conexos y de estos con $\mathrm{tw}\le 2$. Para $n=7$: 1 866 256, 969 664, 435 120, 292 320 y 52 920. A obtiene los etiquetados como $\sum n!/|\mathrm{Aut}|$.
2. A y B coinciden en las 57 clases de firma (aristas, grados ordenados, triángulos, tw) de los no certificados 2-conexos, con sus recuentos etiquetados.
3. Control con valores públicos: 1 866 256 es el número conocido de grafos conexos etiquetados de 7 vértices (OEIS A001187), y 21, 112, 853 los no etiquetados (A001349). Para $n\le 5$ se reproduce la tabla del report del sitio: conexos/elegibles/no certificados = 1/1/0, 1/1/0, 2/2/0, 6/5/0, 21/16/1, con $K_4^*$ como único caso.
4. R5 no certifica ningún grafo de orden $\le 7$ que R1–R4 no certifiquen (contador de A igual a 0 en todos los órdenes). R4 tampoco se usa en bloques de estos órdenes: R1 certifica 5, R2 28 y R3 6 de los 2-conexos elegibles de orden 7.
5. Clausura (`codigo/minimales.py`): para todo grafo certificado de orden $\le 7$, quitar una arista cualquiera deja un grafo certificado (0 fallos). Así ningún grafo de las listas es subgrafo de un certificado de orden $\le 7$.
6. **Comprobación independiente** (Claude Opus 5.5). Escribí un programa propio sin leer los de arriba: `codigo/comprobacion_independiente.py`, con la salida en `datos/comprobacion_independiente.txt`.
   - Lee la lista de geng de grafos conexos de órdenes 5, 6 y 7 y halla los bloques por fuerza bruta (subconjuntos inducidos 2-conexos maximales).
   - Aplica R1–R5 tal como están escritos arriba, R5 de forma recursiva. Para $m_2\le2$ recorre todos los subgrafos inducidos, y para $\mathrm{tw}\le2$ usa reducción serie-paralelo.
   - Da exactamente los recuentos de la tabla del Teorema 1 (21/16/15/1/1/1, 112/70/56/14/11/4 y 853/386/231/155/105/21) y los del Teorema 2: 0, 3 y 18 grafos 2-conexos con $\mathrm{tw}\le2$ no certificados, con 2 y 5 minimales en órdenes 6 y 7.
   - La lista de los 117 grafos 2-conexos no certificados coincide, grafo a grafo en graph6, con `datos/no_certificados_2conexos.txt`.

7. No comprobado: las demostraciones de los teoremas citados; que no exista otro criterio publicado que certifique algún grafo de las listas (en particular no revisé cotas $\mathrm{ex}=O(n^{3/2})$ para bipartitos distintas de la de Füredi, ni las notas de Davis y Demin citadas en jf96b6); subgrafos de grafos certificados de orden $\ge 8$. Nada de esto afecta al Teorema 1, que solo afirma "RSL salvo quizá".

## 6. Qué queda abierto

Todo #568. En particular, decidir si EQzO o el 3-sol son RSL: son casos de la Pregunta 2 de Balister–Schelp–Simonovits (añadir un camino de longitud 2 entre dos vértices) en los que la hipótesis de #568 sí está probada.

## 7. Reproducir

```
cd codigo
for n in 3 4 5 6 7; do python3 -I censoA.py $n < ../datos/g6_$n.txt; done
cc -O3 -o censoB censoB.c && for n in 3 4 5 6 7; do ./censoB $n; done
python3 -I minimales.py ../datos/g6_3.txt ../datos/g6_4.txt ../datos/g6_5.txt ../datos/g6_6.txt ../datos/g6_7.txt
```

Tiempos: A unos 3 s para $n=7$; B unos 2 s; `minimales.py` unos segundos. Las salidas están en `datos/` (`salidaA_*.txt`, `salidaB_*.txt`, `salida_minimales.txt`).
