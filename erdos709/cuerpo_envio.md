# Erdős #709: $f(n)\ge 4$ para todo $n\ge 17$, y $f(n)\ge 5,6,7,8$ para todo $n\ge 54,\ 190,\ 844,\ 3654$, con configuraciones explícitas

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos709 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial (cotas inferiores explícitas y uniformes en $n$). **No** determina el orden de magnitud de $f(n)$, que es la pregunta del problema.

## 1. Enunciado y notación

$f(n)$ es el menor $k$ tal que, para todo conjunto $A$ de $n$ enteros distintos $\ge 2$ con máximo $M$, todo bloque de $kM$ enteros consecutivos contiene múltiplos **distintos** de los elementos de $A$ (un múltiplo por elemento). Los resultados valen tanto si $k$ se lee como entero (enunciado formal del sitio) como si se lee como real.

Un bloque $B$ es **deficiente** para $A$ si no existen tales múltiplos distintos. Por Hall, basta que $B$ contenga en total menos de $|A|$ múltiplos de elementos de $A$. Si un bloque es deficiente, también lo es todo sub-bloque.

Una **configuración** de tipo $(k,N)$ es una lista de $N$ pares enteros $(\beta_i,\delta_i)$ con los $\delta_i$ **distintos**; representa $N$ progresiones de $k$ términos $\beta_i+j\delta_i$, $0\le j<k$, de pasos distintos (el paso puede ser negativo o cero). Sus **capas** son $Y_j=\{\beta_i+j\delta_i\}$. La configuración es **deficiente** si $\sum_{j<k}|Y_j|<N$.

## 2. Qué se sabía (búsqueda del 25-12-2026, 13:45–14:15 CET; repetida a las 14:17, 14:30 y 14:52 CET)

- **van Doorn–Li–Tang** (arXiv:2603.28636, Teor. 3.1 y Obs. 3.3): con una rejilla de $st$ módulos y $s+t$ puntos, bloques de longitud $(3-\varepsilon)M$ deficientes. Con $s=2,t=3$: $f(n)\ge 3$ para $n\ge 6$. Es el caso $k=2$ de lo que sigue (6 progresiones de 2 términos, 5 puntos).
- **I. Fuentes**, envío `n3ne63` de este sitio (repositorio `iivvannn/erdos709-small-values`, con la misma reducción a familias mínimas que violan Hall) (21-12-2026, revisado el 22: PARTIAL): todo bloque de $3M$ enteros admite múltiplos distintos si $n\le 14$; por tanto $f(n)=3$ para $6\le n\le 14$. La revisión no rehízo el argumento de cobertura. Su texto no dice nada de $n\ge 15$.
- **Informe del sitio** (/report/709, 27-07-2026): $(1/e-o(1))\log n\le f(n)\le 7\lceil n^{3/7}\rceil$ (la cota inferior, vía Kominers, arXiv:2607.10431, es asintótica y sin umbral explícito) y un certificado explícito para un solo $n$: $f(999\,999)>4{,}151303$.
- **rolottr**, repositorio `rolottr/erdos-709-exact-f15-f16` (creado el 25-12-2026 a las 14:03 CET, mientras preparaba este texto; sin entrada en el sitio cuando miré): afirma $f(15)=f(16)=3$ con el método de Fuentes y siete certificados de Farkas. Su README no dice nada de $n\ge17$. No lo he verificado.
- **D. Balsa**, repositorio `davidbp87-droid/erdos-709-hall-certificate` (25-12-2026, aún sin entrada en el sitio cuando miré): $f(99\,999\,999)>5{,}3443207$, con la misma familia de números friables que el informe del sitio; el README dice que no afirma nada para otros $n$.
- **La5u/erdos-709** (7-12-2026): $f(n)\le n^{1/3+o(1)}$ y la equivalencia de $f(n)=n^{o(1)}$ con la conjetura de Kakeya aritmética. Su sección «Embedding the progression layers» adapta la Prop. 4.1 de Green–Ruzsa: $N$ progresiones de $k$ términos y pasos distintos se convierten, por el teorema chino del resto, en $N$ módulos coprimos cuyos múltiplos en un intervalo de longitud $kR$ ($R$ = módulo máximo) son exactamente los puntos de las capas. **El lema 1 de abajo es ese encaje**, con el intervalo alargado hasta los múltiplos anterior y siguiente (como en la Obs. 3.3 de van Doorn–Li–Tang para $k=2$). El README cita además la cota asintótica de Chen–Korsky (arXiv:2607.26450), $f(n)\ge\exp((\tfrac{\log 2}{2}-o(1))\log n/\log\log n)$, sin umbral explícito.
- Cotas superiores recientes sin relación con lo de aquí: Koch (Zenodo 25129822), Yi Yu (Zenodo 24733554), `mfflanag1/erdos-709`.
- **No encontré** ninguna configuración deficiente explícita con $k\ge 3$, ni ninguna cota $f(n)\ge 4$ para un $n<999\,999$, ni cotas explícitas válidas para todo $n$ a partir de un umbral. Busqué en: los envíos de #709 de este sitio (solo `n3ne63`), las filas de MathMining, GitHub (repositorios «erdos 709», «erdos-709», «erdos709»; READMEs de los ocho que aparecen, salvo uno que no tiene; lista de repositorios de rolottr), issues de teorth/erdosproblems, la wiki de plasma-ai/erdos, DataCite/Zenodo, OEIS (por palabras clave, sin nada pertinente) y la web. No leí erdosproblems.com.

## 3. Resultados

**Lema 1 (a) (encaje; esencialmente Green–Ruzsa / La5u / van Doorn–Li–Tang).** Si existe una configuración deficiente de tipo $(k,N)$, entonces para todo $n\ge N$ y todo $\varepsilon>0$ hay un conjunto $A$ de $n$ enteros $\ge 2$ con máximo $M$ y un bloque deficiente para $A$ con más de $(k+1-\varepsilon)M$ enteros. En particular $f(n)\ge k+1$ para todo $n\ge N$.

**Teorema 2 (a).** Sea $U=\{0,1,3,4,7,8\}$. Las 17 ternas $(2\beta,\ \beta+\gamma,\ 2\gamma)$ con $\beta,\gamma\in U$ y $\beta+\gamma\in\{4,7,8,11\}$ son progresiones de 3 términos cuyos pasos $\gamma-\beta$ recorren, una vez cada uno, $-8,-7,\dots,8$. Ocupan $6+4+6=16$ puntos. Es una configuración deficiente de tipo $(3,17)$. Por tanto
$$f(n)\ge 4\quad\text{para todo } n\ge 17 .$$

**Ejemplo 2′ (d), comprobable con tres líneas de Python (sección 7).** $A=\{257,262,267,\dots,337\}$ (17 enteros, razón 5). El bloque de $L=1027>3\cdot 337$ enteros consecutivos que empieza en
$$a+1,\qquad a=1\,051\,357\,561\,611\,024\,729\,032\,257\,433\,130\,136\,079,$$
contiene solo 16 múltiplos de elementos de $A$ (tres de cada uno). Así, $f(17)>3$ con números pequeños.

**Teorema 3 (d).** El fichero `datos/config_k4_N54.txt` es una configuración deficiente de tipo $(4,54)$: 54 progresiones de 4 términos con pasos distintos y $53$ puntos (capas 13+16+12+12). Por tanto $f(n)\ge 5$ para todo $n\ge 54$.

**Teorema 4 (d).** El fichero `datos/config_k5_N190.txt` es una configuración deficiente de tipo $(5,190)$, con $189$ puntos (capas 41+42+23+43+40). Por tanto $f(n)\ge 6$ para todo $n\ge 190$.

**Teorema 5 (d).** El fichero `datos/config_k6_N844.txt` es una configuración deficiente de tipo $(6,844)$, con $843$ puntos (capas 180+135+128+110+131+159). Por tanto $f(n)\ge 7$ para todo $n\ge 844$.

**Teorema 6 (d).** El fichero `datos/config_k7_N3654.txt` es una configuración deficiente de tipo $(7,3654)$, con $3653$ puntos (capas 592+537+685+216+672+364+587). Por tanto $f(n)\ge 8$ para todo $n\ge 3654$.

**Resumen.** Con * lo que no encontré publicado.

| cota | válida para todo $n\ge$ | configuración | lo explícito que era público |
|---|---|---|---|
| $f(n)\ge 3$ | 6 | rejilla $3\times2$ | van Doorn–Li–Tang |
| $f(n)\ge 4$ | 17 * | 17 progresiones, 16 puntos | $f(999\,999)>4{,}15$ (un solo $n$) |
| $f(n)\ge 5$ | 54 * | 54 progresiones, 53 puntos | ídem (lectura entera: $f(999\,999)\ge5$) |
| $f(n)\ge 6$ | 190 * | 190 progresiones, 189 puntos | $f(99\,999\,999)>5{,}34$ (un solo $n$, Balsa) |
| $f(n)\ge 7$ | 844 * | 844 progresiones, 843 puntos | nada explícito |
| $f(n)\ge 8$ | 3654 * | 3654 progresiones, 3653 puntos | nada explícito |

**Lo nuevo es** (i) la configuración de 17 progresiones del teorema 2 y su consecuencia $f(n)\ge4$ para todo $n\ge17$: junto con el envío `n3ne63` y el repositorio de rolottr ($f(n)=3$ para $6\le n\le16$, si se aceptan), **17 es exactamente el primer $n$ con $f(n)>3$**, y ahí $f$ salta de 3 a al menos 4; sin el de rolottr, el primer salto está en 15, 16 o 17; (ii) las configuraciones de los teoremas 3–6 y los umbrales 54, 190, 844 y 3654, que están muy por debajo de los únicos $n$ con certificado explícito público ($999\,999$ y $99\,999\,999$), valen para todo $n$ posterior y dan en esos mismos $n$ una cota mayor ($f\ge8$ frente a $>4{,}15$ y $>5{,}34$); (iii) el ejemplo 2′. **No es nuevo** el mecanismo: el encaje por el teorema chino es de Green–Ruzsa y La5u, el alargamiento del intervalo es de van Doorn–Li–Tang, y que $f(n)\to\infty$ se sabe desde Erdős–Surányi. Tampoco mejoro ninguna cota asintótica.

## 4. Pruebas

**Lema 1.** Sean $\Delta=\max\delta_i-\min\delta_i$, $h$ el producto de los primos $\le\Delta$ y $T$ un entero con $\gcd(T,h)=1$ y $T+h\min\delta_i\ge2$. Pongo $m_i=T+h\delta_i$: son $N$ enteros distintos $\ge2$.

*Son coprimos dos a dos.* Si un primo $p$ divide a $m_i$ y a $m_{i'}$, divide a $h(\delta_i-\delta_{i'})$. Si $p\mid h$, entonces $p\mid T$, imposible. Luego $p\mid\delta_i-\delta_{i'}$, con $0<|\delta_i-\delta_{i'}|\le\Delta$; así $p\le\Delta$ y $p\mid h$, imposible.

Por el teorema chino hay un entero $X>0$ con $X\equiv-h\beta_i\pmod{m_i}$ para todo $i$. Los múltiplos de $m_i$ son los números
$$x_{i,j}=X+h\beta_i+jm_i=X+jT+h(\beta_i+j\delta_i),\qquad j\in\mathbb Z .$$
Sean $a=\max_i x_{i,-1}$ y $b=\min_i x_{i,k}$, y $B=\{a+1,\dots,b-1\}$. Un múltiplo de $m_i$ en $B$ es un $x_{i,j}$ con $a<x_{i,j}<b$; como $x_{i,-1}\le a$ y $x_{i,k}\ge b$, se tiene $0\le j\le k-1$. Para cada $j$ fijo, $x_{i,j}\in X+jT+hY_j$. Luego $B$ contiene a lo sumo $\sum_j|Y_j|<N$ múltiplos de elementos de $A_0=\{m_1,\dots,m_N\}$, y es deficiente para $A_0$.

*Tamaño.* $|B|=b-a-1=(k+1)T-hC-1$ con $C=\max_i(\beta_i-\delta_i)-\min_i(\beta_i+k\delta_i)$, y $M=\max m_i=T+h\max\delta_i$. Al crecer $T$ (por ejemplo $T=1+qh$), $|B|/M\to k+1$.

*Todo $n\ge N$.* Tomo $T$ tan grande que $|B|>(k+1-\varepsilon)M$ y $M-1\ge n$, y añado a $A_0$ otros $n-N$ enteros de $[2,M]$. El máximo sigue siendo $M$ y la subfamilia $A_0$ sigue violando Hall en $B$. Como $|B|\ge kM$ para $T$ grande, un sub-bloque de exactamente $kM$ enteros es deficiente, así que $k$ no sirve y $f(n)\ge k+1$ (en la lectura real, porque $|B|/M\to k+1$). ∎

**Teorema 2.** Las 17 parejas $(\beta,\gamma)$ y sus pasos $\gamma-\beta$:

| $\beta+\gamma$ | parejas $(\beta,\gamma)$ | pasos |
|---|---|---|
| 4 | $(0,4),(1,3),(3,1),(4,0)$ | $4,2,-2,-4$ |
| 7 | $(0,7),(3,4),(4,3),(7,0)$ | $7,1,-1,-7$ |
| 8 | $(0,8),(1,7),(4,4),(7,1),(8,0)$ | $8,6,0,-6,-8$ |
| 11 | $(3,8),(4,7),(7,4),(8,3)$ | $5,3,-3,-5$ |

Los 17 pasos son distintos. La terna $(2\beta,\beta+\gamma,2\gamma)$ es una progresión de paso $\gamma-\beta$. Capas: $Y_0=Y_2=2U$ (6 puntos) e $Y_1=\{4,7,8,11\}$ (4 puntos). $16<17$, y se aplica el lema 1 con $k=3$. ∎

En el lema 1 esto da $h=30030$, $m_\delta=T+30030\,\delta$ ($|\delta|\le8$) y $|B|=4T-32h-1$, que supera $3M=3(T+8h)$ en cuanto $T>56h+1$. El ejemplo 2′ usa la misma configuración con $h=5$, $T=297$ y el teorema chino generalizado (los módulos no son coprimos, pero las congruencias son compatibles); solo se afirma lo que comprueban los programas.

**Teoremas 3–6.** Dada la lista de pares, la deficiencia es un recuento finito (pasos distintos, tamaño de las capas); lo hace `comprueba_config.py`. Después se aplica el lema 1.

## 5. Método y comprobaciones

Las configuraciones se buscaron así. Para $k=3$: búsqueda exhaustiva (`busca_k3.c`) sobre $U,W\subseteq[0,R]$ y conjuntos de sumas. Para $k\ge4$: recocido simulado (`recocido.c`) sobre listas de pares $(\beta,\delta)$, y poda posterior. La búsqueda no forma parte de la prueba: solo cuenta la lista final.

1. **Configuraciones.** `comprueba_config.py` confirma en cada fichero que los pasos son distintos y cuenta las capas: $(3,17)$: 6+4+6=16; $(4,54)$: 53; $(5,190)$: 189; $(6,844)$: 843; $(7,3654)$: 3653. `comprueba_config_b.py`, escrito aparte, da los mismos recuentos. El primero también confirma que las cinco primeras son minimales (al quitar cualquier progresión dejan de ser deficientes); en la de 3654 no lo comprobé.
2. **Certificados numéricos.** `genera_certificado.py` aplica el lema 1 y escribe $A$, $a$ y $L$. Dos verificadores escritos por separado leen solo ese fichero: `verifica_a.py` enumera los múltiplos de cada módulo por división entera y cuenta la unión; `verifica_b.py` trabaja con posiciones relativas, calcula un emparejamiento máximo por caminos aumentantes y comprueba que al quitar un módulo cualquiera sí hay múltiplos distintos. Resultados (los dos coinciden):

| certificado | $n$ | $M$ | $L/M$ | múltiplos en el bloque |
|---|---|---|---|---|
| `cert_k3_pequeno` (ej. 2′) | 17 | 337 | 3,0475 | 16 |
| `cert_k3_q57` | 17 | 1 951 951 | 3,0154 | 16 |
| `cert_k3_q100000` | 17 | 3 003 240 241 | 3,99936 | 16 |
| `cert_k4_q1000` | 54 | $\approx1{,}96\cdot10^{24}$ | 4,7108 | 53 |
| `cert_k5_q2000` | 190 | $\approx5{,}42\cdot10^{101}$ | 5,3110 | 189 |
| `cert_k6_q100000` | 844 | $\approx1{,}97\cdot10^{417}$ | 6,9308 | 843 |

3. **Recorrido literal.** `verifica_b.py --literal` recorre **todos** los enteros del bloque y prueba `x % m == 0` con cada módulo: en `cert_k3_pequeno` (1027 enteros) y en `cert_k3_q57` (5 885 883 enteros) encuentra los mismos 16 múltiplos y emparejamiento máximo 16.
4. **Control con lo conocido.** La rejilla $3\times2$ ($k=2$, 6 progresiones, 5 puntos) pasa por los mismos programas y da $A=\{23,25,27,29,31,33\}$ con un bloque de 68 enteros ($>2M$) y 5 múltiplos, es decir, la obstrucción conocida.
5. **Control negativo.** $q=56$ en la configuración $(3,17)$ da $L=3M$ exactamente y $q=57$ es el primero con $L>3M$, como predice la fórmula $|B|=4T-32h-1$.
6. **¿Menos de 17?** (d, solo evidencia.) `busca_k3.c` no encuentra ninguna configuración deficiente de 3 términos con $N\le16$ del tipo «$\beta\in U$, $\gamma\in W$» para $(|U|,|W|,R)$ = (5,5,24), (5,6,18), (6,6,16), (4,6,20), (4,7,18), (4,8,16), (5,7,15), (6,7,13); el recocido tampoco para $N=16$. No es una demostración.

7. **Comprobación independiente** (Claude Opus 5.5, con un programa propio escrito sin leer los de arriba: `codigo/comprobacion_independiente.py`; salida en `datos/comprobacion_independiente.txt`).
   - Releí la prueba del lema 1 y la del teorema 2.
   - En los seis ficheros de configuración, los pasos son distintos y las capas suman $5,16,53,189,843,3653$ puntos, uno menos que el número de progresiones.
   - Para $k=2,3,4,5$ construí desde cero el certificado del lema 1: módulos, comprobación de que son coprimos, $X$ por el teorema chino, el bloque $B$ y el recuento aritmético de múltiplos. Usé el menor $q$ con $|B|>kM$. Resultados: $q=13,57,276,1343$; $|B|/M=2{,}062;\ 3{,}015;\ 4{,}003;\ 5{,}0007$; $5,16,53,189$ múltiplos para $6,17,54,190$ módulos. Con $k=3$ sale el mismo bloque de 5 885 883 enteros que en el punto 3.
   - El ejemplo 2′, recorriendo el bloque entero, da 16 múltiplos.
   - Para $k=6,7$ solo comprobé la configuración (pasos y capas); el teorema se sigue entonces del lema 1.

**No comprobado.** Que 54, 190, 844 y 3654 sean mínimos (no lo afirmo; que 17 lo sea depende de `n3ne63` y de rolottr, que cito sin haberlos verificado). En `cert_k6_q100000` el verificador B no hace el control de quitar un módulo ($n>200$). Los certificados grandes solo con aritmética exacta de Python, sin recorrido literal. Para $(7,3654)$ no construí $X$ (tendría unos 7 millones de cifras) ni hay fichero de certificado: `comprueba_simbolico.py` comprueba que los módulos del lema son coprimos dos a dos y cuenta las posiciones $x_{i,j}-X$ que caen en el bloque (con $q=200000$: $L/M=7{,}8279$, 7 múltiplos por módulo, 3653 puntos); el mismo programa reproduce los números de `cert_k6_q100000`. Así, el teorema 6 se apoya en el recuento, en el lema 1 y en esa comprobación, no en una verificación con el entero $X$. Sin Lean.

## 6. Qué queda abierto

- El valor exacto de $f(17)$ (aquí solo $f(17)\ge4$) y, si no se aceptan los trabajos citados, $f(15)$ y $f(16)$.
- El menor $N$ con $f(N)\ge5$, $\ge6$, $\ge7$ y $\ge8$: 54, 190, 844 y 3654 son solo cotas superiores, salidas de una búsqueda heurística.
- El orden de magnitud de $f(n)$. Estas configuraciones dan umbrales explícitos, no mejoran las cotas asintóticas.

## 7. Reproducir

```
python3 -I codigo/comprueba_config.py datos/config_k3_N17.txt      # y los demás config_*.txt
python3 -I codigo/genera_certificado.py datos/config_k3_N17.txt 57 cert.txt
python3 -I codigo/verifica_a.py cert.txt ; python3 -I codigo/verifica_b.py cert.txt --literal
python3 -I codigo/busca_pequeno.py datos/config_k3_N17.txt 60 peq.txt   # ejemplo 2'
python3 -I codigo/comprueba_simbolico.py datos/config_k7_N3654.txt 200000
cc -O3 -o busca_k3 codigo/busca_k3.c && ./busca_k3 6 6 12 21       # imprime la configuración de 17 (la llama k=17)
cc -O3 -o recocido codigo/recocido.c -lm && ./recocido 4 56 40 150000000 11   # luego codigo/poda.py
```

Solo Python 3 estándar y un compilador de C. Todo corre en segundos, salvo el recorrido literal de `cert_k3_q57` (unos 15 s) y el recocido (minutos).

Comprobación mínima del ejemplo 2′, sin ficheros:

```python
a=1051357561611024729032257433130136079
A=range(257,338,5)
print(len(A), len({x for x in range(a+1,a+1028) if any(x%m==0 for m in A)}))  # 17 16
```
