# Erdős #539: $h(14)=11$ por búsqueda exhaustiva exacta, y los dos tipos de conjuntos de 13 elementos con 10 cocientes

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos539 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial, computacional (un valor exacto nuevo). **No** dice nada sobre el crecimiento de $h(n)$, que es lo que pregunta el problema.

## 1. Enunciado y notación

Para $A\subset\mathbb Z_{>0}$ finito, $Q(A)=\{a/\gcd(a,b):a,b\in A\}$ y $h(n)=\min_{|A|=n}|Q(A)|$. Siempre $1\in Q(A)$. Para $x\in\mathbb Z^d$, $x^+$ es la parte positiva coordenada a coordenada.

Con la convención de Formal Conjectures (y del enunciado del sitio), que admite el $0$ en $A$, el umbral es $h_0(n)=\min(h(n),1+h(n-1))$ (observación de J. Soriano, recogida en 7ecfr6). Con $h(13)=10$ y $h(14)=11$ sale también $h_0(14)=11$.

## 2. Qué se sabía (búsqueda del 25-12-2026)

- **Este sitio:** el informe de #539 (28-07-2026) da $h(1..4)$. **backlands420** (envíos 2yvwt6 y 7ecfr6, VERIFIED) da $h(5..13)=5,6,6,7,8,8,9,10,10$ por enumeración exhaustiva de patrones con hasta $q=9$ cocientes. Sus registros publican el número de patrones a cada tamaño para $q\le 9$. No llegó a $q=10$, que es lo que hace falta para $h(14)$.
- **D. Balsa** (repositorio `davidbp87-droid/erdos-539-h14-upper-bounds`, 24-12-2026, no enviado a este sitio) da $10\le h(14)\le 11$ con el conjunto $\{18,24,27,36,48,54,72,81,96,108,144,162,216,288\}$, que tiene 11 cocientes. Dice expresamente que deja abierto si $h(14)$ vale 10 u 11. Su CP-SAT solo excluye la caja de exponentes $\{0,\dots,5\}^2$.
- Los demás envíos (8hgyrq de Soriano, jwtfjt de Bitmatico) y los trabajos que citan (Sarfraz–Ahmed, Tiruviluamala con $\lceil 2\sqrt n\rceil-1$, Schmitt et al.) tratan el orden de crecimiento; para $n=14$ dan como mucho $h(14)\ge7$ ($\lceil2\sqrt{14}\rceil-1$). Lo mejor que había es $h(14)\ge h(13)=10$ por monotonía.
- **Dónde busqué:** la página del problema y sus 4 envíos, el informe del sitio, los datos de MathMining (4 filas de #539), plasma-ai/erdos (#539 abierto, sin valores pequeños), GitHub (los 14 repositorios de «erdos-539»; búsquedas de código de «h(14)» con 539; issues de teorth/erdosproblems), OEIS (la sucesión $1,2,3,4,5,6,6,7,8,8,9,10,10$ no está) y una búsqueda web. **No encontré** ninguna cota inferior $h(14)\ge 11$, ni recuentos de patrones con $q=10$.

## 3. Resultados

**Teorema 1 (a + d).** Todo conjunto de 14 enteros positivos tiene al menos 11 cocientes distintos $a/\gcd(a,b)$. Con el conjunto de Balsa, $h(14)=11$. Por monotonía, $h(n)\ge 11$ para todo $n\ge 14$, y $11\le h(15)\le 12$ (la cota superior es de Balsa).

**Resultado 2 (d).** Número de patrones realizables con a lo sumo 10 cocientes, salvo reordenar los puntos y renombrar los cocientes (entre paréntesis: salvo además $x\mapsto -x$, que traspone el patrón):

| $n$ | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| patrones | 678 | 9 629 | 27 465 | 36 401 | 26 833 | 11 453 | 2 845 | 392 | 40 | 2 | **0** |
| (mod. $-x$) | (375) | (4 871) | (13 936) | (18 285) | (13 593) | (5 774) | (1 473) | (206) | (25) | (2) | (0) |

En particular hay **exactamente dos tipos** de conjuntos de 13 elementos con 10 cocientes: todo conjunto así tiene el patrón de uno de estos dos,
$\{8,12,16,18,24,27,36,48,54,72,81,108,162\}$ (dos primos) y $\{6,10,12,15,18,20,30,45,50,60,75,90,150\}$ (tres primos; es el testigo de 7ecfr6).

**Resultado 3 (d, reproducción).** El programa A reproduce, nivel a nivel, todos los recuentos publicados por backlands420 para $q=4,\dots,9$ (con y sin trasposición, y por número de cocientes), y con ellos $h(5..13)$.

**Lo nuevo es** la cota $h(14)\ge 11$, y con ella el valor exacto $h(14)=11$; la tabla con $q=10$; y la clasificación de los conjuntos de 13 elementos con 10 cocientes. Ya era público: $h(n)$ para $n\le 13$ y los recuentos con $q\le 9$ (backlands420), y la cota $h(14)\le 11$ con su testigo (Balsa). El método (vectores de exponentes, patrones, conos) es el de backlands420. El código es nuevo y no usa el suyo. Los lemas 2–6 escriben de forma completa la reducción.

## 4. Lemas y pruebas (a)

Un **patrón** en los puntos $0,\dots,n-1$ es una matriz $L$ con $L(i,i)=0$ y valores («etiquetas») $0,\dots,r-1$, todos usados. Es **realizable** si existen $x_0,\dots,x_{n-1}\in\mathbb Z^d$ distintos y vectores $v_0=0,v_1,\dots,v_{r-1}$ distintos tales que $(x_i-x_j)^+=v_{L(i,j)}$ para todo $i,j$.

**Lema 1.** $v_p(a/\gcd(a,b))=\max(v_p(a)-v_p(b),0)$. Por eso $|Q(A)|=r$ para el patrón de los vectores de exponentes de $A$; y todo patrón realizable con $r$ etiquetas procede de un $A$ con $|Q(A)|=r$ (se traslada $X$ a $\mathbb Z^d_{\ge0}$ y se toma $\prod p_t^{x_t}$). Así, $h(n)\le q$ si y solo si hay un patrón realizable con $n$ puntos y como mucho $q$ etiquetas. *Prueba:* $v_p(\gcd)=\min(v_p(a),v_p(b))$ y la factorización es única. $\square$

Fijado $L$, para $c\in\mathbb R^r$ con $c_0=0$ pongo $\varphi_c(i)=c_{L(i,0)}-c_{L(0,i)}$. Sea $W$ el subespacio (racional) de los $c$ con $c_{L(i,j)}-c_{L(j,i)}=\varphi_c(i)-\varphi_c(j)$ para $1\le i<j$; $C=W\cap\mathbb R^{r-1}_{\ge0}$; y $G$ el grafo sobre $\{1,\dots,r-1\}$ con una arista $\{L(i,j),L(j,i)\}$ por cada par con las dos etiquetas no nulas. Si $L(i,j)=L(j,i)=a$, la arista es un lazo, y ningún conjunto independiente contiene $a$.

**Lema 2 (una coordenada).** (i) Si $c\in C$ y su soporte es independiente en $G$, entonces $(\varphi_c(i)-\varphi_c(j))^+=c_{L(i,j)}$ para todo $i,j$. (ii) Si $X$ realiza $L$, para cada coordenada $t$ el vector $c^t=(v_a[t])_a$ está en $C$, tiene soporte independiente, y $x_i[t]-x_0[t]=\varphi_{c^t}(i)$.
*Prueba.* (i) La igualdad que define $W$ vale también si $i$ o $j$ es $0$ o si $i=j$, así que $\varphi_c(i)-\varphi_c(j)=c_{L(i,j)}-c_{L(j,i)}$. Ambos términos son $\ge0$ y uno es nulo (independencia), luego la parte positiva es $c_{L(i,j)}$. (ii) $x_i[t]-x_j[t]=(x_i-x_j)^+[t]-(x_j-x_i)^+[t]=c^t_{L(i,j)}-c^t_{L(j,i)}$, y la parte positiva y la negativa de un real no son ambas no nulas. $\square$

Llamo **rayo** a un $\rho\in C\setminus\{0\}$ cuyo soporte es mínimo (por inclusión) entre los de $C\setminus\{0\}$.

**Lema 3.** (a) Dos rayos con el mismo soporte son proporcionales, y los rayos son exactamente los vectores de $C\setminus\{0\}$ de soporte mínimo entre los de $W\setminus\{0\}$. (b) Todo $c\in C$ es suma de múltiplos positivos de rayos con soporte contenido en el de $c$. (c) Todo rayo es múltiplo de un vector entero.
*Prueba.* (a) Sea $\rho$ un rayo y $w\in W\setminus\{0\}$ no proporcional con $\mathrm{supp}\,w\subseteq\mathrm{supp}\,\rho$; cambiando el signo, $w$ tiene alguna entrada positiva. Con $t=\min_{w_j>0}\rho_j/w_j>0$, el vector $\rho-tw$ es $\ge0$, está en $W$, no es nulo y se anula en un punto más del soporte: contradicción. El recíproco es inmediato porque $C\subset W$. (b) Inducción sobre $|\mathrm{supp}\,c|$: se toma $\rho\in C\setminus\{0\}$ de soporte mínimo dentro de $\mathrm{supp}\,c$ (es un rayo), $t=\min_{\rho_j>0}c_j/\rho_j$, y $c-t\rho\in C$ tiene soporte menor. (c) Por (a), $W\cap\{c_j=0,\ j\notin\mathrm{supp}\,\rho\}$ es una recta definida por ecuaciones racionales. $\square$

**Lema 4 (criterio).** Sea $R$ el conjunto de rayos (uno por soporte) con soporte independiente en $G$. $L$ es realizable si y solo si (P0) $L(i,j)\ne L(j,i)$ para $i\ne j$; (S1) para cada etiqueta $a\ge1$ hay $\rho\in R$ con $\rho_a>0$; y (S2) para cada $a\ne b$ hay $\rho\in R$ con $\rho_a\ne\rho_b$.
*Prueba.* ($\Leftarrow$) Se escala cada $\rho\in R$ a un vector entero $\rho'$ y se toma $x_i=(\varphi_{\rho'}(i))_{\rho\in R}$. Por el lema 2(i), $(x_i-x_j)^+=(\rho'_{L(i,j)})_\rho=:v_{L(i,j)}$; (S1) da $v_a\ne0$, (S2) da $v_a\ne v_b$, y (P0) hace que $v_{L(i,j)}$ o $v_{L(j,i)}$ sea no nulo, así que $x_i\ne x_j$. ($\Rightarrow$) (P0): si $x_i\ne x_j$, $(x_i-x_j)^+$ y $(x_j-x_i)^+$ tienen soportes disjuntos y no son ambos nulos. Por el lema 2(ii) y el 3(b), cada $c^t$ es combinación positiva de rayos con soporte dentro del de $c^t$, que es independiente; esos rayos están en $R$. Si fallara (S1) para $a$, sería $v_a=0=v_0$; si fallara (S2), $v_a=v_b$. $\square$

**Lema 5 (herencia y podas).** (a) Quitar puntos a un patrón realizable da un patrón realizable con a lo sumo las mismas etiquetas. (b) $L$ es realizable si y solo si su traspuesta lo es ($x\mapsto -x$). (c) Sea $L$ realizable y $S$ un conjunto de pares de puntos. Sea $W_S$ el conjunto de los $c$ (indexados por las etiquetas que aparecen en $S$) para los que existe $f$ con $f(i)-f(j)=c_{L(i,j)}-c_{L(j,i)}$ en todo $\{i,j\}\in S$. Se definen $C_S$, $G_S$ y $R_S$ como antes, pero solo con $S$. Entonces (P0), (S1) y (S2) se cumplen para $S$. Si $S$ contiene todos los pares $\{0,j\}$, $W_S$ se escribe con $\varphi_c$ como en el §4; así lo hace A.
*Prueba de (c).* Los $c^t$ de una realización, restringidos a esas etiquetas, están en $W_S$ con $f=x[t]$ (lema 2(ii)), son $\ge0$ y tienen soporte independiente en $G_S\subseteq G$. Se repite la prueba de ($\Rightarrow$) del lema 4 con el lema 3(b) para $C_S$. $\square$
Por tanto son condiciones necesarias, y las podas de la búsqueda no pierden nada: que cada terna $\{j,i,k\}$ sea realizable, por (a); que $W_S$ no fuerce $c_a=0$ ni $c_a=c_b$, porque $R_S\subset W_S$; y el criterio completo sobre $S$, por (c).

**Lema 6 (la generación es exhaustiva).** Sea $\mathcal L_k$ el conjunto de clases (salvo permutar puntos, renombrar etiquetas no nulas y trasponer) de patrones realizables con $k$ puntos y como mucho $q$ etiquetas. Se guarda un representante de cada clase de $\mathcal L_k$. Para cada uno se prueban todas las formas de etiquetar los $2k$ pares de un punto nuevo, con etiquetas viejas o nuevas, numerando las nuevas por orden de aparición. Se poda solo con las condiciones del lema 5, se aplica el lema 4 a las hojas y se guarda la clase de cada hoja que lo cumple. El resultado es exactamente $\mathcal L_{k+1}$.
*Prueba.* Lo que se guarda es realizable, por el lema 4. Recíprocamente, si $L'$ está en $\mathcal L_{k+1}$, al quitar el último punto queda (lema 5a) un patrón cuya clase está en $\mathcal L_k$. Hay un representante guardado $P$ y una biyección de puntos, un renombrado y quizá una trasposición (lema 5b) que lo llevan a $P$. Aplicando lo mismo a $L'$, y renombrando las etiquetas nuevas por orden de aparición, se obtiene una extensión de $P$ que está en el espacio de búsqueda. Ninguna poda la elimina (lema 5), así que su clase se guarda. La clave canónica (§5) determina el patrón salvo isomorfía, de modo que dos clases distintas nunca se confunden. $\square$

*Prueba del teorema 1.* Por los lemas 1 y 6, $h(14)\le10$ exigiría $\mathcal L_{14}\ne\varnothing$ con $q=10$. El cálculo (d) da $\mathcal L_{14}=\varnothing$. $\square$

## 5. Método y comprobaciones

**Programa A** (`a539.c`, C, 3 hilos). Usa las ecuaciones de $W$ del §4 en forma escalonada reducida entera e incremental. Calcula los rayos con el lema 7. Poda por ternas (tabla de los patrones de 3 puntos, calculada con el propio criterio), por la prueba lineal y por el criterio completo en cada nodo (lema 5; opción `FTFROM=0`). La clave canónica es la cadena mínima, sobre los órdenes de los puntos compatibles con un invariante, de las etiquetas $L(p_m,p_t),L(p_t,p_m)$ ($t<m$), renombradas por orden de aparición. Esa cadena reconstruye el patrón, así que claves iguales implican patrones isomorfos. Para cada patrón se guarda el mínimo de su clave y la de su traspuesta.

**Lema 7 (cálculo de los rayos en A).** Sea $K$ una matriz entera cuyas columnas forman una base de $W$ (filas = etiquetas, $D$ columnas). Para cada conjunto $T$ de $D-1$ filas linealmente independientes, sea $z$ el vector de cofactores ($z_c=(-1)^c\det K_{T,\hat c}$) y $w=Kz$. Los $w$ así obtenidos, salvo escala, son exactamente los vectores de $W$ de soporte mínimo. A guarda los que tienen signo constante, que por el lema 3(a) son los rayos.
*Prueba.* $w\ne0$ y se anula en $T$. Si $w'\in W$ y $\mathrm{supp}\,w'\subseteq\mathrm{supp}\,w$, entonces $w'=Kz'$ con $z'$ ortogonal a las filas de $T$, luego $z'\parallel z$. Recíprocamente, si $w$ tiene soporte mínimo, las filas donde se anula tienen rango $D-1$ (con rango menor habría dos $z$ independientes, y una combinación tendría soporte menor). Se toma $T$ entre ellas. $\square$

**Programa B** (`b539.c`, escrito aparte y con otro camino de cálculo). Toma como incógnitas los potenciales $f$ y los valores $c$, elimina $f$ por Gauss entero y obtiene los rayos de $\{c\ge0: Ec=0\}$ por doble descripción (Motzkin et al., 1953), con todos los pares y un filtro de soporte mínimo. No usa la prueba lineal. Asigna los pares nuevos en orden inverso, no reduce por trasposición, usa otra clave canónica (otro orden de lectura y otro invariante) y deduplica ordenando.

Las dos usan solo aritmética entera exacta, con detección de desbordamiento que aborta el programa. No hay coma flotante ni programación lineal.

Comprobaciones:
1. **A reproduce a backlands420.** Para $q=4,\dots,9$ y todos los $n$, los recuentos (con y sin trasposición) y el reparto por número de etiquetas son idénticos a sus registros `log_q*.txt` y `log_second_q*.txt`. Para $q=9$: 2, 18, 513, 3840, 7729, 7348, 3581, 876, 82, 5, 0. Los primeros niveles vacíos dan $h(5..13)$.
2. **B coincide con A** para $q=4,\dots,10$ en todos los niveles. Para $q=10$, `xab.c` comprueba que los dos conjuntos de clases son **el mismo conjunto**: cada patrón de B cae en una clase de A, cada clase de A se alcanza, y con la multiplicidad 1 o 2 que corresponde según sea autotraspuesta.
3. **No hay falsos positivos.** Para cada una de las 58 554 clases guardadas con $q=10$ ($n=2..13$), `w539.c` construye un conjunto explícito de enteros (un primo por rayo de $R$). `vwit.py` comprueba con `math.gcd`, desde la definición, que los cocientes inducen exactamente ese patrón y que $|Q(A)|$ es el número de etiquetas.
4. **No faltan patrones en las cajas.** `box539.c` recorre todos los subconjuntos, de hasta 14 puntos y con $|Q|\le10$, de 14 cajas de exponentes: $\{0..4\}^2$, $\{0..6\}^2$, $\{0..7\}^2$, $\{0..5\}\times\{0..3\}$, $\{0..2\}^3$, $\{0..3\}^2\times\{0,1\}$, $\{0..3\}\times\{0..2\}^2$, $\{0..3\}^3$, $\{0..4\}^2\times\{0,1\}$, $\{0..4\}\times\{0..2\}^2$, $\{0..2\}^3\times\{0,1\}$, $\{0..2\}^2\times\{0,1\}^2$, $\{0,1\}^5$ y $\{0,1\}^6$. Son 36,9 millones de subconjuntos. Todos los patrones encontrados están en las listas de A. Juntas, las cajas alcanzan todas las clases guardadas para $n\le4$ y $n=11,12,13$, y entre el 88 y el 97 % para $5\le n\le10$. Ninguna contiene 14 puntos con 10 cocientes.
5. **Cota superior:** `cotas.py` comprueba con `math.gcd` que el conjunto de Balsa tiene $|Q|=11$ y que los dos conjuntos extremales de 13 elementos tienen $|Q|=10$.
6. **Ejecuciones con $q=10$.** La primera de A abortó en el nivel 9: el búfer de la forma canónica se quedó corto con el patrón de 9 primos, que tiene $9!$ automorfismos. Lo hice dinámico y reanudé desde el nivel 8. Después repetí A entero de una vez (10,5 min de reloj con 3 hilos en una máquina compartida). Los conjuntos de clases de las dos ejecuciones son idénticos byte a byte una vez ordenados. B tardó 20 min con 2 hilos. Ningún programa abortó por desbordamiento aritmético.

## 6. Qué queda abierto

El crecimiento de $h(n)$. En valores pequeños: si $h(15)$ vale 11 o 12, lo que exigiría la misma búsqueda con $q=11$ (estimo de 10 a 20 veces más cara).

## 7. Reproducir

```
cc -O3 -march=native -o a539 a539.c -lpthread
FTFROM=0 ./a539 10 15 3 A        # niveles n=2..14; A_q10_n*.bin
cc -O3 -march=native -o b539 b539.c -lpthread
./b539 10 15 2 B                 # mismo cálculo por el otro camino
cc -O3 -o xab xab.c -lpthread && for n in $(seq 2 13); do ./xab $n A_q10_n$n.bin B_q10_n$n.bin; done
cc -O2 -o w539 w539.c && for n in $(seq 2 13); do ./w539 $n A_q10_n$n.bin | python3 vwit.py; done
cc -O3 -o box539 box539.c -lpthread && ./box539 10 2 14 A 4 4      # y las otras cajas
python3 cotas.py
```

Con `q` de 4 a 9 en lugar de 10 se obtienen las tablas de backlands420 (`compare_bl.py` las compara con sus `log_q*.txt`). El código completo, los registros, las listas de clases de A con $q=10$ y las salidas de todas las comprobaciones están en `codigo/` y `datos/`.
