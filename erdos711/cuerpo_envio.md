# Erdős #711: valores exactos $M(27)=64$ y $M(28)=67$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos711 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional. **No** decide la pregunta abierta ($\max_m f(n,m)\le n^{1+o(1)}$). Amplía la tabla exacta de $M(n)=\max_m f(n,m)$, que era pública hasta $n=26$, a $n=27$ y $n=28$.

## 1. Enunciado y notación

$f(n,m)$ es el menor $L$ tal que el intervalo abierto $(m,m+L)$ contiene enteros distintos $a_1,\dots,a_n$ con $k\mid a_k$ (como en Formal Conjectures, `Erdos711`, $m\in\mathbb N$). Escribo $M(n)=\max_{m\ge0}f(n,m)$.

Una **ventana** de longitud $t$ es $W_t(a)=\{a,a+1,\dots,a+t-1\}$. Es **deficiente** si no tiene representantes distintos, es decir, si no hay $x_1,\dots,x_n\in W_t(a)$ distintos con $k\mid x_k$. Como $(m,m+L)$ contiene exactamente $W_{L-1}(m+1)$:

- $M(n)\le t+1$ si y solo si ninguna ventana de longitud $t$ es deficiente;
- $M(n)\ge t+2$ si alguna ventana de longitud $t$ es deficiente.

## 2. Qué se sabía (búsqueda del 25-12-2026)

- **itsfinidi**, envío `z8dwud` de este sitio (21-12-2026, PARTIAL): $M(1),\dots,M(26)$ exactos, con $M(17)=34$, $M(18)=35$, $M(19)=40$, $M(20)=M(21)=43$, $M(22)=49$, $M(23)=M(24)=52$, $M(25)=58$ y $M(26)=61$. También la fórmula $\max(2n-1,\,3n-17-3\cdot[3\mid n])$ para $n\le26$ y las construcciones $M(n)\ge3n-17$ ($3\nmid n$) y $M(n)\ge 3n-20$ ($3\mid n$). El revisor del sitio rehízo los valores con $n\le13$ y las cotas inferiores, pero dice expresamente que no rehízo las cotas superiores para $n\ge14$.
- **David Balsa**, envío `vg1v6c` de este sitio (25-12-2026, VERIFIED) y repositorio `davidbp87-droid/erdos-711-m27-lower-bound`: **$M(27)\ge64$**. Da una ventana deficiente de longitud 62 que empieza en $a=37\,550\,594\,908$; los módulos $\{21,\dots,27\}$ solo tienen múltiplos en 6 de sus posiciones. Ni el repositorio ni el envío afirman el valor exacto; el repositorio dice que la longitud 63 quedó sin decidir.
- **rolottr**, repositorio `rolottr/erdos-711-golomb-hall-bounds` (25-12-2026): ventanas deficientes explícitas para $n$ grandes (la primera que supera $3n-17$ da $M(401)\ge1253$) y $M(n)\ge4n-C$ para $n$ enormes. Para $n=27$ repite el $64$ de Balsa, y para $n=39$ da $M(39)\ge100$. Solo cotas inferiores.
- Contexto asintótico: Erdős–Pomerance (1980) dan $O(n^{3/2})$; Chen–Korsky (arXiv 2607.26450) dan $n^{4/3+o(1)}$, y Shin y otros lo refinan; van Doorn (arXiv 2601.16972) da la cota inferior $M(n)\gg n\log n/\log\log n$.
- **No encontré** $M(27)$ ni $M(28)$ exactos, ni ninguna cota superior para ellos. Busqué en los envíos de este sitio para #711 (4, el último revisado el 25-12 a las 12:56), en las filas de MathMining, en la wiki de plasma-ai/erdos, en teorth/erdosproblems (el PR #464 enlaza A390246, que es $f(n,n)$ y no $M(n)$), en GitHub (repositorios «erdos 711»: Balsa, rolottr, itsfinidi, mocca95, JesusC97, La5u, nil-commits, IronCodeTrade, lean4human, vibemathing) y en la OEIS (la sucesión $34,35,40,43,43,49,52,52,58,61$ no aparece).

**Lo nuevo es** lo siguiente:

1. La cota superior $M(27)\le64$, que junto con la cota inferior de Balsa da **$M(27)=64$**. Además, la lista completa de las ventanas deficientes de longitud 62: son 1292 por periodo, y en todas el obstáculo es el mismo, $\{21,\dots,27\}$ en 6 posiciones.
2. **$M(28)=67$** exacto: la cota superior $M(28)\le67$ es nueva. La inferior $M(28)\ge67$ ya se deducía de la construcción $M(n)\ge3n-17$ de itsfinidi; doy un testigo explícito, $f(28,\,421\,828)=67$. También doy la lista completa de las ventanas deficientes de longitud 65: 41 344 por periodo, con dos obstáculos de Hall.

## 3. Resultados

**Teorema 1 (d).** $M(27)=64$.

- Cota inferior (de Balsa, recomprobada): la ventana $W_{62}(37\,550\,594\,908)$ es deficiente, así que $f(27,\,37\,550\,594\,907)=64$.
- Cota superior (nueva): ninguna ventana de longitud 63 es deficiente para $n=27$.
- Estructura (nueva): módulo $\Lambda=\mathrm{mcm}(1,\dots,27)$ hay exactamente 1292 ventanas deficientes de longitud 62. La primera empieza en $a=4\,686\,508$. El conjunto de inicios es simétrico respecto a $a\mapsto 1-62-a$ (lema 2). En las 1292, $f(27,a-1)=64$ y el obstáculo de Hall es $S=\{21,22,23,24,25,26,27\}$, cuyos múltiplos ocupan solo 6 posiciones.

**Teorema 2 (d).** $M(28)=67$.

- Cota inferior (ya conocida, recomprobada): $f(28,\,421\,828)=67$. En la ventana $W_{65}(421\,829)$ los módulos $S=\{22,24,25,26,27,28\}$ solo tienen múltiplos en 5 posiciones (desplazamientos $20,22,44,47,48$ desde $m$).
- Cota superior (nueva): ninguna ventana de longitud 66 es deficiente para $n=28$.
- Estructura (nueva): módulo $\Lambda$ hay exactamente 41 344 ventanas deficientes de longitud 65, y el conjunto de inicios es simétrico por el lema 2. En todas, $f(28,a-1)=67$. En 29 716 el obstáculo es $\{22,24,25,26,27,28\}$ y en las 11 628 restantes es $\{22,23,24,25,26,28\}$; en ambos casos son 6 módulos en 5 posiciones.

Así $M(28)=3\cdot28-17$: la fórmula de itsfinidi, que falla en $n=27$, vuelve a dar el valor exacto en $n=28$.

## 4. Pruebas de los lemas

**Lema 1 (periodicidad) (a).** La deficiencia de $W_t(a)$ depende solo de $a\bmod\Lambda(n)$, con $\Lambda(n)=\mathrm{mcm}(1,\dots,n)$. Aquí $\Lambda(27)=\Lambda(28)=80\,313\,433\,200=2^4\cdot3^3\cdot5^2\cdot7\cdot11\cdot13\cdot17\cdot19\cdot23$.
*Prueba.* La posición $a+j$ es múltiplo de $k$ si y solo si $a\equiv -j\pmod k$, así que el grafo módulos–posiciones de $W_t(a)$ depende solo de los restos $a\bmod k$, $k\le n$, que fija $a\bmod\Lambda$. Toda clase módulo $\Lambda$ tiene representantes $a=m+1$ con $m\ge0$, así que recorrer un periodo cubre todos los $m$. $\square$

**Lema 2 (reflexión) (a).** $W_t(a)$ es deficiente si y solo si $W_t(1-t-a)$ lo es.
*Prueba.* $x\mapsto-x$ lleva $W_t(a)$ a $\{-a-t+1,\dots,-a\}=W_t(1-t-a)$, y $k\mid x$ si y solo si $k\mid-x$; los dos grafos son isomorfos. $\square$

**Lema 3 (monotonía) (a).** Si $W_t(a)$ tiene representantes distintos, también los tiene $W_{t+1}(a)$.
*Prueba.* $W_t(a)\subset W_{t+1}(a)$, y los mismos representantes sirven. $\square$
Por eso basta un $t$ para la cota superior, y una ventana deficiente de longitud $t$ da $f(n,a-1)\ge t+2$.

**Lema 4 (Berge; Kuhn) (b).** Un emparejamiento es máximo si y solo si no hay camino aumentante. Si desde un vértice libre $k$ no hay camino aumentante respecto a $\mu$, tampoco lo hay respecto a ningún emparejamiento obtenido de $\mu$ aumentando desde otros vértices. Son resultados clásicos (Berge 1957; el segundo es la base del algoritmo de Kuhn de 1955), y los uso sin demostrarlos.

## 5. Método y comprobaciones

**Programa A** (C, `sweep_a.c`). Recorre las ventanas $W_t(a)$ en orden, para todo $a$ de un periodo completo $[0,\Lambda)$, y mantiene un emparejamiento máximo entre módulos y posiciones (máscaras de bits de 128 bits). Al pasar de $a$ a $a+1$ sale la posición $a$. Si estaba ocupada por el módulo $k$, se busca un camino aumentante desde $k$ (Kuhn, en profundidad), y después se reintenta desde cada módulo que siga libre. Por el lema 4, el emparejamiento es máximo tras cada paso, y la ventana es deficiente si y solo si queda algún módulo libre.

**Programa B** (C, `sweep_b.c`, escrito por separado). Examina cada ventana **desde cero**. Primero prueba una asignación voraz (módulos $n,n-1,\dots,1$, cada uno a su múltiplo libre más a la izquierda); si funciona, la ventana tiene representantes. Si falla, calcula un emparejamiento máximo exacto con caminos aumentantes en anchura y listas de adyacencia explícitas. Por el lema 2 recorre solo medio periodo: los $s$ de $[s_0,\,s_0+\Lambda/2+2]$ con $s_0=\lfloor(1-t)/2\rfloor-1$, que contienen un representante de $s$ o de $1-t-s$ para cada clase. Usa máscaras de 64 bits si $t\le64$.

**Programa C** (Python, `verify711.py`, definición literal). Para un $m$ dado calcula $f(n,m)$ probando $L=n+1,n+2,\dots$ con un emparejamiento máximo. Después extrae un obstáculo de Hall: el conjunto $S$ de módulos alcanzables desde un módulo libre por caminos alternantes (König), y comprueba que sus múltiplos en la ventana son menos que $|S|$.

Comprobaciones:

1. **$n=27$, $t=63$:** A recorre el periodo completo ($8{,}03\cdot10^{10}$ ventanas) y encuentra 0 deficientes. B recorre medio periodo más la reflexión y también encuentra 0. B tarda unos 20 minutos de CPU.
2. **$n=27$, $t=62$:** A encuentra 1292 ventanas deficientes. El conjunto es cerrado bajo la reflexión del lema 2 y contiene la de Balsa. C calcula $f(27,a-1)=64$ desde la definición en las 1292 y encuentra siempre el mismo obstáculo $\{21,\dots,27\}$ en 6 posiciones.
3. **$n=28$:** con $t=66$, A recorre el periodo completo y encuentra 0 ventanas deficientes, y B (medio periodo y reflexión, máscaras de 128 bits) también 0. Con $t=65$, A encuentra 41 344, un conjunto cerrado por reflexión. C calcula $f(28,a-1)=67$ desde la definición en las 41 344 y da los dos obstáculos de Hall del teorema 2.
4. **Control con lo publicado.** A rehízo la tabla de itsfinidi para $14\le n\le26$, recorriendo periodos completos, incluidas las cotas superiores que el revisor de `z8dwud` no había rehecho. Para cada $n$ no hay ninguna ventana deficiente de longitud $M(n)-1$ y sí alguna de longitud $M(n)-2$ (`datos/tabla/resumen.txt`). Esto confirma la tabla publicada, sin novedad. B da exactamente los mismos conjuntos de ventanas deficientes que A (tras cerrar los de B por reflexión) en $(n,t)=(17,32),(18,33),(19,38),(22,47)$, que tienen 32, 40 252, 264 y 624 ventanas. La versión de B de 128 bits, la que uso para $n=28$ y $t=66$, también coincide con A en $(16,29)$ y $(22,47)$ (`datos/control/`).
5. **Controles de C.** Reproduce $f(17,485\,749)=34$ y $f(17,256)=33$, que el revisor del sitio dio para `z8dwud`.

6. **Comprobación independiente** (Claude Opus 5.5, programa propio escrito sin leer A ni B; `codigo/comprobacion_independiente.c`, salida en `datos/comprobacion_independiente.txt`):
   - Recorre de nuevo el periodo completo $[0,\Lambda)$, en 8 trozos, para $n=27$ y para $n=28$. Para cada $a$ construye un sistema de representantes en $W_{62}(a)$ (o $W_{65}(a)$): primero de forma voraz y, si eso falla, con un emparejamiento máximo exacto (Kuhn). Solo cuando no existe decide también la ventana una posición más larga.
   - Resultado: 0 ventanas deficientes de longitud 63 para $n=27$ y 0 de longitud 66 para $n=28$. Las ventanas deficientes de longitud 62 (1292) y de longitud 65 (41 344) son **exactamente** las listas de A, inicio por inicio, y son cerradas por la reflexión del lema 2.
   - Las dos ventanas testigo ($a=37\,550\,594\,908$ y $a=421\,829$) las comprobé también a mano: los módulos del obstáculo de Hall tienen múltiplos en 6 y en 5 posiciones.

Tiempos: cada recorrido completo de A para $n=27,28$ tarda unos 11–14 minutos de CPU en un núcleo (unos 9 ns por ventana). B tarda unos 30 ns por ventana con máscaras de 64 bits y algo más con las de 128, pero recorre solo medio periodo.

## 6. Qué queda abierto

La pregunta de Erdős (exponente $1+o(1)$) sigue abierta. $M(29)$ exigiría recorrer $\Lambda(29)=29\cdot\Lambda(28)\approx2{,}3\cdot10^{12}$ ventanas, 29 veces más; no lo he hecho. Los valores muestran que la fórmula $\max(2n-1,3n-17-3[3\mid n])$ deja de valer en $n=27$, como ya había visto Balsa. En $n=28$ la fórmula vuelve a dar el valor exacto ($3\cdot28-17=67$). No sé si sigue valiendo para $n\ge29$.

## 7. Reproducir

```
cc -O3 -march=native -o sweep_a sweep_a.c
cc -O3 -march=native -DMASK64 -o sweep_b64 sweep_b.c     # t <= 64
cc -O3 -march=native -o sweep_b sweep_b.c                # t <= 127
L=80313433200
./sweep_a 27 63 0 $L        # DONE ... deficient=0
./sweep_a 27 62 0 $L        # 1292 ventanas deficientes
./sweep_b64 27 63 $L        # medio periodo: deficient=0
./sweep_a 28 66 0 $L        # deficient=0
./sweep_a 28 65 0 $L        # 41344 ventanas deficientes
./sweep_b 28 66 $L          # medio periodo, 128 bits: deficient=0
python3 -I verify711.py 27 37550594907            # f = 64, obstáculo {21..27}
python3 -I verify711.py 28 421828                 # f = 67
python3 -I hallstats.py 27 62 A_n27_t62.txt       # las 1292 ventanas
python3 -I hallstats.py 28 65 A_n28_t65.txt       # las 41344 ventanas
python3 -I cmp.py 17 32 12252240 A_n17_t32.txt B_n17_t32.txt   # compara A y B (datos/control)
./tabla_14_26.sh                                  # comprobación 4: M(14..26)
```

Código en `codigo/`: `sweep_a.c`, `sweep_b.c`, `verify711.py`, `hallstats.py`, `cmp.py` y `tabla_14_26.sh`. Salidas completas en `datos/`: los recorridos de A y B, los análisis de Hall (`hall_*.txt`), los testigos (`verify_testigos.txt`), `tabla/` y `control/`.
