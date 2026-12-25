# Erdős #1085: valores exactos $f_3(8)=18$, $f_3(9)=22$, $f_3(10)=27$ y $f_3(11)=31$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos1085 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial: valores exactos para $n$ pequeño en dimensión $3$, con prueba asistida por ordenador. No dice nada del comportamiento asintótico de $f_3(n)$. Extiende $f_3(n)$ de $n\le7$ (informe de este sitio) a $n\le11$.

## 1. Enunciado y notación

$f_d(n)$ es el máximo número de pares a distancia exactamente $1$ entre $n$ puntos distintos de $\mathbb R^d$ (se permiten distancias menores que $1$). Erdős pregunta por el orden de magnitud de $f_d(n)$. Aquí trato solo $d=3$ y $n\le 12$. El **grafo unidad** de un conjunto de puntos tiene una arista por cada par a distancia $1$. Un grafo $G$ es **realizable** si existen puntos distintos $p_v$ con $|p_u-p_v|=1$ para cada arista $uv$ (los no-vecinos pueden quedar a cualquier distancia). Trabajo en el sistema en que la distancia unidad tiene cuadrado $U=2$: el punto real es $x/\sqrt2$.

## 2. Qué se sabía (búsqueda del 25-12-2026, 15:10–15:56 CET)

- **Informe del sitio** (/report/1085, 29-07-2026): demuestra $f_3(4),\dots,f_3(7)=6,9,12,15$; el extremal de $n=7$ es la bipirámide pentagonal.
- **Fernando Moreno Ruiz** (envíos yknhcq y ek652s, VERIFIED): $f_d(n)=\binom n2-4n+7d$ para $d\ge3$ y $2d\le n\le\lfloor(5d-3)/2\rfloor$, y $f_d(2d+1)=2d^2-4$ para $d\ge4$. En $d=3$ esto solo cubre $n=6$; su repositorio dice que en $d=3$ la fórmula de $2d+1$ falla porque $f_3(7)=15$. Revisé también sus repositorios erdos-1085-unit-distances-finite-band (24-12) y erdos-1085-palomar (actualizado hoy a las 13:20 UTC): no tratan $d=3$, $n\ge8$.
- **Martini** (envío 2bxc3a, UNVERIFIED) y rolottr/erdos-1085-unit-distances: cota asintótica $n^{103/69+\varepsilon}$. Nada para $n$ pequeño. Otros repositorios formalizan en Lean resultados clásicos, sin valores pequeños en $\mathbb R^3$: rbethencourt/erdos-1085-unit-distances-proof, la cota plana $O(n^{4/3})$, y BeaconLight-Research/palomar-erdos-1085, las cotas inferiores clásicas.
- **Wolfram Demonstrations**, «Maximal Unit Lengths in 3D»: lista las **mejores configuraciones conocidas**, sin prueba de optimalidad: $8{:}18$, $9{:}22$, $10{:}27$, $11{:}31$, $12{:}35$, … Este trabajo demuestra que las de $n\le11$ son óptimas.
- **No encontré** ninguna cota superior ni valor exacto de $f_3(n)$ para $n\ge8$. Busqué en los envíos de este sitio (página de #1085 de nuevo a las 15:53: siguen los mismos 3), en MathMining, en la wiki de plasma-ai/erdos, en GitHub (repositorios «erdos 1085» a las 15:54; código con «f_3(8)», «f_3(9)», «f_3(10)», «f_3(11)» junto a «unit»: sin resultados), en arXiv (Swanepoel 0707.0213, Zahl 1706.05118 y búsquedas de tablas pequeñas en 3D), en la web (15:56) y en OEIS (15:55: la sucesión $1,3,6,9,12,15,18,22,27,31$ no está; A186705 es el caso plano).

## 3. Resultados

**Teorema.** $f_3(8)=18$, $f_3(9)=22$, $f_3(10)=27$ y $f_3(11)=31$. Además, $35\le f_3(12)\le 37$.

- Las cotas inferiores son (a): coordenadas enteras explícitas (sección 4.3), que se pueden comprobar a mano.
- Las cotas superiores son (d): los lemas 1–6 son elementales (a), y la parte finita la hacen programas: enumeración de grafos con nauty y exclusión de una lista explícita de 70 grafos ($6+3+61$). Cada exclusión la confirman **dos programas escritos por separado**.
- $f_3(12)\le37$ sale del lema 1 a partir de $f_3(11)=31$; $f_3(12)\ge35$, de la construcción.

## 4. Pruebas

### 4.1 Lemas

**Lema 1 (herencia y promedio).** Si $P$ tiene $n$ puntos y $e$ pares unidad, entonces cada subconjunto de $k$ puntos tiene a lo sumo $f_3(k)$ pares unidad, y $(n-2)\,e\le n\,f_3(n-1)$. *Prueba:* cada par está en $n-2$ de los $n$ subconjuntos de $n-1$ puntos. Además, si $v$ tiene grado $\deg v$, se tiene $e-\deg v\le f_3(n-1)$.

**Lema 2 (tres esferas).** Tres puntos distintos $a,b,c$ tienen a lo sumo dos puntos comunes a distancia $1$, y ninguno si están alineados. Por tanto el grafo unidad no contiene $K_{3,3}$. *Prueba:* esos puntos están en los planos mediadores de $ab$ y $ac$. Si $a,b,c$ no están alineados, los planos se cortan en una recta perpendicular al plano $abc$ que pasa por el circuncentro, y la recta corta la esfera unidad de centro $a$ en $\le2$ puntos. Si están alineados, los planos son paralelos y distintos.

**Lema 3 (reflexión).** Si $p\ne q$ están ambos a distancia $1$ de $a,b,c$ (no alineados), entonces $q$ es la reflexión de $p$ en el plano $abc$: $q=p-2\frac{(p-a)\cdot\nu}{\nu\cdot\nu}\nu$ con $\nu=(b-a)\times(c-a)$. *Prueba:* los dos puntos del lema 2 son simétricos respecto del plano $abc$.

**Lema 4 (trilateración).** Si $a,b,c$ no están alineados, los puntos a distancia $1$ de los tres son $a+x\pm\sqrt{h^2/\nu\cdot\nu}\;\nu$, donde
$$x=\frac{|b-a|^2\,((c-a)\times\nu)+|c-a|^2\,(\nu\times(b-a))}{2\,\nu\cdot\nu}$$
y $h^2=U-|x|^2$. Si $h^2<0$ no hay ninguno. Si $abc$ es un triángulo unidad, en el sistema $U=2$ los dos puntos son el baricentro $\pm\frac23\nu$, que son racionales.

**Lema 5 (circunferencia).** Si $0<|a-b|^2<4U$, los puntos a distancia $1$ de $a$ y $b$ forman la circunferencia de centro $m=\frac{a+b}2$ y radio $r$, con $r^2=U-|a-b|^2/4$, en el plano perpendicular a $d=b-a$. Tomo $u_0=d\times e$ y $v_0=d\times u_0$, con $e$ un vector de la base canónica no paralelo a $d$. Las cartas
$$s\mapsto m\pm r\Big(\tfrac{1-s^2}{1+s^2}\tfrac{u_0}{|u_0|}+\tfrac{2s}{1+s^2}\tfrac{v_0}{|v_0|}\Big),\qquad s\in[-1,1],$$
cubren la circunferencia entera (cada signo cubre media vuelta).

**Lema 6 (octaedro).** Si $x,y$ tienen 4 vecinos comunes $c_1,\dots,c_4$ con aristas $c_1c_2,c_2c_3,c_3c_4,c_4c_1$, los seis puntos forman un octaedro regular de arista 1. *Prueba:* los $c_i$ están en la circunferencia del lema 5. Una cuerda de longitud 1 abarca un ángulo fijo $\theta$, y el ciclo cierra con cuatro pasos $\pm\theta$ entre puntos distintos. Eso solo es posible con los cuatro del mismo signo y $\theta=\pi/2$: un cuadrado de radio $1/\sqrt2$, luego $|x-y|=\sqrt2$.

**Normalización.** Un $K_4$ del grafo unidad es un tetraedro regular. Por una isometría lo fijo en $(1,0,0),(0,1,0),(0,0,1),(1,1,1)$; un octaedro, en $\pm e_i$ (sistema $U=2$).

### 4.2 Cotas superiores

**Filtro.** Un grafo con $n$ vértices **sobrevive** si cada subconjunto de $k<n$ vértices induce a lo sumo $f_3(k)$ aristas ($k\ge4$) y no hay tres vértices con tres vecinos comunes. Por los lemas 1–2, el grafo unidad de un conjunto extremal, y cualquier subgrafo suyo con el mismo número de vértices, sobreviven.

**Exclusión.** Un superviviente $G$ queda **excluido** si se demuestra que no es realizable. Sea $G$ con un $K_4$ (o un octaedro, lema 6) fijado como arriba:

1. *Etapa exacta (aritmética racional).* Coloco por los lemas 3–4 los vértices que tengan tres vecinos colocados no alineados, con ramificación en el signo $\pm$ y solo cuando las soluciones son racionales. Una rama muere si dos puntos coinciden, si una arista colocada no mide $1$, o si $h^2<0$.
2. *Etapa de intervalos.* Si la etapa exacta se atasca, tomo un vértice $w$ con dos vecinos colocados, $a$ y $b$, y lo pongo en la circunferencia del lema 5 con parámetro $s$. Cada estado atascado se trata por separado. Subdivido $[-1,1]$ en cada carta. En cada caja propago con aritmética de intervalos de redondeo hacia fuera, ramificando en los signos del lema 4 o usando el lema 3, que da una sola rama porque la rama $q=p$ queda excluida por ser los puntos distintos. Una caja queda **certificada** si toda rama acaba en $h^2<0$ seguro o en una arista cuyo intervalo de $|p_u-p_v|^2-U$ no contiene $0$. $G$ queda excluido si todas las cajas de las dos cartas quedan certificadas.

Esto es correcto porque toda realización con $w$ en una caja coincide, para alguna elección de signos, con una rama, y en esa rama todas las aristas miden exactamente $1$.

**$n=8$.** Lema 1: $f_3(8)\le\lfloor 8\cdot15/6\rfloor=20$. Los 221 grafos de 8 vértices y 20 aristas no sobreviven. De los 402 de 19 aristas sobreviven 6: GEhf~{, GEnbv{, GQyuv{, GQyuz{, GUZuv[, GUxvuw (formato graph6). Los 6 quedan excluidos de forma exacta. Los dos últimos se excluyen partiendo de un octaedro (lema 6). Así, $f_3(8)\le18$.

**$n=9$.** $f_3(9)\le\lfloor 9\cdot18/7\rfloor=23$. De los 10 120 grafos con 23 aristas sobreviven 3: HQzTvh}, HQyuvh}, HQyurzu. Los 3 quedan excluidos en la etapa de intervalos, con entre 394 y 2 298 cajas según el grafo y el método. Así, $f_3(9)\le22$.

**$n=10$.** $f_3(10)\le\lfloor10\cdot22/8\rfloor=27$. Como control, ninguno de los 11 649 grafos con 28 aristas y grado mínimo $\ge5$ sobrevive.

**$n=11$.** $f_3(11)\le\lfloor 11\cdot27/9\rfloor=33$. Con 33 aristas, el lema 1 da $\deg v\ge 33-27=6$, y como la suma de grados es $66$, el grafo es 6-regular: de los 266 sobreviven 3. Con 32 aristas, $\deg v\ge5$: de los 2 173 681 sobreviven 58. Los 61 quedan excluidos. Con el método A, 54 en la etapa exacta y 7 con intervalos; con el método C, 37 y 24 (datos/n11_*). Así, $f_3(11)\le31$.

**$n=12$.** $f_3(12)\le\lfloor12\cdot31/10\rfloor=37$.

### 4.3 Construcciones (cotas inferiores)

Cada punto es $v/(t\sqrt2)$ con $v\in\mathbb Z^3$; un par está a distancia $1$ si y solo si $|v-v'|^2=2t^2$.

- $n=8$, $t=9$ (unidad: $162$): $(9,0,0)$, $(-11,5,5)$, $(4,20,5)$, $(4,5,20)$, $(0,9,0)$, $(0,0,9)$, $(9,9,9)$, $(-3,12,12)$. Tiene **18** pares unidad, y la distancia mínima es $1$.
- $n=9$, $t=33$ (unidad: $2178$): $(33,0,0)$, $(-11,44,44)$, $(57,24,72)$, $(0,33,0)$, $(44,-11,44)$, $(24,57,72)$, $(0,0,33)$, $(12,12,69)$, $(33,33,33)$. Tiene **22**.
- $n=10$, $t=3$ (unidad: $18$): el octaedro regular $(\pm3,0,0)$, $(0,\pm3,0)$, $(0,0,\pm3)$ (12 aristas) y el tetraedro regular $(-1,-1,-1)$, $(-4,-4,-1)$, $(-4,-1,-4)$, $(-1,-4,-4)$ (6 aristas). Entre ambos hay $3+2+2+2$ aristas más: $(-1,-1,-1)$ con $(3,0,0)$, $(0,3,0)$ y $(0,0,3)$, y cada uno de los otros tres con dos vértices negativos del octaedro. En total, **27**.
- $n=11$: se añade $(3,-3,-3)$, vecino de $(3,0,0)$, $(0,-3,0)$, $(0,0,-3)$ y $(-1,-4,-4)$. Total **31**.
- $n=12$: se añade además $(-3,3,-3)$, vecino de $(-3,0,0)$, $(0,3,0)$, $(0,0,-3)$ y $(-4,-1,-4)$. Total **35**.

Comprobado con aritmética entera por `construcciones/verify_constructions.py`. Los valores coinciden con los de la demostración de Wolfram.

**Lo nuevo es** la cota superior: que nadie puede superar 18, 22, 27 y 31 pares unidad con 8, 9, 10 y 11 puntos de $\mathbb R^3$. Con las construcciones, esto da los cuatro valores exactos $f_3(8..11)$ y la cota $f_3(12)\le37$. Antes solo se conocían los valores exactos de $f_3(n)$ hasta $n=7$ (informe de este sitio), y para $n\ge8$ solo había mejores valores conocidos sin prueba (Wolfram). Las construcciones no son nuevas como valores, porque coinciden con las de Wolfram; aquí se dan con coordenadas enteras exactas. Del informe del sitio uso solo el valor $f_3(7)=15$ como punto de partida, y además lo recalculo (control 6).

## 5. Método y comprobaciones

1. **Enumeración.** `geng` de nauty 2.8.9 genera todas las clases de isomorfía; las restricciones de grado del lema 1 (`-d5`, `-d6 -D6`) se aplican solo donde el lema las justifica.
2. **Filtro, tres implementaciones.** `filt.py` (Python, listas), `filt2.py` (Python, máscaras de bits) y `hfilt.c` (C). `filt.py` y `hfilt.c` coinciden grafo a grafo para $n=8$ (19 y 20 aristas) y $n=9$ (22 y 23); `filt2.py` también para $n=8$ (19, 20) y $n=9$ (23). Para $n=10$ (27 y 28 aristas) y $n=11$ (33 aristas, y dos de las 100 rebanadas `res/mod` de geng con 32 aristas: 70 578 grafos, el 3,2 %) comparé `filt2.py` con `hfilt.c`; coinciden grafo a grafo (datos/xcheck_out.txt). Las 32 aristas completas solo las filtró `hfilt.c`.
3. **Método A** (`exact.py`, `param2.py`, `param3.py`, `run_param.py`): propagación racional con las reglas del ápice (triángulo unidad) y de reflexión, arranque en tetraedro u octaedro, y después intervalos en coma flotante con redondeo hacia fuera (`nextafter`). Una caja se certifica si algún plan de construcción, entre 40 planes deterministas, mata todas las ramas.
4. **Método B, solo para $n=8$** (`extend.py`): para cada $v$, resuelve $G-v$ exactamente y comprueba por eliminación gaussiana sobre $\mathbb Q$ que ninguna realización admite un punto a distancia $1$ de todos los vecinos de $v$. Excluye también los 6 grafos de 19 aristas.
5. **Método C** (`metodo_C/fxcert.py`): escrito desde cero, sin código común con A. Usa la regla general del lema 4 y el lema 3, aritmética de intervalos en coma fija sobre enteros (escala $2^{100}$, suelo y techo exactos) y elección adaptativa del triángulo mejor condicionado en cada caja. Excluye los 3 grafos de $n=9$ y los 61 de $n=11$, y 4 de los 6 de $n=8$. Los dos grafos que arrancan en octaedro los deja indecisos, y esos ya los cubren A y B.
6. **Control con valores públicos.** `pipeline.py` parte solo de $f_3(4)=6$ y recalcula $f_3(5)=9$, $f_3(6)=12$ y $f_3(7)=15$ (excluye $K_5$ y el único superviviente con 16 aristas en 7 vértices), y después $f_3(8)=18$ y $f_3(9)=22$. Los valores de $n\le7$ coinciden con el informe del sitio.
7. **Control de falsos negativos.** De los 59 supervivientes con 18 aristas en 8 vértices, A realiza exactamente 31 (44 realizaciones, cada una con exactamente 18 pares unidad) y C realiza 24. Ningún grafo realizado por un método es excluido por el otro. C excluye un grafo (GEhuv{) en el que A se atasca; lo comprobé a mano: tras tres reflexiones forzadas, el vértice 2 queda a distancia 1 de un triángulo con $h^2=-52<0$. Los 5 grafos de 18 aristas que solo se realizan numéricamente (flexibles) quedan **sin certificar** por A y C, como debe ser.
8. **Numérica independiente** (`realize.py`, Levenberg–Marquardt con 20 a 80 arranques): no realiza ninguno de los 70 grafos excluidos (residuo mínimo entre $4\cdot10^{-2}$ y $8\cdot10^{-2}$) y sí realiza 20 de los 59 grafos de 18 aristas en 8 vértices. Es solo heurística, no forma parte de la prueba.
9. **Construcciones.** `fgrow2.py` (búsqueda en haz numérica a partir de tetraedro, octaedro y bipirámide) encontró 18, 22, 27, 31 y 35 para $n=8..12$. Las coordenadas son racionales exactas y `verify_constructions.py` (aritmética entera, ejecutado con `python3 -I`) cuenta 18, 22, 27, 31 y 35.
10. **Comprobación independiente** (Claude Opus 5.5).
    - Escribí un programa propio, `codigo/comprobacion_independiente.py`, con la salida en `datos/comprobacion_independiente.txt`. Recalcula con enteros exactos las cinco construcciones de la sección 4.3, y salen 18, 22, 27, 31 y 35 pares unidad, sin puntos repetidos. Recalcula también las cotas de promedio $\lfloor n f_3(n-1)/(n-2)\rfloor$: 20, 23, 27, 33 y 37.
    - Repetí desde una copia de `codigo/` lo siguiente, con los mismos resultados que en `datos/`:
      - el filtro para $n=8$: 402 grafos con 19 aristas, de los que sobreviven los mismos 6, y 221 grafos con 20 aristas, de los que no sobrevive ninguno;
      - el filtro C para $n=11$: los mismos 61 supervivientes;
      - el método B en $n=8$: 6 de 6 excluidos, con líneas idénticas;
      - el método C: 3 de 3 en $n=9$, 61 de 61 en $n=11$ y 4 de 6 en $n=8$.
    - Es una reproducción, no una prueba independiente de las exclusiones: no escribí un programa propio de no realizabilidad.

Lo que **no** hice: no revisé a mano las 70 exclusiones (solo la de GEhuv{ como control), no formalicé nada en Lean, y no comprobé con un segundo programa el filtrado completo de los 2 173 681 grafos de 32 aristas en 11 vértices: solo hay coincidencia exacta en las dos rebanadas y en todos los demás casos. Ningún paso tarda más de unos 6 minutos en un núcleo.

## 6. Qué queda abierto

- $f_3(12)\in\{35,36,37\}$. No intenté enumerar los grafos de 12 vértices con 36 o 37 aristas, porque son demasiados para un núcleo. Haría falta un filtro más fino o una búsqueda que extienda los grafos de 11 vértices que sobreviven.
- La lista completa de configuraciones extremales para cada $n\le11$: aquí solo se clasifican los grafos, no las realizaciones flexibles.
- El problema asintótico, $n^{4/3}\lesssim f_3(n)\lesssim n^{295/197+\varepsilon}$, no lo toco.

## 7. Reproducir

Con Python 3.9+ (solo la biblioteca estándar; `realize.py` y `fgrow2.py` usan numpy), un compilador de C y `geng` de nauty:

```
export GENG=/ruta/a/geng
cd codigo/metodo_A && python3 pipeline.py 9            # recalcula f_3(5..9); n=10 tarda más
$GENG -q 8 19:19 > g8_19.g6 && python3 filt.py g8_19.g6   # supervivientes -> g8_19.g6.surv
python3 exact.py g8_19.g6.surv ; python3 extend.py g8_19.g6.surv
cd ../filtro && cc -O3 -o hfilt hfilt.c
$GENG -q -d6 -D6 11 33:33 | ./hfilt 9 12 15 18 22 27 >  c11.txt
$GENG -q -d5 11 32:32     | ./hfilt 9 12 15 18 22 27 >> c11.txt   # ~1 min
cd ../metodo_C && python3 fxcert.py ../filtro/c11.txt      # 61 EXCLUDED
python3 fxcert.py ../../datos/g9_23.g6.surv                 # 3 EXCLUDED
cd ../metodo_A && python3 run_param.py ../../datos/n11_restantes_metodoA.txt
python3 -I ../construcciones/verify_constructions.py
```

En `datos/` están todas las listas de supervivientes, las salidas de cada método y los registros de los controles.
