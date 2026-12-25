# Erdős #475: la conjetura de reordenación de Graham es cierta para $p=61$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos475 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial: un caso completo nuevo, el primo $p=61$, con demostración asistida por ordenador. #475 sigue abierto en general.

## 1. Enunciado y notación

Sea $p$ primo y $A\subseteq\mathbb F_p^\times$ con $|A|=t$. Una ordenación $a_1,\dots,a_t$ de $A$ es **válida** si las sumas parciales no vacías $s_j=a_1+\dots+a_j$ ($1\le j\le t$) son distintas dos a dos. Graham pregunta si todo $A$ tiene una ordenación válida (#475).

Para $p=61$ llamo $Q$ a los 30 cuadrados no nulos y $N$ a los 30 no cuadrados. Como $61\equiv5\pmod 8$, se tiene $-1\in Q$ y $2\in N$, así que $-Q=Q$, $-N=N$ y $2Q=N$. Escribo $N_1=N\cup\{1\}$ (31 elementos) y uso dos familias:
$$\mathcal F_A=\{A\subseteq Q:\textstyle\sum A=1\},\qquad \mathcal F_B=\{B\subseteq N_1:\textstyle\sum B=1\}.$$

Sea $X$ con $\sum X=1$ y sea $R\subseteq\mathbb F_{61}\setminus\{0,1\}$. Un **camino de $X$ en $R$** es una ordenación $x_1,\dots,x_r$ de $X$ cuyas sumas parciales $s_1,\dots,s_{r-1}$ son distintas y están todas en $R$. La última suma es $s_r=1$.

Uso cinco particiones $\mathbb F_{61}\setminus\{0,1\}=U_i\sqcup W_i$, $i=0,\dots,4$. Cada $U_i$ es una máscara hexadecimal: el bit $v$ (con $2\le v\le60$) vale 1 si y solo si $v\in U_i$.

| $i$ | $U_i$ | $\lvert U_i\rvert$ | $\lvert W_i\rvert$ |
|---|---|---|---|
| 0 | `d1741809e23ffdc` | 31 | 28 |
| 1 | `1a015e1ec099e7f8` | 30 | 29 |
| 2 | `1c1fefb91414ca60` | 30 | 29 |
| 3 | `406e08133ffe374` | 29 | 30 |
| 4 | `737c70e06d001b4` | 26 | 33 |

## 2. Qué se sabía (búsqueda del 25-12-2026, 11:00–12:30 CET)

- **Envío fg7ew5 de Josep Tormo Costa** (25-12-2026, PARTIAL; lo vi después de escribir esto): una clase estructural, la de los conjuntos de suma cero cuyos subconjuntos minimales de suma cero tienen a lo sumo 3 elementos, en grupos abelianos sin 2-torsión. No trata ningún primo concreto ni $p=61$.
- **Literatura.** Las referencias salen de la página E0475 de la wiki plasma-ai/erdos y de la lista del repositorio de rolottr:
  - Bode–Harborth (2005): $|A|\ge p-2$.
  - Hicks–Ollis–Schmitt (2018): $|A|=p-3$.
  - Costa–Pellegrini (2020): $|A|\le12$.
  - Kravitz (2024).
  - Bedert–Kravitz (2024, arXiv:2409.07403): $|A|\le e^{(\log p)^{1/4}}$.
  - Pham–Sauermann (arXiv:2602.15797): todo primo suficientemente grande, sin constante explícita. Por eso los primos pequeños necesitan cálculo.
  - Atomicium-org/graham-rearrangement-certificates: un «candidato de prueba» general que el propio repositorio no da por aceptado.
- **Primos completos por ordenador:**
  - $p\le37$: Sevcheck/erdos-475.
  - $p\le41$: Frostbyrne/erdos-lean, versión v1.1.0.
  - $p\le43$: envío g3xmhq de este sitio (PARTIAL).
  - $p=47$: apeirontrade/erdos-475-check.
  - $p=41,43,47,53$: Cameron-Lyons/formal-math-lab (PR #17, fusionada el 28-11-2026; nota `erdos/475-graham-rearrangement/notes/modulo-53.md`). **Tomo de esa nota el método:** la separación en cuadrados y no cuadrados, la normalización y el pegado de dos caminos $0\to1$. A $p=53$ le bastan 3 particiones en las que cada $A$ y cada $B$ funcionan en 2 de las 3. La reducción a conjuntos de suma cero está en el README de ese directorio, que cita a Atomicium.
- **Capas densas:**
  - $p=47$, $38\le|A|\le46$: z66cvq.
  - $p=53$, $44\le|A|\le52$: s5rq2u.
  - rolottr/erdos-475-dense-p47-p59-p61 (25-12-2026, 07:11 UTC): $p=59$ con $50\le|A|\le58$, y **$p=61$ con $52\le|A|\le60$**.
  - Para todo primo: $|A|=p-4$ y $|A|=p-5$ (hx29xm), $|A|=p-6$ (bw8ege, en Lean) y $|A|\ge p-4$ (j4u5dp, en Lean).
- **No encontré $p=61$ completo (ni $p=59$).** Busqué en:
  - los 10 envíos de #475 en este sitio, el último del 23-12;
  - MathMining y la wiki de plasma-ai/erdos;
  - GitHub: repositorios «erdos 475», «graham rearrangement» y «graham rearrangement 61», y las cuentas de Cameron-Lyons (último cambio en el directorio de #475: 05-12), rolottr, jartox11, backlands420, davidbp87-droid y otras;
  - arXiv y una búsqueda web.

## 3. Resultados

### Teorema (a)+(d)

Para $p=61$, todo $A\subseteq\mathbb F_{61}^\times$ tiene una ordenación válida.

### Lema finito (d)

Sean $A\in\mathcal F_A$ y $B\in\mathcal F_B$ con $|A|+|B|\le54$. Entonces existe $i\in\{0,\dots,4\}$ tal que $A$ tiene un camino en $U_i$ y $B$ tiene un camino en $W_i$, **salvo** en 40 pares. En todos ellos $B=B^*:=N_1$, y $A$ es uno de 40 conjuntos explícitos de tamaño 3 a 7.
- 10 de esos 40 conjuntos $A$ contienen a $-1$, y esos pares no pueden aparecer (lema 3).
- Para los otros 30, el conjunto $A\cup N\cup\{-1\}$, de suma cero y tamaño 34 a 38, tiene una ordenación válida explícita, que figura en `datos/`.

Tamaños de las familias: $|\mathcal F_A|=17\,602\,410$ y $|\mathcal F_B|=35\,205\,289$.

### Capas densas (d), ya publicadas

Todo $A$ con $54\le|A|\le59$ tiene una ordenación válida. Aquí $A$ es el complemento de $k=1,\dots,6$ residuos, y basta tratar una ordenación por órbita bajo multiplicación por $\mathbb F_{61}^\times$. El caso $|A|=60$ tiene una ordenación explícita. rolottr ya lo había publicado para $52\le|A|\le60$. Lo recalculo con dos programas propios para que la prueba no dependa de ese resultado.

**Lo nuevo es** que #475 queda demostrado para el primo $p=61$, es decir, para los $2^{60}$ subconjuntos de $\mathbb F_{61}^\times$. Hasta ahora, en $p=61$ solo estaban comprobadas las capas $|A|\ge52$ (rolottr) y los rangos generales ($|A|\le12$ y $|A|\ge p-6$), y el mayor primo completo publicado era $p=53$ (Cameron Lyons). El método base es el de Cameron Lyons para $p=53$. Lo que cambia aquí:
- la intersección de patrones solo se exige a los pares con $|A|+|B|\le54$, y el resto lo cubren las capas densas;
- se usan 5 particiones, porque con 3 (al azar u optimizadas por búsqueda local) no conseguí la intersección;
- quedan 30 excepciones, que se ordenan directamente.

## 4. Pruebas

**Lema 1 (reducción a suma cero; (a), README de Cameron-Lyons/formal-math-lab).** Supongamos que todo $S\subseteq\mathbb F_p^\times$ con $\sum S=0$ y $|S|\le m+1$ tiene una ordenación válida. Entonces todo $T\subseteq\mathbb F_p^\times$ con $|T|\le m$ también la tiene.

*Prueba.* Sea $s=\sum T$. Si $s=0$, ya está.

Si $s\ne0$, sea $X=T\cup\{0\}$. Hay algún $a\in X$ con $a-s\notin X$. Si no lo hubiera, $X$ sería cerrado por $x\mapsto x-s$, y por tanto unión de clases de $\langle s\rangle=\mathbb F_p$. Entonces $T=\mathbb F_p^\times$, cuya suma es $0$, contra la hipótesis. Pongo $b=a-s$. Como $b\notin X$, se tiene $b\ne0$ y $b\notin T$. Defino
$$S=\begin{cases}(T\setminus\{a\})\cup\{b\} & \text{si } a\ne0,\\ T\cup\{b\} & \text{si } a=0.\end{cases}$$
Entonces $\sum S=0$ y $|S|\le|T|+1$.

Sea $c_1,\dots,c_k$ una ordenación válida de $S$, con sumas parciales $\sigma_1,\dots,\sigma_k=0$. Una rotación cíclica que empiece tras la posición $j$ tiene sumas parciales $\sigma_i-\sigma_j$. Son las mismas $\sigma_i$ trasladadas, así que siguen siendo distintas. Puedo suponer entonces que $c_1=b$.
- Si $a\ne0$, cambio $c_1$ por $a$. Todas las sumas parciales se trasladan en $a-b=s$, siguen distintas, y la sucesión obtenida ordena $T$.
- Si $a=0$, la sucesión $0,c_2,\dots,c_k$ tiene sumas parciales distintas. Al quitar el $0$ inicial queda una ordenación de $T$ cuyas sumas parciales son un subconjunto de esas. $\square$

**Lema 2 (pegado; (a), Cameron Lyons).** Sean $A\in\mathcal F_A$ y $B\in\mathcal F_B$ con $A\cap(-B)=\emptyset$. Si $A$ tiene un camino en $U_i$ y $B$ tiene un camino en $W_i$, entonces $A\cup(-B)$ tiene una ordenación válida.

*Prueba.* Sean $a_1,\dots,a_r$ el camino de $A$, con sumas $u_1,\dots,u_{r-1}\in U_i$ y $u_r=1$, y $b_1,\dots,b_q$ el de $B$, con sumas $v_1,\dots,v_{q-1}\in W_i$ y $v_q=1$. Tomo la ordenación
$$a_1,\dots,a_r,\,-b_q,\,-b_{q-1},\dots,-b_1.$$
Sus sumas parciales son $u_1,\dots,u_{r-1},\,1,\,v_{q-1},\dots,v_1,\,0$. Los conjuntos $U_i$, $W_i$, $\{0\}$ y $\{1\}$ son disjuntos, así que todas esas sumas son distintas. $\square$

**Lema 3 (normalización; (a), Cameron Lyons).** Sea $S\subseteq\mathbb F_{61}^\times$ no vacío con $\sum S=0$. Entonces existe $c\ne0$ tal que $cS=A\sqcup(-B)$ con $A\in\mathcal F_A$, $B\in\mathcal F_B$ y $|A|+|B|=|S|$. En particular nunca se tienen a la vez $-1\in A$ y $1\in B$.

*Prueba.* Sea $t=\sum(S\cap Q)$.

Primero me aseguro de que $t\in Q$, o de que $t=0$ con $S\cap Q\ne\emptyset$. Si no ocurre, cambio $S$ por $2S$. Como $2\in N$, la multiplicación por 2 intercambia $Q$ y $N$, y la nueva $t$ es $\sum 2(S\cap N)=-2t$:
- si $t\in N$, entonces $-2t\in Q$, porque $-1\in Q$;
- si $t=0$ y $S\cap Q=\emptyset$, entonces $S\subseteq N$ no es vacío, así que $2S\subseteq Q$ no es vacío y la nueva $t$ es $0$.

Pongo $X=S\cap Q$ e $Y=-(S\cap N)\subseteq N$. Así $S=X\sqcup(-Y)$ y $\sum X=\sum Y=t$.

Si $t=0$, entonces $|X|\ge2$, porque un solo elemento no nulo no suma $0$. Tomo $a\in X$ y paso a $(X\setminus\{a\},\,Y\cup\{-a\})$. La unión $X\sqcup(-Y)$ no cambia, y ahora las dos partes suman $-a\in Q$.

En todos los casos $t\in Q$. Con $c=t^{-1}\in Q$, pongo $A=cX\subseteq Q$ y $B=cY$. Se tiene $B\subseteq N\cup\{1\}$, porque el único elemento de $Y$ que puede no estar en $N$ es $-a$, y $c(-a)=1$. Además $\sum A=\sum B=1$. Como $cS=A\cup(-B)$ es un conjunto de $|S|$ elementos, $A\cap(-B)=\emptyset$. $\square$

**Prueba del teorema.**
- Si $|T|\ge54$, $T$ está en las capas densas o es $\mathbb F_{61}^\times$, y se usa el cálculo de §5.
- Si $|T|\le53$, por el lema 1 basta ordenar cada $S$ con $\sum S=0$ y $|S|\le54$. Por el lema 3, $cS=A\sqcup(-B)$ con $|A|+|B|\le54$. Por el lema finito hay dos casos:
  - existe $i$ con un camino de $A$ en $U_i$ y uno de $B$ en $W_i$, y el lema 2 ordena $cS$;
  - $B=B^*$ y $A$ es uno de los 40 conjuntos. Como $-B^*=N\cup\{-1\}$ y $A\cap(-B^*)=\emptyset$, se tiene $-1\notin A$, así que $A$ es uno de los 30, y $cS=A\cup N\cup\{-1\}$ tiene una ordenación explícita.

Multiplicar por $c^{-1}$ conserva la validez, así que $S$ también queda ordenado. $\square$

## 5. Método y comprobaciones

El lema finito solo usa caminos **encontrados y reproducidos**. Si un programa no encuentra un camino, el lema se vuelve más exigente, pero nunca falso.

1. **Programa 1** (`lemma61_a.c`, C). Enumera $\mathcal F_A$ y $\mathcal F_B$ por encuentro a mitad de camino. Para cada conjunto y cada partición busca un camino con una DFS aleatorizada sobre máscaras de bits: semilla fija, hasta 6–10 reinicios y un límite de nodos. Cada camino encontrado se reproduce con una rutina aparte antes de contarlo. Guarda la clave (tamaño, patrón $I\subseteq\{0,\dots,4\}$) y comprueba todos los pares de claves con tamaños que suman como mucho 54. Resultado: hay 5 pares de claves sin intersección, todos con $B^*$ (patrón $\{3,4\}$) y conjuntos $A$ de patrón $\{0,1,2\}$ y tamaños 3–7. Son $3+8+16+11+2=40$ conjuntos. Todos los conjuntos de las dos familias tienen camino en al menos 2 de las 5 particiones. Tardó unos 13 min con 1 hilo.
2. **Programa 2** (`lemma61_b.c`, C, escrito por separado). Calcula $Q$ por el criterio de Euler. Recorre los $2^{30}$ subconjuntos de $Q$ y los $2^{31}$ de $N_1$ con un código Gray y la suma acumulada. Busca con *backtracking* iterativo y un orden de prioridad aleatorio, y reproduce cada camino con otra rutina.
   - Cuenta las mismas familias: $17\,602\,410$ y $35\,205\,289$ conjuntos.
   - Sus violaciones son **exactamente las mismas** que las del programa 1: 5 pares de claves, todos con $B^*$ (patrón $\{3,4\}$), y los mismos 40 conjuntos $A$. Tardó unos 25 min con 1 hilo.
   - Las cuentas por (tamaño, patrón) de los dos programas coinciden salvo en 6 claves de tamaño 14, 27 y 29. Ahí uno de los dos encontró un camino más en algún conjunto.
   - Los dos programas dan que todo $A\in\mathcal F_A$ tiene camino en al menos 3 de las 5 particiones, y todo $B\in\mathcal F_B$ en al menos 2.
   - Una primera versión del programa 2 no encontró el camino de $B^*$ en $W_3$, que tiene que usar los 30 elementos de $W_3$. Por eso la versión final busca con más esfuerzo (200 reinicios) cuando el camino debe llenar la región.
3. **Programa 3** (`exceptional61.py`, Python, sin azar).
   - Calcula por búsqueda exhaustiva el patrón exacto de los 45 978 conjuntos $A\in\mathcal F_A$ con $|A|\le7$. Las cuentas por (tamaño, patrón) coinciden con las del programa 1.
   - Exactamente 40 de ellos no tienen camino ni en $U_3$ ni en $U_4$. $B^*$ solo puede tener camino en $W_3$ o $W_4$, porque $|W_0|,|W_1|,|W_2|<30=|B^*|-1$, y el programa da caminos explícitos en los dos.
   - Ordena directamente los 30 conjuntos $A\cup N\cup\{-1\}$ con $-1\notin A$ y comprueba cada ordenación con la definición.
   - Da una ordenación válida de $\mathbb F_{61}^\times$.
4. **`famcount61.py`.** Cuenta por programación dinámica $|\mathcal F_A|$ y $|\mathcal F_B|$ por tamaños, y coincide con el programa 1 en cada tamaño.
5. **Capas densas.** Las calculo con dos programas escritos por separado, ambos con búsqueda aleatorizada, respaldo exhaustivo y comprobación independiente de cada ordenación:
   - `gen_a.c`: collares en el espacio de exponentes de la raíz primitiva 2, con el algoritmo FKM;
   - `gen_b.c`: subconjuntos por el truco de Gosper y representante canónico de cada rotación.

   Para $k=1..6$ ambos dan $1,30,571,8135,91026,834472$ órbitas, y la suma de sus tamaños es $\binom{60}{k}$ ($60$; $1770$; $34220$; $487635$; $5\,461\,512$; $50\,063\,860$). Ninguno da fallos. Para $k=6$, el número de órbitas coincide con la tabla de rolottr. Comprobaciones previas de estos programas:
   - coinciden con las cuentas de Burnside en todas las capas de $p\in\{13,17,19,23,29\}$;
   - una fuerza bruta literal sin simetría (`brute_small.py`) no da fallos para $p\le13$;
   - en $p=53$, $k=9$, ambos dan $70\,751\,450$ órbitas, con suma de tamaños $3\,679\,075\,400=\binom{52}{9}$.
6. **De extremo a extremo** (`endtoend61.py`, Python). Toma conjuntos $T$ al azar y aplica la cadena completa: lema 1, lema 3, búsqueda de una partición común, lema 2 y deshacer los cambios. Comprueba la ordenación final con la definición.
   - Datos de prueba: 1000 conjuntos al azar de tamaños 1 a 53, más los 30 conjuntos excepcionales multiplicados por unidades al azar.
   - Resultado: 1030 ordenaciones válidas, 0 inválidas.
   - Solo 3 veces no hubo partición común. Las 3 fueron con $B=N_1$, y la vía directa las resolvió.
   - Que haya 3 y no 30 se explica porque la normalización elige el elemento que mueve. Según cuál mueva, el mismo $S$ da otros pares $(A,B)$.
7. Las particiones salieron de una búsqueda local (`opt2.c`) que minimiza los conjuntos pequeños con pocos éxitos. Esa búsqueda no forma parte de la prueba.
8. **Comprobación independiente** (Claude Opus 5.5, programas propios escritos sin leer los anteriores; `codigo/comprobacion_independiente*`, salida en `datos/comprobacion_independiente.txt`):
   - Recorrí de nuevo $\mathcal F_A$ y $\mathcal F_B$ completas: código Gray, DFS aleatorizada con reinicios y búsqueda exhaustiva en los casos pequeños, y cada camino encontrado se vuelve a recorrer. Salen $|\mathcal F_A|=17\,602\,410$ y $|\mathcal F_B|=35\,205\,289$. Todo $A$ funciona en al menos 3 particiones y todo $B$ en al menos 2.
   - El único par de patrones disjuntos con $|A|+|B|\le54$ es (patrón 7, patrón 24), con $B=N\cup\{1\}$. Los $A$ afectados son exactamente los 40 conjuntos de `programa3_excepciones.txt`, 10 de ellos con $-1$.
   - Comprobé con la definición las 30 ordenaciones directas, los dos caminos de $B^*$ y la ordenación de $\mathbb F_{61}^\times$.
   - Capas densas: para $k=1,\dots,6$ residuos omitidos encontré una ordenación válida de un representante de cada órbita bajo multiplicación ($1+30+571+8135+91\,026+834\,472$ órbitas; los tamaños de órbita suman $\binom{60}{k}$) y la comprobé.
   - Releí los lemas 1, 2 y 3 y el paso de pegado.

## 6. Qué queda abierto

- #475 en general. Siguen sin comprobar los primos $p=59$ y $p\ge67$ hasta el umbral no explícito de Pham–Sauermann.
- En $p=59$ solo se sabe $|A|\ge50$. Como $59\equiv3\pmod4$, $-1\notin Q$ y esta normalización no sirve tal cual.
- El lema finito está comprobado con programas en C y Python, no en un asistente de pruebas.

## 7. Reproducir

```
cc -O3 -march=native -o lemma61_a lemma61_a.c && ./lemma61_a particiones_p61.txt 54
cc -O3 -march=native -o lemma61_b lemma61_b.c && ./lemma61_b particiones_p61.txt 54
python3 exceptional61.py particiones_p61.txt
python3 famcount61.py programa1_lema_L54.txt
cc -O3 -march=native -o gen_a gen_a.c && for k in 1 2 3 4 5 6; do ./gen_a 61 $k 100000; done
cc -O3 -march=native -o gen_b gen_b.c && for k in 1 2 3 4 5 6; do ./gen_b 61 $k 100000; done
python3 endtoend61.py particiones_p61.txt 1000 2 programa3_excepciones.txt
```
Las salidas están en `datos/`. Los programas 1 y 2 ejecutan la búsqueda de caminos unas $2{,}6\cdot10^8$ veces, y tardaron unos 13 y 25 min con un hilo.
