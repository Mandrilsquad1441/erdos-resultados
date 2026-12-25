# Erdős #158: $L_{2,2}(18)=75$ exacto (conjuntos $B_2[2]$ de 18 puntos), sus 3 óptimos canónicos y $77\le L_{2,2}(19)\le 88$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos158 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial, finito y computacional. **No** decide la pregunta de Erdős sobre conjuntos $B_2[2]$ infinitos. Añade un término exacto a la tabla de amplitudes mínimas $L_{2,2}(k)$ que ya figura en el envío zp4hsg de este sitio ($k\le 16$) y en un repositorio público ($k=17$).

## 1. Enunciado y notación

Un conjunto $A\subset\mathbb{Z}$ es $B_2[2]$ si todo entero $n$ tiene como mucho dos representaciones $n=a+a'$ con $a\le a'$, $a,a'\in A$ (convención del enunciado del sitio: pares no ordenados y se admite $a=a'$). Erdős #158 pregunta si todo $B_2[2]$ infinito $A\subseteq\mathbb{N}$ cumple $\liminf |A\cap[1,N]|\,N^{-1/2}=0$.

Parte finita: $L(k)=L_{2,2}(k)=\min\{\max A-\min A:\ |A|=k,\ A\ \text{es}\ B_2[2]\}$ y $F(N)$ = mayor tamaño de un subconjunto $B_2[2]$ de $\{1,\dots,N\}$. Trasladando, $F(N)\ge k\iff N\ge L(k)+1$. Escribo $r_A(n)$ para el número de representaciones de $n$. «Canónico» significa: con mínimo $0$ y salvo la reflexión $x\mapsto L-x$.

## 2. Qué se sabía (búsqueda del 24/25-12-2026)

- **Martin y O'Bryant**, *Constructions of generalized Sidon sets* (arXiv:math/0408081, JCTA 2006), tabla «$\min\{n: R(g,n)\ge k\}$», columna $g=4$ (representaciones ordenadas $\le 4$, que equivale a $B_2[2]$): da $L(k)+1$ para $k\le 14$ y solo la cota $L(15)\le 51$.
- **Envío zp4hsg de este sitio** (itsfinidi, 21-12-2026, PARTIAL): $L(1..16)=0,1,2,3,5,7,10,13,17,21,26,30,36,43,50,57$ y los 80 óptimos canónicos.
- **Repositorio público `rolottr/erdos-158-b2-2-frontier`** (24-12-2026): $L(17)=66$ exacto, con sus 2 óptimos canónicos y dos programas; para $k=18$ solo el testigo de amplitud 89, es decir $67\le L(18)\le 89$. **$L(17)=66$ no es mío.**
- **Repositorio `davidbp87-droid/erdos-158-b22-span-17`** (24-12-2026): $58\le L(17)\le 69$ (superado por el anterior).
- Existe además un repositorio `Aleznox/erdos-158`, creado el 24-12-2026 a las 22:54 UTC, que estaba vacío cuando lo consulté (25-12, 00:25 UTC).
- **No encontré** $L(18)$ ni ninguna cota de $L(19)$. Busqué en: la página y los envíos de #158 de este sitio; MathMining (una sola fila sobre #158, zp4hsg); GitHub (búsqueda de repositorios «erdos-158» y «erdos 158», y lectura de los README y datos de los repositorios citados); OEIS (las sucesiones $5,7,10,13,17,21,26,30,36,43$, $17,21,\dots,57$, $7,10,\dots,57,66$ y las desplazadas en $+1$ no dan ningún resultado); arXiv («generalized Sidon sets») y búsqueda web. No leí erdosproblems.com. No pude consultar las tablas de Habsieger–Plagne (2002) más que por título; tratan cotas asintóticas.

**Lo nuevo es** (i) el valor exacto $L_{2,2}(18)=75$, (ii) la lista completa de sus 3 conjuntos óptimos canónicos, (iii) las consecuencias $F(N)=17$ para $67\le N\le 75$ y $F(76)=F(77)=18$, y (iv) $77\le L_{2,2}(19)\le 88$. **No es nuevo:** la tabla $L(1..17)$ (aquí solo se recalcula como control y se usa en la poda), el método (búsqueda exhaustiva con poda por la tabla, igual en espíritu al de los trabajos citados) ni la pregunta finita.

## 3. Resultados

**Resultado 1 (d).** $L_{2,2}(18)=75$. No existe ningún conjunto $B_2[2]$ de 18 enteros con amplitud $\le 74$, y sí con amplitud 75.

**Resultado 2 (d, un solo programa).** Los conjuntos $B_2[2]$ de 18 puntos y amplitud 75 son, salvo traslación y reflexión, exactamente tres:

- $S_1=\{0,1,2,3,14,15,29,32,48,49,52,54,57,59,65,69,73,75\}$
- $S_2=\{0,1,2,8,10,16,24,39,43,44,48,50,55,65,68,69,72,75\}$
- $S_3=\{0,1,8,9,14,17,22,25,42,43,46,53,55,65,69,71,73,75\}$

Que los tres son $B_2[2]$ se comprueba a mano o con `verify.py` (basta eso para $L(18)\le 75$).

**Resultado 3 (a)+(d).** $77\le L_{2,2}(19)\le 88$ (la cota inferior depende del resultado 2). La cota superior es el testigo
$\{0,1,2,3,5,7,12,17,35,37,46,50,58,59,66,74,77,85,88\}$ (comprobable a mano; no afirmo que sea óptimo, salió de una búsqueda de pocos segundos). La cota inferior es el lema 4.

**Corolario (a) a partir de 1 y 3.** $F(N)=17$ para $67\le N\le 75$ y $F(76)=F(77)=18$. En la notación de Martin–O'Bryant, la columna $g=4$ de su tabla continúa $51, 58, 67, 76$ para $k=15,16,17,18$ (los tres primeros ya públicos, el último nuevo). El cociente $k/\sqrt{L(k)+1}$ vale $2{,}1009$, $2{,}0769$ y $2{,}0647$ para $k=16,17,18$.

Tabla de control (todo recalculado aquí desde cero con el programa A; * = nuevo):

| $k$ | 12 | 13 | 14 | 15 | 16 | 17 | 18 |
|---|---|---|---|---|---|---|---|
| $L(k)$ | 30 | 36 | 43 | 50 | 57 | 66 | 75 * |
| óptimos canónicos | 3 | 1 | 9 | 2 | 1 | 2 | 3 * |

## 4. Lemas (a)

**Lema 1 (ventanas).** Si $a_0<\dots<a_{k-1}$ es $B_2[2]$, cualquier bloque de $m$ elementos consecutivos $a_j,\dots,a_{j+m-1}$ es $B_2[2]$, luego $a_{j+m-1}-a_j\ge L(m)$. *Prueba:* un subconjunto de un $B_2[2]$ es $B_2[2]$. $\square$

En particular $L(k+1)\ge L(k)+1$, y un conjunto de 18 puntos tiene amplitud $\ge L(17)+1=67$.

**Lema 2 (reflexión).** Si $A\subseteq[0,L]$ es $B_2[2]$, también lo es $L-A$, y si $A=\{0=a_0<\dots<a_{k-1}=L\}$, entonces $A$ o $L-A$ cumple $a_1\le L-a_{k-2}$. *Prueba:* $x\mapsto L-x$ lleva representaciones de $n$ a representaciones de $2L-n$, y cambia $(a_1,\,L-a_{k-2})$ por $(L-a_{k-2},\,a_1)$. $\square$

**Lema 3 (añadir un punto).** Sea $A$ un $B_2[2]$ y $x\notin A$. Entonces $A\cup\{x\}$ es $B_2[2]$ si y solo si $r_A(2x)\le 1$ y $r_A(x+a)\le 1$ para todo $a\in A$. Además, si $x$ no se puede añadir a $A$, tampoco a ningún $B_2[2]$ que contenga a $A$. *Prueba:* las sumas nuevas son $2x$ y $x+a$ ($a\in A$), todas distintas entre sí, y cada una gana exactamente una representación; las demás sumas no cambian. La segunda frase vale porque $r$ no decrece al ampliar el conjunto. $\square$

**Lema 4 ($L(19)\ge 77$; (a) dado el resultado 2).** Sea $0=a_0<\dots<a_{18}=L$ un $B_2[2]$ de 19 puntos. Por el lema 1 y el resultado 1, $a_{17}\ge 75$, luego $L\ge 76$. Si $L=76$, entonces $a_{17}=75$ y $S=\{a_0,\dots,a_{17}\}$ es un óptimo de 18 puntos con mínimo 0, es decir, uno de $S_1,S_2,S_3$ o de sus reflejados $75-S_i$, y $S\cup\{76\}$ sería $B_2[2]$. `verify.py` comprueba que ninguno de los seis admite el punto 76 (de hecho el menor $x>75$ que se puede añadir es, respectivamente, 139, 139, 125, 135, 147 y 134). $\square$

## 5. Método y comprobaciones

Para $k$ y $L$ fijos se buscan todos los $B_2[2]$ $\{0=a_0<\dots<a_{k-1}=L\}$. Como $L(18)\ge 67$, el resultado 1 equivale a: no hay solución para $L=67,\dots,74$ y sí para $L=75$. Podas, todas justificadas por los lemas: (P1) lema 1 con la tabla $L(m)$, $m\le 17$, aplicado a todos los bloques que contienen el punto que se va a colocar; (P2) lema 2: solo se recorren conjuntos con $a_1\le L-a_{k-2}$; (P3) lema 3: una posición muerta no revive, y si quedan menos posiciones vivas que puntos por colocar se abandona la rama.

- **Programa A** (`solveA.c`, C, máscaras de 128/256 bits): coloca $a_1,a_2,\dots$ en orden creciente y mantiene de forma incremental la máscara de posiciones prohibidas.
- **Programa B** (`solveB.c`, C, escrito aparte): coloca $a_{k-2},a_{k-3},\dots$ en orden decreciente, con listas explícitas de posiciones vivas por nivel y pertenencia en un vector de enteros.
- **Programa C** (`verify.py`, Python, solo biblioteca estándar): comprueba conjuntos directamente con la definición y calcula $L(k)$ para $k\le 10$ por fuerza bruta sin ninguna poda (todos los subconjuntos de $\{0,\dots,L\}$ que contienen $0$ y $L$).

Comprobaciones realizadas:

1. **A, cadena desde cero.** Partiendo solo de $L(1),L(2),L(3)=0,1,2$, A recalcula $L(4),\dots,L(17)$ (cada $k$ usa en la poda únicamente valores que A ha obtenido antes) y el número de óptimos canónicos. Coincide en todo con zp4hsg ($k\le16$: recuentos $1,2,3,7,7,17,14,10,3,1,9,2,1$ para $k=4..16$) y con `rolottr` ($L(17)=66$ y los mismos 2 conjuntos). Registro: `datos/solverA_cadena_k4_a_k17.log`.
2. **A, $k=18$.** $L=67,\dots,74$: 0 soluciones; nodos recorridos (suma de las dos mitades en que se partió cada búsqueda): $0{,}90$, $2{,}14$, $4{,}17$, $6{,}43$, $10{,}36$, $14{,}46$, $21{,}92$ y $29{,}45$ miles de millones, en total $8{,}98\cdot10^{10}$. $L=75$: $4{,}38\cdot10^{10}$ nodos y exactamente 3 soluciones con $a_1\le L-a_{16}$, que son $S_1,S_2,S_3$ (no son reflejadas unas de otras). Registro: `datos/solverA_k18.log`.
3. **B contra A.** B reproduce $L(4..15)$ y los recuentos de óptimos canónicos de A. Para $k=18$, B recorrió completos $L=67,\dots,74$ (dos mitades cada uno): 0 soluciones en todos, con $0{,}75$, $1{,}78$, $3{,}48$, $5{,}43$, $8{,}97$, $12{,}75$, $19{,}76$ y $26{,}84$ miles de millones de nodos (total $7{,}98\cdot10^{10}$; los recuentos difieren de los de A porque el orden y la poda P3 no son idénticos). Así, la inexistencia para amplitud $\le 74$ está confirmada por los dos programas. En $L=75$ B **no** se había completado al cerrar este texto: que los óptimos sean exactamente tres (y por tanto el lema 4) descansa solo en A. B no se ejecutó para $k=16,17$. Registro: `datos/solverB_k18.log`.
4. **C.** Fuerza bruta sin poda para $k\le10$: mismos $L(k)$ y mismos recuentos de óptimos canónicos ($1,1,1,1,2,3,7,7,17,14$). C comprueba además con la definición los tres conjuntos $S_i$, el testigo de 19 puntos, la no extensión del lema 4 y controles negativos (p. ej. $\{0,1,2,3,4\}$, donde $4=0+4=1+3=2+2$, debe rechazarse). Salida: `datos/verify_salida.txt`, termina en `ALL CHECKS PASS`.
5. **Partición de la búsqueda.** Las búsquedas de $k=18$ se partieron en dos mitades (contador de nodos de un nivel fijo, módulo 2). Probé el mecanismo en casos conocidos: A con $(k,L)=(16,57)$ en dos mitades da en total el óptimo único y su reflejado (ahí $a_1=L-a_{14}$), y B con $(14,43)$ en tres partes da las mismas 11 soluciones que A sin partir.
6. **Convención.** Con pares no ordenados y $a=a'$ admitido, los programas reproducen la tabla pública $0,1,2,3,5,7,\dots$; la columna $g=4$ de Martin–O'Bryant ($6,8,11,14,18,22,27,31,37,44$ para $k=5..14$) es $L(k)+1$.

Intento de refutación: revisé a mano cada desplazamiento de bits de A (ninguno alcanza 128), los extremos de los intervalos de candidatos y que la partición no descarta hojas; las tres versiones sucesivas de B (dos estructuras de datos distintas) dieron los mismos recuentos de nodos entre sí. Lo que **no** hay: una demostración formal ni un certificado comprobable por terceros de la inexistencia para $L\le74$; esa parte descansa en los programas.

## 6. Qué queda abierto

- La pregunta de Erdős #158 (conjuntos infinitos) sigue abierta; este cálculo no dice nada sobre el $\liminf$.
- $L(19)$ exacto: solo $77\le L(19)\le 88$. Con A, $k=19$ costaría del orden de $10^{12}$ nodos.
- Los incrementos $L(k)-L(k-1)$ son $7,7,7,9,9$ para $k=14..18$; no conjeturo nada a partir de ellos.

## 7. Reproducir

Hace falta un compilador de C y Python 3 (biblioteca estándar). En `codigo/`:

```
cc -O3 -march=native -o solveA solveA.c
cc -O3 -march=native -o solveB solveB.c
python3 verify.py ../datos/optimos_k18_L75.txt ../datos/testigo_k19_L88.txt   # segundos
python3 chain.py ./solveA 17        # L(4..17) desde cero; unos 15-20 min en un núcleo
T="0 1 2 3 5 7 10 13 17 21 26 30 36 43 50 57 66"
echo $T | ./solveA 18 74            # 0 soluciones; ~3e10 nodos, unos 20-35 min
echo $T | ./solveA 18 75            # imprime las 3 soluciones SOL ...
echo $T | ./solveB 18 74 2 0        # B, mitad 0 de 2 (la otra: 2 1)
```

Uso: `solveX k L [M r]`, con $L(1),\dots,L(k-1)$ por la entrada estándar; `M r` recorre solo la parte $r$ de $M$. Cada ejecución termina con una línea `DONE k=.. L=.. nodes=.. sols=..`. `run18.sh` y `runB.sh` son los guiones usados para $L=67..75$. Tiempos medidos en un Mac compartido con otras tareas (los procesos recibían cerca de media CPU): A, unas 2,7 h de reloj sumando las dos mitades de $L=67..75$.
