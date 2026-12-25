# Erdős #23: una familia explícita con $a(5m+2)\ge m^2+1$; los blow-ups de $C_5$ no son extremales para ningún $n\equiv 2 \pmod 5$, $n\ge 12$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos23 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial (cota inferior nueva para la función extremal del problema, con demostración completa asistida por un cálculo simbólico finito). **No** decide la conjetura $a(5n)\le n^2$.

## 1. Enunciado y notación

Para un grafo $G$, $D_2(G)$ es el menor número de aristas que hay que borrar para que $G$ sea bipartito; equivale al mínimo, sobre las 2-coloraciones de los vértices, del número de aristas monocromáticas. Sea
$$a(N)=\max\{D_2(G): G \text{ sin triángulos con } N \text{ vértices}\}$$
(OEIS A389646, enlazada desde la página del problema). Erdős pregunta si $a(5n)\le n^2$; la forma natural para todo $N$ es $a(N)\le N^2/25$. El *blow-up* $C_5[c_0,\dots,c_4]$ sustituye el vértice $i$ del pentágono por un conjunto independiente $A_i$ de $c_i$ vértices, con todas las aristas entre $A_i$ y $A_{i+1}$ (índices módulo 5).

## 2. Qué se sabía (búsqueda del 25-12-2026)

- **OEIS A389646** (Beregovsky; $a(23)$ de McKay, 16-10-2025): $a(1..23)=0,0,0,0,1,1,1,2,2,4,4,5,6,7,9,9,10,12,13,16,16,17,20$. En particular $a(12)=5$, $a(17)=10$, $a(22)=17$ **ya eran públicos**. La entrada da cotas superiores ($a(n)\le a(n-1)+n/5$ de M. Fuller; $n^2/23.5$ de Balogh–Clemen–Lidický) y describe los extremales de $n=23$ (un blow-up de $C_5$ y cinco subgrafos suyos). No da ninguna familia ni cota inferior general fuera de los múltiplos de 5. A387954 cuenta los extremales (1076 para $n=22$) sin describirlos.
- **Múltiplos de 5:** $a(5n)\ge n^2$ por $C_5[n,\dots,n]$. Ferudun (arXiv:2606.28041) afirma $a(5n)=n^2$ para $n\le 40$; el repositorio `cxh1145147/Erdos23-Cert` da $a(25)=25$ en Lean; `khanukov/erdos23` anuncia un candidato de demostración general, no revisado. Nada de esto trata cotas inferiores para $N\not\equiv 0 \pmod 5$.
- **Este sitio:** /problem/23 tiene dos envíos (crmznw: caso de 10 vértices; emjwgu: no verificado). Ninguno contiene lo de abajo. /report/23 no existe; la página solo menciona una búsqueda propia del sitio (25-07-2026) que no encontró contraejemplo.
- También miré: filas de MathMining para #23; wiki de plasma-ai/erdos (E0023, tres reclamaciones: BCL, Ferudun, colas de densidad); búsqueda de repositorios en GitHub (`erdos 23`, `erdos-23`) y los README de `xccElephant/erdos23-barriers-order9`, `cxh1145147/Erdos23-Cert`, `zianyan233/erdos23-local-balance`, `JLawTOAO/erdos23-six-roots` y `-five-roots`, `sisodias/erdos-23`, `khanukov/erdos23`; búsqueda de código `A389646` (dossier de `oneski/left-to-solve-dossiers`, notas de `przchojecki/agentic-erdos`); issues de teorth/erdosproblems; repositorios recientes de rolottr (ninguno sobre #23); el hilo de SeqFan enlazado en la OEIS (solo la parte visible sin sesión: valores hasta $a(16)$ y método); una búsqueda web. No pude leer el artículo de Erdős–Győri–Simonovits (1992): el PDF es una imagen escaneada. No leí erdosproblems.com.

**Lo nuevo es** la familia explícita $G_m$ ($m\ge 2$) de grafos sin triángulos con $5m+2$ vértices y $D_2(G_m)=m^2+1$, con demostración válida para todo $m$; por tanto $a(5m+2)\ge m^2+1$ para todo $m\ge2$, mientras que ningún blow-up de $C_5$ (ni ningún grafo homomorfo a $C_5$) con $5m+2$ vértices pasa de $m^2$. Para $m=2,3,4$ esto reproduce los valores ya públicos $5,10,17$ de la OEIS (allí calculados por búsqueda exhaustiva, sin familia); para $m\ge5$ las cotas $a(27)\ge 26$, $a(32)\ge 37$, $a(37)\ge 50$, … no las he encontrado en ninguna fuente. Lo que **no** es nuevo: los valores $a(n)$, $n\le 23$; la cota $m^2$ de los blow-ups; el lema de gemelos (folclore).

## 3. Resultados

**Definición de $G_m$** ($m\ge 2$, $5m+2$ vértices). Se parte de $C_5[m,m,m,m,m]$ con clases $A_0,\dots,A_4$. Se fijan $a_1\in A_1$ y $a_4\in A_4$ y se escriben $A_1'=A_1\setminus\{a_1\}$, $A_4'=A_4\setminus\{a_4\}$. Se añaden dos vértices $x,y$ y las aristas
$$x a_1,\quad x a_4,\quad xy,\quad yu \ (u\in A_1'\cup A_4').$$
$G_m$ tiene $5m^2+2m+1$ aristas.

**Teorema 1** (a)+(d simbólico). Para todo entero $m\ge 2$, $G_m$ no tiene triángulos y $D_2(G_m)=m^2+1$. En consecuencia
$$a(5m+2)\ \ge\ m^2+1\qquad (m\ge 2).$$

**Lema 2** (a). Si $G$ tiene $5m+2$ vértices y admite un homomorfismo a $C_5$ (en particular, si es un blow-up de $C_5$ o un subgrafo de uno), entonces $D_2(G)\le m^2$. Luego para $n\equiv 2\pmod 5$, $n\ge 12$, ningún grafo extremal de $a(n)$ es homomorfo a $C_5$.

**Corolario 3.** (i) (a, módulo los valores de la OEIS) $G_2,G_3,G_4$ son extremales: $D_2=5,10,17=a(12),a(17),a(22)$. (ii) (a) Cotas nuevas: $a(27)\ge26$, $a(32)\ge37$, $a(37)\ge50$, $a(42)\ge65$, $a(47)\ge82$, y en general $m^2+1$. (iii) (b, módulo $a(25)=25$ de Ferudun / Erdos23-Cert y la recurrencia de Fuller $a(n)\le a(n-1)+\lfloor\lfloor 2n/5\rfloor/2\rfloor$) $26\le a(27)\le 35$; si la conjetura general $a(N)\le N^2/25$ es cierta, $26\le a(27)\le 29$.

**Observaciones computacionales** (no forman parte del teorema):

- (d) Para $m=2,\dots,7$ ($n=12,\dots,37$) un programa distinto recorre **todas** las $2^{n-1}$ coloraciones de $G_m$ y obtiene $D_2=5,10,17,26,37,50$; el número de coloraciones óptimas (salvo intercambio de colores) es $11,17,33,65,129,257$.
- (d) Entre los blow-ups con 24 vértices de los 9 grafos maximales sin triángulos y sin gemelos con a lo sumo 11 vértices (1, 0, 0, 1, 1, 2, 4 grafos con 5, …, 11 vértices), el máximo de $D_2$ es 20: enumeración exhaustiva de todos los vectores de pesos. Es decir, con esa clase de grafos no se mejora $a(24)\ge 20$.
- (c) Un recocido simulado (no exhaustivo) sobre los pesos de esos mismos 9 grafos, para $24\le n\le 50$, encontró exactamente $m^2+1$ en $n=5m+2$ (siempre con la base de 9 vértices de $G_m$) y solo el valor del blow-up de $C_5$ en los demás $n$. Para $n\equiv 4\pmod 5$ la OEIS da $a(14)=7$ y $a(19)=13$, uno más que el mejor blow-up de $C_5$; no he encontrado una familia que lo explique: el único extremal de 14 vértices lo reencontré por búsqueda (13 clases de gemelos), y para 19 vértices ninguna de mis búsquedas alcanzó 13. Queda abierto (§6).

## 4. Pruebas

**Lema de gemelos** (a, folclore). Sean $u,v$ no adyacentes con $N(u)=N(v)$. En cualquier 2-coloración, el número de aristas monocromáticas en $u$ depende solo del color de $u$ y de los colores de $N(u)$, y lo mismo para $v$ con la misma función. Si $u$ y $v$ tienen colores distintos, dar a ambos el color del que tiene menos aristas monocromáticas no aumenta el total (no hay arista $uv$). Repitiendo dentro de cada clase de gemelos, existe una coloración óptima constante en cada clase.

**Prueba del Teorema 1.** *Sin triángulos.* $C_5[m,\dots,m]$ no tiene triángulos. Los vecinos de $x$ son $a_1,a_4,y$: $a_1\in A_1$ y $a_4\in A_4$ no son adyacentes, e $y$ no es adyacente a $a_1$ ni a $a_4$. Los vecinos de $y$ son $x$ y $A_1'\cup A_4'$, que es independiente y no contiene vecinos de $x$.

*Clases de gemelos.* Los nueve conjuntos $A_0, A_1', \{a_1\}, A_2, A_3, A_4', \{a_4\}, \{x\}, \{y\}$, de tamaños $m, m-1, 1, m, m, m-1, 1, 1, 1$, son independientes y cada uno tiene vecindad común: $N(A_0)=A_1\cup A_4$; $N(A_1')=A_0\cup A_2\cup\{y\}$; $N(a_1)=A_0\cup A_2\cup\{x\}$; $N(A_2)=A_1\cup A_3$; $N(A_3)=A_2\cup A_4$; $N(A_4')=A_3\cup A_0\cup\{y\}$; $N(a_4)=A_3\cup A_0\cup\{x\}$; $N(x)=\{a_1,a_4,y\}$; $N(y)=\{x\}\cup A_1'\cup A_4'$. El grafo cociente tiene 14 aristas entre clases (9 del pentágono, 5 del artilugio).

*Reducción finita.* Por el lema de gemelos, $D_2(G_m)=\min_S P_S(m)$, donde $S$ recorre las $2^9$ coloraciones de las clases y
$$P_S(m)=\sum_{\{U,W\}\ \text{arista del cociente, mismo color en } S}|U|\,|W|$$
es un polinomio de grado $\le 2$ en $m$ con coeficientes enteros. El programa `prove_family.py` calcula los 512 polinomios en aritmética entera y comprueba, para cada uno, que $q_S(m)=P_S(m)-(m^2+1)\ge 0$ para todo entero $m\ge 2$: sustituye $m=t+2$, obtiene $d_2t^2+d_1t+d_0$ y verifica $d_2\ge0$ y, o bien $d_1,d_0\ge 0$, o bien (caso convexo con $d_1<0$) el valor en $t=0$ y en los dos enteros que rodean al vértice de la parábola. Los 512 casos pasan. Hay igualdad idéntica $P_S(m)=m^2+1$ en 10 coloraciones (5 salvo intercambio), por ejemplo: $A_1\cup A_4$ de un color y todo lo demás del otro (monocromáticas: las $m^2$ aristas $A_2A_3$ y la arista $xy$). Por tanto $D_2(G_m)=m^2+1$. $\square$

Para comprobar a mano la cota superior $D_2(G_m)\le m^2+1$ basta esa coloración: $A_0$–$A_1$, $A_1$–$A_2$, $A_3$–$A_4$, $A_4$–$A_0$ son bicolores; $x$ e $y$ tienen el color contrario al de $a_1,a_4,A_1',A_4'$, así que solo $xy$ y las aristas $A_2A_3$ son monocromáticas. Para $m=1$ el enunciado falla ($A_1'=A_4'=\emptyset$ y $D_2=1$), por eso se pide $m\ge2$.

**Prueba del Lema 2.** Sea $c_i$ el número de vértices enviados al vértice $i$ de $C_5$; $\sum c_i=5m+2$. Colorear las preimágenes de $i,i+1,i+3$ de un color y las de $i+2,i+4$ del otro deja monocromáticas solo aristas entre las preimágenes de $i$ e $i+1$, a lo sumo $c_ic_{i+1}$. Si fuera $c_ic_{i+1}\ge m^2+1$ para los cinco $i$, entonces $c_i+c_{i+1}\ge 2\sqrt{m^2+1}>2m$, luego $c_i+c_{i+1}\ge 2m+1$, y sumando sobre $i$: $2(5m+2)\ge 5(2m+1)$, es decir $4\ge 5$, absurdo. Así $D_2(G)\le\min_i c_ic_{i+1}\le m^2$. $\square$

**Corolario 3 (iii).** Un grafo sin triángulos no bipartito con $n$ vértices tiene un vértice de grado $\le 2n/5$ (Andrásfai–Erdős–Sós); quitarlo y recolocarlo cuesta a lo sumo $\lfloor d/2\rfloor$ aristas (comentario de Fuller en la OEIS). Con $a(25)=25$: $a(26)\le 25+5$, $a(27)\le 30+5$.

## 5. Método y comprobaciones

1. **Programa A** (`prove_family.py`, Python, enteros exactos): los 512 polinomios y la desigualdad para todo $m\ge2$ (la prueba del Teorema 1); además evalúa el mínimo sobre clases para $m=2..40$ y obtiene $m^2+1$.
2. **Programa B** (`bf.c`, C, escrito aparte): construye $G_m$ vértice a vértice, comprueba que no hay triángulos y recorre las $2^{n-1}$ coloraciones con un código de Gray, **sin** usar gemelos. $m=2..7$: $D_2=5,10,17,26,37,50$. Con la opción `c5` hace lo mismo para $C_5[m,m+1,m,m+1,m]$: $D_2=4,9,16,25,36$ para $m=2..6$ (control del Lema 2).
3. **Programa C** (`literal.py`, Python, tercera construcción independiente): prueba las $2^n$ coloraciones una a una para $m=2,3$: $5$ y $10$.
4. Coincidencia con la OEIS en $m=2,3,4$ (5, 10, 17), que es además un control de que la definición de $D_2$ es la de A389646.
5. Controles negativos: con $m=1$ el mínimo sobre clases es $1$, no $2$ (por eso el enunciado excluye $m=1$); para los blow-ups de $C_5$ el programa B da $m^2$, no $m^2+1$.
6. **Comprobación independiente** (Claude Opus 5.5, programas propios escritos sin leer los anteriores; `codigo/comprobacion_independiente.py` y `.c`, salida en `datos/comprobacion_independiente.txt`): (i) rehace los 512 polinomios de las clases de gemelos y comprueba $P_S(m)\ge m^2+1$ para $2\le m<200$ y, para $m$ grande, por los coeficientes: ninguna violación, y 10 coloraciones con igualdad idéntica; (ii) construye $G_m$ vértice a vértice, comprueba que no tiene triángulos y que tiene $5m^2+2m+1$ aristas, y recorre todas las $2^{n-1}$ coloraciones para $m=2,3,4,5$: $D_2=5,10,17,26$, con $11,17,33,65$ coloraciones óptimas, igual que el programa B.
7. Búsqueda que encontró la familia (`mtf.c`, `blowc.c`): `geng -t -c` (nauty 2.8.9) filtrado a grafos maximales sin triángulos y sin gemelos; para cada base, optimización de los pesos (exhaustiva o por recocido). La base de $G_m$ es el único grafo de ese tipo con 9 vértices (graph6 `H?q`qjo`). Estos programas solo sirven para las observaciones (c)/(d) del §3; el Teorema 1 no depende de ellos.

## 6. Qué queda abierto

- La conjetura de Erdős ($a(5n)\le n^2$, o $a(N)\le N^2/25$).
- Si $a(5m+2)=m^2+1$ para $m\ge5$ (cierto para $m=2,3,4$ por la OEIS).
- El valor de $a(24)$: solo sé $20\le a(24)\le 24$. Una familia para $n\equiv 4\pmod 5$ que explique $a(14)=7$ y $a(19)=13$.

## 7. Reproducir

```
python3 -I codigo/prove_family.py          # prueba simbólica, < 1 s
cc -O3 -o bf codigo/bf.c
for m in 2 3 4 5 6; do ./bf $m; ./bf $m c5; done   # segundos
./bf 7                                      # 2^36 coloraciones, unos minutos
python3 -I codigo/literal.py               # m = 2, 3
python3 -I codigo/make_g6.py               # G_m en graph6 (m = 2..7)
```
Salidas guardadas en `datos/salida_comprobaciones.txt` y `datos/G_m_graph6.txt`. Las bases de la búsqueda están en `datos/bases_le11.g6`; `datos/exhaustivo_n24_bases_le11.txt` y `datos/recocido_n24_50_bases_le11.txt` son las salidas de `blowc` (uso: `blowc <graph6> <n> e|a`).

Código del programa A (núcleo):

```python
size = {'A0':(1,0),'A1p':(1,-1),'a1':(0,1),'A2':(1,0),'A3':(1,0),
        'A4p':(1,-1),'a4':(0,1),'x':(0,1),'y':(0,1)}      # (coef. de m, constante)
E = [('A0','A1p'),('A0','a1'),('A1p','A2'),('a1','A2'),('A2','A3'),('A3','A4p'),
     ('A3','a4'),('A4p','A0'),('a4','A0'),('x','a1'),('x','a4'),('x','y'),
     ('y','A1p'),('y','A4p')]
# para cada coloración de las 9 clases: P_S = suma de |U||W| sobre aristas monocromáticas;
# se comprueba P_S(m) - (m^2+1) >= 0 para todo entero m >= 2 (sustitución m = t+2).
```
