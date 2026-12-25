# Erdős #831: $h(10)\le 23$, $h(11)\le 37$, $h(12)\le 42$, $h(13)\le 62$, $h(14)\le 68$, $h(15)\le 95$ y $h(16)\le 102$, con una configuración base nueva de 10 puntos en la hipérbola $xy=1$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos831 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial. Son cotas superiores explícitas para siete valores de $n$, con un certificado exacto que se comprueba en unos 2 segundos. No digo nada sobre el orden de crecimiento de $h(n)$, que es lo que pregunta el problema, ni sobre cotas inferiores.

## 1. Enunciado y notación

$h(n)$ es el mínimo, sobre los conjuntos $P$ de $n$ puntos del plano sin tres alineados ni cuatro concíclicos, del número de radios distintos de las circunferencias que pasan por tres puntos de $P$. Cualquier conjunto admisible con $k$ radios distintos prueba $h(n)\le k$.

Todos los puntos están en la hipérbola $xy=1$. Para cada índice $i$ uso el par antipodal $P_{\pm i}=(\pm s_i,\pm 1/s_i)$, con $s_i>0$, y escribo $u_i=s_i^2$. El **tipo** de un triángulo es el multiconjunto de los índices de sus vértices. Un índice puede repetirse una vez, cuando el triángulo usa los dos puntos de un par.

## 2. Qué se sabía (búsqueda del 25-12-2026; última comprobación del sitio y de GitHub a las 18:17 UTC)

- $h(4)=1$ (E. Szekeres, citado por Erdős). $h(5)=4$, $h(6)=5$ y $h(7)=8$ son de C. Vander Galien (Zenodo, doi 10.5281/zenodo.24939293; repositorio CraigVG/erdos-831-general-position-circles).
- $h(8)\le 11$: backlands420, envío **w59dna** (VERIFIED). Ocho puntos $(\pm s_i,\pm1/s_i)$ en $xy=1$, en un cuerpo exacto de grado 6, con la fórmula de producto del lema 3. De este envío tomo el modelo de la hipérbola.
- $h(9)\le 16$: Ivaj, envío **f9aj8t** (VERIFIED), con tres triángulos equiláteros concéntricos.
- $h(10)\le 28$: David Balsa, envío **xlkdol** (VERIFIED).
- **rolottr/erdos-831-hyperbola-bounds** (GitHub, commit 37aa09e del 25-12-2026 a las 03:35 UTC; en mi última comprobación no figura como envío de este sitio) da $h(10)\le24$, $h(11)\le38$, $h(12)\le43$, $h(13)\le63$ y $h(14)\le69$. Para ello amplía la semilla de backlands420 añadiendo pares uno a uno, cada uno fijado por una ecuación y certificado por el teorema del valor intermedio. Para $n$ impar quita un punto. Da también una fórmula cerrada para todo $n$ y afirma que, para $n\ge14$, añadir pares grandes la rebaja en 8. Eso da $h(15)\le97$ y $h(16)\le104$.
- Antes de w59dna, la mejor cota para $n=8$ era $h(8)\le16$, con un ejemplo en retícula de sallerk. Hay otros trabajos sobre el crecimiento asintótico, pero ninguno da cotas para $n\ge9$: los envíos 6zu3bg y phr8fb (Fahd Afwallah, UNVERIFIED), varias notas de diciembre en Zenodo sobre polígonos regulares y sus imágenes afines, y el preprint de S. Roy del 25-12 en Zenodo (familias grandes, casi cúbicas).
- Dónde busqué: la página /problem/831 y sus 5 envíos; /report/831 (el sitio no lo intentó); las filas de MathMining para el problema 831; GitHub (repositorios con «erdos 831», «erdos-831» y «circumradii», ordenados por actualización, los repositorios recientes de rolottr y una búsqueda de código); Zenodo («circumradii», «Erdős problem 831»); la wiki de plasma-ai/erdos (abierto, sin reclamaciones). No encontré ninguna cota menor que las de esta lista para ningún $n\ge 8$.

## 3. Resultados

**Teorema.** $h(10)\le 23$, $h(11)\le 37$, $h(12)\le 42$, $h(13)\le 62$, $h(14)\le 68$, $h(15)\le 95$ y $h(16)\le 102$.

| $n$ | 10 | 11 | 12 | 13 | 14 | 15 | 16 |
|---|---|---|---|---|---|---|---|
| mejor cota pública | 24 | 38 | 43 | 63 | 69 | 97* | 104* |
| esta nota | **23** | **37** | **42** | **62** | **68** | **95** | **102** |

(*) Se deduce de la frase de rolottr citada arriba, no de una configuración publicada.

Etiquetas: lemas 1 a 3 (a), elementales. El certificado de la sección 4 es (d): un cálculo exacto (aritmética racional, de intervalos racionales y teorema del valor intermedio), sin ninguna decisión en coma flotante.

### 3.1 La configuración base de 10 puntos

Sea $z$ la raíz en $(4{,}37;\,4{,}38)$ de
$$p(z)=3z^3-34z^2+148z-248,\qquad z\approx 4{,}37765790406499826571\ldots$$
Sean $c=\sqrt z$ y $d=\sqrt{z-4}$ (positivas). Defino, para $i=0,\dots,4$,
$$u_i=\tfrac12\bigl(c\,f_i(z)+d\,g_i(z)\bigr),$$
con los polinomios de la tabla.

| $i$ | $f_i(z)$ | $g_i(z)$ | $u_i\approx$ |
|---|---|---|---|
| 0 | $1$ | $1$ | 1,35341205195239 |
| 1 | $\frac{77}{6}-\frac{29}{6}z+\frac58z^2$ | $-\frac{211}{6}+\frac{27}{2}z-\frac{15}{8}z^2$ | 0,13319107587137 |
| 2 | $\frac{50}{3}-6z+\frac34z^2$ | $32-\frac{34}{3}z+\frac74z^2$ | 9,88666175281767 |
| 3 | $\frac{22}{3}-\frac{19}{6}z+\frac12z^2$ | $\frac{65}{3}-\frac{49}{6}z+\frac54z^2$ | 6,22650379868972 |
| 4 | $5-\frac{11}{6}z+\frac14z^2$ | $-\frac{28}{3}+\frac{19}{6}z-\frac12z^2$ | 0,29418181399896 |

Los diez puntos son $P_{\pm i}=(\pm\sqrt{u_i},\pm1/\sqrt{u_i})$, $i=0,\dots,4$. El fichero datos/coordenadas.txt da los $s_i$ con 40 cifras.

Hay 30 tipos: 10 con tres índices distintos (8 triángulos cada uno) y 20 con un índice repetido (2 triángulos cada uno). Por el lema 3, todos los triángulos de un tipo tienen el mismo radio. En la base hay exactamente siete igualdades entre tipos, que forman cinco clases no triviales:

| clase | $4R^2\approx$ | triángulos |
|---|---|---|
| 001, 344 | 16,1686177108 | 4 |
| 013, 044 | 18,1339434163 | 10 |
| 003, 012, 134 | 22,0645948271 | 18 |
| 002, 014, 123 | 32,3372354217 | 18 |
| 023, 144 | 101,7943522013 | 10 |

Los otros 18 tipos tienen radios distintos entre sí y distintos de estos cinco. Total: $30-7=23$ radios.

### 3.2 Extensiones (un parámetro y una ecuación cada una)

- $u_5\approx0{,}04320835665409776670508652538645$ es una raíz, en un intervalo certificado de anchura $7\cdot10^{-42}$, de $4R^2(3,3,5)=4R^2(2,3,4)$.
- $u_6\approx0{,}01652103232640195524945630516468$ es una raíz de $4R^2(0,1,6)=4R^2(2,3,3)$ (anchura $3\cdot10^{-42}$).
- $u_7\approx0{,}04080574642872893980162615646306$ es una raíz de $4R^2(4,4,7)=4R^2(3,5,6)$ (anchura $5\cdot10^{-41}$).

| $n$ | puntos | tipos | igualdades | radios |
|---|---|---|---|---|
| 10 | $P_{\pm0},\dots,P_{\pm4}$ | 30 | 7 | 23 |
| 11 | la de 12 sin $P_{-1}$ | 45 | 8 | 37 |
| 12 | $P_{\pm0},\dots,P_{\pm5}$ | 50 | 8 (las 7 y 234=335) | 42 |
| 13 | la de 14 sin $P_{-1}$ | 71 | 9 | 62 |
| 14 | $P_{\pm0},\dots,P_{\pm6}$ | 77 | 9 (además 016=233) | 68 |
| 15 | la de 16 sin $P_{-1}$ | 105 | 10 | 95 |
| 16 | $P_{\pm0},\dots,P_{\pm7}$ | 112 | 10 (además 356=447) | 102 |

**Lo nuevo es** la configuración base de 10 puntos de §3.1: cinco parámetros $u_0,\dots,u_4$ con **siete** coincidencias de radios, en el cuerpo explícito $\mathbb Q(z,\sqrt z,\sqrt{z-4})$, de grado 12 como mucho, con $z$ cúbico. La mejor semilla pública (backlands420, w59dna) tiene cuatro parámetros y cinco coincidencias. rolottr la amplía con una coincidencia por cada par nuevo y obtiene $30-6=24$ radios para $n=10$. Con la base nueva y las mismas extensiones (un par y una ecuación cada vez, como hace rolottr) se gana un radio en $n=10,\dots,14$: 23, 37, 42, 62 y 68 frente a 24, 38, 43, 63 y 69. Para $n=15,16$ salen 95 y 102 frente a los 97 y 104 que se deducen de la frase de rolottr. El modelo de la hipérbola, la fórmula de producto, el criterio de concíclicos, las extensiones por valor intermedio y el truco de quitar un punto para $n$ impar no son míos: vienen de backlands420 y de rolottr.

## 4. Pruebas

**Lema 1 (a).** Una recta corta a $xy=1$ en dos puntos como mucho. Por tanto no hay tres puntos alineados.
*Prueba.* Si $Ax+By+C=0$ pasa por $(w,1/w)$, entonces $Aw^2+Cw+B=0$. Esto tiene como mucho dos raíces, salvo que $A=B=C=0$. $\square$

**Lema 2 (a).** Si cuatro puntos distintos $(w_k,1/w_k)$ de $xy=1$ están en una circunferencia, entonces $w_1w_2w_3w_4=1$.
*Prueba.* Al sustituir en $x^2+y^2+Dx+Ey+F=0$ y multiplicar por $w^2$ queda $w^4+Dw^3+Fw^2+Ew+1=0$. Sus cuatro raíces son los $w_k$, y su producto es el término independiente, 1. $\square$
En nuestros conjuntos $|w|=s_i$, así que basta comprobar que $u_au_bu_cu_d\ne1$ para todo multiconjunto de cuatro índices que no use un índice más veces que puntos tiene.

**Lema 3 (a).** Si tres puntos $(w_k,1/w_k)$ tienen $|w_a|=s_a$, $|w_b|=s_b$ y $|w_c|=s_c$, su radio cumple
$$4R^2=\frac{(u_au_b+1)(u_au_c+1)(u_bu_c+1)}{u_au_bu_c}.$$
*Prueba.* $|P_aP_b|^2=(w_a-w_b)^2\bigl(1+(w_aw_b)^{-2}\bigr)$. El doble del área es $|(w_a-w_b)(w_b-w_c)(w_c-w_a)|/|w_aw_bw_c|$. Con $R=abc/(4\cdot\text{área})$ queda $4R^2=\prod_{\text{pares}}|q+1/q|$, donde $q=w_aw_b$ recorre los tres productos. Además $|q+1/q|=(u_au_b+1)/(s_as_b)$. $\square$
El radio depende solo del tipo. Un tipo con tres índices distintos (todos con sus dos puntos) agrupa 8 triángulos, y uno con un índice repetido agrupa 2. Si a un índice le falta un punto, cuentan solo los triángulos que existen. El programa comprueba que la suma da $\binom n3$.

**Lema 4 (d, exacto).** Sea $\bar u_i=\frac12(c\,f_i-d\,g_i)$. En el anillo $L=\mathbb Q[z,c,d]/(p(z),\,c^2-z,\,d^2-z+4)$ se cumple $u_i\bar u_i=1$ para $i=0,\dots,4$. Las siete igualdades de §3.1 se cumplen como igualdades de elementos de $L$.
*Prueba.* Es un cálculo con fracciones exactas (`verifica_exacto.py`). Cada elemento de $L$ se escribe como $A+Bc+Cd+Dcd$, con $A,B,C,D$ polinomios de grado $\le2$ en $z$. Se reduce con $z^3=(34z^2-148z+248)/3$, $c^2=z$ y $d^2=z-4$. $4R^2$ se calcula como $\prod(u_au_b+1)\cdot\bar u_a\bar u_b\bar u_c$, sin divisiones. Evaluar en el $z$ real, $c=\sqrt z$ y $d=\sqrt{z-4}$ es un homomorfismo de anillos, así que una igualdad en $L$ implica la misma igualdad entre números reales. Esto no necesita saber si $p$ es irreducible. $\square$

**Prueba del teorema.** Las igualdades dentro de la base salen del lema 4. Cada extensión $u_j$ ($j=5,6,7$) cumple su ecuación exactamente, por el teorema del valor intermedio. El programa evalúa $g(v)=4R^2(T_1)-4R^2(T_2)$ en aritmética de intervalos racionales en los dos extremos racionales $a_j<b_j$, con $z$, $c$, $d$ y los $u$ anteriores encerrados en intervalos racionales de anchura $\le10^{-40}$, y comprueba que $g(a_j)$ y $g(b_j)$ tienen signos opuestos para todos los valores de esas cajas. Así existe $u_j\in(a_j,b_j)$ con $g(u_j)=0$; tomo uno cualquiera. Todas las desigualdades se comprueban para todo el intervalo, así que no hace falta saber si la raíz es única.

Para las desigualdades, el programa encierra el $4R^2$ de un representante de cada clase en un intervalo racional, y los intervalos de clases distintas resultan disjuntos dos a dos. La separación relativa mínima entre clases es del $0{,}95\%$ (en $n=15,16$). Los $u_i$ son positivos y distintos (intervalos disjuntos), así que hay $n$ puntos distintos. Para cada multiconjunto de cuatro índices admisible, el producto $u_au_bu_cu_d$ está en un intervalo que no contiene el 1: dista de 1 al menos $0{,}092$. Por los lemas 1 y 2 no hay tres puntos alineados ni cuatro concíclicos. Por el lema 3, el número de radios distintos es el número de clases. $\square$

## 5. Método y comprobaciones

**Cómo se encontró.** No forma parte de la prueba.
1. En variables $x_i=\log u_i$, el programa en C `hyp.c` empieza en un punto aleatorio. En cada paso elige al azar uno de los 8 pares de tipos más próximos, añade la ecuación de igualdad y resuelve el sistema por Gauss-Newton. Al acabar comprueba la posición general y cuenta las clases. Como control, con 4 pares y $2\cdot10^5$ intentos el mínimo es 11, y las 6 veces que sale es la semilla de backlands420 ($s=2{,}67800\ldots,\ 1{,}05080\ldots$, como en w59dna). Con 5 pares, en más de $3\cdot10^6$ intentos (sumando todas las ejecuciones) el mínimo es 23, alcanzado por al menos cinco configuraciones distintas (salvo permutar índices y cambiar $u\mapsto1/u$). Ninguna dio 22, lo que es solo un indicio.
2. `hp.py` refina la configuración con 800 cifras usando cinco de las siete ecuaciones. Las otras dos se cumplen hasta $10^{-797}$. El jacobiano $7\times5$ tiene rango 5 (valores singulares $\ge0{,}065$), así que el punto está aislado.
3. Con una implementación propia de LLL (`lll2.py`) encontré que $(u_0+1/u_0)^2$ es raíz de $p$, que todos los $u_i+1/u_i$ están en $c\cdot\mathbb Q(z)$ y que todos los $u_i-1/u_i$ están en $d\cdot\mathbb Q(z)$. Los cocientes son los $f_i$ y $g_i$ de la tabla (`field.py`).
4. `ext.py` recorre todas las ecuaciones posibles para un par nuevo y elige, entre las que dan el mínimo, la de mayor margen.

**Comprobaciones.**
1. `verifica_exacto.py` (exacto, solo biblioteca estándar, 1,8 s) hace todo lo de la sección 4 para los siete $n$ y termina con `ALL CHECKS PASSED`. Salida en datos/salida_verifica_exacto.txt.
2. Control negativo (`--control`): si se cambia en $10^{-12}$ un coeficiente de $f_1$, el programa falla ($u_1\bar u_1\ne1$) y las cuentas suben a 30, 44, 49, 69, 75, 102 y 109.
3. `comprobacion_cartesiana.py` es un programa escrito aparte, numérico, con 90 cifras decimales. Parte de los mismos datos de §3.1 ($p$, $f_i$, $g_i$), pero no usa la fórmula del lema 3 ni el anillo $L$: construye las coordenadas cartesianas y calcula cada radio como $|AB|^2|BC|^2|CA|^2/(4\,\mathrm{cruz}^2)$. Obtiene $u_5$, $u_6$ y $u_7$ por bisección sobre radios calculados así. Da las mismas cuentas, 23, 37, 42, 62, 68, 95 y 102, con una dispersión relativa dentro de cada clase $\le5\cdot10^{-88}$ y una separación entre clases $\ge0{,}0095$. Para $n=16$, el menor determinante de colinealidad en valor absoluto es $0{,}0063$ y el menor determinante $4\times4$ de concíclicos es $0{,}0435$, sobre los 1820 cuartetos. En $n=10$ esos mínimos son $0{,}19$ y $0{,}63$.
4. En ambos programas la suma de triángulos por clase da $\binom n3$ para los siete $n$.
5. **Comprobación independiente** (Claude Opus 5.5). Un programa escrito aparte, solo a partir de las definiciones de §3.1 (`codigo/comprobacion_independiente/c831.py`, biblioteca estándar, 1 s), agrupa numéricamente los 30 tipos de la base y demuestra en aritmética exacta, en $\mathbb Q[z,c,d]/(p,\,c^2-z,\,d^2-z+4)$, cada una de las 7 igualdades que encuentra. Halla $u_5$, $u_6$ y $u_7$ por bisección propia, con cambio de signo en intervalos de anchura $\approx10^{-161}$ (los valores de §3.2 coinciden en sus 32 cifras). Recuenta con coordenadas cartesianas, a 330 cifras, los radios de todos los triángulos (23, 37, 42, 62, 68, 95 y 102) y comprueba la posición general con los determinantes de todos los tríos y cuaternas (mínimos $0{,}0063$ y $0{,}0435$). Control: cambiar $u_0$ en $10^{-30}$ da 30 radios para $n=10$. Salida en `datos/comprobacion_independiente.txt`.

**Qué descansa en un solo programa.** Las siete igualdades exactas de la base están comprobadas por dos programas escritos por separado: `verifica_exacto.py` y el del punto 5. El certificado con intervalos racionales de las extensiones y de la posición general descansa en `verifica_exacto.py`; los otros dos programas lo confirman con 88 y 330 cifras, pero sin intervalos. Los lemas 1 a 3 son demostraciones a mano, breves.

## 6. Qué queda abierto

- Cotas inferiores para $n\ge8$, y si 23 es óptimo para $n=10$. La búsqueda no encontró 22, pero no es exhaustiva.
- Si existen configuraciones con más coincidencias por parámetro. Para $n=9$ no intenté mejorar el 16 de Ivaj: con este modelo hay 26 tipos y harían falta once coincidencias.
- El crecimiento de $h(n)$, que es lo que pregunta el problema, queda intacto.

## 7. Reproducir

```
python3 codigo/verifica_exacto.py            # certificado exacto; -v lista las clases; --control: debe fallar
python3 codigo/comprobacion_cartesiana.py    # comprobación numérica independiente (90 cifras)
python3 codigo/comprobacion_independiente/c831.py   # comprobación de Claude Opus 5.5
python3 codigo/coordenadas.py                # coordenadas s_i con 40 cifras
```

Solo usan la biblioteca estándar de Python 3 y tardan unos segundos. La búsqueda está en codigo/busqueda: `cc -O3 -o hyp hyp.c -lm; ./hyp 5 0 3000000 8 11 23`. `ext.py` usa numpy. `field.py`, `subf.py` y `subf2.py` importan `lll2.py` y deben ejecutarse desde esa carpeta sin `-I`. Los registros están en datos/busqueda.
