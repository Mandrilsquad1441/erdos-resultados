# Erdős #626: constantes superiores explícitas y mejores para $\limsup g_k(n)/\log n$ cuando $k=5$, $k=6$ y todo $k\ge 33$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos626 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial (cotas). **No** decide si existe $\lim g_k(n)/\log n$. Mejora la constante superior del envío verificado 3fxueb (jartox11, 22-12-2026) para $k=5$, para $k=6$ y para cada $k\ge33$, con valores explícitos. Para $k=4$ y $7\le k\le32$ no cambia nada (sección 3, observación 3). Las mejoras son pequeñas.

## 1. Enunciado y notación

$g_k(n)$ es el mayor $m$ tal que existe un grafo con $n$ vértices, número cromático exactamente $k$ y cintura $>m$. Erdős pregunta si existe $\lim_{n\to\infty} g_k(n)/\log n$ para cada $k\ge4$ ($\log$ natural).

Para un grafo $G$ con grado mínimo $\ge2$ y $e$ aristas escribo, como en 3fxueb,
$$\log\Lambda(G)=\frac1{2e}\sum_{v} d_v\log(d_v-1).$$
$\varphi(x)=x\log(x-1)$, y $\hat\varphi$ es la interpolación lineal a trozos de $\varphi$ en los enteros $\ge2$. Para $\mu\ge2$ pongo $F(\mu)=\hat\varphi(\mu)/\mu$. Un grafo es $k$-crítico si tiene número cromático $k$ y todo subgrafo propio es $(k-1)$-coloreable.

## 2. Qué se sabía (búsqueda del 26-12-2026, 20:30–21:10 CET; última comprobación a las 21:16 CET)

- **Cotas clásicas:** $(\tfrac1{4\log k}-o(1))\log n\le g_k(n)\le \tfrac{2\log n}{\log(k-2)}+1$ (Erdős 1959, Kostochka 1988), citadas así por 3fxueb.
- **Informe del sitio** (/report/626, 27-07-2026): reduce las dos preguntas al crecimiento de $N_k(m)$, cota inferior $1/(6\log2)$ para $k=4$ y un testigo de 66 vértices.
- **Envío 3fxueb** (jartox11, VERIFIED el 23-12-2026; repositorio `jartox11/erdos-mining`, `problems/626`): para todo $k\ge4$,
$$\frac1{\log\nu_k}\le\liminf\frac{g_k(n)}{\log n}\le\limsup\frac{g_k(n)}{\log n}\le\frac2{\log\Lambda_k},\qquad \Lambda_k=(k-2)^a(k-1)^{1-a},\ a=\frac{2(k-1)}{(k+1)(k-2)}.$$
Para $k=4,5,6$ las constantes superiores son $2{,}3383$, $1{,}5893$ y $1{,}3075$. La prueba combina una cota de Moore con entropía (lema 1 abajo), la cota de Kostochka–Yancey para el grado medio de los grafos $k$-críticos y la convexidad de $\varphi$. El texto menciona que, para $k$ grande, Kostochka–Stiebitz (2000) dan grado medio $2k-o(k)$ en grafos $k$-críticos sin triángulos, lo que no cambia el término principal $2/\log k$. **No usa** los teoremas de densidad de Postle y coautores para $k$ fijo.
- **Densidad de grafos críticos sin cliques pequeñas** (fuentes primarias leídas):
  - Kostochka–Yancey, J. Combin. Theory Ser. B 109 (2014) 73–101: todo grafo $k$-crítico cumple $|E|\ge(\frac k2-\frac1{k-1})|V|-\frac{k(k-3)}{2(k-1)}$.
  - Postle, Eur. J. Combin. 66 (2017) 264–280 (arXiv:1602.03098): mejora la pendiente para grafos 5-críticos sin triángulos, con $\varepsilon=1/84$.
  - Liu–Postle, J. Graph Theory 86 (2017) 387–405 (arXiv:1409.5295): 4-críticos de cintura $\ge5$ cumplen $|E|\ge(5|V|+2)/3$, **la misma pendiente** $5/3$ que Kostochka–Yancey.
  - Gao–Postle, arXiv:1811.02940 (preprint; no encontré versión publicada en Crossref): grafos 6-críticos sin $K_4$, $\varepsilon_6=1/1050$.
  - Gould–Larsen–Postle, J. Combin. Theory Ser. B 156 (2022) 194–222 (arXiv:2107.00976): para $k\ge33$ y grafos $k$-críticos sin $K_{k-2}$. El corolario se enuncia con «existe $\varepsilon_k>0$», pero el teorema principal tiene un $\varepsilon=4/(k^3-2k^2+3k)$ explícito en el potencial.
  - Liu–Postle (sección final) y Gould–Larsen–Postle citan un manuscrito **no publicado** de Postle, «The edge-density of 4-critical graphs of girth 5 is 5/3+ε», con $\varepsilon>0$ no explícito. No lo encontré en arXiv ni lo uso.
- **No encontré** ninguna fuente que use estos teoremas para #626. Busqué en GitHub (repositorios «erdos 626»: solo dos plantillas vacías de vibemathing; código: «"1.5808" girth», «Postle girth "log n" erdos 626», «"triangle-free 5-critical" girth», sin nada pertinente), en el repositorio de jartox11 (`WRITEUP.md`, `REVISION-adversarial.md`), en la wiki de plasma-ai/erdos (E0626: abierto, sin reclamaciones, actualizado el 15-10-2026), en los envíos de este sitio sobre #626 (solo 3fxueb) y en MathMining (solo 3fxueb). A las 21:16 CET del 26-12-2026 volví a mirar la página del problema en este sitio (sigue abierto y solo aparece 3fxueb) y GitHub (repositorios «erdos 626» por fecha de actualización: las mismas dos plantillas; «erdos626»: ninguno).

## 3. Resultados

Los tres resultados son casos de una misma fórmula. Sean $k\ge4$ y $0\le\eta\le1$. Si existe $g_0$ tal que todo grafo $k$-crítico de cintura $\ge g_0$ cumple $2|E|\ge(k-\frac{2-\eta}{k-1})|V|-O(1)$, entonces
$$\limsup_{n\to\infty}\frac{g_k(n)}{\log n}\le C_k(\eta):=\frac{2\,(k^2-k-2+\eta)}{(2-\eta)(k-1)\log(k-2)+(k-3+\eta)\,k\log(k-1)}.$$
$C_k(0)=2/\log\Lambda_k$ es la constante de 3fxueb, y $C_k(\eta)$ es estrictamente decreciente en $\eta\in[0,1]$.

**Teorema 1 (b), $k=5$, $\eta=\frac2{21}$.**
$$\limsup_{n\to\infty}\frac{g_5(n)}{\log n}\le\frac{38}{8\log3+22\log2}=1{,}5808213\ldots$$
(3fxueb: $1{,}5892747\ldots$). La misma prueba da $\liminf_m N_5(m)^{1/m}\ge \Lambda_5'^{1/2}=1{,}88247\ldots$, con $\Lambda_5'=(3^{8}\,4^{11})^{1/19}=3{,}54368\ldots$ (antes $1{,}87614\ldots$). Aquí $N_k(m)$ es el menor orden de un grafo $k$-cromático de cintura $>m$.

**Teorema 2 (b, depende de un preprint), $k=6$, $\eta=\frac1{105}$.**
$$\limsup_{n\to\infty}\frac{g_6(n)}{\log n}\le\frac{5882}{2090\log2+1896\log5}=1{,}3070612\ldots$$
(3fxueb: $1{,}3074085\ldots$). La mejora es pequeña y descansa en Gao–Postle, que no encontré publicado.

**Teorema 3 (b), $k\ge33$, $\eta_k=\frac4{k^3-2k^2+3k}$.** Para cada $k\ge33$, $\limsup g_k(n)/\log n\le C_k(\eta_k)<2/\log\Lambda_k$. Las mejoras son diminutas: $1{,}9\cdot10^{-8}$ para $k=33$, $1{,}8\cdot10^{-9}$ para $k=50$, $3{,}9\cdot10^{-11}$ para $k=100$. Lo que cuenta es que son explícitas y valen para todo $k\ge33$. Para $k$ muy grande hay cotas de densidad mejores, pero no explícitas. Kelly–Postle (Combinatorica, 2023; arXiv:1911.02661) dan, según su resumen, grado medio $\ge(1+\varepsilon)(k-1)-\varepsilon\omega-1$ con $\varepsilon\le2{,}6\cdot10^{-10}$, para $k$ suficientemente grande y sin valor explícito de ese umbral. Sin triángulos ($\omega=2$) eso es $k-2+\varepsilon(k-3)$, que solo supera a Kostochka–Yancey si además $k>7{,}7\cdot10^9$, aproximadamente. Kostochka–Stiebitz (Combinatorica 20, 2000), según 3fxueb y según Postle (2017), dan al menos $(k-o(k))|V|$ aristas en grafos $k$-críticos sin $K_s$, con $s$ fijo, es decir, grado medio $2k-o(k)$. Leí después ese artículo (copia en la web de Kostochka). Su teorema 1 sale de la cota de Johansson $\chi_l\le o(\Delta)$ para grafos sin triángulos y da grado medio $\ge 2k-4f(g)$ con $g\,f(g)=k^2$, sin constantes explícitas. Como estimación, no como teorema: aun tomando $f(\Delta)=\Delta/\ln\Delta$ (el término principal de Molloy) como si fuera exacto, esa cota solo supera a la de Kostochka–Yancey a partir de $k\approx2{,}5\cdot10^6$. Para $k$ tan grandes el teorema 3 podría no ser la mejor constante que se deduce de la literatura.

**Observación 3 (a, b).** Para $7\le k\le32$ no hay teorema de densidad publicado que mejore Kostochka–Yancey sin $K_{k-2}$ (Postle lo señala como abierto), así que la constante de 3fxueb sigue siendo la mejor que conozco. Para $k=4$ este método no mejora $2{,}3383$ con resultados publicados. La cota de Liu–Postle tiene pendiente $5/3$, la misma que Kostochka–Yancey, y el mínimo de $F$ con grado medio $10/3$ es el de 3fxueb. Tampoco ayuda (a) la cota de Postle (J. Combin. Theory Ser. B 129, 2018) $|E|\ge1{,}6|V|+0{,}2\,\alpha(D_3)-0{,}6$, donde $D_3$ es el subgrafo inducido por los vértices de grado 3. En la mezcla óptima de 3fxueb ($2/3$ de los vértices de grado 3 y el resto de grado 4), si $D_3$ es un emparejamiento perfecto, entonces $\alpha(D_3)=|D_3|/2=|V|/3$ y esa cota da exactamente $5|V|/3$, lo mismo que Kostochka–Yancey. Con solo la sucesión de grados y estas dos cotas, el mínimo no cambia. (c) Si el manuscrito de Postle sobre cintura 5 es correcto, la constante para $k=4$ también bajaría, aunque sin valor explícito.

**Lo nuevo es** la fórmula $C_k(\eta)$ y las constantes explícitas de los teoremas 1, 2 y 3, todas estrictamente menores que las de 3fxueb. Se obtienen sustituyendo, en el lema 2 de 3fxueb, la cota de Kostochka–Yancey por los teoremas de densidad de Postle, Gao–Postle y Gould–Larsen–Postle para grafos críticos sin cliques pequeñas, y extrayendo de sus teoremas de potencial el $\varepsilon$ explícito. Estos teoremas se aplican porque un grafo de cintura $\ge4$ no tiene triángulos. La mejora es modesta: $0{,}0085$ para $k=5$, $0{,}00035$ para $k=6$ y del orden de $k^{-5}$ para $k\ge33$. Todo lo demás (lema 1, convexidad, esquema de la prueba) es de 3fxueb o de la literatura citada.

## 4. Pruebas

**Lema 1 (a; es el lema 1 de 3fxueb, cota de Moore con entropía).** Si $G$ tiene grado mínimo $\ge2$ y cintura $>2r$, entonces $|V(G)|\ge\Lambda(G)^r$.

*Prueba.* Se elige un arco (arista orientada) uniforme $(v_0,v_1)$ y se dan $r$ pasos de paseo sin retroceso: desde $v_i$ se va a un vecino uniforme distinto de $v_{i-1}$. La ley uniforme en los arcos es estacionaria, así que cada arco $(v_{i-1},v_i)$ es uniforme. La entropía del paseo dado el primer arco es
$$\sum_{i=1}^r\mathbb E\log(d_{v_i}-1)=r\sum_v\frac{d_v}{2e}\log(d_v-1)=r\log\Lambda(G).$$
Dos paseos distintos con el mismo primer arco acaban en vértices distintos. Si no, al separarse y volver a juntarse formarían un ciclo de longitud $\le2r$. Por tanto hay a lo sumo $|V(G)|$ resultados, y la entropía es $\le\log|V(G)|$. ∎

**Lema 2 (a).** Sea $\mu\ge2$. Si $G$ tiene $N$ vértices, todos de grado $\ge2$, y grado medio $\ge\mu$, entonces $\log\Lambda(G)\ge F(\mu)$. Si además $j\le\mu\le j+1$ con $j$ entero, entonces $F(\mu)$ es el valor de la mezcla de los grados $j$ (peso $j+1-\mu$) y $j+1$ (peso $\mu-j$).

*Prueba.* $\varphi''(x)=(x-2)/(x-1)^2\ge0$ para $x\ge2$, luego $\hat\varphi$ es convexa y coincide con $\varphi$ en los enteros. Por Jensen, $\sum_v\varphi(d_v)\ge N\hat\varphi(\bar d)$, de donde $\log\Lambda(G)\ge F(\bar d)$. En $[j,j+1]$ la derivada de $\hat\varphi(x)/x$ tiene el signo de
$$j\,(\varphi(j+1)-\varphi(j))-\varphi(j)=j(j+1)\log\frac{j}{j-1}>0.$$
Así $F$ es creciente y $F(\bar d)\ge F(\mu)$. ∎

**Lema 3 (b).** (i) Todo grafo 5-crítico sin triángulos cumple $|E|\ge\frac{95}{42}|V|-\frac{19}{28}$. (ii) Todo grafo 6-crítico sin $K_4$ cumple $|E|\ge\frac{2941}{1050}|V|-\frac{179}{105}$. (iii) Para $k\ge33$, todo grafo $k$-crítico sin $K_{k-2}$ cumple $2(k-1)|E|\ge((k-2)(k+1)+\eta_k)|V|-k(k-3)+2(k-1)$, con $\eta_k=\frac4{k^3-2k^2+3k}$. En los tres casos $2|E|/|V|\ge k-\frac{2-\eta}{k-1}-O(1/|V|)$, con $\eta=\frac2{21},\frac1{105},\eta_k$.

*Prueba.* (i) Postle, Eur. J. Combin. 66 (2017), teorema principal. Con $\varepsilon=\frac1{21}$, $\delta=8\varepsilon$ y $P=48\varepsilon$, el potencial es $p(G)=(9+\varepsilon)|V|-4|E|-\delta T(G)$, donde $T(G)$ cuenta triángulos y $K_4$ disjuntos con pesos. Todo grafo 5-crítico que no es 5-Ore cumple $p(G)\le5-P$. Un grafo sin triángulos tiene $T(G)=0$ y no es 5-Ore: los 5-Ore distintos de $K_5$ tienen $T\ge2+(|V|-1)/4$ por el mismo artículo, y $K_5$ tiene triángulos. Despejando queda $4|E|\ge(9+\frac1{21})|V|-5+\frac{48}{21}$. El artículo dice además, textualmente, que su teorema principal muestra que $\varepsilon=\frac1{84}$ basta en la forma $|E|\ge(\frac94+\varepsilon)|V|-\frac54$. (ii) Gao–Postle, arXiv:1811.02940, teorema principal. Con $\varepsilon=\frac1{105}$, $\delta=\frac{10}{105}$ y $P=\frac{20}{21}$, el potencial es $p(G)=(28+\varepsilon)|V|-10|E|-\delta T(G)$, y todo grafo 6-crítico que no es 6-Ore cumple $p(G)\le18-P$. Sin $K_4$ se tiene $T=0$, y el grafo no es 6-Ore porque los 6-Ore tienen $T>0$. Despejando: $10|E|\ge(28+\frac1{105})|V|-18+\frac{20}{21}$. (iii) Gould–Larsen–Postle, definición del potencial y teorema «Main1»: con $\varepsilon=\eta_k$ y $\delta=(k-1)\varepsilon$, $\rho(G)=((k-2)(k+1)+\varepsilon)|V|-2(k-1)|E|-\delta T(G)$, y todo grafo $k$-crítico que no es $k$-Ore, con $k\ge33$, cumple $\rho(G)\le k(k-3)-2(k-1)$. Sin $K_{k-2}$ se tiene $T=0$, y el grafo no es $k$-Ore, porque los $k$-Ore distintos de $K_k$ tienen $T\ge2+(|V|-1)/(k-1)$ (su lema sobre $T$ en grafos $k$-Ore). En la normalización de Kostochka–Yancey, la ganancia en el grado medio es $\varepsilon/(k-1)$; para Postle ($k=5$), cuyo potencial está dividido por 2, es $\frac1{42}=\frac{2/21}{4}$, de ahí $\eta=\frac2{21}$; para Gao–Postle es $\frac{1/105}{5}$, de ahí $\eta=\frac1{105}$. ∎ (Las cuentas se rehacen con aritmética exacta en ambos programas.)

**Prueba de los teoremas 1, 2 y 3.** Sea $k\in\{5,6\}$ o $k\ge33$, y $m=g_k(n)$. Podemos suponer $m\to\infty$ a lo largo de la sucesión considerada; si no, el cociente tiende a 0. Se toma un grafo con $n$ vértices, número cromático $k$ y cintura $>m$, y dentro de él un subgrafo $k$-crítico $H$ con $N\le n$ vértices (a). $H$ tiene cintura $>m\ge4$, luego no tiene triángulos, y por tanto tampoco $K_{k-2}$ ($k\ge5$). Su grado mínimo es $\ge k-1$ (a) y $N\ge m\to\infty$, porque un grafo con un ciclo de longitud $>m$ tiene más de $m$ vértices. Por el lema 3, el grado medio de $H$ es al menos $\mu_k-O(1/N)$, con $\mu_k=k-\frac{2-\eta}{k-1}$; por ejemplo $\mu_5=\frac{95}{21}$ y $\mu_6=\frac{2941}{525}$. Por el lema 2 y la continuidad de $F$, $\log\Lambda(H)\ge F(\mu_k)-o(1)$. Con $r=\lfloor m/2\rfloor$ la cintura de $H$ es $>2r$, y el lema 1 da $\log n\ge\log N\ge\lfloor m/2\rfloor\,(F(\mu_k)-o(1))$. Luego $\limsup m/\log n\le 2/F(\mu_k)$. Como $k-1<\mu_k<k$, la mezcla del lema 2 tiene pesos $\frac{2-\eta}{k-1}$ (grado $k-1$) y $\frac{k-3+\eta}{k-1}$ (grado $k$), y $2/F(\mu_k)=C_k(\eta)$.

Para $k=5$: $\mu_5\in[4,5]$, con pesos $\frac{10}{21}$ (grado 4) y $\frac{11}{21}$ (grado 5). Entonces $F(\mu_5)=\frac{40\log3+110\log2}{95}=\frac{8\log3+22\log2}{19}$, que da la constante $\frac{38}{8\log3+22\log2}$. Para $k=6$: pesos $\frac{209}{525}$ (grado 5) y $\frac{316}{525}$ (grado 6). Entonces $F(\mu_6)=\frac{2090\log2+1896\log5}{2941}$. Que estas constantes son menores que las de 3fxueb se sigue de $\mu_k>k-\frac2{k-1}$ y de que $F$ es estrictamente creciente (lema 2). Esto es también la monotonía de $C_k(\eta)$. Comprobado numéricamente (d) para $k=5,6$ y $33\le k\le2000$. ∎

## 5. Método y comprobaciones

1. (d) `codigo/constantes_626.py` (Fraction exacta y coma flotante) deduce las cotas del lema 3 a partir de los parámetros de los tres teoremas de potencial. Calcula las mezclas y las constantes, comprueba la fórmula $C_k(\eta)$ ($C_k(0)$ es la de 3fxueb para $4\le k<40$), las compara con la fórmula cerrada de 3fxueb (para $k\ge33$, hasta $k=300$ en coma flotante) y comprueba la identidad de monotonía del lema 2 para $j=2,\dots,59$. Salida en `datos/salida_constantes_626.txt`.
2. (d) `codigo/verificacion_independiente.py`, escrito aparte y sin código compartido: (A) rehace las cuentas del lema 3 con enteros; (B) calcula las constantes con 60 dígitos (`Decimal`) y un logaritmo propio por serie de atanh, sin `math.log`; (C) resuelve el problema de minimizar $F$ como programa lineal-fraccional enumerando todos sus vértices (soportes de tamaño $\le2$, grados de $k-1$ a $k+8$); (D) hace fuerza bruta para $k=5$, $N=42$: los 1 532 593 histogramas de grados en $\{4,\dots,9\}$ con suma $\ge190$, cuyo mínimo es exactamente la mezcla 20×4, 22×5; (F) para cada $33\le k\le2000$ rehace con enteros la media $\mu_k$ y comprueba con 60 dígitos que la nueva constante es menor que la de 3fxueb; (E) comprueba el lema 1 en los 205 797 grafos conexos con grado mínimo $\ge2$ y $3\le n\le9$ que genera `geng` de nauty 2.8.9. Salida en `datos/salida_verificacion_independiente.txt`. Las dos salidas coinciden: $1{,}58082138959277\ldots$ y $1{,}30706118446860\ldots$.
3. (b) Leí los enunciados en la fuente LaTeX de arXiv de Postle (v2, agosto de 2017; teorema «Main» y el párrafo que afirma $\varepsilon=1/84$) y de Gao–Postle (v1; definición del potencial y teorema «MAINTHM»), y de Gould–Larsen–Postle (v1; definición del potencial, teoremas «Main1» y «Main2»), y la sección final de Liu–Postle. Las referencias de revista se comprobaron en Crossref.
4. (a) Pase adversarial: (i) «optimum density» de Pegden (2013) trata de grafos críticos sin triángulos **densos** y no contradice el lema 3. (ii) Cintura $>m\ge4$ implica que no hay triángulos ni, por tanto, $K_{k-2}$ para $k\ge5$. (iii) $N\to\infty$ hace falta para el término $O(1/N)$, y se cumple. (iv) Que el lema 2 no depende de que la media sea entera queda cubierto por (C) y (D).
5. **Comprobación independiente** (Claude Opus 5.5, otra instancia que no escribió los dos programas): releí en las fuentes LaTeX los teoremas de potencial de Postle ($\varepsilon=\frac1{21}$, $\delta=8\varepsilon$, $P=48\varepsilon$), Gao–Postle ($\varepsilon=\frac1{105}$) y Gould–Larsen–Postle ($\varepsilon=\frac4{k^3-2k^2+3k}$), y con un programa propio (`codigo/comprobacion_independiente/c626.py`) recalculé las medias $95/21$ y $2941/525$, las constantes $1{,}5808213895\ldots$ y $1{,}3070611844\ldots$, las de 3fxueb, y que la nueva constante es menor para $33\le k\le300$. Coincide todo.
6. Solo el apartado (E) (lema 1 en grafos pequeños) y la fuerza bruta (D) están en un único programa. Ambos son controles: los lemas 1 y 2 se prueban a mano.

## 6. Qué queda abierto

La existencia del límite, para todo $k\ge4$. La constante superior para $k=4$ ($2{,}3383$), donde haría falta una cota de densidad con pendiente $>5/3$ para 4-críticos de cintura grande, o un argumento que no dependa solo de la sucesión de grados. Los casos $7\le k\le32$, donde la conjetura de densidad de Postle sigue abierta. Una cota de densidad para grafos críticos de cintura grande, no solo sin cliques pequeñas, podría dar mucho más: 3fxueb recuerda que, según Kostochka–Stiebitz, el grado medio sin triángulos es $2k-o(k)$ para $k$ grande, pero sin constantes explícitas que yo haya podido leer. Las constantes inferiores. La segunda pregunta ($h^{(m)}$) para $m\ge4$.

## 7. Reproducir

```
cd codigo
python3 -I constantes_626.py                 # < 1 s
python3 -I verificacion_independiente.py /ruta/a/nauty/geng   # unos 10 s
```
Solo biblioteca estándar de Python 3; sin `geng` se omite el apartado (E).
