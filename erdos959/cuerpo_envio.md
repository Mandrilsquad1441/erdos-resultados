# Erdős #959: valores exactos del salto máximo $M(n)$ entre las dos multiplicidades mayores, para $4\le n\le 12$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos959 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial (valores exactos para $n$ pequeño, con demostración asistida por ordenador). **No** estima el orden de $M(n)$, que es lo que pide el problema.

## 1. Enunciado y notación

Para $A\subset\mathbb R^2$ con $|A|=n$ sean $d_1,\dots,d_k$ sus distancias distintas y $f(d)$ el número de pares a distancia $d$, con $f(d_1)\ge f(d_2)\ge\dots$. El problema pide estimar $M(n)=\max_{|A|=n}\,(f(d_1)-f(d_2))$ (en Formal Conjectures, `extremalGap n`: se exige $k\ge 2$). Escribo $u(n)$ para el máximo número de pares a distancia 1 entre $n$ puntos del plano ($u=5,7,9,12,14,18,20,23,27$ para $n=4,\dots,12$; Schade 1993 y Alexeev–Mixon–Parshall, «AMP»).

Identifico $\mathbb R^2=\mathbb C$ y pongo $\omega=e^{i\pi/3}$. Dado $A$, lo escalo para que $d_1=1$. Su **grafo unidad** $G(A)$ tiene por vértices los puntos y por aristas *todos* los pares a distancia 1; así $f(d_1)=e(G(A))$ y $f(d_2)=s(A)$, la mayor multiplicidad de una distancia $\neq 1$.

## 2. Qué se sabía (búsqueda del 25-12-2026, repetida a las 15:33 CET)

- Clemen–Dumitrescu–Liu (arXiv:2505.04283): $M(n)=\Omega(n\log n)$; preguntan si $M(n)\ge n^{1+c/\log\log n}$. Formal Conjectures cita una prueba en Lean de esa cota inferior (W. J. Blair). En la wiki de plasma-ai/erdos constan reclamaciones de C. Snyder y T. Xeff (cotas inferiores asintóticas). En este sitio hay dos envíos, ambos UNVERIFIED (J. S. Prieto, `bge48n`; F. AfwAllah, `j9xpte`): $M(n)\ge c\,u(n)/(\log n)^{34}$ y $/(\log n)^{7}$. Todo ello es asintótico.
- Es inmediato que $M(n)\le u(n)-1$ para $n\ge 4$. Los valores de $u(n)$ y la lista de grafos unidad con $u(n)$ aristas para $n\le 21$ son de AMP (arXiv:2412.11914; OEIS A385657). El «lema del rombo» (lema 1) es conocido (lo usan AMP y varios envíos de este sitio sobre #668), y descartar grafos con ecuaciones lineales de rombos y triángulos es una técnica del mismo tipo que los filtros de AMP y de Globus–Parshall (arXiv:1905.07829) y que el envío `a7j43w` de Bitmatico sobre #1070: el método no es nuevo; lo es su aplicación a $M(n)$.
- **No encontré** ningún valor exacto de $M(n)$, ni tabla para $n$ pequeño. Busqué en: la página y los envíos de #959 de este sitio; las filas de MathMining; la wiki de plasma-ai/erdos; GitHub (repositorios «erdos 959», «erdos-959»: `srfahd/erdos-959`, `jsprieto10/erdos-959`, `theofilxeff/erdos_959`, `vibemathing/...959...`; y los repositorios recientes de rolottr); el texto de arXiv:2505.04283; OEIS (la sucesión $4,5,8,9,12,15,16,18,22$ no está); y la web.

**Lo nuevo es** la tabla de valores exactos $M(4),\dots,M(12)$ del teorema A, con testigos exactos y una cota superior demostrada por un cálculo exhaustivo que no depende de la clasificación de AMP; y la observación (teorema B) de que $M(n)=u(n)-1$ solo ocurre para $n=4$ y $n=6$ entre $4\le n\le 21$. Ya era público: $u(n)$, la lista de AMP, el lema del rombo, el tipo de método y las cotas asintóticas citadas.

## 3. Resultados

**Teorema A** (cota inferior: (a), con coordenadas exactas; cota superior: (d), cálculo exhaustivo exacto apoyado en los lemas 1–6).

| $n$ | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 |
|---|---|---|---|---|---|---|---|---|---|
| $u(n)$ (conocido) | 5 | 7 | 9 | 12 | 14 | 18 | 20 | 23 | 27 |
| $M(n)$ | **4** | **5** | **8** | **9** | **12** | **15** | **16** | **18** | **22** |

(Además $M(3)=1$: un triángulo isósceles no equilátero.) Diferencias $u(n)-M(n)$: $1,2,1,3,2,3,4,5,5$.

Testigos (grafo unidad en graph6; aristas $=f(d_1)$; $f(d_2)$): $n=4$ `C^` (5; 1), el rombo de dos triángulos; $n=5$ `DR{` (7; 2), tres triángulos en abanico; $n=6$ `E{Sw` (9; 1), triángulo $+$ segmento (prisma); $n=7$ `FCrRo` (10; 1); $n=8$ ``G`iiqk`` (14; 2), rombo $+$ segmento; $n=9$ `H{dQXgj` (18; 3), triángulo $+$ triángulo; $n=10$ `I?qbBYit_` (19; 3). $n=11$ ``J`GhcpJdQL_`` (23; 5) y $n=12$ `KwC[KLQIibDJ` (27; 5), grafos de la lista de AMP. («$+$» es suma de Minkowski con un ángulo genérico.) Las coordenadas exactas, en $\mathbb Q(\sqrt3)$, están en `datos/witness_n*.json`.

Para $n=7$ y $n=10$ el máximo **no** lo alcanza ningún conjunto con $u(n)$ distancias unidad: el único de 7 puntos con 12 (hexágono con centro) da salto $12-6=6$, y los de 10 puntos con 20 dan a lo sumo $20-5=15$.

**Proposición C** (a). $M(n+1)\ge M(n)+1$ para $n\ge4$. (Se añade un punto a distancia 1 de uno solo de los puntos, en dirección genérica; lema 7.)

**Teorema B** ((b): módulo la lista de AMP de grafos unidad con $u(n)$ aristas, $n\le 21$; el resto es (d)). Para $5\le n\le 21$, $n\ne 6$, se tiene $M(n)\le u(n)-2$. Con más detalle, todo conjunto de $n$ puntos con $u(n)$ distancias unidad tiene otra distancia repetida al menos $r(n)$ veces, con

| $n$ | 5 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 | 16 | 17 | 18 | 19 | 20 | 21 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| $r(n)$ | 2 | 6 | 2 | 3 | 5 | 5 | 5 | 7 | 8 | 9 | 9 | 9 | 11 | 12 | 12 | 13 |

**Subproducto (control, no es nuevo):** el mismo cálculo demuestra sin usar AMP que $u(n)\le 5,7,9,12,14,18,20,23,27$ para $n=4,\dots,12$, y encuentra exactamente 4, 1, 1, 1, 2, 1 grafos candidatos con $u(n)$ aristas para $n=6,7,9,10,11,12$, que son los de AMP (para $n=8$ pasan 6 candidatos; AMP prueba que solo 3 son grafos unidad).

## 4. Lemas y pruebas

**Lema 1 (rombo; conocido) (a).** Si $a,b,c,d$ son cuatro puntos distintos con $|a-b|=|b-c|=|c-d|=|d-a|=1$, entonces $a+c=b+d$.
*Prueba.* $a$ y $c$ están en las circunferencias unidad de centros $b\neq d$, que tienen a lo sumo dos puntos comunes; el giro de $180^\circ$ en torno a $(b+d)/2$ intercambia las circunferencias y por tanto permuta esos puntos. No fija ninguno (el único punto fijo es el centro del giro, y si fuera común las circunferencias serían tangentes, con un solo punto común, pero $a\ne c$). Luego intercambia $a$ y $c$. ∎

**Lema 2 (triángulo) (a).** Si $a,b,c$ están dos a dos a distancia 1, entonces $c-a=\omega^{\pm1}(b-a)$.

**Lema 3 (a).** $G(A)$ no contiene $K_4$ ni $K_{2,3}$ (no hay cuatro puntos equidistantes en el plano; dos puntos tienen a lo sumo dos vecinos unidad comunes).

**Definición.** Sea $G$ un grafo con vértices $1,\dots,n$ y $\sigma$ una elección de signo $\sigma(t)=\pm1$ para cada triángulo $t$ de $G$. $V(G,\sigma)\subset\mathbb C^n$ es el espacio de soluciones $p=(p_1,\dots,p_n)$ del sistema lineal (sobre $\mathbb Q(\omega)$):

- $p_a+p_c=p_b+p_d$ para cada 4-ciclo $a\,b\,c\,d$ de $G$;
- $p_c-p_a=\omega^{\sigma(t)}(p_b-p_a)$ para cada triángulo $t=\{a<b<c\}$.

Digo que una igualdad lineal *es forzosa* si se cumple en todo $V(G,\sigma)$. $\sigma$ es **admisible** si (A1) ninguna igualdad $p_u=p_v$ ($u\ne v$) es forzosa, y (A2) para ninguna no-arista $uv$, arista $xy$ y $k$ es forzosa $p_u-p_v=\omega^k(p_x-p_y)$. Dos no-aristas $uv$, $xy$ son *equivalentes* si para algún $k\in\{0,\dots,5\}$ es forzosa $p_u-p_v=\omega^k(p_x-p_y)$ (es una relación de equivalencia). $m(G,\sigma)$ es el tamaño de la mayor clase y $m(G)=\min_\sigma m(G,\sigma)$ sobre los $\sigma$ admisibles. $G$ es **factible** si no contiene $K_4$ ni $K_{2,3}$ y tiene algún $\sigma$ admisible.

**Lema 4 (a).** Si $A$ tiene $n\ge4$ puntos y $d_1=1$, entonces $G=G(A)$ es factible y $s(A)\ge m(G)$. Por tanto $f(d_1)-f(d_2)\le e(G)-m(G)$.
*Prueba.* Por el lema 2 cada triángulo de $G$ tiene un signo con el que se cumple su ecuación, y por el lema 1 se cumplen las de los 4-ciclos: $A\in V(G,\sigma)$ para ese $\sigma$. Una igualdad forzosa se cumple en $A$; como los puntos son distintos y las no-aristas no miden 1 (y $|\omega^k|=1$), $\sigma$ es admisible. Si $uv$ y $xy$ son equivalentes, $|p_u-p_v|=|p_x-p_y|\ne1$ en $A$: toda la clase comparte una distancia distinta de 1. Con el lema 3, $G$ es factible. ∎

**Corolario 5 (a).** $M(n)\le\max\{e(G)-m(G): G \text{ factible con } n \text{ vértices}\}$, y $e(G)-m(G)\le e(G)-1$. Así, si $B$ es una cota inferior de $M(n)$, basta examinar los grafos factibles con $e\ge B+2$ aristas.

**Lema 6 (herencia y extensión) (a).** Si $G$ es factible y $v$ es un vértice, $G-v$ es factible. En consecuencia, todo grafo factible con $n$ vértices y $e\ge E$ aristas se obtiene de un grafo factible con $n-1$ vértices y al menos $E-\lfloor 2E/n\rfloor$ aristas añadiendo un vértice de grado mínimo.
*Prueba.* Las ecuaciones de $G-v$ con $\sigma$ restringido son parte de las de $G$ y no contienen $p_v$; luego la proyección de $V(G,\sigma)$ está en $V(G-v,\sigma')$ y toda igualdad forzosa en $G-v$ lo es en $G$. Las no-aristas y aristas de $G-v$ lo son de $G$. Así, si $\sigma$ es admisible para $G$, $\sigma'$ lo es para $G-v$. Para la segunda parte se quita un vértice de grado mínimo $\delta\le\lfloor 2e/n\rfloor$ y se usa que $e-\lfloor 2e/n\rfloor$ no decrece con $e$. ∎

**Lema 7 (a).** Sea $A$ con $n\ge4$ puntos, $d_1=1$, y $x_0\in A$. Para todo $\theta$ salvo un número finito, $A'=A\cup\{x_0+e^{i\theta}\}$ cumple $f'(d_1)=f(d_1)+1$ y $f'(d_2)=f(d_2)$.
*Prueba.* Sea $P=x_0+e^{i\theta}$. Para $x\in A$, $x\ne x_0$, la función $\theta\mapsto|P-x|^2=1+|x_0-x|^2+2\,\mathrm{Re}(e^{i\theta}\overline{(x_0-x)})$ no es constante, así que toma cada valor a lo sumo dos veces; y $|P-x|=|P-y|$ ($x\ne y$) solo ocurre para a lo sumo dos $\theta$ (mediatriz). Quitando esos $\theta$, las $n-1$ distancias nuevas son distintas entre sí, distintas de 1 y de las distancias de $A$, y $P\notin A$. Queda una distancia unidad más y las demás multiplicidades no cambian ($f(d_2)\ge1$). ∎

**Prueba del teorema A.** *Cota inferior:* los testigos; sus puntos tienen coordenadas en $\mathbb Q(\sqrt3)$ y las multiplicidades se cuentan con aritmética exacta (comprobación 4). *Cota superior:* por el corolario 5 y la tabla de la sección 5, que da para cada nivel $e$ el mínimo de $m(G)$ sobre **todos** los grafos factibles con $n$ vértices y $e$ aristas. ∎

**Prueba del teorema B.** Si $A$ tiene $u(n)$ distancias unidad, $G(A)$ está en la lista de AMP y $s(A)\ge m(G(A))\ge r(n)$, donde $r(n)$ es el mínimo de $m(G)$ sobre la lista (fichero `datos/amp_forced.txt`). Si tiene menos, $f(d_1)-f(d_2)\le (u(n)-1)-1$. Como $r(n)\ge2$, $M(n)\le u(n)-2$. Para $n=4,6$ los testigos dan $u(n)-1$. ∎ (Para $n\le 12$ no hace falta AMP: es el teorema A.)

## 5. Método y comprobaciones

`forced.py` (programa 1, Python, aritmética exacta en $\mathbb Q(\omega)$): enumera los $\sigma$ con retroceso, resuelve el sistema (clases de aristas paralelas con unión-búsqueda ponderada en $\mathbb Z/6$ y eliminación de Gauss exacta sobre los generadores de dirección) y calcula admisibilidad y clases. `scan.py` descarta antes los grafos con $K_4$ o $K_{2,3}$. `ext.py` hace la extensión del lema 6 y `labelg` (nauty) elimina isomorfos. Umbrales $E_n$: todos los grafos para $n\le5$; $e\ge 6,8,10,13,16,19,24$ para $n=6,\dots,12$. Cumplen $E_n-\lfloor2E_n/n\rfloor\ge E_{n-1}$ (para $n=12$: $24-4=20\ge19$), como pide el lema 6. En total 185 798 grafos candidatos tras quitar isomorfos, de ellos 84 736 factibles.

Resultado (d), por niveles:

- $n=4$: $e=5$: 1, $m\ge1$ (4); $e=4$: 2 (3).
- $n=5$: $e=7$: 1, $m\ge2$ (5); $e=6$: 4, $m\ge1$ (5); $e=5$: 6 (4).
- $n=6$: $e=9$: 4, $m\ge1$ (8); $e=8$: 10, $m\ge1$ (7); $e=7$: 18, $m\ge1$ (6); $e=6$: 19, $m\ge1$ (5).
- $n=7$: $e=12$: 1, $m\ge6$ (6); $e=11$: 7, $m\ge2$ (9); $e=10$: 34, $m\ge1$ (9); $e=9$: 68, $m\ge1$ (8); $e=8$: 72, $m\ge1$ (7).
- $n=8$: $e=14$: 6, $m\ge2$ (12); $e=13$: 37, $m\ge2$ (11); $e=12$: 162, $m\ge1$ (11); $e=11$: 326, $m\ge1$ (10); $e=10$: 373, $m\ge1$ (9).
- $n=9$: $e=18$: 1, $m\ge3$ (15); $e=17$: 1, $m\ge8$ (9); $e=16$: 48, $m\ge2$ (14); $e=15$: 299, $m\ge2$ (13); $e=14$: 1079, $m\ge1$ (13); $e=13$: 2076, $m\ge1$ (12).
- $n=10$: $e=20$: 1, $m\ge5$ (15); $e=19$: 47, $m\ge3$ (16); $e=18$: 598, $m\ge2$ (16); $e=17$: 3478, $m\ge1$ (16); $e=16$: 10442, $m\ge1$ (15).
- $n=11$: $e=23$: 2, $m\ge5$ (18); $e=22$: 53, $m\ge5$ (17); $e=21$: 989, $m\ge3$ (18); $e=20$: 10465, $m\ge2$ (18); $e=19$: 51805, $m\ge1$ (18).
- $n=12$: $e=27$: 1, $m\ge5$ (22); $e=26$: 3, $m\ge7$ (19); $e=25$: 95, $m\ge4$ (21); $e=24$: 2081, $m\ge3$ (21).

(Formato: nivel: número de grafos factibles, $\min m$, y entre paréntesis $e-\min m$.) En cada $n$ el máximo de $e-\min m$ sobre los niveles calculados es el valor $M(n)$ de la tabla, y los niveles no calculados ($e\le E_n-1$) dan a lo sumo $E_n-2\le M(n)$ (para $n=12$, $E_n-2=22$). No hay grafos factibles por encima del primer nivel de cada fila.

Comprobaciones realizadas:

1. **Segundo programa** (`check2.py`, escrito aparte): plantea el sistema directamente en las incógnitas $p_v$ y lo resuelve módulo el primo $2^{31}-1$ (con $\omega$ una raíz sexta primitiva de la unidad), sin unión-búsqueda ni generadores. Sobre los 185 798 candidatos de la cadena ($n=4,\dots,12$) da el mismo veredicto (factible o no) y el mismo $m(G)$ que el programa 1 en todos y cada uno. Al ser modular no es por sí solo una prueba; la prueba es el programa 1, exacto.
2. **Dos generaciones independientes de los grafos** (hasta $n=10$). Además de la cadena de extensiones, recorrí con `geng` (nauty) *todos* los grafos con $e\ge E_n$ para $n=6,7,8$, todos los de 9 vértices con $13\le e\le19$ y todos los de 10 vértices con $17\le e\le 21$ (4 132 633 grafos estos últimos): los grafos factibles y sus $m$ coinciden uno a uno con los de la cadena (51, 182, 904, 3504 y 4124 grafos). Para $n=11,12$ solo hay la cadena.
3. **Control con lo publicado:** los grafos factibles del nivel máximo coinciden con la lista de AMP para $n\le 7$ y $n=9,10,11,12$, y la contienen para $n=8$; no aparece ningún grafo factible con más de $u(n)$ aristas. Los 53 grafos de AMP ($3\le n\le21$) se decodifican con el número de aristas correcto y son todos factibles.
4. **Testigos:** `verify_witness.py` (independiente de los demás programas) lee solo las coordenadas, calcula las $\binom n2$ distancias al cuadrado exactamente en $\mathbb Q(\sqrt3)$ y obtiene $(f(d_1),f(d_2))=(5,1),(7,2),(9,1),(10,1),(14,2),(18,3),(19,3),(23,5),(27,5)$ para $n=4,\dots,12$; el recuento en coma flotante coincide.
5. **Control numérico** (`numcheck.py`, numpy; no es prueba): para cada grafo factible busca realizaciones reales por Gauss–Newton desde puntos al azar, se queda con las que tienen exactamente ese grafo unidad y compara la mayor multiplicidad observada $s$ de una distancia $\ne1$ con la cota $m(G)$. En 3275 grafos examinados (todos los de $n=6,7,8$ y los niveles altos de $n=9,\dots,12$; `datos/numcheck_resumen.txt`) halló realizaciones de 1160; en ninguna $s<m(G)$, y en 1092 $s=m(G)$.
6. La versión rápida de `forced.py` (enteros en vez de fracciones) da salida idéntica a la primera en una muestra de 300 grafos de 10 vértices.
7. **Comprobación independiente** (Claude Opus 5.5).
   - Escribí un programa propio sin leer `verify_witness.py`: `codigo/comprobacion_independiente.py`, con la salida en `datos/comprobacion_independiente.txt`.
   - Lee las coordenadas de los nueve testigos y calcula los $\binom n2$ cuadrados de las distancias como elementos exactos $u+v\sqrt3$ de $\mathbb Q(\sqrt3)$, con fracciones exactas.
   - En los nueve casos, $f(d_1)-f(d_2)$ es exactamente el $M(n)$ de la tabla. Esto confirma las cotas inferiores.
   - Repetí `chain.sh` hasta $n=9$ desde una copia de `codigo/`: los ficheros `feas_4..9.txt` salen idénticos a los de `datos/`. Esto es una reproducción, no una prueba independiente de la cota superior.
   - No escribí un programa propio para la cota superior.

No comprobado: no he formalizado nada; la cota superior descansa en la corrección de `forced.py` (y en nauty para generar y canonizar grafos). El teorema B depende de la clasificación de AMP, que no he repetido para $n\ge 13$.

## 6. Qué queda abierto

El orden de magnitud de $M(n)$ (el problema). En lo finito: $M(n)$ para $n\ge 13$ (el método sirve, pero el número de candidatos crece deprisa; por la proposición C y el teorema B, $23\le M(13)\le 28$); y si $u(n)-M(n)\to\infty$.

## 7. Reproducir

Python 3.9 sin paquetes (numpy solo para `numcheck.py`); nauty (`geng`, `labelg`) solo para generar grafos; la variable `NAUTY` indica su carpeta.

```
zsh codigo/chain.sh 11 && zsh codigo/step12.sh   # cadena de extensiones; escribe feas_N.txt ("F graph6 e m")
python3 codigo/summary.py datos/feas_10.txt   # tabla por niveles
geng -q 10 19:19 | python3 codigo/scan.py -1 | tail -1     # recorrido completo de un nivel
zsh codigo/compare12.sh datos                              # segundo programa frente al primero
python3 codigo/forced.py datos/amp_g6.txt 21               # grafos de AMP (teorema B)
python3 codigo/verify_witness.py datos/witness_n*.json     # testigos
```

Tiempos (un núcleo compartido): $n\le 9$, menos de 3 minutos; $n=10$, unos 20 minutos; $n=11$, unos 30 minutos; $n=12$, unos 10 minutos.
