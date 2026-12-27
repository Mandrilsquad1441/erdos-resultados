# Erdős #461: mínimo exacto de $f(n,t)$ para $65\le t\le69$ ($m=32,32,32,33,33$), más allá de la tabla publicada

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos461 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional. **No** decide si $f(n,t)\gg t$. Amplía la tabla exacta pública de $m(t)=\min_n f(n,t)$, que llegaba a todo $t\le54$ y a los $t$ pares hasta $64$ (quantavane, 20-11-2026), con $m(65)=m(66)=m(67)=32$ y $m(68)=m(69)=33$, y confirma con dos programas los $t$ impares $55,\dots,63$, que allí salieron de un solo programa. En $t=67$ y $t=69$ deja de valer la regla $m(t)=\lfloor(t-1)/2\rfloor$, que se cumple para todo $57\le t\le66$ y en $t=68$.

## 1. Enunciado y notación

$s_t(m)=\prod_{p<t}p^{v_p(m)}$ es la parte $t$-lisa de $m$ y $f(n,t)$ es el número de valores distintos de $s_t(m)$ para $m\in[n+1,n+t]$. Erdős y Graham preguntan si $f(n,t)\gg t$ uniformemente en $n$ y $t$; dicen poder probar $f(n,t)\gg t/\log t$. Escribo $m(t)=\min_{n\ge0}f(n,t)$. Para cada primo $p<t$, $a_p$ es el menor exponente con $p^{a_p}\ge t$, y $Q_t=\prod_{p<t}p^{a_p}$. Llamo «posiciones» a $i=1,\dots,t$ y «etiqueta» de $i$ a $s_t(n+i)$.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **rolottr/erdos-461-constant-0382** (GitHub, 25-12-2026, 09:33 UTC; lo vi después de escribir esto): certificados por el teorema chino del resto con $f(n,t)\le0{,}3821\,t$ para $t$ entre 500 y 16 000. Son cotas superiores para $t$ grandes. No da ningún $m(t)$ exacto, así que no toca $t=55,\dots,69$.
- **Envío `rxet6g` de este sitio** (David Balsa, 25-12-2026, VERIFIED; revisado después de escribir esto): ejemplos explícitos con $f(n,500)=212$, $f(n,1000)=420$ y $f(n,2000)=816$, es decir, cotas superiores de $m(t)$ para $t$ grandes. No da valores exactos de $m(t)$ y no se solapa con los de este envío ($t\le69$).
- **Informe del sitio** (/report/461, 26-07-2026): $m(t)$ exacto para $t\le13$ por enumeración periódica, y $f(n,500)=218$ con un $n$ explícito.
- **backlands420** (/submission/5vsybf, 24-12-2026, verificado): $m(14),\dots,m(17)=8,8,9,9$.
- **quantavane** (GitHub `arhancanli/quantavane-erdos-results`, carpeta `461`, commit 061fd87 del 20-11-2026): $m(t)$ exacto para $2\le t\le54$ y $t=56,58,60,62,64$, con dos programas, un árbitro y testigos por CRT. Da también $27,28,29,30,31$ para $t=55,57,59,61,63$, obtenidos con un solo programa y, según su texto, «no contados» como resultado. Además, cotas superiores como $f(n,2560)=1004$.
- **Foundation-0** (GitHub `Foundation-0/math0`, `studies/erdos-open-progress-2/erdos_461`, 19-12-2026): $m(t)$ para $2\le t\le56$ por ramificación y poda, con los mismos valores. Así $t=55$ y $t=56$ ya tenían dos fuentes.
- Cotas superiores para un solo $t$ grande: AlecKriebel/Math (PR 1181, 10-10-2026) da $f(N,500)=208$; RexHannes y ProofFleet dan valores muestreados. Los otros envíos de este sitio (Javi Lopez /submission/73w2h8, DotCSV /submission/de8cad), egeoztass/erdos-461-lean (según su descripción, cotas inferiores parciales en Lean) y el issue 1114 de 1337isnot1337/solved-conjectures son argumentos teóricos, sin valores de $m(t)$. Lo mismo los registros de Zenodo 24705985, 24721862 y 24721864 (resultados para el caso típico, de diciembre de 2026) y el repositorio Javilop/erdos-461-smooth-components (actualizado el 24-12-2026: cotas lineales bajo condiciones, con Lean).
- OEIS A401328 es la tabla de $f(n,k)$; no encontré en OEIS la sucesión de mínimos (busqué el tramo $20,21,21,22,22,22,23,23,23,24,24,25,25,26,27$). La página de plasma-ai/erdos (#461 abierto, sin reclamaciones) solo da $t=2,3$.
- **No encontré $m(t)$ para ningún $t\ge65$.** Busqué en GitHub (repositorios «erdos 461», código «erdos 461 minimum f(n,t) exhaustive» y «461 min_n f(n,t)», issues), en teorth/erdosproblems (sus issues sobre #461 solo enlazan OEIS), en plasma-ai/erdos, en OEIS, en la web (solo aparecen quantavane, el informe del sitio y trabajos teóricos) y en los envíos de este sitio; repetí la búsqueda de repositorios e issues al terminar.

**Lo nuevo es** el valor exacto de $m(t)$ para $t=65,\dots,69$: $m(65)=m(66)=m(67)=32$ y $m(68)=m(69)=33$ (resultados 1 y 2), con lo que la regla $m(t)=\lfloor(t-1)/2\rfloor$ falla en $t=67$ y $t=69$; y la confirmación con dos programas de los $t$ impares $55,\dots,63$, que quantavane había obtenido con uno solo y no daba por resultado (resultado 3). **Ya era público**: $m(t)$ para $t\le54$ y para los $t$ pares hasta $64$ (quantavane; Foundation-0 hasta $56$; backlands420 y el informe para $t$ pequeños), los valores de un programa en $t=55,\dots,63$ y las cotas superiores para $t$ grandes.

- **Envíos posteriores** (revisados el 27-12-2026 hacia las 03:50 CET, antes de enviar; aparecieron en el sitio después de que escribiera esto): x28hda (thealex9817, 25-12-2026) reproduce los mínimos para $t=13,\dots,17$ y da valores alcanzados, no mínimos probados, para $t=18,\dots,22$; evg5zv (Nicolas Fernando Martini, 25-12-2026) da cotas superiores explícitas para $t$ grande ($t=500$ a $16\,000$), igual que davidbp87-droid/erdos-461-constant-0408 (David Balsa, 25-12-2026; $t=500,1000,2000$). Ninguno trata $55\le t\le69$, así que no cambian lo que reclamo.

## 3. Resultados

### Resultado 1 (d): $m(65)=32$, $m(66)=32$ y $m(68)=33$

Para $t=65$ y $t=66$ hay un $n$ explícito con $f(n,t)=32$, y para $t=68$ uno con $f(n,68)=33$ (de 50, 51 y 54 cifras, en `datos/testigos.txt`). Dos programas exhaustivos, A y B, escritos por separado, comprueban que ningún resto de $n$ módulo $Q_t$ da $f(n,t)\le m(t)-1$ (tabla del resultado 3). Por el lema 1 eso cubre todos los $n\ge0$.

### Resultado 2 (a, d): $m(67)=32$ y $m(69)=33$

A da unos restos para los que D reconstruye un $n$ de 50 cifras con $f(n,67)=32$, así que $m(67)\le32$; como 66 no es primo, el lema 6 da $m(67)\ge m(66)=32$. Igual, el $n$ de 54 cifras del testigo de $t=68$ cumple también $f(n,69)=33$ (lo da A buscando en $t=69$ y lo recalcula D), y como 68 no es primo, $m(69)\ge m(68)=33$. Como control, A recorre todo y no encuentra ningún $n$ con $f(n,67)\le31$ (306 s).

### Resultado 3 (d): los dos programas en $t=55,\dots,66$ y $t=68$

En la tabla, «sí» quiere decir que el programa recorrió todo y no encontró ningún $n$ con $f(n,t)\le m(t)-1$; entre paréntesis, el tiempo de esa ejecución (un hilo, con otra carga en la máquina). La última columna es el tamaño del $n$ con $f(n,t)=m(t)$ que da A y que D recalcula desde la definición.

| $t$ | $m(t)$ | antes | A | B | testigo |
|---|---|---|---|---|---|
| 55 | 27 | quantavane (1 programa), Foundation-0 | sí (16 s) | sí (30 s) | 43 cifras |
| 56 | 28 | quantavane, Foundation-0 | sí (41 s) | sí (75 s) | 41 cifras |
| 57 | 28 | quantavane, 1 programa | sí (28 s) | sí (62 s) | 42 cifras |
| 58 | 28 | quantavane | sí (19 s) | sí (49 s) | 43 cifras |
| 59 | 29 | quantavane, 1 programa | sí (63 s) | sí (134 s) | 43 cifras |
| 60 | 29 | quantavane | sí (38 s) | sí (80 s) | 46 cifras |
| 61 | 30 | quantavane, 1 programa | sí (102 s) | sí (288 s) | 46 cifras |
| 62 | 30 | quantavane | sí (64 s) | sí (143 s) | 50 cifras |
| 63 | 31 | quantavane, 1 programa | sí (177 s) | sí (405 s) | 50 cifras |
| 64 | 31 | quantavane | sí (100 s) | sí (258 s) | 49 cifras |
| 65 | 32 | — (nuevo) | sí (620 s) | sí (1172 s) | 50 cifras |
| 66 | 32 | — (nuevo) | sí (373 s) | sí (859 s) | 51 cifras |
| 68 | 33 | — (nuevo) | sí (641 s) | sí (1512 s) | 54 cifras |

Así, para $t\ge44$ la tabla exacta queda así (* = nuevo):

| $t$ | 44 | 45 | 46–52 | 53 | 54 | 55 | 56 | 57 | 58 | 59 | 60 | 61 | 62 | 63 | 64 | 65 | 66 | 67 | 68 | 69 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| $m(t)$ | 22 | 23 | $\lfloor t/2\rfloor$ | 27 | 27 | 27 | 28 | 28 | 28 | 29 | 29 | 30 | 30 | 31 | 31 | 32* | 32* | 32* | 33* | 33* |

Es decir, $m(t)=\lfloor (t-1)/2\rfloor$ para $t=55$ y para todo $57\le t\le66$ ($\lfloor t/2\rfloor$ en los impares y $t/2-1$ en los pares), y también en $t=68$ ($m=33$), pero $m(67)=32<33$ y $m(69)=33<34$.

**Observación (c).** Según quantavane, el valor $\lfloor t/2\rfloor+1$ del «centro» ($Q_t\mid n+h$ en la posición central) es óptimo hasta $t=43$. Entre $t=44$ y $56$, $m(t)-\lfloor t/2\rfloor$ vale $0$ salvo en $t=45$ y $t=53$ (vale $1$); entre $57$ y $66$ vale $0$ en los impares y $-1$ en los pares, y en $t=67,68,69$ vale $-1$. Esto, junto con las cotas de quantavane ($f(n,2560)=1004\approx0{,}39\,t$), sugiere que $m(t)/t$ sigue bajando despacio, pero ningún dato finito decide si se queda por encima de una constante positiva.

## 4. Lemas y pruebas (a)

**Lema 1 (tope y periodo).** Si $i\ne j$ son posiciones, a lo sumo una cumple $v_p(n+i)\ge a_p$, porque $p^{a_p}\ge t>|i-j|$. Por eso la igualdad de etiquetas no cambia si cada $v_p$ se sustituye por $\min(v_p,a_p)$, y $f(n,t)$ solo depende de $n\bmod Q_t$.
*Prueba.* Dos etiquetas son iguales si y solo si coinciden todas las $v_p$, $p<t$. Si las dos $v_p$ son $<a_p$, el tope no las cambia; si una es $\ge a_p$, la otra es $<a_p$ y siguen distintas con el tope. Y $\min(v_p(n+i),a_p)$ depende solo de $n+i\bmod p^{a_p}$. $\square$

**Lema 2 (etiquetas grandes).** Si $s_t(n+i)\ge t$, ninguna otra posición tiene esa etiqueta.
*Prueba.* Si $s_t(n+i)=s_t(n+j)=L$ con $i\ne j$, $L$ divide a $n+i$ y a $n+j$, luego a $i-j$, y $0<|i-j|<t$ da $L<t$. $\square$
Así, una posición con $v_p\ge a_p$, o cuyo producto parcial ya llega a $t$, es una clase de un solo elemento.

**Lema 3 (refinamiento).** Para un conjunto $S$ de primos $<t$, sea $c_S$ el número de clases de la partición de las posiciones según $\prod_{p\in S}p^{v_p(n+i)}$, donde las posiciones que el lema 2 ya hace únicas cuentan cada una como clase propia. Si $S\subseteq S'$, entonces $c_S\le c_{S'}$, y $c_S\le f(n,t)$.
*Prueba.* Dos posiciones con productos parciales distintos para $S$ difieren en algún $v_p$ con $p\in S$, y siguen distintas para $S'$; las posiciones únicas lo siguen siendo. Con todos los primos $p<t$ la partición es la de las etiquetas. $\square$
Esto justifica las podas de A y B: si las clases ya pasan de la cota, ninguna elección de los primos que faltan baja de ahí.

**Lema 4 (primos grandes).** Sea $t\ge5$ y $p$ primo con $t/2\le p<t$. Si $p\mid n+i$, ninguna otra posición tiene la etiqueta de $i$.
*Prueba.* Si $s_t(n+j)=s_t(n+i)$ con $j\ne i$, entonces $p\mid n+j$, así que $p\mid i-j$, y $0<|i-j|<t\le2p$ obliga a $|i-j|=p$. Entonces $(n+i)/p$ y $(n+j)/p$ son enteros consecutivos y solo uno es par; como $p$ es impar, $v_2(n+i)\ne v_2(n+j)$, y como $2<t$, las etiquetas difieren. $\square$
*Consecuencia (la usa B).* Sean $\ell$ las clases de las posiciones según los primos $p<t/2$ (con los lemas 1 y 2), $c_\ell$ su tamaño y $h_\ell$ cuántas de sus posiciones divide algún primo de $[t/2,t)$. Entonces $f(n,t)=\sum_\ell\bigl(1+\min(h_\ell,c_\ell-1)\bigr)$: la clase conserva una etiqueta si le queda alguna posición sin tocar, y cada posición tocada es única. Qué posiciones divide un tal $p$ depende solo de $n\bmod p$ (si $p^2\mid n+i$, la etiqueta ya era única), y por el teorema chino de los restos $n\bmod\prod_{2p<t}p^{a_p}$ y los $n\bmod p$ de los primos grandes varían de forma independiente.

**Lema 5 (reflexión).** $f(n,t)=f(n',t)$ si $n'\equiv-n-t-1\pmod{Q_t}$.
*Prueba.* $n'+i\equiv-(n+t+1-i)\pmod{Q_t}$ y $v_p(-x)=v_p(x)$: las valuaciones con tope de $n'+i$ son las de $n+(t+1-i)$, y la ventana se recorre al revés. $\square$
Solo A lo usa, y solo para probar uno de cada par de patrones reflejados del primo 2.

**Lema 6 (monotonía).** Si $t$ no es primo, $f(n,t+1)\ge f(n,t)$ para todo $n$, y por tanto $m(t+1)\ge m(t)$.
*Prueba.* Los primos $<t+1$ son los primos $<t$ más $t$ si $t$ es primo; como no lo es, $s_{t+1}=s_t$. La ventana $[n+1,n+t+1]$ contiene a $[n+1,n+t]$, así que tiene al menos tantas etiquetas distintas. $\square$
Todos los valores de la tabla lo cumplen.

## 5. Método y comprobaciones

- **A** (`dfs461b.c`, C, un hilo). Para cada primo $p<t$ calcula los patrones distintos de valuaciones con tope sobre las $t$ posiciones, al recorrer los restos de $n$ módulo $p^{a_p}$, con su multiplicidad. Recorre en profundidad los primos en orden creciente; cada posición guarda su producto parcial (un entero $<t$) o la marca «única». Poda cuando las clases pasan de la cota (lema 3) y con una anticipación: descarta la rama si algún primo posterior sube las clases por encima de la holgura con todos sus patrones (también lema 3). Usa el lema 5 en el primo 2. En modo «primer testigo» imprime los restos $n\bmod p^{a_p}$ de un $n$ con $f\le$ cota.
- **B** (`lb461b.c`, C, un hilo, escrito por separado y sin compartir código con A). Enumera solo los primos $p<t/2$; las clases son identificadores que se refinan por (clase, valuación). Los primos de $[t/2,t)$ se tratan en las hojas con la consecuencia del lema 4: mínimo exacto de $\sum_\ell\min(h_\ell,c_\ell-1)$ sobre los $n\bmod p$. No usa reflexión ni anticipación.
- **C** (`brute461.c`, C): la definición literal. Para cada $n$ de un intervalo calcula $s_t(n+i)$ dividiendo por cada primo $p<t$ mientras se pueda, ordena las $t$ etiquetas y cuenta las distintas. No usa ningún lema.
- **D** (`verify_cert.py`, Python 3, enteros exactos): reconstruye $n$ por el teorema chino de los restos a partir de los restos que imprime A y calcula $f(n,t)$ por división por tentativa.

Comprobaciones:
1. A (sin reflexión), B y C dan el mismo mínimo y el mismo número de $n$ minimizadores en un periodo para $3\le t\le13$; C recorre literalmente los $Q_t$ valores de $n$ (hasta $Q_{13}=64\,033\,200$). A y B coinciden también en el mínimo y en el número de minimizadores módulo $Q_t$ para $14\le t\le24$ (`datos/countcheck.txt`, hecho con `countcheck.py`).
2. Los mínimos de A coinciden con todos los publicados que recalculé: $t\le13$ (informe), $14$–$17$ (backlands420), y quantavane/Foundation-0 en $t=55,\dots,64$. C, recorriendo todos los $n$ desde 0 sin usar el periodo, encuentra que el menor $n$ con $f(n,t)\le m(t)$ es $12\,252\,230$ ($t=18$), $73\,513\,430$ ($t=19$) y $2\,109\,177$ ($t=26$), y que en ellos $f=m(t)$.
3. Para cada $t=55,\dots,66$ y $t=68$, A y B terminan sin encontrar ningún $n$ con $f(n,t)\le m(t)-1$; A en modo «primer testigo» devuelve unos restos con $f=m(t)$, y D reconstruye el $n$ (de 40 a 54 cifras) y obtiene $f(n,t)=m(t)$ (`datos/A_runs.txt`, `datos/B_runs.txt`, `datos/testigos.txt`).
4. Controles negativos: cambiar en un testigo el resto módulo $81$ en una unidad sube $f$ (de 28 a 36 en $t=57$, de 29 a 37 en $t=60$, de 31 a 38 en $t=63$).

## 6. Qué queda abierto

La pregunta de Erdős y Graham, y $m(t)$ para $t\ge70$. Para $t=68$, que sigue a un primo, el lema 6 no daba nada e hizo falta la búsqueda completa. El coste de la ejecución más cara («ninguno con $f\le m-1$») pasa en A de 177 s ($t=63$) a 641 s ($t=68$), y en B de 405 s a 1512 s. Una búsqueda con A de algún $n$ con $f(n,70)=33$ no terminó en 15 minutos, así que solo sé que $m(70)\in\{33,34\}$: el lema 6 da $m(70)\ge33$, y el $n$ del testigo de $t=69$ da $f(n,70)=34$ (recalculado con D). Algunos valores más son alcanzables, pero no cambian la naturaleza del resultado.

## 7. Reproducir

```
cc -O3 -march=native -o dfs461b dfs461b.c; cc -O3 -march=native -o lb461b lb461b.c; cc -O3 -march=native -o brute461 brute461.c
./dfs461b 65 31 1 0 2      # A: "no n with f<=UB"
./lb461b 65 31             # B: "none<=UB"
python3 -I verify_cert.py "$(./dfs461b 65 32 1 1 2)"   # A da un testigo y D lo comprueba: f=32
python3 -I countcheck.py 24                            # comprobación 1 (usa los tres binarios)
./brute461 18 0 12252231 10                            # comprobación 2
```
(igual con $t=66$ y cotas 31/32, $t=68$ y 32/33, y `./dfs461b 69 33 1 1 2` para el testigo de $t=69$; argumentos de A: $t$, cota, reflexión, primer testigo, anticipación.)
