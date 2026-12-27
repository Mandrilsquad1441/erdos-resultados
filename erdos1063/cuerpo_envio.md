# Erdős #1063: valores exactos nuevos de $n_k$ para $k=165$, $k=168$ y $170\le k\le188$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos1063 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional. **No** da la estimación asintótica de $n_k$ que pide el problema. Amplía la tabla de valores exactos (OEIS A389360): con estos valores, $n_k$ se conoce para todo $k\le 188$ (antes, para todo $k\le164$ y para $166$, $167$ y $169$).

## 1. Enunciado y notación

Para $k\ge2$, $n_k$ es el menor $n\ge2k$ tal que todos los $n-i$ con $0\le i<k$ salvo uno dividen a $\binom nk$. Uso la definición `erdos_1063.n` de Formal Conjectures: existe $i_0<k$ con $(n-i_0)\nmid\binom nk$ y $(n-i)\mid\binom nk$ para todo $i\ne i_0$. Si $n\ge 2k$ cumple esto con $i_0=e$, digo que $n$ es una *solución con excepción $e$*.

Notación: $W=\{n-i:0\le i<k\}$ (son $k$ enteros consecutivos). Para un primo $p$: $v_p$ es la valoración $p$-ádica, $J=\lfloor\log_pk\rfloor$, $L=\lfloor\log_p\max(e,k-1-e)\rfloor$ y $\tau(n)=\#\{1\le j\le J:\ n\bmod p^j<k\bmod p^j\}$. Digo que $i$ *falla en $p$* si $v_p(n-i)>v_p\binom nk$. Así, $(n-i)\mid\binom nk$ si y solo si $i$ no falla en ningún primo.

## 2. Qué se sabía (búsqueda del 26-12-2026; repetida el 26-12-2026 a las 23:56 UTC)

- **OEIS A389360**: b-file hasta $k=59$.
- **thealex9817** (envío VERIFICADO en este sitio, 24-12-2026): $60\le k\le75$.
- **ybkim95/world1-math-records-2026** (GitHub): $76\le k\le102$; el issue #798 de teorth/erdosproblems da $76\le k\le100$.
- **Paulee314/erdos1063** (P. Lee): todos los $k\le140$ y los primos $149,151,157,163,167$. Para $k=173$ solo da una cota: $n_{173}\ge 22\,151\,438\,727\,274\,856\,546\,650$, porque detuvo la búsqueda ahí.
- **helguera13/erdos-1063**: $141\le k\le148$ y $k=150$.
- **rolottr/erdos-1063-minima-beyond-150** (N. F. Martini; envío VERIFICADO en este sitio, 26-12-2026): $152$–$156$, $158$–$162$, $164$, $166$ y $169$.
- **Lemas.** Según el README de Paulee314, rickyc probó en el foro de erdosproblems.com (26-06 y 10-07-2026) que la excepción es $e=n\bmod k$ y que $p^{a+v_p\binom{k-1}{e}+L}\mid n-e$ si $p^a\,\|\,k$. Paulee314 lo formalizó en Lean (`index_eq_mod`, `D_dvd`), y Formal Conjectures lo recoge como variante. El lema U de abajo es una variante elemental del mismo argumento. No reclamo novedad por él; lo pruebo porque lo usa el programa B.
- **No encontré** ningún valor de $n_k$ para $k=165$, $k=168$ ni $k\ge170$. Busqué en GitHub (repositorios ordenados por fecha de actualización con «1063», «erdos 1063» y «A389360», y código con cada valor nuevo), en la lista de envíos de #1063 de este sitio, en el b-file de OEIS, en los issues de teorth/erdosproblems y en la wiki de plasma-ai/erdos. No leí erdosproblems.com.

## 3. Resultados

### Resultado (d): valores exactos

| $k$ | $n_k$ | $e=n_k\bmod k$ |
|---|---|---|
| 165 | $83\,261\,239\,178\,864\,222\,126\,784\,512$ | 137 |
| 168 | $41\,933\,104\,916\,394\,996\,905\,545\,792$ | 64 |
| 170 | $185\,014\,920\,829\,726\,729\,730\,560\,090$ | 90 |
| 171 | $14\,769\,470\,556\,989\,013\,758\,880\,520$ | 82 |
| 172 | $78\,418\,424\,553\,119\,350\,209\,701\,010$ | 146 |
| 173 | $27\,810\,398\,416\,234\,464\,325\,036$ | 91 |
| 174 | $595\,627\,417\,071\,821\,103\,406\,682\,168$ | 56 |
| 175 | $32\,462\,796\,588\,501\,164\,828\,862\,504$ | 4 |
| 176 | $70\,976\,641\,404\,395\,392\,938\,748\,000$ | 96 |
| 177 | $53\,068\,923\,138\,689\,323\,240\,575\,376$ | 10 |
| 178 | $246\,522\,178\,759\,673\,298\,894\,344\,625$ | 177 |
| 179 | $21\,543\,048\,187\,596\,675\,278\,002$ | 91 |
| 180 | $455\,789\,935\,455\,926\,236\,070\,400\,148$ | 148 |
| 181 | $378\,231\,559\,329\,723\,791\,731\,380$ | 98 |
| 182 | $4\,404\,520\,261\,562\,357\,888\,004\,924\,531$ | 115 |
| 183 | $103\,549\,577\,778\,961\,844\,778\,443\,650$ | 94 |
| 184 | $192\,585\,917\,685\,760\,792\,862\,859\,282$ | 18 |
| 185 | $1\,414\,065\,634\,653\,065\,223\,466\,665\,784$ | 159 |
| 186 | $139\,666\,591\,706\,267\,834\,557\,261\,160$ | 104 |
| 187 | $295\,376\,928\,496\,328\,585\,128\,768\,536$ | 166 |
| 188 | $310\,124\,186\,851\,689\,229\,853\,847\,057$ | 17 |

Para cada $k$ de la tabla, $n_k$ es una solución, comprobada con la definición literal en aritmética exacta, y **ningún** entero de $[2k,n_k)$ lo es (dos búsquedas exhaustivas independientes, §5). Por ejemplo, $n_{173}=27\,810\,398\,416\,234\,464\,325\,036$ queda por encima de la cota de Paulee314, como debe.

**Lo nuevo es** la tabla anterior: 21 valores exactos de $n_k$ (los $k=165$, $168$ y $170\le k\le188$) que no estaban publicados en ninguna de las fuentes de §2. Con ellos y con los valores ya publicados de §2, se conoce $n_k$ para todo $k\le188$. Para $k=173$ solo se conocía la cota inferior citada. Los lemas de §4 no son nuevos en sustancia (ver §2): los incluyo para que la exhaustividad de las búsquedas se pueda comprobar sin fuentes externas.

## 4. Pruebas (a)

**Lema 0 (recuento).** Para $q\ge1$, el número de múltiplos de $q$ en $W$ es $\lfloor k/q\rfloor+[\,n\bmod q<k\bmod q\,]$.
*Prueba.* Ese número es $\lfloor n/q\rfloor-\lfloor (n-k)/q\rfloor$. Si $k=fq+s$ con $0\le s<q$, vale $f+\lfloor n/q\rfloor-\lfloor (n-s)/q\rfloor=f+[\,n\bmod q<s\,]$. $\square$

Con Legendre, $v_p\binom nk=\sum_{x\in W}v_p(x)-v_p(k!)=\sum_{j\ge1}[\,n\bmod p^j<k\bmod p^j\,]$. Si $p>k$, $W$ tiene a lo sumo un múltiplo $x$ de $p$ y $v_p\binom nk=v_p(x)$, así que nadie falla en $p$. Solo cuentan los primos $p\le k$.

**Lema 1.** $L+1\ge J$.
*Prueba.* Sea $m=\max(e,k-1-e)$, de modo que $m\ge (k-1)/2$ y $p^{L+1}>m$. Si fuera $L+1\le J-1$, tendríamos $p^{L+1}\le p^{J-1}\le k/p\le k/2$. Para $k$ par, $m\ge k/2$ (es entero), y $p^{L+1}>m\ge k/2$ es una contradicción. Para $k$ impar, ningún entero cumple $(k-1)/2<p^{L+1}\le k/2$. $\square$

**Lema U.** Sea $n\ge2k$ una solución con excepción $e$, y sea $p\le k$ primo. Entonces $\tau(n)=J$, o bien $v_p(n-e)\ge\max\bigl(L+1,\ L+J-\tau(n)\bigr)$.
*Prueba.* Sea $V=\max_{x\in W}v_p(x)$. Como $p^J\le k$, $W$ contiene un múltiplo de $p^J$, luego $V\ge J$. Para $j>J$ se tiene $\lfloor k/p^j\rfloor=0$, y por el lema 0 el término $j$ de la suma vale 1 si y solo si $W$ contiene un múltiplo de $p^j$, es decir, si y solo si $j\le V$. Por tanto $t:=v_p\binom nk=\tau(n)+V-J$.
(1) Si algún $x=n-i\in W$ con $i\ne e$ tiene $v_p(x)=V$: como $x\mid\binom nk$, $V\le t=\tau(n)+V-J$, luego $\tau(n)\ge J$, y como $\tau(n)\le J$, $\tau(n)=J$.
(2) Si no, $n-e$ es el único elemento de $W$ con valoración $V$. Como $p^L\le m=\max(e,k-1-e)$, uno de los dos números $y=n-e\pm p^L$ está en $W$ (es $n-(e\mp p^L)$ con $0\le e\mp p^L\le k-1$). Si fuera $V\le L$, $p^V$ dividiría a $n-e$ y a $p^L$, luego $v_p(y)\ge V$ con $y\neq n-e$: contradicción. Así $V\ge L+1$ y $v_p(y)=L$. Como $y\mid\binom nk$, $L\le t=\tau(n)+V-J$, es decir, $V\ge L+J-\tau(n)$. $\square$

**Consecuencias que usa el programa B.** (i) Si $p\mid k$, el caso $\tau(n)=J$ es imposible ($k\bmod p=0$). Por el lema 1, $v_p(n-e)\ge L+1\ge J$, luego $n\equiv e\pmod{p^J}$ y $\tau(n)=\tau(e)$. Así, $n\equiv e\pmod{p^{E_p}}$ con $E_p=\max(L+1,L+J-\tau(e))$. Si $p^a\|k$, $\tau(e)\le J-a$ y por tanto $E_p\ge L+a$, que es la forma débil (sin $v_p\binom{k-1}{e}$) del lema de rickyc. En particular $k\mid n-e$, es decir, $e=n\bmod k$. (ii) Si $p\nmid k$, por el lema 1, $n\bmod p^J$ está en $A_p(e)=\{r:\tau(r)=J\}\cup\{e\bmod p^J\}$.

**Lema T (tablas exactas del programa A).** Sea $p\le k$ primo, $Q=p^2$ si $J=1$ y $Q=p^{2J+1}$ si $J\ge2$. Entonces $Q>k$, y el estado de $n$ en $p$ («ninguno falla», «solo falla $i$» o «fallan dos o más») depende solo de $n\bmod Q$.
*Prueba.* $W$ tiene a lo sumo un elemento $n-i^*$ divisible por $Q$. Las valoraciones $v_i=v_p(n-i)<\log_pQ$ de los demás están determinadas por $n\bmod Q$. Sea $w=v_p(n-i^*)\ge\log_pQ$ y $c=\sum_{i\ne i^*}v_i-v_p(k!)$. Entonces $i\ne i^*$ falla si y solo si $v_i>c+w$, e $i^*$ falla si y solo si $c<0$. Por el lema 0, hay al menos $\lfloor k/p^j\rfloor$ múltiplos de $p^j$ en $W$, luego $\sum_{i\ne i^*}v_i\ge v_p(k!)-J$, es decir, $c\ge-J$. Por eso, al crecer $w$, el conjunto de índices que fallan no aumenta, y para $w\ge\log_pQ+64$ solo puede contener a $i^*$, sin cambiar más. El programa A calcula ese conjunto con $w=\log_pQ$ y con $w=\log_pQ+64$, y se detiene con un error si los dos estados no coinciden. Nunca se detuvo. Por la monotonía, el estado es entonces el mismo para todo $w\ge\log_pQ$. $\square$

Por el lema T, $n$ es una solución con excepción $e$ si y solo si, en todo primo $p\le k$, el estado de $n\bmod Q_p$ es «ninguno falla» o «solo falla $e$», y en algún primo es «solo falla $e$».

## 5. Método y comprobaciones

- **A** (`progA_nk2.c`, C, 1 hilo): construye las tablas exactas del lema T para cada primo $p\le k$. Para cada $e$, proyecta los restos permitidos a un divisor $p^j$ de $Q_p$ y elige primos cuyo producto de módulos sea $M\le2^{124}$. Enumera **todos** los $n\in[2k,X]$ con esos restos mediante un encuentro a medio camino (dos listas, suma CRT y búsqueda binaria). Filtra cada $n$ con las tablas completas de todos los primos y lo vuelve a comprobar calculando las valoraciones (Legendre). Da todas las soluciones $n\le X$ y la menor.
- **B** (`progB_nkb2.c` y `progB_literal.py`, escrito aparte): no usa tablas, solo las consecuencias (i) y (ii) del lema U. Escribe $n=e+D_e t$ con $D_e=\prod_{p\mid k}p^{E_p}$, combina las condiciones (ii) sobre $t$ con un CRT multiplicativo en dos grupos ($t=x_1+M_1y$) y aplica a cada candidato el lema U completo en todo primo $p\nmid k$. Después, `progB_literal.py` prueba cada candidato con la **definición literal**: calcula $\binom nk$ en enteros de Python y comprueba $(n-i)\mid\binom nk$ para todo $i<k$.
- **C** (`progC_brute.py`): fuerza bruta literal, $n=2k,2k+1,\dots$, para $k\le29$.

Reparto del trabajo. Para $165\le k\le179$, A buscó primero con $X=2^{84},2^{86},\dots$ (para $k$ primo, $X=2^{74},2^{75},\dots$) hasta encontrar soluciones, y después B recorrió $[2k,n_k^{A}]$. Para $k\ge180$ los papeles se invierten: B buscó con $X=2^{86},2^{88},\dots$ (para $k=181$, primo, de bit en bit desde $2^{74}$) y después A recorrió $[2k,n_k^{B}]$ con esa cota exacta. En los dos casos, **los dos programas recorren todo $[2k,n_k]$** y dan $n_k$ como la menor solución.

Comprobaciones:
1. A y B reproducen los 58 valores del b-file de OEIS ($2\le k\le59$), buscando cada uno hasta $2n_k+10$.
2. C reproduce el b-file para $2\le k\le29$.
3. A (buscando hasta $2n_k$) y B (recorriendo $[2k,n_k]$) reproducen los valores publicados para $k=148$ y $150$ (helguera13) y $156$, $166$ y $169$ (rolottr).
4. Para cada $k$ de la tabla de §3, ni A ni B encuentran soluciones en $[2k,n_k)$, y los dos encuentran $n_k$. Para $k\le180$, B recorrió además exactamente $[2k,n_k]$ y dio **un solo** candidato, $n_k$. Así, que $n_k$ es solución se comprueba tres veces (tablas de A, valoraciones de A y definición literal en B), y su minimalidad dos veces, con dos criterios distintos (lema T y lema U).
5. A nunca dio una solución que su comprobación por valoraciones rechazara, y el error de «estado mixto» del lema T no saltó nunca.

6. **Comprobación independiente** (Claude Opus 5.5, otra instancia que no escribió A, B ni C ni leyó su código; `codigo/comprobacion_independiente/c1063.c`, salida en `datos/salida_comprobacion_independiente.txt`). Volví a demostrar el lema U y el lema 1, y escribí una tercera búsqueda en C que solo usa sus consecuencias: $n=e+D_et$, restos permitidos de $t$ módulo $p^J$ para $p\nmid k$, enumeración con dos listas ordenadas y CRT, y para cada candidato el lema U completo y después el **cálculo exacto** de qué índices fallan ($v_p\binom nk$ por la suma de §4 y $v_p(n-i)$ para todo $i<k$ y todo $p\le k$). Resultado: para cada uno de los 21 valores de $k$, recorriendo **todo** $[2k,n_k]$ (los $k$ restos de $e$, en cuatro tramos), la única solución es $n_k$, con excepción $n_k\bmod k$; en total unos 30 min de CPU. Controles: reproduce los 58 valores del b-file de OEIS buscando hasta $n_k$ y hasta $2n_k+10$, coincide con una fuerza bruta literal propia para $k\le22$, y reproduce los valores publicados de $k=148$ y $150$ (helguera13) y $156$, $166$ y $169$ (rolottr). Además comprobé los 21 valores con la definición literal ($\binom nk$ exacto en Python): en cada uno falla exactamente el índice $e$.

Qué se apoya en un solo programa: nada de la tabla. Las líneas intermedias «no hay solución por debajo de $2^{86}$», etc., de las búsquedas por duplicación (`datos/A_progress.txt`, `datos/B2s_progress.txt`) las calculó un solo programa, y no las uso para ninguna afirmación.

Tiempos (un hilo de un Mac): la pasada final de A tardó entre 12 s y 5 min por valor de $k$, y la de B entre 9 s y 12 min.

## 6. Qué queda abierto

Lo que pide el problema, estimar $n_k$, sigue abierto. En Formal Conjectures constan $\prod_{p^a\|k}p^{a+\lfloor\log_p(k-1)\rfloor}\le n_k$ (variante `lower_bound`) y $n_k\ll\exp\bigl(\frac{k}{\log k}(\log\log k+\log\log\log k+\log2)\bigr)$ (variante `subexponential_upper_bound`, probada en Lean por LEAP).

Observación (c). Paulee314 propone el modelo $n_k\approx\xi/\delta_k$, con $\delta_k$ la densidad exacta de las soluciones y $\xi$ exponencial de media 1, y publica $\log(1/\delta_k)$ hasta $k=200$ (`data/density2_111_200.txt`, que no he recalculado). Con esos valores, $\ln(n_k\delta_k)$ está entre $-4{,}8$ y $1{,}2$ para los $k$ de la tabla, lo que encaja con el modelo salvo quizá $k=186$, cuyo $n_k$ es pequeño: con $\xi$ exponencial, $\Pr(\xi\le e^{-4{,}8})\approx0{,}8\%$. Los valores siguientes de la tabla ($k>188$) quedan por calcular.

## 7. Reproducir

```
cc -O3 -march=native -o nk2 progA_nk2.c -lm
./nk2 165 88 20          # A: todas las soluciones n <= 2^88 para k=165, y la menor
./nk2 180 n455789935455926236070400148 20   # A con cota exacta X = n
cc -O3 -march=native -o nkb2 progB_nkb2.c -lm
./nkb2 165 83261239178864222126784512 20 | python3 progB_literal.py   # B en [2k, n_k]
python3 progC_brute.py 29                                              # C
```

Las búsquedas de A con $k\le179$ usaron este mismo programa antes de añadirle la opción `n<decimal>` (una sola línea). Hasta $k=172$, `progB_literal.py` exigía además que el índice que falla fuera el $e$ del candidato; la versión final solo lo cuenta, porque con $k$ primo un mismo $n$ puede salir con varios $e$. `codigo/scripts/` tiene los guiones que encadenaron las búsquedas. `datos/` contiene la tabla (`tabla_nk.txt`), los registros de A (`A_summary.txt`, `A_progress.txt` y, por cada $k$, `A_k.out` con todas las soluciones halladas y `A_k.err` con los datos por $e$), los de B (`B2_summary.txt` para $[2k,n_k]$, `B2s_summary.txt` y `B2s_progress.txt` para las búsquedas) y los de las comprobaciones 1–3 (`val/`).
