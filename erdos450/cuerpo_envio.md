# Erdős #450: umbrales exactos $Y(\varepsilon,n)$ para $n\le 14$ y perfil exacto de la peor ventana

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos450 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional (valores exactos nuevos). **No** aporta una fórmula cerrada ni el orden de crecimiento en $n$; la fórmula finita general ya es pública (Henriksson, 8-12-2026) y aquí solo se evalúa mucho más lejos, con otros programas.

## 1. Enunciado y notación

Un entero $m$ está *marcado* (para $n$) si tiene un divisor $d$ con $n<d<2n$. Erdős #450 pregunta cómo de grande debe ser $y$ para que toda ventana $(x,x+y)$ tenga a lo sumo $\varepsilon y$ marcados. Uso la lectura de Formal Conjectures (`450.lean`), que es también la de Henriksson: $x,y$ enteros, $x\ge0$; la ventana abierta $(x,x+y)$ tiene $y-1$ casillas; $y$ es *mala* si para algún $x$ hay más de $\varepsilon y$ marcados en $(x,x+y)$; y
$$Y(\varepsilon,n)=\texttt{windowThreshold}(\varepsilon,n)=\min\{y_0:\ \text{ningún } y\ge y_0 \text{ es malo}\},$$
es decir, $Y=0$ si ninguna longitud es mala y, si no, $Y=1+$ (última longitud mala). Los marcados son periódicos de periodo $P=\operatorname{mcm}(n+1,\dots,2n-1)$, con densidad $\rho_n$, y $Y(\varepsilon,n)<\infty$ si y solo si $\varepsilon>\rho_n$. Escribo $d_j$ para el menor número de casillas consecutivas que contienen $j$ marcados, y $M_n(w)=\max\{j: d_j\le w\}$ para el máximo de marcados en $w$ casillas consecutivas.

## 2. Qué se sabía (última comprobación: 25-12-2026, 17:35 CET)

- **Snyder** (julio de 2026): para $\varepsilon$ fijo, $Y(\varepsilon,n)$ es de orden lineal en $n$. **Plasma AI**: reducción periódica. El repositorio `ApacheWang/erdos-450-linear-scale-audit` (julio de 2026) recoge otra prueba candidata del orden lineal; no trae valores.
- **Henriksson**, *Worst intervals for divisors between n and 2n* (preprint v1.1, 8-12-2026, `adkn-ox/erdos-number-theory-preprints`): orden de $M_n(w)$ salvo constantes (teorema 1) y **fórmula finita exacta de $Y(\varepsilon,n)$ para todo $\varepsilon$ y $n$** (teorema 5, ec. (17); segunda forma por huecos, ec. (20)). Valores numéricos publicados: $Y(1/2,n)=0,4,28$ para $n=2,3,4$ en el texto; $Y(1/2,5)=18$ en `independent.json` y otros 20 umbrales con $n\le5$ (tolerancias como $25/49$ o $307/707$) en `certificate.json`, los dos ficheros de su paquete. Su paquete incluye un programa en Python que evalúa la fórmula.
- **hamiltoneyeinc/erdos450-lean** (10-12-2026): formalización en Lean del teorema 5 y de los testigos $n=2,3,4$ con $\varepsilon=1/2$. **mrigankswork/erdos-450-divisor-windows** (16-12-2026): borrador sobre el régimen $\varepsilon\to\rho_n$; repite el ejemplo $n=4$.
- En este sitio no hay envíos sobre #450 (su informe de julio lo dejó sin intentar) y MathMining no tiene entradas. Busqué en GitHub (repositorios «erdos 450» por fecha de actualización; código con los valores nuevos), en OEIS (la sucesión $4,28,18,126,76,94$ no está) y en la wiki de plasma-ai/erdos. **No encontré ningún valor de $Y(\varepsilon,n)$ con $n\ge6$**, ni tablas de $d_j$ o de $M_n(w)$.

**Lo nuevo es** la tabla del resultado 1 para $6\le n\le14$ (y, fuera de $\varepsilon=1/2$, también los valores con $n=4,5$ que no figuran en los ficheros de Henriksson), cada valor positivo con su ventana testigo (salvo $Y(3/4,14)$), y los perfiles exactos $d_j$, $j\le1024$, para $2\le n\le13$ (resultado 2), que dan $M_n(w)$ exacto para todo $w\le2280$ y $Y(\varepsilon,n)$ para cualquier otro $\varepsilon$ racional no demasiado cercano a $\rho_n$. **No es nuevo** que $Y$ se pueda calcular con un recorrido finito del periodo: eso es el teorema 5 de Henriksson. Los lemas 1 a 3 de abajo son reformulaciones elementales que uso para calcular con periodos de hasta $8\cdot10^{10}$ sin guardar el periodo en memoria; el lema 3 (cierre por subaditividad) no lo he visto escrito, pero es inmediato.

## 3. Resultados

### Resultado 1 (d): umbrales exactos

Con * marco los valores que ya eran públicos (Henriksson). Los demás no los encontré publicados.

| $n$ | $P$ | $\rho_n$ | $Y(1/2,n)$ | $Y(3/5,n)$ | $Y(2/3,n)$ | $Y(3/4,n)$ |
|---|---|---|---|---|---|---|
| 2 | 3 | 0,3333 | 0 * | 0 | 0 * | 0 |
| 3 | 20 | 0,4000 | 4 * | 4 * | 0 | 0 |
| 4 | 210 | 0,4286 | 28 * | 5 | 5 | 0 |
| 5 | 504 | 0,4048 | 18 * | 9 | 6 | 6 |
| 6 | 27 720 | 0,4459 | 126 | 32 | 8 | 7 |
| 7 | 51 480 | 0,4219 | 76 | 22 | 11 | 8 |
| 8 | 180 180 | 0,4219 | 94 | 29 | 17 | 10 |
| 9 | 4 084 080 | 0,4283 | 164 | 49 | 17 | 11 |
| 10 | 232 792 560 | 0,4353 | 284 | 52 | 29 | 14 |
| 11 | 21 162 960 | 0,4121 | 112 | 39 | 23 | 15 |
| 12 | 5 354 228 880 | 0,4363 | 426 | 82 | 39 | 19 |
| 13 | 2 059 318 800 | 0,4125 | 164 | 65 | 35 | 19 |
| 14 | 80 313 433 200 | 0,4135 | 200 | 69 † | 42 † | 23 † |

† Valores del perfil $d_j$ ($j\le320$) del programa 2, confirmados después por un programa independiente (punto 7 de la sección 5); ver «No comprobado».

Ventanas testigo para $\varepsilon=1/2$ (la última longitud mala $y=Y-1$, con $k>y/2$ marcados en $(x,x+y)$):

| $n$ | $x$ | $y$ | $k$ |
|---|---|---|---|
| 6 | $P-68=27\,652$ | 125 | 63 |
| 7 | 7 | 75 | 38 |
| 8 | 8 | 93 | 47 |
| 9 | $P-106=4\,083\,974$ | 163 | 82 |
| 10 | $P-146=232\,792\,414$ | 283 | 142 |
| 11 | 10 | 111 | 56 |
| 12 | $P-214=5\,354\,228\,666$ | 425 | 213 |
| 13 | $P-86=2\,059\,318\,714$ | 163 | 82 |
| 14 | 12 | 199 | 100 |

Los testigos de las otras tres tolerancias están en `datos/salida_paseo.txt` y `datos/salida_paseo35.txt`. Hay dos tipos de peor ventana: la que empieza en $x=n$ o $n-1$ (contiene el tramo $n+1,\dots,2n-1$, todo marcado) y la centrada en un múltiplo de $P$ (contiene ese tramo, su simétrico y el propio múltiplo). En cinco casillas ($\varepsilon=2/3$ con $n=8,10,12$; $\varepsilon=3/5$ con $n=8$; $\varepsilon=3/4$ con $n=12$) la ventana testigo que devuelve el programa no es de ninguno de los dos tipos (puede haber otras ventanas de la misma longitud). La sucesión $Y(1/2,n)$ no es monótona.

### Resultado 2 (d): perfil exacto

Los ficheros `datos/perfil_n<n>.txt`, $2\le n\le13$, contienen $d_j$ para $1\le j\le1024$ (y `perfil_n14.txt`, para $j\le320$). Con ellos, `umbral450.py` da $M_n(w)$ para todo $w<d_{1024}$ ($d_{1024}\ge2281$ en los doce casos) y $Y(a/b,n)$ para todo racional $a/b$ en el que el cierre del lema 3 ocurra antes de $j=1024$; en particular reproduce las cuatro columnas de la tabla.

### Lemas [(a), elementales]

Sea $\varepsilon=a/b$ con $\rho_n<a/b<1$, y $\omega(m)=b-a$ si $m$ está marcado, $\omega(m)=-a$ si no.

**Lema 1.** Una longitud $y\ge1$ es mala si y solo si hay un bloque de $y-1$ enteros consecutivos con $\sum\omega\ge a+1$. Por tanto $Y=L_{\max}+2$, donde $L_{\max}$ es la longitud máxima de un bloque con $\sum\omega\ge a+1$ ($Y=0$ si no hay ninguno).

**Lema 2.** Sea $S_t=\sum_{m\le t}\omega(m)$ (paseo en $\mathbb Z$, con $S_t\to+\infty$ cuando $t\to-\infty$) y $\tau(v)=\min\{u:S_u\le v\}$. El bloque más largo con $\sum\omega\ge a+1$ que acaba en $t$ es $(\tau(S_t-a-1),\,t]$. Además, si $D=aP-b\rho_nP>0$ es la caída por periodo y $G=\max_{u<t}(S_t-S_u)$, ningún bloque de longitud mayor que $P$ tiene suma $\ge a+1$ cuando $G<a+1+D$.

**Lema 3.** $j$ es *mala* (hay una longitud mala con $j$ marcados) si y solo si $d_j+1\le\lceil bj/a\rceil-1$, y entonces la mayor longitud mala de ese $j$ es $\lceil bj/a\rceil-1$. La función $g_j=bj-ad_j$ es subaditiva y $g_j>a$ si $j$ es mala. Si $g_j\le0$ para todo $j\in[J_0,2J_0)$, ningún $j\ge J_0$ es malo, y $Y=\max\{\lceil bj/a\rceil:\ j<J_0 \text{ mala}\}$.

## 4. Pruebas de los lemas

**Lema 1.** Un bloque de $y-1$ enteros con $k$ marcados cumple $k>ay/b$ si y solo si $bk\ge ay+1$, o sea $\sum\omega=bk-a(y-1)\ge a+1$. Como $\varepsilon>\rho_n$, las sumas de bloques largos tienden a $-\infty$ y $L_{\max}$ es finito. $\square$

**Lema 2.** El bloque $(u,t]$ tiene suma $S_t-S_u$, que es $\ge a+1$ si y solo si $S_u\le S_t-a-1$; el menor $u$ así es $\tau(S_t-a-1)$. Un bloque de longitud $qP+r$ con $q\ge1$, $0\le r<P$, tiene suma (suma de un bloque de longitud $r$) $-\,qD\le G-D$. $\square$

**Lema 3.** $y$ es mala con $j$ marcados si y solo si $d_j\le y-1$ y $y<bj/a$, es decir $d_j+1\le y\le\lceil bj/a\rceil-1$. Un bloque mínimo con $j_1+j_2$ marcados contiene dos bloques disjuntos, uno con sus primeros $j_1$ marcados y otro con los últimos $j_2$; luego $d_{j_1+j_2}\ge d_{j_1}+d_{j_2}$ y $g$ es subaditiva. Si $j$ es mala, $a(d_j+1)<bj$, o sea $g_j>a$. Todo $j\ge2J_0$ es $j_1+j_2$ con $j_1\in[J_0,2J_0)$ y $j_2\ge J_0$, y por inducción $g_j\le0$. $\square$

## 5. Método y comprobaciones

1. **Programa 1** (`paseo450.c`, lemas 1 y 2). Criba por segmentos de los marcados y paseo $S_t$ sobre tres periodos; guarda $\tau(v)$ para cada nivel nuevo y en cada $t$ prueba el candidato $t-\tau(S_t-a-1)$, aceptando solo los $\tau$ del segundo periodo en adelante (ahí los primeros pasos del paseo truncado coinciden con los del paseo completo, porque esos niveles no se habían visitado antes). Comprueba $G<a+1+D$ («cota_larga: OK» en todas las filas de la tabla) y recuenta directamente el testigo.
2. **Programa 2** (`huecos450.c`, lema 3), escrito aparte: lista los marcados de un periodo, calcula $d_j$ para $j\le1024$ con todos los inicios del periodo y aplica el cierre. **Coincide con el programa 1 en las 48 casillas de la tabla con $n\le13$.**
3. **Controles con los valores públicos.** Los dos programas reproducen los 20 umbrales de `certificate.json` de Henriksson ($n\le5$; por ejemplo $Y(307/707,4)=473$, $Y(871/2121,5)=495$, $Y(41/101,3)=235$) y $Y(1/2,n)=0,4,28,18$. No ejecuté su código; solo leí sus ficheros de resultados.
4. **Fuerza bruta literal** (`huecos450.py bruta`, directamente de la definición): $Y(1/2,n)=0,4,28,18$ para $n=2,\dots,5$. La versión numpy del método de huecos (tercer programa) coincide para $n\le8$.
5. **Testigos.** `testigos450.py` recuenta con enteros de Python las 41 ventanas testigo con $Y>0$ de la tabla ($n\le13$): todas tienen $k>\varepsilon y$ marcados, lo que prueba las cotas inferiores $Y\ge y+1$ en segundos.
6. **$n=14$** (periodo $8{,}03\cdot10^{10}$). $Y(1/2,14)=200$ sale de los dos programas (unos 20 minutos cada uno) y su testigo $x=12$, $y=199$, $k=100$ está recontado aparte. Los otros tres valores de la fila salen del perfil del programa 2; para $3/5$ y $2/3$ hay además testigo recontado.
7. **Comprobación independiente** (Claude Opus 5.5). Un programa escrito aparte (`codigo/comprobacion_independiente/c450.c`: criba por segmentos de todo el periodo, $d_j$ para $j\le300$ con un búfer circular y su propio cierre por subaditividad) reproduce las 48 casillas de la tabla para $n\le13$ y la fila $n=14$: $200$, $69$, $42$, $23$, todas con la cola certificada. Salida en `datos/comprobacion_independiente.txt`.

**No comprobado.** Las cotas superiores (que no hay longitudes malas mayores) descansan en los programas: tres programas independientes para $n\le13$ y para $Y(1/2,14)$, y dos (el 2 y el del punto 7) para $Y(3/5,14)$, $Y(2/3,14)$ e $Y(3/4,14)$. De esos tres, los dos primeros tienen testigo recontado a mano ($x=14$: $y=68$ con $41$ marcados; $y=41$ con $28$), así que su cota inferior es segura; para $Y(3/4,14)=23$ no localicé la ventana testigo (el programa 2 da $d_{17}\le21$ pero no guarda la posición), de modo que ese valor descansa en los dos programas, sin testigo recontado. No hay formalización. No revisé la prueba del teorema 5 de Henriksson; mis lemas no dependen de ella.

## 6. Qué queda abierto

El orden exacto de $Y(\varepsilon,n)$ en $n$ con su constante, la forma de la peor ventana para cada $\varepsilon$, y los casos $n\ge15$ (el periodo de $n=15$ es $2{,}33\cdot10^{12}$).

## 7. Reproducir

```
cd codigo
cc -O2 -o paseo450 paseo450.c && ./paseo450 12 1 2          # n=12, eps=1/2: unos 70 s
cc -O3 -o huecos450 huecos450.c && ./huecos450 13 1024 1 2 3 5 2 3 3 4   # unos minutos; escribe perfil_n13.txt
python3 -I umbral450.py perfil_n13.txt 1 2                  # Y a partir del perfil
python3 -I umbral450.py perfil_n13.txt M 500                # M_13(500)
python3 -I testigos450.py ../datos/salida_paseo.txt ../datos/salida_paseo35.txt
python3 huecos450.py bruta 5 1 2                            # fuerza bruta literal
./reproducir.sh                                             # todo (cerca de una hora estimada, 1 hilo; ningún paso pasa de 20 min)
```
