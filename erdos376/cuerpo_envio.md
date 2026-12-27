# Erdős #376: mapa exacto de décadas y de desiertos hasta $10^{2000}$, un desierto récord de 31 órdenes de magnitud y la menor solución por encima de $10^{10000}$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos376 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional. **No** decide si hay infinitos $n$ con $\gcd\!\big(\binom{2n}{n},105\big)=1$. No enumera todas las soluciones: localiza con exactitud dónde las hay y dónde no, mucho más allá del censo completo público.

## 1. Enunciado y notación

Erdős #376 (Graham): ¿hay infinitos $n$ con $\binom{2n}{n}$ coprimo con $105$? Por Kummer, para $p$ primo impar, $p\nmid\binom{2n}{n}$ si y solo si todos los dígitos de $n$ en base $p$ son $\le (p-1)/2$. Sea $S_b$ el conjunto de enteros $n\ge 0$ con todos los dígitos en base $b$ menores o iguales que $(b-1)/2$. Las **soluciones** son los elementos de $S=S_3\cap S_5\cap S_7$ (OEIS A030979, que incluye el $0$). Llamo **década** $e$ al intervalo $[10^e,10^{e+1})$, y **desierto** a un par $(a,b)$ de soluciones consecutivas ($1\le a<b$, ninguna solución entre ambas) con $b\ge 100a$.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Envío `c7aa8p` de este sitio** (N. F. Martini, 24-12-2026, PARTIAL el 25-12-2026; revisado después de escribir esto): los recuentos hasta $10^{200}$ y la exclusión con 11 hasta $10^{1000}$ del repositorio de rolottr citado abajo. Ya los trato como públicos; lo nuevo de este envío está por encima de $3^{600}$ y, para el primo 11, por encima de $10^{1000}$.
- **OEIS A030979**: b-file de J. Croom, completo hasta $10^{100}$ (14 274 términos con el $0$).
- **Informe del sitio** (/report/376, 28-07-2026): la misma lista hasta $10^{100}$, $A(10^{100})=14\,273$. Sin envíos de usuarios en /problem/376 (comprobado hoy).
- **farev/Matematica** (GitHub, `conjectures/graham-105`, 14-08-2026): censo completo por debajo de $3^{600}\approx1{,}87\cdot10^{286}$ (585 823 270 términos), recuentos $G(3^k)$, la observación de que $[3^{474},3^{530})$ no contiene soluciones (unos 26,7 órdenes de magnitud) y que $0,1,3160$ son las únicas soluciones coprimas además con 11 por debajo de $3^{600}$. **Es el censo público más extenso que encontré.**
- **rolottr/erdos-376-binomial-105-frontier** (GitHub, 24-12-2026): recuentos por década hasta $10^{200}$ ($A(10^{200})=4\,775\,434$) y la exclusión con 11 hasta $10^{1000}$.
- **jaredwilder/erdos376-successor-frontier** (GitHub, 11-09-2026): la menor solución $\ge 10^{1000}$ (1006 dígitos) y el argumento de «cierre por sucesores» que uso en el lema 2.
- Literatura: Erdős–Graham–Ruzsa–Straus (1975, dos primos), Pomerance (2015, heurística $x^{0{,}02595\ldots}$), Bloom–Croot (arXiv:2509.02835), Yu (arXiv:2004.05924). Ninguno da datos más allá de los anteriores.
- **No encontré** ningún dato sobre soluciones por encima de $1{,}87\cdot10^{286}$, salvo la solución aislada de 1006 dígitos. Busqué en GitHub (repositorios «erdos 376», «erdos376», «A030979», «binomial 105»; código: los primeros dígitos de los valores nuevos de abajo, 0 resultados), issues de teorth/erdosproblems, wiki de plasma-ai/erdos (#376 abierto, sin reclamaciones), OEIS (no hay sucesión con los recuentos), MathMining (0 filas sobre #376) y este sitio.

**Lo nuevo es** (i) el mapa de décadas para $287\le e<2000$: qué décadas contienen soluciones y la primera y la última solución de cada una (422 décadas habitadas nuevas); (ii) la lista completa de los desiertos cuyo extremo superior está entre $3^{600}$ y $10^{2000}$ (293 pares), entre ellos uno de cociente $2{,}65\cdot10^{31}$, mayor que el de $[3^{474},3^{530})$, que era el mayor conocido; (iii) la menor solución $\ge10^{k}$ para $k=2000,5000,10000$; (iv) la exclusión con el primo 11 hasta $10^{10000}$. **Ya era público** todo lo que queda por debajo de $3^{600}$: las 78 décadas habitadas con $e\le 285$, los 44 desiertos con $b<3^{600}$ (incluido el de $1{,}75\cdot10^{27}$), los recuentos $A(10^e)$ hasta $10^{250}$ y la solución de 1006 dígitos; aquí solo sirven de control.

- **Envíos posteriores** (revisados el 27-12-2026 hacia las 03:50 CET, antes de enviar; aparecieron en el sitio después de que escribiera esto): m46mjk (David Balsa, 25-12-2026, censo hasta $10^{120}$) y wnkpal (Aleznox, 25-12-2026, $A(10^{150})=428\,799$). Los dos quedan por debajo de $3^{600}\approx10^{286}$, donde empieza lo que reclamo.

## 3. Resultados

### Resultado 1 (d): mapa de décadas hasta $10^{2000}$

De las 2000 décadas $[10^e,10^{e+1})$, $0\le e<2000$, **exactamente 500 contienen alguna solución**. Por tramos de 250 décadas ($e\in[0,250),[250,500),\dots$): 69, 63, 64, 51, 71, 66, 60, 56. El fichero `datos/mapa2000_cyl.txt` da, para cada década habitada, $e$, la menor y la mayor solución de la década (SHA-256 del fichero: `fedb1fcea336df14bfe6d34316fdd559aecadec75456f77446f4e6141f12d3b3`). La primera década habitada por encima del censo público es $e=292$ (menor solución $3{,}3216\ldots\cdot10^{292}$) y la última por debajo de $10^{2000}$ es $e=1998$.

### Resultado 2 (d): todos los desiertos hasta $10^{2000}$

Hay **exactamente 337 pares de soluciones consecutivas $(a,b)$ con $b\ge100a$ y $b<10^{2000}$** (44 con $b<3^{600}$, ya públicos; 293 nuevos). `datos/desiertos2000.txt` los lista (SHA-256 `ae3703913b2bd6190b422c64ce2403d870d535126eb6dae7e66ae80eea77d4d8`). Número de desiertos con $b/a\ge10^t$:

| $t$ | 2 | 5 | 10 | 15 | 20 | 25 | 30 |
|---|---|---|---|---|---|---|---|
| total | 337 | 128 | 36 | 8 | 3 | 2 | 1 |
| de ellos con $b<3^{600}$ (públicos) | 44 | 14 | 7 | 1 | 1 | 1 | 0 |

Los mayores:

| dígitos de $a$ | dígitos de $b$ | $\lfloor b/a\rfloor$ | |
|---|---|---|---|
| 791 | 822 | $2{,}6520\cdot10^{31}$ | nuevo, récord |
| 226 | 254 | $1{,}7532\cdot10^{27}$ | público (farev: $[3^{474},3^{530})$) |
| 1887 | 1911 | $6{,}9458\cdot10^{23}$ | nuevo |
| 504 | 522 | $1{,}4901\cdot10^{18}$ | nuevo |
| 1556 | 1574 | $5{,}4711\cdot10^{17}$ | nuevo |

**Desierto récord.** Sean

$a^*=$ `15108607546817248205068999926166923680903885970569774743787309519686666784036854393642565782327983764577100823015611300782734089114735497614687940379841713534227113456996822070404479655612361092282995250727127951337736764956115633588221120669603158144940038679061983661972614076027916430796758673100920893299220295355308719983634160283096022554240306795530871718760133356227998061024629105559689470689448549544015136288233740036991223398815370258585410162304687906225872388519998660606389228860020403838969601539870817072255418996743895475845279510008461225935254617755058817667433947719076258408699974587969339085872136482030399526307651415748078023443546498375906937823371103756440134383248419391097586266409194816707173630065454868574953995423624075822414184226029586273446759369447453435`

$b^*=$ `400689612764375070800700792119906127768021065997210761917136225780326303142955198085911833863428314464172910057187319707168931913602693065388768972509676670122148722549836999898469259918956882824635949395777960176056790230594079171620909366972800838962167216106816668405157356231180049949882589941006949247124717492318703910636375425835876868773078925549983090866500181861600233293720511367552429589514829286753664328579057899957428496731396156610396855949606113947824499253240276159556612883402238823466328181572409422178525341070745303494470747477381726468085460920244062776795032384764291187455980629846375233321688488942948992264448796393195109217271564029999119270200950349943948201657722424503413722076180540189221477389349437602716137700890888230336663953932607896482736795822092814122711369592004244899965200004677`

Entonces $a^*,b^*\in S$ y **ningún $n$ con $a^*<n<b^*$ cumple $\gcd(\binom{2n}{n},105)=1$**; $b^*/a^*\approx2{,}652\cdot10^{31}$. Todo par de soluciones consecutivas por debajo de $10^{2000}$ distinto de este tiene cociente menor que $1{,}76\cdot10^{27}$.

### Resultado 3 (d): menor solución por encima de $10^k$

| $k$ | dígitos de $\min\{n\in S:n\ge10^k\}$ | empieza por | SHA-256 de «decimal + salto de línea» |
|---|---|---|---|
| 1000 (público, control) | 1006 | 664834178481… | `20b4c56371db6929ffe00d73fd8c2cf7be50f25f9ddbaaa96f7f4f31da2a2847` (igual que jaredwilder) |
| 2000 | 2002 | 339898986260… | `06ea8c1a87854ee84c22ed156612ca4f2944a01be898c881bc42d9d1ec14c9da` |
| 5000 | 5002 | 680785629497… | `61a522fce7ee090831a695ae65d8caed5670897552f4cf355adac692d84017f0` |
| 10000 | 10001 | 333906505772… | `9175af7d5021ab747d1e0ffb9d4fd0e8e2441d02880a3547adf513d0fa8ad220` |

Los enteros están en `datos/min_sol_10e*.txt`. En particular existe una solución de 10 001 dígitos, y no hay ninguna en $[10^{10000},\,3{,}339\cdot10^{10000})$.

### Resultado 4 (d): el primo 11

Los únicos $n\in[0,10^{10000}]$ con $\gcd(\binom{2n}{n},3\cdot5\cdot7\cdot11)=1$ son $0$, $1$ y $3160$ (público hasta $3^{600}$ y hasta $10^{1000}$).

## 4. Pruebas de los lemas (a)

**Lema 1 (sucesor y predecesor en una base).** Sea $b$ impar, $m=(b-1)/2$, $x\ge0$ con dígitos $d_k$ en base $b$, y sea $i$ la posición más alta con $d_i>m$ (si no existe, $x\in S_b$). Sea $j>i$ la menor posición con $d_j<m$ (existe: los dígitos por encima del más alto valen 0). Entonces $\min\{y\in S_b:y\ge x\}=(\lfloor x/b^j\rfloor+1)b^j$ y $\max\{y\in S_b:y\le x\}=\lfloor x/b^{i+1}\rfloor b^{i+1}+(b^{i+1}-1)/2$.
*Prueba.* El primer número tiene los dígitos de $x$ por encima de $j$ (todos $\le m$), $d_j+1\le m$ en $j$ y ceros debajo: está en $S_b$ y es $\ge x$. Si $z\in S_b$ con $x\le z<(\lfloor x/b^j\rfloor+1)b^j$, $z$ comparte con $x$ los dígitos de posición $\ge j$; en las posiciones $i<k<j$ es $d_k=m\ge z_k$, y como $z\ge x$ debe ser $z_k=d_k$ ahí y luego $z_i\ge d_i>m$, absurdo. Para el segundo: tiene los dígitos de $x$ por encima de $i$ y $m$ en las posiciones $\le i$, luego está en $S_b$ y es $<x$. Si $z\in S_b$, $z\le x$, el prefijo de $z$ por encima de $i$ es $\le$ el de $x$; si es menor, $z$ es menor que el número propuesto; si es igual, sus dígitos bajos son $\le m$ y $z$ no lo supera. $\square$

**Lema 2 (cierre por sucesores; argumento de J. Wilder, variante cíclica).** Sea $T\ge0$ y supongamos que existe $y^*=\min\{n\in S:n\ge T\}$. Partiendo de $x=T$, se sustituye $x$ por $\mathrm{suc}_b(x)=\min\{y\in S_b:y\ge x\}$ recorriendo cíclicamente $b=7,5,3$, hasta que tres pasos seguidos no cambian $x$. El proceso termina en $x=y^*$.
*Prueba.* Si $x\le y^*$, como $y^*\in S_b$ es $\mathrm{suc}_b(x)\le y^*$. Así $x$ crece sin pasar de $y^*$, luego se estabiliza; al parar, $x\in S_3\cap S_5\cap S_7$ y $T\le x\le y^*$, de donde $x=y^*$. $\square$ Lo mismo con predecesores (ahí siempre termina, porque $0\in S$).

**Lema 3 (árbol de cilindros; es el método del informe del sitio).** Un *cilindro* de base $b$ es $[cb^r,(c+1)b^r)$ con $c\in S_b$. Un nodo es un cilindro por cada base, con intersección común no vacía con $[L,H]$. Refinar un cilindro en sus $(b+1)/2$ hijos con dígito siguiente permitido reparte $S_b\cap$cilindro sin pérdidas, y solo se descartan hijos que no cortan a los otros dos cilindros o a $[L,H]$. Por tanto el recorrido en profundidad, por dígitos crecientes (decrecientes), visita todas las soluciones de $[L,H]$ en orden creciente (decreciente); la primera hoja es el mínimo (máximo). $\square$

**Lema 4 (mapa).** Sea $f=\min\{n\in S:n\ge10^e\}$ y $e'$ su década. Entonces las décadas $e,\dots,e'-1$ están vacías, y la última solución de la década $e'$ es $\max\{n\in S:n\le10^{e'+1}-1\}$. Repitiendo desde $e'+1$ se obtiene el mapa. Dos soluciones consecutivas con cociente $\ge100$ no están en la misma década ni en décadas contiguas, así que todos los desiertos son pares (última de una década habitada, primera de la siguiente habitada) y basta filtrar esos pares por $b\ge100a$. $\square$

## 5. Método y comprobaciones

Dos programas independientes en la lógica: `cyl.py` (lema 3) y `succ_leap.py` (lemas 1 y 2). `mapa.py` aplica el lema 4 con uno u otro.

1. **Mapa con los dos métodos**: `mapa.py cyl 2000` y `mapa.py leap 2000` dan ficheros idénticos byte a byte (500 filas). La ejecución `leap` se hizo en dos tramos (desde $e=0$ y desde $e=1630$, con 4 filas de solape idénticas) para repartirla en dos procesos.
2. **Contra la lista completa**: el mapa coincide con el deducido de la lista completa hasta $10^{150}$ (48 décadas habitadas, primera y última solución de cada una). Esa lista (428 800 términos con el 0, SHA-256 `07c928fc…0c078`) la generé con tres programas propios (`enumA.py`, `enumB.c`, `cylh.c`); sus primeros 14 274 términos son idénticos al b-file de A030979 (SHA-256 `802a1053…27676`, el del informe del sitio).
3. **Contra los censos públicos**: `cylh.c` da $A(10^{200})=4\,775\,434$ y el mismo último término $\le10^{200}$ que rolottr (también `enumB.c`, mismo SHA de la lista); $A(10^{226})=A(10^{250})=29\,814\,851=G(3^{480})-1$ de farev; la mayor solución $<3^{600}$ del mapa es el entero de `data/max600.txt` de farev; el desierto de 226 a 254 dígitos es el de $[3^{474},3^{530})$.
4. **Resultado 3**: `cyl.py` y `succ_leap.py` dan el mismo entero para $k=1000,2000,5000,10000$; el de $k=1000$ tiene el SHA publicado por jaredwilder.
5. **Resultado 4**: `cyl.py 3,5,7,11 0 10^10000` devuelve $\{0,1,3160\}$ y `succ_leap.py 3,5,7,11 3161 10^10000` no encuentra ninguno.
6. **Legendre, sin Kummer**: para las 1000 soluciones del mapa y las 4 del resultado 3, $v_p((2n)!)-2v_p(n!)=0$ para $p=3,5,7$ (`legendre.py`); también para toda la lista hasta $10^{100}$.
7. **Literal**: `literal.py` calcula $\binom{2n}{n}$ exacto para $n\le30000$ y su mcd con 105 y 1155; coincide con el criterio de dígitos (soluciones: 0, 1, 10, 756, 757, 3160, 3186, 3187, 3250, 7560, 7561, 7651, 20007; con 11: 0, 1, 3160).
8. **Fuerza bruta de sucesores y predecesores** (`pruebas.py`): por base, para todo $x<5000$ y miles de enteros aleatorios de hasta 2000 bits; para $S$, sucesor de todo $T\le20007$ y predecesor de todo $T<60000$, contra la enumeración literal.

Lo que **no** hice: no enumeré las soluciones por encima de $10^{250}$ (el mapa no da recuentos $A(X)$); para $k=5000$ y $10000$ no calculé el predecesor.

## 6. Qué queda abierto

La pregunta de Erdős y Graham. Los datos muestran soluciones agrupadas y separadas por desiertos largos (el mayor, de $10^{31{,}4}$, cerca de $10^{800}$); aun así 500 de 2000 décadas están habitadas y los recuentos por tramos de 250 décadas (resultado 1) no muestran una caída clara hasta $10^{2000}$. Esto es solo una descripción de los datos (c). No hay argumento que impida un desierto infinito.

## 7. Reproducir

Python 3 sin dependencias (segundos o minutos; `leap` es el lento):

```
python3 -I codigo/pruebas.py
python3 -I codigo/literal.py 30000 lista_hasta_1e100.txt
python3 -I codigo/mapa.py cyl 2000  > mapa_cyl.txt
python3 -I codigo/mapa.py leap 2000 > mapa_leap.txt ; cmp mapa_cyl.txt mapa_leap.txt
python3 -I codigo/cyl.py 3,5,7 10^10000 10^10020 1
python3 -I codigo/succ_leap.py 3,5,7 10^10000
python3 -I codigo/cyl.py 3,5,7,11 0 10^10000
python3 -I codigo/succ_leap.py 3,5,7,11 3161 10^10000
python3 -I codigo/enumA.py 100 lista_hasta_1e100.txt
cc -O3 -o cylh codigo/cylh.c && ./cylh 250   # control: e, A(10^e), SHA-256 (macOS, usa CommonCrypto)
```

El núcleo del sucesor (lema 1); `succ_leap.py` contiene una versión equivalente (`nxt_simple`) y otra más rápida (`nxt`), comparadas entre sí en `pruebas.py`:

```python
def nxt_simple(x, b):
    m = (b-1)//2; d = []; y = x
    while y: d.append(y % b); y //= b
    i = len(d)-1
    while i >= 0 and d[i] <= m: i -= 1
    if i < 0: return x
    j = i+1
    while j < len(d) and d[j] >= m: j += 1
    return (x//b**j + 1)*b**j
```
