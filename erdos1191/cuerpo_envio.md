# Erdős #1191: valores exactos $\rho_{30},\rho_{31},\rho_{32}$ del perfil cuadrático de reglas de Golomb (y confirmación independiente de $\rho_{28},\rho_{29}$)

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos1191 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional. **No** responde a ninguna de las dos preguntas de #1191 (conjuntos de Sidon infinitos). Amplía de $n=29$ a $n=32$ la tabla exacta pública de $\rho_n$.

## 1. Enunciado y notación

Una *regla de Golomb* con $n+1$ marcas es una sucesión de enteros $0=b_0<b_1<\dots<b_n$ cuyas diferencias $b_j-b_i$ ($i<j$) son todas distintas; es lo mismo que el segmento inicial, trasladado, de un conjunto de Sidon. El informe de este sitio sobre #1191 (28-07-2026) define el perfil finito

$$\rho_n=\min_{0=b_0<\dots<b_n\ \text{Golomb}}\ \max_{1\le k\le n}\frac{b_k}{k^2}$$

(es su $\Lambda_n(0)$). Mide cuánto hay que ensanchar la envolvente $b_k\le \rho k^2$ para que quepa una regla de Golomb cuyos prefijos sean *todos* densos. Escribo $t(m)=m(m+1)/2$.

## 2. Qué se sabía (búsqueda del 25-12-2026)

- **Envío esybn7 de DerFredy** (25-12-2026, VERIFIED; lo vi después de escribir esto): $\rho_{28}=61/49$ y $\rho_{29}=495/392$. Coinciden con mis valores, y su recuento de nodos para $n=29$ (341 376 156) es el mío más 1, como en todas las filas anteriores (los recuentos públicos cuentan la raíz). La tabla pública termina ahora en $n=29$, y lo nuevo de este envío empieza en $n=30$.
- **Informe del sitio** (/report/1191, 28-07-2026): reducción de #1191 a los perfiles $\Lambda_n(d)$, la tabla exacta $\rho_1,\dots,\rho_{21}$ ($\rho_n=1$ para $n\le 12$, …, $\rho_{21}=147/128$) y los recuentos de nodos de sus búsquedas exhaustivas.
- **Envío httr89 de DerFredy** (24-12-2026, VERIFIED; repositorio `derfredy/erdos-problems`, carpeta `problems/1191-rho-ladder`): $\rho_{22}=147/128$, $\rho_{23}=94/81$, $\rho_{24}=341/288$, $\rho_{25}=695/576$, $\rho_{26}=206/169$, $\rho_{27}=149/121$, con recuentos de nodos. La tabla pública termina en $n=27$.
- **Envío rfgytn de David Balsa** (21-12-2026): otro perfil ($b_k\le k^2\log_2(2k)$ hasta $n=700$). No trata $\rho_n$.
- **No encontré** ningún valor de $\rho_n$ con $n\ge 28$. Busqué en: los envíos y el informe del sitio para #1191; las filas de MathMining (dos envíos, los citados); el repositorio de DerFredy (ficheros `data/exact` y `data/ladder`: solo $n\le 27$; último commit sobre #1191 el 24-12); GitHub, repositorios con «erdos 1191» y los repositorios recientes de rolottr, davidbp87-droid, backlands420, jartox11, Aleznox, Javilop y viftode4 (ninguno trata $\rho_n$); búsqueda de código en GitHub de «495/392» y «1013/784» (solo ficheros ajenos al tema: escalas musicales y modelos 3D), «185/144» y «rho_28» junto a «golomb» (0 resultados); para «885/676» y «61/49» GitHub respondió 429 (límite de la búsqueda de código) y no reintenté; la wiki de plasma-ai/erdos (#1191 abierto, sin reclamaciones); los issues de teorth/erdosproblems (el #511 enlaza A005282, A003022 y A143824, que son otras sucesiones). Una búsqueda sin resultados no prueba que no exista.

## 3. Resultados

### Resultado 1 (d): valores exactos nuevos

| $n$ | $\rho_n$ | decimal | alcanzado en $k$ | $L_n$ | nodos del certificado (UNSAT) | nodos de la búsqueda del valor |
|---|---|---|---|---|---|---|
| 28 | $61/49$ | 1,244898 | 28 | $778/625$ | 85 415 930 | 146 918 479 |
| 29 | $495/392$ | 1,262755 | 28 | $101/80$ | 341 376 155 | 482 085 093 |
| 30 | $185/144$ | 1,284722 | 12 | $289/225$ | 1 478 610 157 | 1 612 149 123 |
| 31 | $1013/784$ | 1,292092 | 28 | $31/24$ | 2 390 773 375 | 3 453 759 106 |
| 32 | $885/676$ | 1,309172 | 26 | $1101/841$ | 7 506 935 350 | 10 557 625 012 |

Las filas $n=28$ y $29$ ya son públicas (DerFredy, esybn7); aquí son una comprobación independiente. «Alcanzado en $k$» son los índices del testigo con $b_k/k^2=\rho_n$. $L_n$ es el mayor número de la forma $m/k^2$ ($k\le n$) menor que $\rho_n$, para poder comparar con el formato de las tablas públicas. «Nodos» es el número de prefijos $(b_1,\dots,b_k)$, $k\ge1$, que visita la búsqueda exhaustiva que demuestra $\rho_n\ge$ el valor dado.

**Lo nuevo es** la lista de valores exactos $\rho_{30}=185/144$, $\rho_{31}=1013/784$ y $\rho_{32}=885/676$, con sus testigos y sus certificados exhaustivos: la tabla pública (informe del sitio hasta $n=21$, DerFredy hasta $n=29$) terminaba en $n=29$. **No es nuevo** nada de lo que hay para $n\le 29$: lo recalculo solo como control, y coincide. $\rho_{28}$ y $\rho_{29}$ los publicó DerFredy el mismo día que hice mis cálculos. Tampoco son nuevos la definición de $\rho_n$, la reducción de #1191 a estos perfiles ni el método de búsqueda en profundidad, que son del informe del sitio y de DerFredy. La única diferencia de método es menor: el certificado de la cota inferior es directo (lema 2) y no necesita el argumento del «hueco» en $S_n$.

Los testigos, completos, están en `datos/tabla.txt`. Los de los valores nuevos son:

- $n=28$: `0 1 3 8 14 23 33 49 67 91 112 129 169 205 234 277 304 308 358 427 455 502 597 636 697 768 824 884 976`
- $n=29$: `0 1 3 11 17 24 29 56 75 97 117 132 157 166 216 270 318 355 388 453 500 536 579 623 704 781 811 901 990 1028`
- $n=30$: `0 1 3 8 12 18 37 60 76 103 116 154 185 215 250 282 304 337 411 425 474 560 606 630 650 795 866 913 993 1046 1156`
- $n=31$: `0 1 5 7 15 24 42 45 76 102 122 138 185 196 228 250 309 358 397 425 450 560 615 644 694 797 853 886 1013 1085 1158 1224`
- $n=32$: `0 1 4 9 11 30 43 55 70 103 126 150 178 200 214 263 279 368 406 426 504 510 591 628 747 792 885 902 920 1036 1136 1222 1331`

### Resultado 2 (d): control con todo lo público

Los mismos programas dan, para $13\le n\le 27$, exactamente los valores públicos. Además el recuento de nodos de cada búsqueda exhaustiva es el publicado menos 1 (los recuentos públicos cuentan la raíz): 619, 698, 2 036, 3 966, 4 197, 27 009, 39 536, 128 629, 350 809 para $n=13,\dots,21$ (informe del sitio: 620, …, 350 810) y 675 612, 2 320 412, 8 249 957, 16 236 205, 40 119 673 para $n=23,\dots,27$ (DerFredy: 675 613, …, 40 119 674).

## 4. Pruebas de los lemas

**Lema 1 (a) (monotonía).** $\rho_n\le\rho_{n+1}$. *Prueba.* Quitar la última marca de una regla de Golomb con $n+2$ marcas da una con $n+1$ marcas y el máximo de $b_k/k^2$ no crece. $\square$

**Lema 2 (a) (certificado de la cota inferior).** Sea $V>0$ racional y $U_k=\lceil Vk^2\rceil-1$. Si no existe ninguna regla de Golomb $0=b_0<\dots<b_n$ con $b_k\le U_k$ para todo $k$, entonces $\rho_n\ge V$. *Prueba.* Para enteros, $b_k\le U_k$ equivale a $b_k<Vk^2$. Si $\rho_n<V$, la regla que alcanza el mínimo cumple $b_k/k^2<V$ para todo $k$. $\square$

Así, $\rho_n=V$ queda probado por (i) un testigo con $\max_k b_k/k^2=V$ y (ii) una búsqueda exhaustiva sin solución para la envolvente $U_k=\lceil Vk^2\rceil-1$.

**Lema 3 (a) (única poda).** En una regla de Golomb, $b_j-b_k\ge t(j-k)$ para $k<j$. Por tanto, si $b_i\le U_i$ para todo $i$, entonces $b_k\le h_k:=\min_{j\ge k}\,(U_j-t(j-k))$. *Prueba.* Los $j-k$ huecos consecutivos entre $b_k$ y $b_j$ son enteros positivos distintos (son diferencias de la regla), así que suman al menos $1+2+\dots+(j-k)$. $\square$

**Lema 4 (a) (corrección de la búsqueda con máscaras de bits, programa `rhoF.c`).** Con las marcas $b_0<\dots<b_k=p$ colocadas, sean $\mathrm{list}=\{p-b_i:i<k\}$, $\mathrm{dist}=\{b_j-b_i:i<j\le k\}$ y $\mathrm{comp}=\{o\ge1:\ p+o-b_i\in\mathrm{dist}\text{ para algún }i\le k\}$. Añadir la marca $p+o$ conserva la propiedad de Golomb si y solo si $o\notin\mathrm{comp}$ (las diferencias nuevas $p+o-b_i$ son distintas entre sí, así que solo pueden chocar con $\mathrm{dist}$). Al pasar a $p'=p+s$: $\mathrm{list}'=(\mathrm{list}+s)\cup\{s\}$, $\mathrm{dist}'=\mathrm{dist}\cup\mathrm{list}'$ y $\mathrm{comp}'=(\mathrm{comp}-s)\cup\mathrm{dist}'$. *Prueba de la última igualdad.* $o\in\mathrm{comp}'$ significa $p'+o-b_i\in\mathrm{dist}'$ para algún $i\le k+1$. Para $i=k+1$ es $o\in\mathrm{dist}'$. Para $i\le k$: o bien $p+(o+s)-b_i\in\mathrm{dist}$, es decir $o+s\in\mathrm{comp}$; o bien $p'+o-b_i=p'-b_j$ con $j\le k$, es decir $o=b_i-b_j>0$, que está en $\mathrm{dist}\subseteq\mathrm{dist}'$. $\square$ Las máscaras tienen $64\cdot 28=1792$ bits y el programa se niega a ejecutarse si $U_n+64\ge1792$, de modo que los desplazamientos no pierden ningún bit relevante.

## 5. Método y comprobaciones

Para cada $n$: (1) `rhoF` en modo 2 (ramificación y poda: empieza con la cota $3/2$ y cada regla encontrada baja la cota a su propio valor) propone el valor $V$ y un testigo; (2) el certificado es una ejecución aparte de `rhoF` en modo 1, que recorre todo el árbol de la envolvente $U_k=\lceil Vk^2\rceil-1$ con la poda del lema 3 y nada más, y responde UNSAT. El modo 2 no forma parte de la prueba.

Comprobaciones:

1. **Testigos**: `check_witness.py` (Python, fracciones exactas, no comparte código con las búsquedas) comprueba para cada $n$ de 13 a 32 que el testigo es estrictamente creciente, que sus $n(n+1)/2$ diferencias son distintas y que $\max_k b_k/k^2$ es exactamente el valor de la tabla.
2. **Segundo programa**: `rhoA.c`, escrito antes y aparte (coordenadas absolutas, mapa de diferencias usadas, comprobación explícita de cada diferencia; sin máscaras desplazadas), repite las búsquedas exhaustivas. Con la misma poda (lema 3; opción `TMAX=0`) debe visitar exactamente el mismo árbol. Resultado: `rhoA` responde UNSAT para $n=28,29,30,31,32$ con exactamente los mismos recuentos de nodos que `rhoF` (85 415 930; 341 376 155; 1 478 610 157; 2 390 773 375; 7 506 935 350). Registro en `datos/indep.log`.
3. **Fuerza bruta literal**: `brute.py` (Python, fracciones, sin envolvente precalculada ni poda del lema 3) recalcula $\rho_n$ para $1\le n\le 19$: coincide con la tabla pública.
4. **Control externo**: resultado 2 (valores y recuentos de nodos públicos para $13\le n\le 27$).
5. **Controles**: para cada $n$ de 28 a 32, `rhoF` en modo 0 con la cota $\rho_n$ (envolvente $\lfloor \rho_n k^2\rfloor$) responde SAT tras 23 549 693, 144 299 747, 218 499 784, 1 967 842 429 y 4 778 357 448 nodos, y en modo 1 responde UNSAT: el programa distingue la cota del valor inmediatamente inferior (`datos/sat0.log`).
6. **Revisión adversaria**: releí la definición del informe (el máximo es sobre $1\le k\le n$ y $b_0=0$); comprobé que $U_k$ se calcula con aritmética entera de 64 bits sin desbordamiento ($mk^2<10^{7}$); y que el modo 1 no usa nada del modo 2.
7. **Tercer programa** (Claude Opus 5.5, `codigo/comprobacion_independiente.c`, escrito aparte a partir solo de la definición y del lema 3). Repite las búsquedas exhaustivas de $n=13$ a $32$ con la envolvente estricta: responde UNSAT en todos los casos con exactamente los mismos recuentos de nodos que `rhoF` y `rhoA` (para $n=32$, 7 506 935 350 nodos en 503 s). Con la envolvente no estricta encuentra una regla para $n=28,\dots,32$, con los mismos recuentos de nodos que el control 5. Para $13\le n\le25$ coincide también con los recuentos públicos. Registro en `datos/comprobacion_independiente.log`.

Límites: los certificados son computacionales (d). No hay formalización en un asistente de pruebas. Cada certificado se ha obtenido con tres programas distintos, en una sola máquina (Apple arm64, clang); los tres son deterministas y de un solo hilo.

## 6. Qué queda abierto

Todo #1191. (b) Por el teorema de Erdős citado en el informe del sitio ($\limsup a_k/(k^2\log k)>0$ para todo conjunto de Sidon infinito), $\rho_n\to\infty$, pero estos datos (de $1$ en $n\le12$ a $1,309172$ en $n=32$) no dicen nada sobre la velocidad. El coste del certificado crece aproximadamente por un factor entre 1,6 y 4,3 por cada $n$; con este método $n\ge 33$ pide horas de cálculo.

## 7. Reproducir

```
cc -O3 -march=native -DW=28 -o rhoF codigo/rhoF.c
cc -O3 -march=native -o rhoA codigo/rhoA.c
python3 codigo/check_witness.py datos/tabla.txt        # testigos
./rhoF 28 61 49 1        # UNSAT, 85415930 nodos (unos 5 s)
./rhoF 28 61 49 0        # SAT, imprime un testigo
./rhoA 28 61 49 1 0      # segundo programa: UNSAT, mismos nodos
cc -O3 -o ci codigo/comprobacion_independiente.c && ./ci 28 61 49 1   # tercer programa: UNSAT
python3 codigo/brute.py 19
python3 codigo/ladder.py 13 27 1                       # tabla pública, unos 10 s
python3 codigo/ladder.py 28 32 149/121             # n=28..32 (nuevos: 30, 31, 32)
```

Argumentos de `rhoF n m q modo`: modo 0 decide $b_k\le\lfloor (m/q)k^2\rfloor$; modo 1 decide $b_k\le\lceil (m/q)k^2\rceil-1$; modo 2 minimiza. Los registros de las ejecuciones están en `datos/`.
