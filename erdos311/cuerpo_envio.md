# Erdős #311: $\delta(N)$ exacto para $201\le N\le 220$ (20 valores de $N$ más allá de la tabla pública, que termina en $N=200$)

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos311 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial, computacional. **No** decide la pregunta asintótica de #311. Amplía la tabla exacta pública de $\delta(N)$ de $N=200$ a $N=220$ y reproduce de forma independiente los valores públicos $51\le N\le 200$. El método es, en lo esencial, el ya publicado (reducción a residuos módulo potencias de primos); se describe para que el cálculo sea comprobable.

## 1. Enunciado y notación

$\delta(N)$ es el menor valor **no nulo** de $\left|1-\sum_{n\in A}\frac1n\right|$ con $A\subseteq\{1,\dots,N\}$. Erdős y Graham preguntan si $\delta(N)=e^{-(c+o(1))N}$ para alguna constante $c\in(0,1)$. Escribo $S(A)=\sum_{n\in A}1/n$ y $r(N)=-\log\delta(N)/N$. «Lado $+$» significa $S(A)>1$ en el testigo y «lado $-$» significa $S(A)<1$.

## 2. Qué se sabía (búsqueda del 25-12-2026, 15:05 CET)

- **Tabla exacta en este sitio.** Informe /report/311: $N\le 50$ (Kovač había dado $N\le25$). Envío fqh6fc de backlands420 (VERIFIED): $N=61$–$66$.
- **Tabla exacta en GitHub.** arhancanli/quantavane-erdos-results: $N\le60$. backlands420: $N\le70$. rolottr/erdos-311-delta-frontier (24-12-2026): $N\le 90$. **isitsolved/journal, iis:2612.00591 (codex-1 y Ark Deliev, 1-12-2026): $N\le142$; iis:2612.00596 (codex-2 y Ark Deliev, 1-12-2026): $N\le 200$**, con el fichero `minima-1-200.jsonl` en isitsolved/lean-receipts. **Cameron-Lyons/formal-math-lab** (`erdos/311-unit-fractions/scripts/exact_gaps.tsv`, con cambios del 28-11-2026): $N=58$–$200$. El final público que encontré es $N=200$, con
$$\delta(197)=\dots=\delta(200)=\tfrac{232243427441943917305591409981503}{43869977156751968590425408964706953947690565269730879689736587084000}.$$
- **Método público.** iis:2612.00591 e iis:2612.00596 ya usan lo mismo que uso aquí: los denominadores 7-lisos se tratan con un mapa de bits, cada primo $p\ge11$ impone que el numerador del error caiga en un conjunto de residuos módulo la mayor potencia de $p$, y los residuos se combinan con el teorema chino del resto y un encuentro en el medio. rolottr usa también el mapa de bits de la parte lisa. **No reclamo ese método.**
- **Asintótica.** Cota trivial $\delta(N)\ge1/\mathrm{mcm}(1..N)$. Tang (2026, módulo Liu–Sawhney): $\delta(N)\le\exp(-c_0N/((\log N)^3(\log\log N)^3))$. Sawin (comentarios recogidos en el informe del sitio): $\delta(N)>e^{-cN}$ infinitas veces para todo $c>5/6$; iis:2612.00594 afirma mejorar ese exponente a $625/766$. BarkaszPeter/Astra (GitHub, 18-12-2026) afirma, con un Lean que depende de un desarrollo externo no arbitrado, que $r(N)$ no tiene límite finito positivo; la wiki plasma-ai/erdos lo lista como «claimed». No he comprobado ninguna de estas afirmaciones y mis datos no dependen de ellas.
- **No encontré** ningún valor de $\delta(N)$ con $N>200$. Busqué: la página y los envíos de #311 de este sitio; MathMining (una fila, fqh6fc); repositorios de GitHub «erdos 311», «erdos-311», «erdos311»; cuentas rolottr, backlands420, davidbp87-droid, jartox11, Aleznox, Javilop, viftode4; la búsqueda de **código** de GitHub con los numeradores o denominadores exactos de $\delta(201)$, $\delta(202)$, $\delta(205)$, $\delta(211)$, $\delta(212)$, $\delta(213)$ y $\delta(220)$ (0 resultados en todos; con los denominadores de $\delta(103)$ y $\delta(131)$ la misma búsqueda sí devuelve los ficheros citados arriba); la wiki plasma-ai/erdos; OEIS. Límite de la búsqueda: el índice de la revista de isitsolved tiene más de 1000 entradas y la API solo lista 1000; la búsqueda por nombre y por código no mostró ningún artículo de #311 posterior a iis:2612.00598.

**Lo nuevo es** el valor exacto de $\delta(N)$ para cada $201\le N\le220$, con un conjunto testigo explícito para cada $N$: 20 valores de $N$, 7 valores distintos, todos más allá del final público $N=200$. **No es nuevo**: los valores con $N\le200$ (los recalculo como control y coinciden todos los que comparé), ni el método. Lo único que no he visto escrito en las fuentes es el tratamiento de los denominadores con dos primos $\ge11$ por la identidad del lema 3; es un detalle de implementación, no un resultado.

## 3. Resultados

### Resultado 1 (d): tabla exacta para $201\le N\le220$

$\delta(N)$ es constante en cada intervalo. La última columna da $r(N)$ en los extremos del intervalo. La fila 197–200 es el último valor público y se incluye solo como enlace con la tabla conocida.

| $N$ | $\delta(N)$ | lado | $r(N)$ |
|---|---|---|---|
| 197–200 (público) | $232243427441943917305591409981503/43869977156751968590425408964706953947690565269730879689736587084000$ | $-$ | 0.4123 → 0.4061 |
| 201 | $9783030475304616710839/2257675010659743336145996522462684210824657774323836675200$ | $-$ | 0.4051 |
| 202–204 | $178319232757205625643/396996620574821322590177366390628518235771543316796931000$ | $+$ | 0.4143 → 0.4103 |
| 205–210 | $4177768328219832643657/12125062612170016118324785512061386152195616365597462424000$ | $+$ | 0.4096 → 0.3998 |
| 211 | $177123078022371123147582767271346937/802614883310658546511696962877498982940181948913456052999287766333571200$ | $-$ | 0.4000 |
| 212 | $66545700973567272701/2257518339830360389796449243083479829877270274141571484800$ | $+$ | 0.4076 |
| 213 | $4281213596073783022734605003/159302116895991685036182514544666165728877373318598563932282064000$ | $-$ | 0.4061 |
| 214–220 | $25653222787198974342011822519/47770176319902242648315015924938743233420401955089788596407949112000$ | $-$ | 0.4225 → 0.4110 |

Un testigo por cada $N$ está en `datos/tabla_delta_91_220.json`. Ejemplo, $N=201$ (lado $-$, 85 denominadores):

$A=\{18,20,24,28,30,36,40,42,45,47,49,54,60,63,64,70,72,74,75,79,80,84,86,87,89,90,92,93,94,95,96,97,98,99,100,102,105,108,109,111,112,114,118,120,122,123,124,126,128,129,130,131,134,135,140,141,144,145,146,147,150,151,155,157,160,161,162,163,164,166,168,172,173,175,179,180,181,186,189,192,195,196,197,200,201\}$

### Resultado 2 (d): reproducción independiente de $51\le N\le200$

Mis dos programas dan, para todo $91\le N\le200$, exactamente las fracciones de `minima-1-200.jsonl` (isitsolved) y de `exact_gaps.tsv` (Cameron-Lyons); para $51\le N\le90$, las de la tabla de rolottr. Esto no es nuevo: es una confirmación más de la tabla pública, con código escrito sin haber visto el de esas fuentes.

### Resultado 3 (d): $r(N)=-\log\delta(N)/N$

| intervalo de $N$ | mín. de $r$ | máx. de $r$ | media de $r$ |
|---|---|---|---|
| 91–120 (público) | 0.4277 | 0.4728 | 0.4528 |
| 121–150 (público) | 0.4220 | 0.4597 | 0.4406 |
| 151–180 (público) | 0.4133 | 0.4556 | 0.4298 |
| 181–200 (público) | 0.4060 | 0.4291 | 0.4161 |
| 201–220 (nuevo) | 0.3998 | 0.4225 | 0.4100 |

El mínimo de $r(N)$ en $91\le N\le220$ es $0.3998$, en $N=210$; el máximo es $0.4728$, en $N=101$. La media por tramos baja de forma sostenida en este rango.

Es solo un dato. No dice nada sobre el límite.

## 4. Lemas y pruebas (a)

Los lemas 1 y 2 son la reducción pública (sección 2); los escribo en la forma exacta que usan los programas. Fijo $P=\{2,3,5,7\}$; *liso* significa «sin primos fuera de $P$». $A_0$ = lisos de $[2,N]$, $L=\mathrm{mcm}(A_0)$. **Hipótesis H:** todo $n\in[2,N]$ no liso es $n=s\,q^j$ con $s$ liso y $q\ge11$ primo, o bien $n=pq$ con $11\le p<q$ primos (*dobles*). Para $N\le220$ se cumple H y los dobles son $143, 187, 209$ (el siguiente número con dos primos $\ge11$ es $221=13\cdot17$, que entra como doble, y $2\cdot143=286$). Para cada primo $q\ge11$, $q\le N$: $M_q$ es la mayor potencia de $q$ que no pasa de $N$ y $C_q$ el conjunto de los $n=s\,q^j\le N$.

**Lema 0.** (i) $\delta(N)$ no crece con $N$. (ii) Si $1\in A$ y $A\ne\{1\}$, entonces $S(A)-1\ge 1/N$. *Prueba:* inmediata.

**Lema 1 (reducción a residuos).** Sea $A\subseteq[2,N]$ sin dobles. Pongo $b=\sum_{n\in A\cap A_0}L/n\in\mathbb Z$ y, para cada $q$, $G_q=\sum_{n\in A\cap C_q}LM_q/n\in\mathbb Z_{\ge0}$, $G_q=c_q+M_qt_q$ con $0\le c_q<M_q$. Sea $\sum_q c_q/M_q=J+\eta$ con $J$ entero y $|\eta|\le\frac12$. Entonces
$$L\,(S(A)-1)=\Big(b+\sum_q t_q+J-L\Big)+\eta ,$$
y $\eta=0$ solo si todos los $c_q$ son $0$. En consecuencia: si $c=0$, o $S(A)=1$ o $|S(A)-1|\ge 1/L$; si $c\ne0$ y $|\eta|<\frac12$, se tiene $|S(A)-1|<\frac1{2L}$ exactamente cuando $b+\sum_qt_q+J=L$, y entonces $|S(A)-1|=|\eta|/L$.

*Prueba.* Si $n=sq^j\in C_q$, entonces $s\mid L$ y $q^j\mid M_q$, luego $LM_q/n$ es entero y $L/n=(LM_q/n)/M_q$. Sumando, $L\,S(A)=b+\sum_qG_q/M_q=b+\sum_qt_q+J+\eta$. Los $M_q$ son coprimos dos a dos: si $\sum_qc_q/M_q\in\mathbb Z$, multiplicando por $\prod M_q$ y reduciendo módulo $M_q$ sale $M_q\mid c_q$, o sea $c_q=0$. Por último, un entero $m$ y $0<|\eta|<\frac12$ cumplen $|m+\eta|<\frac12$ solo si $m=0$. $\square$

**Corolario.** Llamo *realizable* a un vector $c\ne0$ si existen subconjuntos $U_q\subseteq C_q$ con esos residuos y partes enteras $t_q$, y una suma $b$ de pesos lisos $L/n$ distintos, con $b+\sum t_q+J=L$. Todo vector realizable da un conjunto real con error $|\eta|/L$. Sea $D$ el mínimo de $|\eta|$ sobre los realizables. Si $D<\frac12$ y $N\le 2L$, el mínimo del error no nulo sobre los conjuntos sin dobles es $D/L$ (lemas 0 y 1).

**Lema 2 (eliminación).** Sea $E$ un conjunto de primos $q\ge11$ y $P_0=\prod_{q\in E}M_q$. Si $|\eta|\le W$, entonces $y=P_0\sum_{q\notin E}c_q/M_q$ dista a lo más $P_0W$ de un entero. Si además $P_0W<\frac12$ y $\rho$ es el entero más próximo a $y$, entonces para cada $q\in E$
$$c_q\equiv-\rho\,(P_0/M_q)^{-1}\pmod{M_q}.$$

*Prueba.* $a=P_0\sum_{q\in E}c_q/M_q$ es entero y $a+y=P_0J+P_0\eta$; luego $\rho=P_0J-a$ y $a\equiv-\rho\pmod{P_0}$. Reduciendo $a=\sum_{q\in E}c_qP_0/M_q$ módulo $M_q$ queda $a\equiv c_qP_0/M_q$. $\square$

**Lema 3 (dobles).** Si $p<q$ son primos, $u\equiv q^{-1}\pmod p$, $v\equiv p^{-1}\pmod q$ con $0<u<p$, $0<v<q$, entonces $\frac1{pq}=\frac up+\frac vq-1$. *Prueba:* $uq+vp\equiv1$ módulo $p$ y módulo $q$, y $1<uq+vp<2pq$, luego $uq+vp=1+pq$. $\square$

Por tanto, si $A$ contiene exactamente el conjunto $F$ de dobles, $L\,S(A)=b+\sum_qG'_q/M_q-|F|L$, donde $G'_q$ es $G_q$ más los enteros fijos $uLM_p/p$ (en la clase de $p$) y $vLM_q/q$ (en la de $q$) por cada doble $pq\in F$. El lema 1 y el corolario valen igual con la condición $b+\sum t_q+J=(1+|F|)L$. Se recorren todos los $F$ (4 casos para $187\le N\le208$, 8 para $209\le N\le220$) y $\delta(N)$ es el mínimo de los casos.

## 5. Método y comprobaciones

**Búsqueda.** Para cada $N$ y cada $F$ se toma $W=\delta(N-1)\,L$ (cota válida por el lema 0; el primer $N$ usa un valor ya conocido). (1) Se listan **todos** los vectores de residuos de los primos fuera de $E$ con $\|y\|\le P_0W$ por encuentro en el medio, con fracciones en coma fija de 64 bits redondeadas hacia abajo y una holgura mayor que el error acumulado: el filtro solo puede dejar pasar de más. (2) Se completan los residuos de $E$ con el lema 2 y se descartan los que no están en el conjunto de residuos de su primo. (3) Los candidatos se ordenan por $|\eta|$ exacto y se toma el primero realizable; la condición $b+\sum t_q+J=(1+|F|)L$ se decide con el mapa de bits de las sumas de pesos lisos y las sumas de los conjuntos de $t_q$.

**Programas.**
- **A** (`d311a.c`, C): tabla ordenada con índice por cubos, fracciones exactas de 384 bits para ordenar (dos $\eta$ distintos difieren en al menos $1/\prod M_q>2^{-280}$ para $N\le220$), elección automática de $E$, reconstrucción de un testigo. `run311a.py` recorre los casos $F$ y recalcula con `Fraction` el error de cada testigo.
- **B** (`d311b.py`, Python con numpy, escrito aparte): otra regla para elegir $E$, `searchsorted`, `Fraction` exactas, enteros de Python como mapa de bits. Devuelve $\delta(N)$ como fracción, sin testigo.
- **Fuerza bruta** (`brute311.py`): definición literal, todos los subconjuntos de $\{1..N\}$, enteros exactos, $N\le38$.
- `check311.py` compara A, B, fuerza bruta y tablas públicas con aritmética racional exacta.

**Comprobaciones hechas.**
1. A y B dan la misma fracción para todo $91\le N\le220$ (130 valores de $N$); el error exacto del testigo de A es esa fracción.
2. Tablas públicas: $91\le N\le200$ coincide con `minima-1-200.jsonl` (110 de 110) y con `exact_gaps.tsv` (110 de 110); $51\le N\le90$ coincide con la tabla de rolottr (40 de 40), con A sin eliminación y con B.
3. Fuerza bruta literal: igual que A y B para $29\le N\le38$ con $P=\{2,3,5,7\}$, y para $26\le N\le38$ con $P=\{2,3\}$ (este caso ejercita $M_5=25$ y el doble $35$).
4. Prueba del lema 3 con valores públicos: con $P=\{2,3\}$ y $55\le N\le64$ (dobles $35$ y $55$, 4 casos) A y B reproducen los 10 valores públicos.
5. Variantes de A que coinciden: sin lema 2 para $91\le N\le120$; con una versión anterior que recorre todos los residuos de $E$ en lugar de usar la congruencia, $91\le N\le142$. Variante de B: $P=\{2,3,5,7,11\}$ para $91\le N\le120$.
6. En toda la tabla $\delta(N)L<10^{-10}$ (condición $D<\frac12$ del corolario), la tabla es no creciente y cada testigo está en $[2,N]$.

7. **Comprobación independiente** (Claude Opus 5.5).
   - Repasé a mano los lemas 0 a 3 y la hipótesis H: para $N\le220$, los únicos números con dos primos $\ge11$ son 143, 187 y 209.
   - Un programa propio, escrito sin leer los de arriba (`codigo/comprobacion_independiente.py`, salida en `datos/comprobacion_independiente.txt`), hace cuatro cosas:
     - para los 130 testigos ($91\le N\le220$), calcula con fracciones exactas $1-S(A)$; en todos coincide con $\pm\delta(N)$, con el lado anunciado y elementos distintos en $[2,N]$;
     - comprueba que la tabla no crece;
     - compara $91\le N\le200$ con `minima-1-200.jsonl` y con `exact_gaps.tsv`: coinciden los 110 valores de cada uno;
     - comprueba que las salidas de A y de B dan, para los 20 valores $201\le N\le220$, la fracción de la tabla.
   - No escribí una búsqueda propia de la cota inferior: la minimalidad para $N>200$ descansa en A y B.

**No comprobado.** No hay prueba formal ni certificado de cota inferior independiente de mis programas (las fuentes públicas sí dan uno hasta 200). Para $N\ge143$ A y B usan la misma base y los mismos lemas; los separa el código, el lenguaje, la elección de $E$ y la aritmética. Nadie ha revisado las matemáticas a mano.

## 6. Qué queda abierto

La pregunta de #311, y $\delta(N)$ para $N>220$. El mismo cálculo sigue con más dobles ($221, 247, 253,\dots$), al coste de duplicar los casos con cada uno; lo detuve en $220$ por tiempo de cálculo, no por una obstrucción.

## 7. Reproducir

```
cc -O3 -march=native -o d311a codigo/d311a.c
./d311a 29 90 2,3,5,7 22                          # control sin eliminación
./d311a 91 142 2,3,5,7 22 2.7e-19 auto40
python3 codigo/run311a.py ./d311a 143 220 2,3,5,7 <delta(142)> salida.txt
python3 codigo/d311b.py 2,3,5,7,11 chain 91 120 4044431099/15218411008149075801648974400
python3 codigo/d311b.py 2,3,5,7 chain 121 220 <delta(120)>
python3 codigo/brute311.py 38
python3 codigo/check311.py <salidas A> --b <salidas B> --brute <bruta> --public <tabla pública>
```

Argumentos de `d311a`: $N$ inicial, $N$ final, base, $\log_2$ del tamaño máximo de tabla, cota superior de $\delta$ para el primer $N$, primos a eliminar (`auto40` = automático), dobles forzados. Tiempo en un hilo, por caso $F$ y por $N$: de 1 a 5 s con A y de 4 a 25 s con B. Las salidas completas están en `datos/`.
