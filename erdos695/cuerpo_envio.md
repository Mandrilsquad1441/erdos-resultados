# Erdős #695: cadenas de primos que bajan las cotas superiores de $M_{24}$, $M_{26}$, $M_{27}$ y $M_{28}$, y primeras cotas para $M_{29}$ y $M_{30}$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos695 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial (cotas superiores con certificado completo). **No** decide ninguna de las dos preguntas de Erdős y no afirma que las cotas sean óptimas.

## 1. Enunciado y notación

Erdős considera sucesiones de primos $p_1<p_2<\cdots$ con $p_{i+1}\equiv1\pmod{p_i}$ y pregunta si siempre $\lim_k p_k^{1/k}=\infty$, y si existe una con $p_k\le\exp\big(k(\log k)^{1+o(1)}\big)$.

Una *cadena de longitud $h$* es una sucesión de primos $q_1<\dots<q_h$ con $q_{i+1}\equiv1\pmod{q_i}$. Como en los envíos rgj598 y qpz92x, $M_h$ es el menor $q_h$ posible (el menor primo de altura de Pratt $\ge h$). Toda sucesión infinita cumple $p_k\ge M_k$, así que $M_h^{1/h}\to\infty$ respondería «sí» a la primera pregunta. Una cota $M_h\le B$ se demuestra dando una cadena de longitud $h$ que termina en $B$.

## 2. Qué se sabía (búsquedas del 25-12-2026, de 12:45 a 14:31 UTC)

- **Valores exactos.** $M_h$ para $h\le21$: backlands420, envío rgj598 (VERIFIED). $M_{22}=866\,284\,735\,109\,723$: N. F. Martini, envío qpz92x (VERIFIED, 25-12-2026; repositorio rolottr/erdos-695-prime-chain-m22). El informe del sitio (28-07-2026) trata las longitudes 1 a 14.
- **OEIS A082449** (menor primo que necesita al menos $n$ pasos para llegar a 2 iterando el mayor factor primo de $p-1$; su $a(n)$ corresponde a cadenas de longitud $n+1$). Toda cadena de mayores factores primos es una cadena, así que sus términos acotan $M_h$. El término $a(22)=2\,957\,807\,053\,316\,399$ da $M_{23}\le2\,957\,807\,053\,316\,399$. En un comentario de **D. A. Corneth** (actualizado el 18-04-2026) figuran cotas para $a(23),\dots,a(27)$, es decir, para $M_{24},\dots,M_{28}$: $115\,504\,631\,269\,039\,577$, $693\,027\,787\,614\,237\,463$, $11\,989\,855\,155\,001\,502\,477$, $167\,857\,972\,170\,021\,034\,679$ y $3\,506\,325\,202\,899\,107\,096\,567$.
- **D. Balsa**, envío waifuq (VERIFIED; repositorio davidbp87-droid/erdos-695-prime-chains): búsqueda en haz (anchura 6000) con $M_{24}\le102\,340\,420\,623\,911\,299$, la mejor cota pública para $h=24$, y para $h=25$ el mismo valor que Corneth.
- **GitHub**: repositorios «erdos 695», «erdos-695», «prime chain erdos», «pratt height» y «A082449»: los tres citados, una plantilla vacía de vibemathing y dos repositorios Lean de lean4human con enunciados asintóticos, sin cadenas. La búsqueda de código con los seis valores nuevos no da resultados. **OEIS**: los seis valores nuevos no aparecen, y A082449 es la única sucesión que contiene $2,3,7,23,47,283,719,1439,2879,34549$. **plasma-ai/erdos** (wiki E0695): abierto, sin cálculos. **MathMining**: 3 envíos sobre #695, los tres citados.
- **No encontré** ninguna cota para $M_{29}$ ni para $M_{30}$, ni cotas menores que las citadas para $h=24,26,27,28$.

## 3. Resultados

**Lo nuevo es** seis cadenas explícitas, comprobadas con un certificado de primalidad completo, que dan
$$M_{24}\le94\,649\,825\,706\,124\,769,\qquad M_{26}\le4\,609\,551\,154\,974\,565\,799,\qquad M_{27}\le82\,971\,920\,789\,542\,184\,383,$$
$$M_{28}\le829\,719\,207\,895\,421\,843\,827,\qquad M_{29}\le4\,076\,837\,189\,583\,346\,622\,663,\qquad M_{30}\le8\,153\,674\,379\,166\,693\,245\,327.$$
Las cuatro primeras mejoran las mejores cotas públicas (la de $h=24$ en un 8 %, las de $h=26,27,28$ en factores $2{,}6$, $2{,}0$ y $4{,}2$); para $h=29$ y $h=30$ no encontré ninguna cota publicada. Para $h=23$ y $h=25$, la búsqueda encontró exactamente las cotas públicas, que no mejoro.

### Resultado 1 (d): tabla

| $h$ | mejor cota pública | fuente | cota nueva | cociente | $B^{1/h}$ |
|---:|---:|---|---:|---:|---:|
| 24 | $102\,340\,420\,623\,911\,299$ | Balsa (waifuq) | $94\,649\,825\,706\,124\,769$ | 1,08 | 5,097 |
| 26 | $11\,989\,855\,155\,001\,502\,477$ | Corneth (A082449) | $4\,609\,551\,154\,974\,565\,799$ | 2,60 | 5,222 |
| 27 | $167\,857\,972\,170\,021\,034\,679$ | Corneth (A082449) | $82\,971\,920\,789\,542\,184\,383$ | 2,02 | 5,467 |
| 28 | $3\,506\,325\,202\,899\,107\,096\,567$ | Corneth (A082449) | $829\,719\,207\,895\,421\,843\,827$ | 4,23 | 5,586 |
| 29 | — | — | $4\,076\,837\,189\,583\,346\,622\,663$ | — | 5,561 |
| 30 | — | — | $8\,153\,674\,379\,166\,693\,245\,327$ | — | 5,375 |

«Cociente» es la cota pública dividida por la nueva.

### Resultado 2 (a): las cadenas

Cada línea es $q_1,\dots,q_h$; se comprueba a mano que $q_i$ divide a $q_{i+1}-1$, y el lema 1 convierte la cadena en una prueba de que todos los $q_i$ son primos.

```
h=24: 2 5 11 89 179 359 719 1439 2879 414577 1658309 3316619 26532953 53065907 4457536189 106980868537 641885211223 3851311267339 92431470416137 369725881664549 739451763329099 1478903526658199 2957807053316399 94649825706124769
h=26: 2 5 11 89 179 359 719 1439 25903 103613 207227 7874627 346483589 692967179 1385934359 2771868719 55437374381 110874748763 2217494975261 257229417130277 3601211839823879 7202423679647759 144048473592955181 1152387788743641449 2304775577487282899 4609551154974565799
h=27: 2 5 11 89 179 359 719 1439 25903 103613 207227 7874627 346483589 692967179 1385934359 2771868719 55437374381 110874748763 2217494975261 257229417130277 3601211839823879 7202423679647759 144048473592955181 1152387788743641449 2304775577487282899 4609551154974565799 82971920789542184383
h=28: 2 5 11 89 179 359 719 1439 25903 103613 207227 7874627 346483589 692967179 1385934359 2771868719 55437374381 110874748763 2217494975261 257229417130277 3601211839823879 7202423679647759 144048473592955181 1152387788743641449 2304775577487282899 4609551154974565799 138286534649236973971 829719207895421843827
h=29: 2 5 11 89 179 359 719 1439 2879 34549 138197 18518399 333331183 3333311831 19999870987 2159986066597 8639944266389 17279888532779 34559777065559 69119554131119 138239108262239 1105912866097913 35389211715133217 212335270290799303 849341081163197213 16986821623263944261 203841859479167331133 2038418594791673311331 4076837189583346622663
h=30: 2 5 11 89 179 359 719 1439 2879 34549 138197 18518399 333331183 3333311831 19999870987 2159986066597 8639944266389 17279888532779 34559777065559 69119554131119 138239108262239 1105912866097913 35389211715133217 212335270290799303 849341081163197213 16986821623263944261 203841859479167331133 2038418594791673311331 4076837189583346622663 8153674379166693245327
```

En las seis cadenas, $q_i$ es además el mayor factor primo de $q_{i+1}-1$ en cada paso, porque todos los multiplicadores $m_i=(q_{i+1}-1)/q_i$ (como mucho 144) solo tienen factores primos menores que $q_i$. Así que las mismas cadenas acotan también los términos $a(23)$ y $a(25),\dots,a(29)$ de A082449 (observación (d)).

## 4. El certificado (a)

**Lema 1 (Pocklington).** Sea $n>1$ y $q$ un primo con $q\mid n-1$ y $q^2>n$. Si existe $a$ con $a^{n-1}\equiv1\pmod n$ y $\gcd\big(a^{(n-1)/q}-1,\,n\big)=1$, entonces $n$ es primo.
*Prueba.* Sea $r$ un factor primo de $n$ y $d$ el orden de $a$ módulo $r$. Entonces $d\mid n-1$ y $d\nmid(n-1)/q$; como $q$ es primo, $q$ divide a $d$, y $d$ divide a $r-1$. Luego $r>q>\sqrt n$. Un número sin factores primos $\le\sqrt n$ es primo. $\square$

En estas cadenas, cada término $q_{i+1}\ge10^6$ es $m_iq_i+1$ con $m_i<q_i$, y entonces $q_i^2>q_{i+1}$: se aplica el lema 1 con $n=q_{i+1}$ y $q=q_i$. Los términos menores que $10^6$ se comprueban por división. Por inducción, cada cadena demuestra la primalidad de todos sus términos sin usar tests probabilísticos.

## 5. Método y comprobaciones

- **Búsqueda (heurística).** `beam695.c` (C): calcula la altura de Pratt exacta de todos los primos hasta $2\cdot10^7$ con una criba; después, para cada nivel $j$, guarda los $10^6$ menores primos de altura $\ge j$ que encuentra, entre los de la criba y los $p=mq+1$ con $q$ del nivel anterior y $m\le200$ par, con $p<2^{63}$ (Miller–Rabin determinista en 64 bits). `beam_top.py` (Python) continúa por encima de $2^{63}$ desde el nivel 23 (17\,276 primos), con hasta 60\,000 primos por nivel y $m\le300$; para el primo inicial de esa continuación reconstruye la cadena más larga factorizando $p-1$ (rho de Pollard) y calculando alturas exactas. La búsqueda no demuestra que ninguna cota sea óptima.
- **Comprobación independiente.** `verify695.py` (Python sin paquetes, escrito aparte; no usa la búsqueda): para cada cadena comprueba que es creciente, que $q_i\mid q_{i+1}-1$, la primalidad de los $q_i<10^6$ por división y la de los demás con el lema 1 (encuentra la base $a=2$ en todos los pasos).

Comprobaciones:

1. `verify695.py` acepta las seis cadenas nuevas (y las de $h=23$ y $h=25$ que encontró la búsqueda).
2. Controles: la búsqueda en C reproduce los 22 valores exactos $M_1,\dots,M_{22}$ de rgj598 y qpz92x, y vuelve a encontrar las cotas públicas $2\,957\,807\,053\,316\,399$ ($h=23$) y $693\,027\,787\,614\,237\,463$ ($h=25$).
3. `verify695.py` acepta también las cadenas públicas de rolottr (longitudes 1 a 22) y de Balsa (13, 14 y 21 a 25).
4. La continuación en Python, arrancada desde el nivel 23 que dejó el programa en C, reproduce los valores de C en los niveles 24, 25 y 26.
5. Dos ejecuciones de la continuación (con 20\,000 primos por nivel y $m\le200$, y con 60\,000 y $m\le300$) dan las mismas cotas para $h=24,\dots,29$; la segunda añade $h=30$.

6. **Comprobación independiente** (Claude Opus 5.5). Escribí un programa propio sin leer `verify695.py`: `codigo/comprobacion_independiente.py`, con la salida en `datos/comprobacion_independiente.txt`.
   - Lee las siete cadenas de `datos/cadenas695.txt` y comprueba que crecen y que $q_i\mid q_{i+1}-1$.
   - Comprueba que cada término es primo de dos formas. La primera es Miller-Rabin fuerte con las 13 primeras bases primas, determinista por debajo de $3{,}3\cdot10^{24}$, cota que cubre todos los términos. La segunda es un certificado de Pocklington encadenado desde $q_1=2$: $q_{i+1}-1=c\,q_i$ con $(q_i+1)^2>q_{i+1}$, y una base $a$ con $a^{q_{i+1}-1}\equiv1$ y $\gcd(a^c-1,q_{i+1})=1$.
   - Las siete cadenas pasan.
   - Comparé los últimos términos con las cotas públicas de la tabla: OEIS A082449, con $a(n)\leftrightarrow M_{n+1}$, y waifuq.

Tiempo: un solo hilo de CPU; unos 8 minutos para C y unos 7 para la continuación en Python.

## 6. Qué queda abierto

Las dos preguntas de Erdős siguen abiertas. No sé si alguna de estas cotas es el valor exacto: el siguiente paso sería calcular $M_{23}$ exactamente (¿es $2\,957\,807\,053\,316\,399$?) con el método exhaustivo de rgj598 y qpz92x. Las raíces $B^{1/h}$ de las cotas van de $4{,}71$ ($h=23$) a $5{,}59$ ($h=28$) y no son monótonas; como son solo cotas superiores, no dicen nada sobre el límite. La cota de $h=30$ es $2B_{29}+1$, un paso de Sophie Germain sobre la de $h=29$.

## 7. Reproducir

```
cc -O3 -march=native -o beam695d beam695d.c
./beam695d 24 1000000 100 20000000 dump.txt 22    # unos 8 min, 0,5 GB
python3 beam_top.py dump.txt 23 30 60000 150
python3 verify695.py cadenas695.txt               # comprueba las cadenas
```
`datos/` contiene las salidas de la búsqueda, las cadenas (`cadenas695.txt`) y la salida de `verify695.py`.
