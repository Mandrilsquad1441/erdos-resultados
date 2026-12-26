# Erdős #112: $k(11,3)\ge 79$ y los máximos exactos de los circulantes para $n=10$ y $n=11$ (67 y 78)

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos112 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional. **No** determina ningún valor de $k(n,m)$. Da (i) una exclusión exhaustiva dentro de la clase de los grafos circulantes para $n=10$, (ii) una cota inferior para $k(11,3)$, para la que no encontré antecedente, y (iii) la exclusión exhaustiva correspondiente para $n=11$.

## 1. Enunciado y notación

$k(n,m)$ es el menor $k$ tal que todo grafo dirigido con $k$ vértices contiene un conjunto independiente de $n$ vértices o un torneo transitivo de $m$ vértices. Erdős y Rado piden determinar $k(n,m)$. Como en Ihringer–Rajendraprasad–Weinert (IRW), trabajo con grafos orientados (sin lazos y con a lo sumo un arco entre dos vértices); el valor de $k(n,m)$ es el mismo.

Aquí solo trato $m=3$. Llamo **$(n,3)$-testigo** a un grafo orientado sin triángulo transitivo ($x\to y$, $y\to z$, $x\to z$) y sin $n$ vértices independientes, y $w(n)=k(n,3)-1$ al mayor número de vértices de un $(n,3)$-testigo.

Para $S\subseteq\mathbb Z_N\setminus\{0\}$, el **circulante** $C(N,S)$ tiene vértices $\mathbb Z_N$ y un arco $x\to x+s$ para cada $s\in S$. Escribo $c(n)$ para el mayor $N$ tal que existe un circulante $C(N,S)$ que es $(n,3)$-testigo. Claramente $k(n,3)\ge c(n)+1$.

## 2. Qué se sabía (búsqueda del 25-12-2026, 11:00–13:20 CET)

- **Envío `zq43rj` de este sitio** (Nicolás Fernando Martini, VERIFIED el 26-12-2026; lo vi a las 00:00 CET del 27-12): $k(10,3)\ge68$, $k(7,4)\ge100$, $k(5,5)\ge111$ y $k(4,6)\ge112$ con circulantes de 67, 99, 110 y 111 vértices. La cota $k(10,3)\ge68$ es la misma de `rolottr`, que ya cito; los otros tres casos no los trato. No toca $n=11$ ni las exclusiones exhaustivas de este envío.
- **Valores exactos:** $k(3,3)=9$ (Bermond), $k(4,3)=15$ y $k(5,3)=23$ (IRW, arXiv:1707.09556), con la cota general $k(n,3)\le n^2-n+3$. OEIS A403296 lista $1,4,9,15,23$ y, en comentarios, $30\le k(6,3)\le 31$, $39\le k(7,3)\le 43$, $47\le k(8,3)\le 57$.
- **Circulantes ya públicos:** el repositorio `rsvaultpudgy-create/erdos-112-lower-bounds` (11-11-2026) da circulantes con $N=28,36,45,60$ para $n=6,7,8,9$ y dice que una búsqueda exhaustiva no encuentra circulantes para $n=6$, $N=29$–$32$; $n=7$, $N=37$–$44$; $n=8$, $N=46$–$64$; $n=9$, $N=61$–$65$. J. Sánchez Santamaría (envío 8wtzk6 de este sitio, `jsanchezs/erdos-112`, VERIFIED) demuestra con SAT/LRAT y Lean que el máximo con un ciclo para $n=9$ es exactamente 60 (excluye $N=61$–$80$) y que los máximos con dos ciclos iguales para $n=7,8,9$ son 38, 46 y 60.
- **$n=10$:** `rolottr/erdos-112-oriented-ramsey-bounds` (25-12-2026, 06:52 UTC) da $k(10,3)\ge 68$ con el circulante $C(67,\{6,9,22,23,36,39,49,56,63\})$, hallado por recocido simulado. **Ese testigo y esa cota no son míos.** El repositorio no dice nada sobre si hay circulantes mayores.
- **$n=11$:** no encontré ninguna cota inferior para $k(11,3)$ distinta de la trivial $k(11,3)\ge k(10,3)\ge 68$. Las cotas superiores publicadas son $k(11,3)\le 113$ (IRW) y $k(11,3)\le 111$ (Orden, $k(n,3)\le n^2-n+1$ para $n\ge 6$, asistida por ordenador, Zenodo 25228578).
- **Dónde busqué:** los 10 envíos de #112 de este sitio y su informe (/report/112); las filas de MathMining (`dotcsv/mathmining`, copias de las 10:57 y 12:20 CET); la wiki de `plasma-ai/erdos` (E0112 y su única reclamación, $k(3,4)=21$); GitHub (repositorios «erdos 112» y «erdos-112»; código con «k(11,3)» y «k(10,3)»; los repositorios de `Tyorden`, `jsanchezs`, `sergiopereez`, `rsvaultpudgy-create`, `davidbp87-droid`, `Nickanbe`, `Nursec22b`, `rolottr`); GitLab `faridunislom/math.erdos112`; OEIS A403296; una búsqueda web y otra en Zenodo. No leí erdosproblems.com.

## 3. Resultados

Las etiquetas son: (a) elemental, (b) módulo un teorema citado, (d) computacional.

**Resultado 1 (d + a). $c(10)=67$.** No existe ningún circulante $(10,3)$-testigo con $68\le N\le 99$. Por el lema 1 todo $(10,3)$-testigo tiene a lo sumo 99 vértices, así que el mayor circulante tiene exactamente 67 vértices. Además, en $N=67$ el circulante es **único salvo multiplicadores** ($S\mapsto uS$ con $u$ unidad de $\mathbb Z_{67}$): la búsqueda da exactamente 9 conjuntos con $1\in S$, todos en la misma órbita, y el de `rolottr` está en ella. Un representante es $S=\{1,4,7,10,23,36,49,62,65\}$.

**Resultado 2 (d). $k(11,3)\ge 79$.** El circulante $C(78,S)$ con
$$S=\{1,4,16,24,27,34,46,53,64,76\}$$
no tiene triángulo transitivo y su número de independencia es exactamente 10. Tiene 78 vértices y 780 arcos (fichero `datos/w_k113_N78.txt`).

**Resultado 3 (d). Exclusión para $n=11$.** No existe ningún circulante $(11,3)$-testigo con $N=77$ ni con $79\le N\le 112$. Con la cota de IRW $w(11)\le 112$ (etiqueta (b)) esto da $c(11)=78$: **el mayor circulante $(11,3)$-testigo tiene exactamente 78 vértices**, y los circulantes no pueden mejorar $k(11,3)\ge 79$. Sin IRW, el lema 1 solo da $w(11)\le 120$ y quedarían sin excluir $N=113,\dots,120$, que no he calculado. En $N=78$ el circulante es único salvo multiplicadores (dos conjuntos con $1\in S$, en la misma órbita).

**Tabla (d).** $N$ para los que existe un circulante $(n,3)$-testigo. Para $n\le 10$ está calculado todo $n\le N\le n^2-1$ (el rango que permite el lema 1); para $n=11$, $11\le N\le 112$.

| $n$ | existe circulante exactamente para | $c(n)$ | cota $k(n,3)\ge c(n)+1$ |
|---|---|---|---|
| 3 | $3\le N\le 8$ | 8 | 9 (valor exacto, conocido) |
| 4 | $4\le N\le 13$ | 13 | 14 (el valor exacto es 15) |
| 5 | $5\le N\le 22$ | 22 | 23 (valor exacto, conocido) |
| 6 | $6\le N\le 28$ | 28 | 29 (se conoce $\ge 30$) |
| 7 | $7\le N\le 36$ | 36 | 37 (se conoce $\ge 39$) |
| 8 | $8\le N\le 45$ | 45 | 46 (se conoce $\ge 47$) |
| 9 | $9\le N\le 54$ y $56\le N\le 60$ | 60 | 61 (conocida) |
| 10 | $10\le N\le 63$ y $65\le N\le 67$ | 67 | 68 (conocida, `rolottr`) |
| 11 | $11\le N\le 74$, $N=76$ y $N=78$ | 78 (b) | **79 (nueva)** |

Las filas $n\le 9$ reproducen valores ya públicos y sirven de control; en particular la fila $n=9$ coincide con el teorema de Sánchez Santamaría. Los huecos ($N=55$ para $n=9$, $N=64$ para $n=10$, $N=75$ y $77$ para $n=11$) no los he visto mencionados.

**Lo nuevo es** (1) la exclusión exhaustiva de los circulantes con $68\le N\le 99$ para $n=10$, que convierte la cota de `rolottr` en el máximo exacto de la clase ($c(10)=67$) y muestra que los circulantes no pueden mejorar $k(10,3)\ge 68$, junto con la unicidad del circulante de 67 vértices; (2) la cota $k(11,3)\ge 79$, para la que no encontré ningún antecedente; y (3) la exclusión exhaustiva de los circulantes con $N=77$ y $79\le N\le 112$ para $n=11$, que módulo la cota de IRW da $c(11)=78$. **No es nuevo:** el testigo de 67 vértices y la cota $k(10,3)\ge 68$ (`rolottr`), las filas $n\le 9$ de la tabla y los lemas, que son estándar.

## 4. Pruebas de los lemas

**Lema 1 (a).** $w(n)\le n^2-1$. *Prueba.* Sea $v$ un vértice de un $(n,3)$-testigo. Si $a,b\in N^+(v)$ y $a\to b$, entonces $v\to a\to b$, $v\to b$ es un triángulo transitivo; luego $N^+(v)$ es independiente y $|N^+(v)|\le n-1$. Igual para $N^-(v)$. El conjunto $Z(v)$ de los no vecinos de $v$ no contiene $n-1$ vértices independientes (con $v$ serían $n$) ni un triángulo transitivo, así que $|Z(v)|\le w(n-1)$. Por tanto $w(n)\le 1+2(n-1)+w(n-1)$, y con $w(1)=0$ resulta $w(n)\le\sum_{i=2}^n(2i-1)=n^2-1$. $\square$ (Es la cota $k(n,3)\le n^2$ de Larson y Mitchell, con el argumento habitual; IRW la afinan hasta $w(n)\le n^2-n+2$.)

**Lema 2 (a).** Sea $0\notin S$. $C(N,S)$ es un grafo orientado si y solo si $S\cap(-S)=\emptyset$, y contiene un triángulo transitivo si y solo si existen $a,b\in S$ (quizá iguales) con $a+b\in S$. *Prueba.* Lo primero es inmediato. Si $x\to y\to z$ y $x\to z$, entonces $a=y-x$, $b=z-y$ y $a+b=z-x$ están en $S$. Recíprocamente, si $a,b,a+b\in S$, los vértices $0,a,a+b$ son distintos y $0\to a\to a+b$, $0\to a+b$. $\square$

En particular $S=N^+(0)$ es independiente, luego $|S|\le n-1$ en un $(n,3)$-testigo.

**Lema 3 (a).** Si $u$ es una unidad de $\mathbb Z_N$, $x\mapsto ux$ es un isomorfismo de $C(N,S)$ en $C(N,uS)$. Si $S\ne\emptyset$ y $g=\min\{\gcd(x,N):x\in S\}$, existe una unidad $u$ con $g\in uS$; además $\gcd(ux,N)=\gcd(x,N)$, así que el mínimo no cambia. *Prueba.* Sea $x_0=gy\in S$ con $\gcd(y,N/g)=1$. La reducción $(\mathbb Z/N)^\times\to(\mathbb Z/(N/g))^\times$ es sobreyectiva, así que hay una unidad $u$ módulo $N$ con $uy\equiv 1\pmod{N/g}$, y entonces $ux_0=g\,uy\equiv g\pmod N$. $\square$

Por tanto basta buscar, para cada divisor $g<N/2$ de $N$, los $S$ con $g\in S$ y $\gcd(x,N)\ge g$ para todo $x\in S$.

**Lema 4 (a).** Sea $1\le j\le (N-1)/2$ y supongamos decidido, para cada $d\le j$, si $d\in S$, $-d\in S$ o ninguno. Si hay $n$ enteros en $\{0,1,\dots,j\}$ cuyas diferencias dos a dos $d$ cumplen todas $d\notin S$ y $-d\notin S$, ninguna extensión de $S$ da un $(n,3)$-testigo. Además, si el paso $j-1$ ya superó esta prueba, en el paso $j$ basta mirar los conjuntos que contienen a $0$ y a $j$, y solo cuando $\pm j\notin S$. *Prueba.* Las diferencias son enteros entre 1 y $j$, ya decididos, así que esos $n$ vértices son independientes en $C(N,S)$ final. Un conjunto independiente dentro de $\{0,\dots,j\}$ que no contiene a la vez a $0$ y a $j$ cabe, tras una traslación, en $\{0,\dots,j-1\}$. $\square$

**Lema 5 (a), rechazo por orden.** Codifico $S$ con $1\in S$ por la palabra $e(S)=(e_1,e_2,\dots)$, donde $e_d=0$ si $d\in S$, $1$ si $-d\in S$ y $2$ si ninguno ($1\le d\le (N-1)/2$). Si $s\in S$ es una unidad, $T=s^{-1}S$ contiene a $1$, es isomorfo a $S$ (lema 3) y $e_d(T)$ es el estado del par $\{sd,-sd\}$ en $S$. Si para una asignación parcial (pares $1,\dots,j-1$ decididos) existe tal $s$ y un $d_0<j$ con $e_d(T)=e_d(S)$ para $d<d_0$ y $e_{d_0}(T)<e_{d_0}(S)$, usando solo pares ya decididos, se puede abandonar la rama. *Prueba.* Toda extensión $S'$ de la rama cumple $e(s^{-1}S')<e(S')$ en orden lexicográfico, así que no es la mínima de su clase; la mínima de cada clase (entre las que contienen a $1$) nunca se abandona, y las demás podas (lemas 2 y 4) dependen solo de la clase de isomorfismo o valen para toda extensión. $\square$

## 5. Método y comprobaciones

**Programa 1** (`codigo/bt3.c`, C, máscaras de 128 bits). Recorre los pares $\{j,-j\}$, $j=1,\dots,\lfloor (N-1)/2\rfloor$, con tres opciones por par, manteniendo $S$ libre de sumas (lema 2), $|S|\le n-1$, la normalización del lema 3 y la poda del lema 4. En cada hoja calcula si el circulante completo tiene $n$ vértices independientes (búsqueda exacta en el círculo, sin poda por simetría).

**Programa 1s** (`codigo/bt3s.c`): el programa 1 más el rechazo del lema 5 cuando $g=1$. Cuenta menos soluciones (una por clase cuando $g=1$) y es unas 2–3 veces más rápido; lo uso para $n=11$ y para repetir $n=10$.

**Programa 2** (`codigo/bt3b.c`, C, escrito aparte: tablas en vez de máscaras; comprueba «libre de sumas» y la poda del lema 4 desde cero en cada nodo, sin el atajo de «0 y $j$»; admite desactivar la normalización del lema 3).

Comprobaciones hechas:

1. **Programa 1 frente a programa 2**, mismo recuento de soluciones en los 230 casos comunes: todos los $N$ con $3\le N\le n^2-n+2$ para $n=3,\dots,7$; $3\le N\le 58$ para $n=8$; $3\le N\le 66$ para $n=9$. Ninguna discrepancia. Para $n=10$: el programa 2 da 9 soluciones en $N=67$ y 0 en $N=68$ y $N=69$, igual que el programa 1; el programa 1s repite todo el rango $67\le N\le 99$ con 1 clase en $N=67$ y 0 soluciones en los demás.
2. **Lema 3 comprobado empíricamente:** el programa 2 sin normalización, para $n=3,\dots,7$ y todo $N\le n^2-1$ (110 casos con $N\ge n$): hay solución sin normalizar si y solo si la hay normalizando.
3. **Control contra un resultado demostrado en Lean por otra persona:** para $n=9$ el programa 1 no encuentra ningún circulante con $61\le N\le 80$ y sí con $N=60$, como en el teorema de Sánchez Santamaría. Para $n=6,7,8$ coincide con las exclusiones de `rsvaultpudgy-create`.
4. **Testigos comprobados sin usar la simetría** con dos verificadores escritos aparte: `codigo/verify1.py` (Python, ramificación con máscaras) y `codigo/verify2.c` (C, matrices, búsqueda por secuencias crecientes). Ambos dan, para `w_k113_N78.txt`: 78 vértices, 780 arcos, número de independencia 10, mayor torneo transitivo de tamaño 2; y para `w_k103_N67.txt`: 67 vértices, 603 arcos, número de independencia 9, torneo transitivo máximo 2.
5. **Fuerza bruta literal** (`codigo/brute.py`: todos los subconjuntos de $n$ vértices y todos los tríos) en los circulantes de 8, 22 y 28 vértices ($n=3,5,6$): 0 conjuntos independientes y 0 triángulos transitivos. Dos controles negativos (quitar un elemento de $S$; añadir uno que crea triángulos transitivos) fallan en los tres verificadores, como debe ser.
6. **Unicidad en $N=67$:** las 9 soluciones con $1\in S$ tienen la misma forma canónica $\min_u uS$, y la del conjunto de `rolottr` es la misma.
7. Recuentos de nodos del programa 1 para $n=10$: de $1{,}8\cdot10^7$ ($N=67$) a $7{,}0\cdot10^7$ ($N=99$) por valor de $N$; para $n=11$: de $1{,}6\cdot10^8$ ($N=77$) a $2{,}5\cdot10^8$ ($N=81$) con el programa 1 ($N=77$–$82$), y de $0{,}8\cdot10^8$ a $5{,}5\cdot10^8$ ($N=108$) por valor de $N$ con el programa 1s. Los registros completos están en `datos/`.
8. **Comprobación independiente** (Claude Opus 5.5).
   - Escribí dos programas propios en C sin leer los programas 1, 1s y 2. La salida está en `datos/comprobacion_independiente.txt`.
   - `codigo/comprobacion_testigo.c` comprueba el testigo de $N=78$ directamente. $S\cap(-S)=\varnothing$ (780 arcos, ningún 2-ciclo); $S$ no tiene sumas, y el recuento literal da 0 triángulos transitivos. El número de independencia es exactamente 10: imprime un conjunto independiente de 10 vértices, y una ramificación con poda por coloreo, con el vértice 0 fijo, descarta 11.
   - `codigo/comprobacion_independiente.c` es una búsqueda exhaustiva de circulantes con otra estructura: decide los pares $\{r,N-r\}$ en orden creciente y poda por suma, por $|S|\le n-1$ y por los conjuntos independientes dentro de $\{0,\dots,r\}$. Usa la normalización por el menor $\gcd(s,N)$, que derivé por mi cuenta.
   - Para $n=10$ da: ninguno en $N=64$, sí en $N=65,66,67$ y ninguno en $68\le N\le99$. Esto cubre de forma independiente las exclusiones que en la tabla solo hacen los programas 1 y 1s.
   - Para $n=11$ da: ninguno en 75 y 77, sí en 76 y 78, y ninguno en 79, 80, 81, 85, 86, 94 y 104, todo de acuerdo con la tabla. Los demás $N\le112$ seguían en ejecución al escribir esto.


**Lo que no está comprobado dos veces:** las exclusiones para $n=10$ con $70\le N\le 99$ están hechas con los programas 1 y 1s, que comparten casi todo el código (el programa 2, escrito aparte, solo llegó a $N\le 69$). Para $n=11$, $N=77$–$82$ están hechos con el programa 1 (y $77$–$81$ también con el 1s), y $N\ge 83$ **solo con el programa 1s**; el programa 2 no se ejecutó para $n=11$ (es unas 20 veces más lento). El programa 1s coincide con el programa 1 en existencia de solución en los 259 casos $n\le 9$, $3\le N\le n^2-1$ y en $n=10$, $67\le N\le 99$. Nada está formalizado ni tiene certificado comprobable por terceros: una exclusión solo se puede revisar volviendo a ejecutar el código.

## 6. Qué queda abierto

- El valor de $k(10,3)$ y de $k(11,3)$: solo se sabe $68\le k(10,3)\le 93$ y $79\le k(11,3)\le 113$ (cotas superiores de IRW; 91 y 111 con la cota asistida por ordenador de Orden). Nada aquí excluye grafos no circulantes: para $n=7$ y $n=8$ los bicirculantes superan a los circulantes (38 y 46 frente a 36 y 45).
- Para $n=11$ no he calculado $N=113,\dots,120$; solo hacen falta si no se quiere citar a IRW.
- Una búsqueda breve (unos minutos) por recocido simulado de bicirculantes de 68 vértices para $n=10$ (`codigo/sa3.c`) no encontró ninguno; es una búsqueda incompleta y no prueba nada.
- Observación (d): para $n=4,8,10$ hay circulantes de orden máximo ($N=13,45,67$) en la familia «$S$ recorre $m$ pasos de 3 y $m-1$ pasos de $2m+3$» con $n=2m$, $N=2m^2+4m-3$ (`codigo/fam.py`), pero la familia falla para $m=3,6,7,8$, así que no da una cota general.

## 7. Reproducir

```
cc -O3 -o bt3 codigo/bt3.c ; cc -O3 -o bt3b codigo/bt3b.c ; cc -O3 -o verify2 codigo/verify2.c
./bt3 67 10 20          # 9 soluciones con 1 en S
for N in $(seq 68 99); do ./bt3 $N 10; done      # todas: solutions=0 (del orden de 1 min cada una)
./bt3 78 11             # 2 soluciones (salvo la normalización)
cc -O3 -o bt3s codigo/bt3s.c ; for N in 77 $(seq 79 112); do ./bt3s $N 11; done   # todas: solutions=0 (de 2 a 10 min de CPU cada una)
./bt3b 67 10 1          # programa 2: solutions=9 (varios minutos)
python3 codigo/verify1.py datos/w_k113_N78.txt ; ./verify2 datos/w_k113_N78.txt
python3 codigo/brute.py datos/w_k63_N28.txt
python3 codigo/gen_witness.py 78 1 11 3 "1 4 16 24 27 34 46 53 64 76"   # regenera el testigo
```

`bt3 N n` imprime `RESULT N=.. A=n solutions(up to the WLOG)=.. nodes=..`. Formato de los testigos: primera línea `N n m`, después un arco `u v` por línea ($u\to v$). Los registros de todas las ejecuciones están en `datos/`.
