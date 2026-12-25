# Erdős #1109: valores exactos $a(68)=3311$, $a(69)=3335$, $a(70)=3359$, $a(71)=3543$ y $a(72)=3623$ de OEIS A392165

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos1109 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional (valores exactos finitos). **No** dice nada sobre el crecimiento de $f(N)$, que es lo que pregunta el problema. Los conjuntos que alcanzan estos valores ya eran públicos; lo nuevo es la prueba de que no se puede hacer mejor.

## 1. Enunciado y notación

$f(N)$ es el mayor tamaño de un $A\subseteq\{1,\dots,N\}$ tal que todo $a+b$ con $a,b\in A$ (incluido $a=b$, es decir, cada $2a$) es libre de cuadrados. Erdős y Sárközy preguntan si $f(N)\le N^{o(1)}$, o incluso $f(N)\le(\log N)^{O(1)}$. Escribo $a(k)=\min\{N: f(N)\ge k\}$ (OEIS A392165). Un «$k$-conjunto» es un $A$ válido con $|A|=k$.

## 2. Qué se sabía (búsqueda del 25-12-2026)

- **OEIS**: A392164 ($f(N)$) tiene b-file hasta $N=3065$, y A392165 hasta $a(66)=3065$ (términos 1–65 de Leandre Jack, el 66 de Kevin Russell). Leandre Jack (GitHub `leandrejack-afk/erdos-computations`) da $f(N)$ exacto para $N\le3000$; este sitio, hasta $N=2000$ (/day/1109-squarefree-sumset); el «Erdős Frontier Atlas» (`techno-optimist`), $a(66)=3065$; Yi Yu (Zenodo 25014738) recalcula $f(N)$ para $N\le500$ y da cotas inferiores para $N$ grandes, como $f(10^4)\ge110$.
- **$a(67)$**: Nicolás Iglesias (envío a9nfdd, VERIFIED como cota) da un 67-conjunto con máximo 3173, así que $a(67)\le3173$. Su repositorio `nicogarrr/erdos-1109-squarefree` (carpeta `exact-3173`, 21-12-2026) afirma además $a(67)=3173$ con dos búsquedas exhaustivas que usan $a(66)=3065$; el sitio no revisó esa parte. **Aquí lo reproduzco; no es nuevo.**
- **Cotas superiores** (conjuntos explícitos): David Balsa (envío tiw6gy) da un 68-conjunto con máximo 3311, luego $a(68)\le3311$. Bitmatico (envío htpmhe, Zenodo 25579424) da $k$-conjuntos para $k=69,\dots,100$, con $a(69)\le3335$, $a(70)\le3359$, $a(71)\le3543$, $a(72)\le3623$, …, y dice expresamente que ninguna de esas cotas se afirma óptima.
- **rolottr** (`rolottr/erdos-1109-squarefree-records`, GitHub, creado el 25-12-2026 a las 07:01 UTC, mientras preparaba este envío): conjuntos explícitos que mejoran las cotas de Yi Yu ($f(10^4)\ge115$, $f(3\cdot10^4)\ge169$, $f(10^5)\ge255$) y cotas superiores $a(k)\le M(k)$ para $101\le k\le255$. Son cotas superiores en otro rango; no da ningún valor exacto ni ninguna cota inferior de $a(k)$ para $k\ge67$, y cita $a(67)\le3173$ y $a(68)\le3311$ solo como cotas.
- **Cotas inferiores** para $k\ge68$: solo la trivial $a(k)\ge a(k-1)+4$ (lema 3), que Bitmatico usa con $a(66)=3065$: $a(k)\ge3065+4(k-66)$, es decir $a(68)\ge3073$, …, $a(72)\ge3089$ (con el $a(67)=3173$ afirmado, $a(68)\ge3177$).
- **No encontré** ningún valor exacto de $a(k)$ para $k\ge68$ ni de $f(N)$ para $N>3173$. Busqué en: los cinco envíos de #1109 de este sitio y su página /day; las filas de MathMining (`data.json` de dotcsv/mathmining, 25-12-2026: solo esos cinco envíos); la wiki de plasma-ai/erdos (#1109 abierto, reclamaciones solo de Erdős–Sárközy y Konyagin); los b-files de A392164 y A392165 y búsquedas OEIS de términos consecutivos (3065, 3173, 3311, 3335, 3359: nada); GitHub (repositorios «erdos 1109», «squarefree sumset», «1109 squarefree»; búsqueda de código de «A392165», con los 550 resultados revisados por repositorio, y de «squarefree 3311 3335»; los repositorios de rolottr, davidbp87-droid, backlands420, jartox11, Aleznox, Javilop, viftode4, Danzper, nicogarrr, Bitmatico, techno-optimist y leandrejack-afk); issues de teorth/erdosproblems (#203) y de 1337isnot1337/solved-conjectures (#1226, trabajo analítico sin valores exactos); Zenodo («Erdos 1109», «squarefree sumset», «A392165»: solo 25579424 y 25014738); arXiv («squarefree» con «sumset» o «pairwise sums»: nada pertinente).

Lo nuevo es la cota inferior que hace óptimos esos conjuntos públicos: $f(3310)=67$, $f(3334)=68$, $f(3358)=69$, $f(3542)=70$ y $f(3622)=71$. Con los conjuntos públicos esto da $a(68)=3311$, $a(69)=3335$, $a(70)=3359$, $a(71)=3543$ y $a(72)=3623$, y el valor exacto de $f(N)$ para todo $N\le3623$ (antes: $N\le3065$ publicado y $N\le3173$ afirmado en un repositorio). Los conjuntos (de Balsa y de Bitmatico, y los que encuentran mis programas) no son nuevos como cotas superiores.

## 3. Resultados

### Resultado 1 (d): cinco términos nuevos de A392165

| $k$ | $a(k)$ | cota inferior (A y B) | conjunto que alcanza $a(k)$ |
|---|---|---|---|
| 67 | 3173 (ya afirmado; reproducido) | $f(3172)\le66$ | Iglesias (a9nfdd); B encuentra el mismo |
| 68 | **3311** | $f(3310)\le67$ | Balsa (tiw6gy) |
| 69 | **3335** | $f(3334)\le68$ | Bitmatico (htpmhe); A encuentra Balsa $\cup\{3335\}$ |
| 70 | **3359** | $f(3358)\le69$ | Bitmatico (htpmhe); A encuentra Balsa $\cup\{3335,3359\}$ |
| 71 | **3543** | $f(3542)\le70$ | Bitmatico (htpmhe); A encuentra otro distinto (`datos/testigos.txt`) |
| 72 | **3623** | $f(3622)\le71$ | Bitmatico (htpmhe) |

Como $f$ es no decreciente y sube como mucho 1 en cada paso (lema 3): $f(N)=67$ para $3173\le N\le3310$; $f(N)=68$ para $3311\le N\le3334$; $f(N)=69$ para $3335\le N\le3358$; $f(N)=70$ para $3359\le N\le3542$; $f(N)=71$ para $3543\le N\le3622$; y $f(3623)=72$.

### Observación (d)

Los 69- y 70-conjuntos que encuentra A contienen el 68-conjunto de Balsa; el 71-conjunto que encuentra A solo comparte 4 elementos con él. Todos son $\equiv3\pmod 4$; el 67-conjunto es $\equiv1\pmod4$.

## 4. Pruebas de los lemas (a)

**Lema 1.** Si $A$ es válido, todo $a\in A$ es impar y libre de cuadrados, y todos los elementos de $A$ son congruentes módulo 4.
*Prueba.* $2a$ libre de cuadrados obliga a $a$ impar y libre de cuadrados. Si $a\not\equiv b\pmod 4$ con $a,b$ impares, entonces $4\mid a+b$. $\square$

**Lema 2.** Sea $p$ primo impar y $A$ válido. Ningún $a\in A$ es $\equiv0\pmod{p^2}$, y para cada $r\not\equiv0\pmod{p^2}$, $A$ no tiene a la vez un elemento $\equiv r$ y otro $\equiv-r\pmod{p^2}$. Por tanto, los residuos de $A$ módulo 9 caben en uno de los $2^4=16$ «perfiles» que eligen un lado de cada par $\{1,8\},\{2,7\},\{3,6\},\{4,5\}$, y los residuos módulo 25 en uno de los $2^{12}=4096$ perfiles de los pares $\{r,25-r\}$, $1\le r\le12$.
*Prueba.* Si $a\equiv r$ y $b\equiv-r$, entonces $p^2\mid a+b$. Si $p^2\mid a$, $a$ no es libre de cuadrados (lema 1). Un conjunto de residuos que no contiene ningún par completo está dentro de un perfil. $\square$

Así, $f(N)\ge k$ si y solo si para alguna clase $c\in\{1,3\}$ módulo 4 y algún par de perfiles (módulo 9 y módulo 25) el grafo con vértices los $a\le N$, $a\equiv c\pmod 4$, $2a$ libre de cuadrados, residuos en los perfiles, y aristas $\{a,b\}$ con $a+b$ libre de cuadrados, tiene una clique de tamaño $k$. Son $2\cdot16\cdot4096=131\,072$ grafos. Es la misma reducción que usan Leandre Jack y Nicolás Iglesias.

**Lema 3.** $f(N)\le f(N-1)+1$. Además, si $A$ es un $k$-conjunto, $\max A\ge a(k-1)+4$.
*Prueba.* Quitar $\max A$ deja un $(k-1)$-conjunto contenido, por el lema 1, en $\{1,\dots,\max A-4\}$. $\square$

## 5. Método y comprobaciones

- **A** (`progA_sq1.c`, C, 1 hilo): criba de cuadrados hasta $2N$; recorre los 131 072 grafos del lema 2 y en cada uno busca una clique de tamaño $k$ con un *branch and bound* sobre bits (cota por coloración voraz, estilo BBMC; vértices ordenados por grado). **No usa ningún valor previo de $a$.**
- **B** (`progB_sq2.c`, C, 1 hilo, escrito por separado): libre de cuadrados por división por tentativa; fija el mayor elemento $v$, con lo que el lado de $v$ queda fijado en su par módulo 9 y módulo 25 y quedan $2^{3}\cdot2^{11}$ piezas por $v$; en cada pieza descarta por cuenta y por cotas de pares módulo 49 y 121 (el mismo argumento del lema 2) y busca una clique de tamaño $k-1$ entre los vecinos de $v$ menores que $v$ con un algoritmo tipo MCQ de Tomita (listas, no bits). Sin tercer argumento prueba todos los $v$; con tercer argumento $a(k-1)+4$, solo $v\ge a(k-1)+4$, lo que basta por el lema 3.
- **C** (`progC_brute.py`, Python): definición literal. Para $N\le18$ enumera los $2^N$ subconjuntos; para $N\le140$, *backtracking* sobre $1,\dots,N$ sin reducción módulo 4 ni por residuos.
- **D** (`progD_check_witness.py`, Python): comprueba conjuntos explícitos factorizando por completo cada suma $a+b$ ($a\le b$), con un control negativo.

Comprobaciones:
1. A y B coinciden con C en $f(N)$ para **todo** $N\le140$: para cada $N$ los dos dicen «existe» con $k=f(N)$ y «no existe» con $k=f(N)+1$. C coincide consigo mismo (enumeración completa contra *backtracking*) para $N\le18$.
2. A reproduce el b-file de A392165: para cada $k=2,\dots,66$ dice «no existe» en $N=a(k)-1$ y «existe» en $N=a(k)$. B hace lo mismo para $k=2,\dots,54$.
3. $f(3172)\le66$: A (42 s, $5{,}3\cdot10^7$ nodos) y B anclado en $v\ge3069$ (284 s).
4. **$f(3310)\le67$**: A (103 s, $1{,}29\cdot10^8$ nodos) y B **sin anclar** (1035 s, $2{,}37\cdot10^8$ nodos), los dos sin usar ningún valor previo de $a$; además B anclado en $v\ge3177$ (724 s).
5. $f(3334)\le68$: A ($9{,}4\cdot10^7$ nodos) y B anclado en $v\ge3315$ (132 s). $f(3358)\le69$: A ($7{,}1\cdot10^7$ nodos) y B anclado en $v\ge3339$ (107 s). $f(3542)\le70$: A ($2{,}87\cdot10^8$ nodos) y B anclado en $v\ge3363$ (1959 s, $4{,}7\cdot10^8$ nodos). $f(3622)\le71$: A ($3{,}83\cdot10^8$ nodos) y B anclado en $v\ge3547$ (1712 s, $3{,}9\cdot10^8$ nodos).
6. D valida, sin ninguna suma con factor cuadrado, el 67-conjunto que encuentra B (idéntico al de Iglesias), el 68-conjunto de Balsa y los 69-, 70- y 71-conjuntos que encuentra A (2 278, 2 346, 2 415, 2 485 y 2 556 sumas), y también los conjuntos de Bitmatico con máximos 3359 ($k=70$), 3543 ($k=71$) y 3623 ($k=72$), leídos como datos de su envío. Al cambiar el menor elemento por 9 los rechaza, como debe.

7. **Comprobación independiente** (Claude Opus 5.5, `comprobacion_independiente.c`, escrito aparte de A y B). Recorre los mismos 131 072 grafos del lema 2, pero la condición de arista es $a+b$ libre de cuadrados comprobada directamente con una criba, y busca la clique con su propio *branch and bound* sobre bits (cota por coloración voraz). Toda clique encontrada se vuelve a comprobar por división por tentativa.
   - Coincide con una fuerza bruta propia sin reducciones (`comprobacion_fuerza_bruta.c`) para todo $N\le130$, y reproduce $a(12),\dots,a(56)$ de A392165.
   - Da «no existe» en los seis casos $f(3172)\le66$, $f(3310)\le67$, $f(3334)\le68$, $f(3358)\le69$, $f(3542)\le70$ y $f(3622)\le71$, sin usar ningún valor previo de $a$ ($5{,}3\cdot10^7$; $1{,}29\cdot10^8$; $9{,}4\cdot10^7$; $7{,}1\cdot10^7$; $2{,}87\cdot10^8$ y $3{,}83\cdot10^8$ nodos, 849 s en total).
   - Un comprobador propio de conjuntos acepta los ocho conjuntos de `datos/testigos.txt` y `datos/bitmatico_70_71_72.txt`.
   - Salidas en `datos/comprobacion_independiente.txt`.

Los anclajes de B usan $a(66)=3065$ (OEIS, reproducido por A) y los valores $a(67),\dots,a(71)$ obtenidos antes por A y B. La comprobación 4 no depende de ninguno.

## 6. Qué queda abierto

El problema de Erdős (si $f(N)\le N^{o(1)}$) no se toca. La tabla exacta sigue abierta desde $k=73$: la cota de Bitmatico $a(73)\le3651$ podría no ser óptima. El coste de A crece aproximadamente al doble cada 110 unidades de $N$.

## 7. Reproducir

```
cc -O3 -march=native -o sq1 progA_sq1.c
cc -O3 -march=native -o sq2 progB_sq2.c
./sq1 3310 68           # NONE  (f(3310) <= 67)
./sq1 3334 69; ./sq1 3358 70; ./sq1 3542 71; ./sq1 3622 72   # NONE
./sq1 3543 71           # FOUND (71-conjunto)
./sq2 3310 68           # NONE  (sin anclar)
./sq2 3334 69 3315; ./sq2 3358 70 3339; ./sq2 3542 71 3363; ./sq2 3622 72 3547   # NONE (anclado)
python3 progC_brute.py 140
python3 progD_check_witness.py ../datos/testigos.txt
python3 progD_check_witness.py ../datos/bitmatico_70_71_72.txt
cc -O3 -o ci comprobacion_independiente.c && ./ci 3310 68      # NONE (comprobación 7)
```

Programas en `codigo/` (A y B, unas 140–160 líneas de C cada uno; `driver_A.sh` es el guion que encadenó las consultas de A); salidas, registros y conjuntos en `datos/`.
