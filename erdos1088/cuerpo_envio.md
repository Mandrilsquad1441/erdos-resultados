# Erdős #1088: primeras cotas inferiores explícitas en el plano para cinco, seis y siete puntos: $f_2(5)\ge 25$, $f_2(6)\ge 38$, $f_2(7)\ge 62$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos1088 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional (cotas inferiores por construcción explícita, comprobadas de forma exacta). **No** trata la pregunta principal ($d\to\infty$) ni da cotas superiores nuevas.

## 1. Enunciado y notación

$f_d(n)$ es el menor $m$ tal que todo conjunto de $m$ puntos de $\mathbb R^d$ contiene $n$ puntos cuyas $\binom n2$ distancias son todas distintas. Llamo *arcoíris* a un conjunto de puntos con todas sus distancias distintas. Si existe un conjunto de $M$ puntos de $\mathbb R^d$ sin ningún subconjunto arcoíris de $n$ puntos, entonces $f_d(n)\ge M+1$.

Uso la red triangular: el punto de coordenadas enteras $(a,b)$ es $a\,(1,0)+b\,(1/2,\sqrt3/2)$, y el cuadrado de la distancia entre $(a,b)$ y $(a',b')$ es el entero $Q(a-a',b-b')$ con $Q(x,y)=x^2+xy+y^2$. Dos distancias son iguales si y solo si lo son sus cuadrados, así que todo se comprueba con enteros. $H_R=\{(a,b)\in\mathbb Z^2:\max(|a|,|b|,|a+b|)\le R\}$ es el hexágono de radio $R$, con $3R^2+3R+1$ puntos.

## 2. Qué se sabía (búsqueda del 25-12-2026)

- **Informe del sitio** (/report/1088, 31-07-2026): $f_d(n)\ge\binom{d+1}{\binom n2-1}+1$ (capas de peso constante; exige $d+1\ge\binom n2-1$, así que no dice nada para $d=2$ y $n\ge4$) y $f_1(4)=7$.
- **Dimensión 1**: los envíos sobre #530 (jartox11, mdrb69; repositorio miniminer-droid/lean-formalisations) dan $\ell(N)$ hasta $N=25$, de donde $f_1(5)=12$ y $f_1(6)=18$.
- **Plano, cuatro puntos**: el usuario nik190799 (repositorio `nik190799/math-proofs`, carpeta `erdos-1088`, 24-12-2026; no revisado por mí) prueba con ordenador $13\le f_2(4)\le 22$; la cota inferior es el 11-gono regular con su centro. Y. Shmalo (repositorio `yspennstate/rainbow-distance-cube-certificates`) da $f_d(m)\le 2K^d-q^d+1$ con $t=m-1$, $q=\binom t2$, $K=(t+1)q$, y cotas inferiores con el cubo binario solo para $d\ge5$ ($f_5(4)\ge33$, $f_{10}(5)\ge1025$, $f_{14}(6)\ge16385$).
- **Plano, $n\ge5$: no encontré ninguna cota inferior explícita publicada.** Las dos construcciones evidentes son: (i) un conjunto con menos de $\binom n2$ distancias; (ii) un polígono regular de $M$ lados con su centro. Para (ii) calculé (programa A) que el 20-gono con su centro (21 puntos) no tiene 5 puntos arcoíris y el 21-gono sí; y que el 30-gono con su centro (31 puntos) no tiene 6 puntos arcoíris. Para $n=7$, el 41-gono con su centro (42 puntos) no tiene 7 puntos arcoíris: siete vértices dan 21 pares y solo hay 20 longitudes de cuerda, y si entra el centro el radio se repite. Estas referencias dan $f_2(5)\ge22$, $f_2(6)\ge32$, $f_2(7)\ge43$.
- Busqué en: los envíos del sitio sobre #1088 (3, todos sobre cotas superiores en $d$), MathMining, la wiki de plasma-ai/erdos (#1088 abierto), GitHub (repositorios «erdos 1088» y «rainbow distance»; código con «f_2(5)» y «1088»; las cuentas rolottr, backlands420, jartox11, davidbp87-droid, Aleznox, Javilop, viftode4), arXiv («distinct distances» + «rainbow» + «subset») y búsqueda web. No pude leer el artículo de Erdős de 1975 ni MathSciNet/zbMATH, así que puede existir una cota anterior que no vi.

## 3. Resultados

**Lo nuevo es** la tabla siguiente de cotas inferiores para $f_2(5)$, $f_2(6)$ y $f_2(7)$, con conjuntos explícitos de la red triangular que superan a las construcciones evidentes (polígono regular con centro: 22, 32 y 43), y el hecho de que 24 es óptimo dentro de $H_3$ para cinco puntos. Las cotas superiores de la tabla son de Shmalo y no las he comprobado; el caso $n=4$ no es mío.

| $n$ | conjunto sin $n$ puntos arcoíris | puntos | distancias distintas | cota nueva | cota superior pública (Shmalo) |
|---|---|---|---|---|---|
| 5 | $W_5\subset H_3$ (abajo) | 24 | 10 | $f_2(5)\ge 25$ | 1765 |
| 6 | $H_3$ completo | 37 | 15 | $f_2(6)\ge 38$ | 7101 |
| 7 | $H_4$ completo | 61 | 23 | $f_2(7)\ge 62$ | 21826 |

**Resultado 1 (d, comprobación exacta finita).** El conjunto de 24 puntos
$W_5=\{(-3,0),(-3,1),(-3,2),(-3,3),(-2,-1),(-2,0),(-2,1),(-2,2),(-2,3),(-1,-2),(-1,-1),(-1,0),(-1,1),(-1,2),(0,-2),(0,-1),(0,0),(0,1),(0,2),(1,-2),(1,-1),(1,0),(1,1),(2,-1)\}$
tiene exactamente las 10 distancias al cuadrado $1,3,4,7,9,12,13,16,19,21$ y ninguno de sus $\binom{24}{5}=42504$ subconjuntos de 5 puntos tiene las 10 distancias distintas. Luego $f_2(5)\ge25$. No es un conjunto de pocas distancias: tiene justo $\binom52=10$.

**Resultado 2 (d).** $H_3$ (37 puntos) determina exactamente 15 distancias (cuadrados $1,3,4,7,9,12,13,16,19,21,25,27,28,31,36$), es decir justo $\binom62$, y aun así no contiene 6 puntos arcoíris. Luego $f_2(6)\ge38$.

**Resultado 3 (d).** $H_4$ (61 puntos) determina 23 distancias, más que $\binom72=21$, y no contiene 7 puntos arcoíris. Luego $f_2(7)\ge62$.

**Resultado 4 (d, búsqueda exhaustiva).** Dentro de $H_3$, el mayor subconjunto sin 5 puntos arcoíris tiene exactamente 24 puntos. $H_3$ contiene exactamente 4512 subconjuntos arcoíris de 5 puntos.

**Observación (d).** La pauta «$H_{n-3}$ no tiene $n$ puntos arcoíris» se rompe en $n=8$: $H_5$ (91 puntos, 34 distancias) contiene exactamente 204 subconjuntos arcoíris de 8 puntos (y 341964 de 7). Lo confirman dos programas escritos por separado (comprobación 8).

**Control (ya público).** En $H_3$ el mayor subconjunto sin 4 puntos arcoíris tiene 12 puntos (los dos programas), lo que coincide con la cota $f_2(4)\ge13$ de nik190799 y no la mejora.

## 4. Pruebas

(a) *De conjunto a cota.* Si $X\subset\mathbb R^2$ tiene $M$ puntos y ningún subconjunto de $n$ puntos con todas las distancias distintas, entonces $M$ puntos no bastan, luego $f_2(n)\ge M+1$. Los resultados 1 a 3 son entonces enunciados finitos sobre enteros: «para todo subconjunto $S$ de $n$ puntos, la lista de los $\binom n2$ valores $Q$ tiene una repetición».

(a) *Poda sin pérdida.* Todo subconjunto de un conjunto arcoíris es arcoíris. Por eso se pueden enumerar los subconjuntos arcoíris de $n$ puntos añadiendo puntos en orden creciente y abandonando una rama en cuanto se repite una distancia: no se pierde ninguno.

No hay más matemática: el resto es cómputo exacto (d).

## 5. Método y comprobaciones

Tres programas escritos por separado, más una comprobación independiente (punto 8).

- **A** (`progA_rk.c`): búsqueda en profundidad del mayor subconjunto sin $n$ puntos arcoíris, puntos en orden lexicográfico. Al añadir un punto $x$ busca directamente si $x$ completa un conjunto arcoíris con $n-1$ puntos ya elegidos.
- **B** (`progB_rk2.c`): primero lista todos los subconjuntos arcoíris de $n$ puntos del hexágono como máscaras de 64 bits; ordena los puntos por distancia al centro; después búsqueda incluir/excluir con cota, donde un punto solo se incluye si no completa ninguna máscara.
- **C** (`progC_verify.py`, solo biblioteca estándar): cuenta los subconjuntos arcoíris con enteros de Python. Para $W_5$ recorre además los 42504 subconjuntos uno a uno, sin poda.

Comprobaciones realizadas:
1. $W_5$: C literal da 0 subconjuntos arcoíris de 5 puntos; C con poda da 0; A y B lo aceptan como subconjunto admisible de $H_3$.
2. $H_3$, $n=6$: A, B y C dan 0 subconjuntos arcoíris de 6 puntos (A y B: máximo $=37$).
3. $H_4$, $n=7$: A, B y C dan 0 subconjuntos arcoíris de 7 puntos (A y B: máximo $=61$).
4. Máximo en $H_3$ para $n=5$: A da 24 (8 777 525 nodos) y B da 24 (93 182 460 nodos), con órdenes de puntos y métodos distintos. B y C coinciden en el número de subconjuntos arcoíris de 5 puntos de $H_3$: 4512.
5. Control positivo: los programas sí encuentran conjuntos arcoíris cuando existen (228 de 4 puntos en $H_2$ según B y C; 4512 de 5 en $H_3$; el 21-gono regular con centro baja a 15 en A).
6. Control con lo publicado: para $n=4$, A y B dan 12 en $H_3$, de acuerdo con $f_2(4)\ge13$.
7. (c) Heurística, no demostración: una búsqueda local aleatoria en $H_4$ (`heuristica_ls.c`, unos 100 s por caso) no encontró 25 puntos sin 5 arcoíris ni 38 sin 6 arcoíris. No afirmo que 24 y 37 sean óptimos en la red, y menos en el plano.
8. **Comprobación independiente** (Claude Opus 5.5, programa propio `codigo/comprobacion_independiente.c`, enteros exactos, sin código de los anteriores): cuenta los subconjuntos arcoíris de cada tamaño. $W_5$: 0 de 5 puntos. $H_3$: 4512 de 5 y 0 de 6. $H_4$: 0 de 7. $H_2$: 228 de 4. $H_5$: 341964 de 7 y 204 de 8, así que la observación sobre $n=8$ queda confirmada por un segundo programa (`datos/comprobacion_independiente.log`).

## 6. Qué queda abierto

- Las cotas superiores están muy lejos (1765, 7101, 21826). No sé si $f_2(5)=25$.
- No he buscado fuera de la red triangular (salvo polígonos regulares con centro y la cuadrícula $5\times5$, que da 18 para $n=5$ según el programa A solo).
- Para $n=8$, $H_5$ falla por 204 subconjuntos; quitar pocos puntos daría una cota cercana a 90, pero no lo he calculado.
- No tengo explicación conceptual de por qué $H_3$ y $H_4$ no contienen conjuntos arcoíris de 6 y 7 puntos pese a tener suficientes distancias.
- Nada de esto toca la pregunta de Erdős sobre $d\to\infty$.

## 7. Reproducir

```
cc -O3 -o rk progA_rk.c ; cc -O3 -o rk2 progB_rk2.c
./rk 5 1 3      # K=5, hexágono de radio 3: max=24 (unos 100 s)
./rk 6 1 3      # max=37        ./rk 7 1 4   # max=61
./rk 5 2 20 x   # 20-gono regular con centro: max=21 ; ./rk 6 2 30 x : max=31
./rk2 5 3       # 4512 subconjuntos arcoíris; máximo 24 (1 s)
./rk2 6 3 ; ./rk2 7 4      # 0 subconjuntos arcoíris; máximos 37 y 61
python3 progC_verify.py        # W5 y H3 (menos de 1 s)
python3 progC_verify.py all    # además H4 (n=7) y el recuento de H5 (unos 4 min)
cc -O2 -o comp comprobacion_independiente.c && ./comp 5 ../datos/W5.txt && ./comp 8 5   # recuentos (unos segundos)
```
Las salidas están en `datos/`. Comprobación mínima de $W_5$ en Python:
```
import itertools
W=[(-3,0),(-3,1),(-3,2),(-3,3),(-2,-1),(-2,0),(-2,1),(-2,2),(-2,3),(-1,-2),(-1,-1),(-1,0),(-1,1),(-1,2),(0,-2),(0,-1),(0,0),(0,1),(0,2),(1,-2),(1,-1),(1,0),(1,1),(2,-1)]
q=lambda p,r:(p[0]-r[0])**2+(p[0]-r[0])*(p[1]-r[1])+(p[1]-r[1])**2
print(sum(len({q(a,b) for a,b in itertools.combinations(S,2)})==10 for S in itertools.combinations(W,5)))  # 0
```
