# Erdős #660: poliedros convexos explícitos con pocas distancias para $n=92,102,120,132,140,150,180$ vértices (más allá de la tabla pública, que acaba en $n=90$)

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos660 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial, constructivo y computacional (cotas superiores explícitas de $f_{\rm cvx}(n)$). **No** toca la cota inferior asintótica $(1-o(1))n/2$ que pide el problema, ni la refuta: son conjuntos finitos fijos.

## 1. Enunciado y notación

Erdős pregunta si los $n$ vértices de todo poliedro convexo de $\mathbb R^3$ determinan al menos $(1-o(1))n/2$ distancias distintas. Como el informe de este sitio, escribo
$$f_{\rm cvx}(n)=\min_X\#\{\lVert x-y\rVert: x,y\in X,\ x\ne y\},$$
donde $X$ recorre los conjuntos de $n$ puntos de $\mathbb R^3$ de rango afín 3 en posición convexa estricta (cada punto es un vértice de la envolvente convexa). Todo lo que sigue son cotas superiores de $f_{\rm cvx}(n)$ mediante conjuntos explícitos.

$I_h$ es el grupo de simetrías del icosaedro (orden 120) en el sistema de coordenadas en que el icosaedro es $\{(0,\pm\varphi,\pm1)\}$ y sus permutaciones cíclicas, con $\varphi=(1+\sqrt5)/2$. Está generado por la permutación cíclica de coordenadas, el cambio de signo de $x$ y la rotación de orden 5
$$H=\tfrac12\begin{pmatrix}1&-\varphi&\varphi^{-1}\\ \varphi&\varphi^{-1}&-1\\ \varphi^{-1}&1&\varphi\end{pmatrix}.$$
$I_h\cdot v$ es la órbita de $v$. Uso las órbitas
$\mathrm{Ico}=I_h(0,\varphi,1)$ (12 puntos), $\mathrm{Dod}=I_h(1,1,1)$ (20), $\mathrm{ID}=I_h(0,0,1)$ (30, icosidodecaedro), $\mathrm{RID}=I_h(0,1,3-\varphi)$ (60, rombicosidodecaedro) y $\mathrm{RID}'=I_h(0,2+\varphi,1)$ (60, su conjugado de Galois).

## 2. Qué se sabía (búsquedas del 25-12-2026; última comprobación del sitio y de GitHub: ver final de esta sección)

- **Informe de este sitio** (/report/660, 28-07-2026): $f_{\rm cvx}(n)$ exacto para $4\le n\le 20$ (valores $1,2,3,5$, módulo Szöllősi–Östergård 2020 y Nozaki–Shinohara 2021) y la pirámide regular, que da $f_{\rm cvx}(n)\le\lfloor (n-1)/2\rfloor$ para todo $n\ge4$.
- **Nicolas Fernando Martini** (envío yqekvk, VERIFIED, 24-12-2026; repositorio `rolottr/erdos-660-convex-distance-bounds`): tabla explícita para $21\le n\le 90$, con los pares (vértices, distancias) $(24,7),(30,8),(32,10),(42,13),(60,17),(72,25),(80,28),(90,33)$ (sólidos arquimedianos, conjugados de Galois y uniones de dos órbitas de $I_h$), y una familia coesférica de prismas con tapas: $n=2m+2$ puntos con a lo sumo $m-1$ distancias si $10\mid m$, $m-3$ si $30\mid m$ y $m-5$ si $60\mid m$.
- **Javi Lopez** (envío 686ts2, PARTIAL, 25-12-2026; `Javilop/erdos-660-circles`): cota inferior $n/2-6$ bajo hipótesis de círculos ricos, y los ejemplos de igualdad $n=2s+2$, $60\mid s$ (por ejemplo 122 vértices y 55 distancias).
- **Literatura de conjuntos de pocas distancias:** Szöllősi y Östergård (Electron. J. Combin. 27 (2020) P1.23, tabla 1) dan para $\mathbb R^3$ las cotas inferiores conocidas $g_3(5)\ge20$ y $g_3(6)\ge21$, sin exigir posición convexa; nada para $s\ge 7$ ni para $n>21$.
- **Otras fuentes:** la wiki de plasma-ai/erdos (E0660: abierto, sin reclamaciones ni construcciones), los issues de teorth/erdosproblems, los repositorios de GitHub con «erdos 660» (además de los dos citados: `Inaccessible-Aleph/erdos-660-altman-proofs`, que es Lean del teorema plano de Altman, y una plantilla vacía de vibemathing), MathMining (solo los dos envíos citados) y una búsqueda web. **No encontré** ninguna construcción con más de 90 vértices salvo la pirámide y las familias de prismas con tapas.

Por tanto, para $91\le n\le 180$ la mejor cota pública que conozco es
$$P(n)=\min\Big(\Big\lfloor\tfrac{n-1}2\Big\rfloor,\ \min_{m:\ 2m+2\ge n,\ 10\mid m} c(m)\Big),\qquad c(m)=m-1,\ m-3\ (30\mid m),\ m-5\ (60\mid m),$$
por ejemplo $P(92)=45$, $P(120)=55$, $P(132)=65$, $P(140)=69$, $P(150)=74$, $P(180)=87$.

Última comprobación de la página /problem/660 del sitio y de la búsqueda de repositorios «erdos 660» ordenada por actualización: **25-12-2026, 17:29 CET (16:29 UTC)**: sin cambios (solo los envíos yqekvk y 686ts2; los repositorios con «erdos 660» son los mismos, y ninguno de los competidores habituales creó uno nuevo sobre el #660).

## 3. Resultados

**Teorema (d, verificado con aritmética exacta).** Los siete conjuntos siguientes son conjuntos de vértices de poliedros convexos de $\mathbb R^3$ (rango afín 3, posición convexa estricta) con el número de distancias indicado:

| conjunto | vértices | distancias | definición exacta |
|---|---|---|---|
| $X_{92}$ | 92 | **38** | $\mathrm{RID}\cup\mathrm{Dod}\cup\lambda\,\mathrm{Ico}$, $\lambda=\frac{3\sqrt5-5}{2}$ |
| $X_{102}$ | 102 | **46** | $\mathrm{RID}\cup\frac{\sqrt5-1}{\sqrt2}\,\mathrm{Ico}\cup\sqrt2(\sqrt5-1)\,\mathrm{ID}$ |
| $X_{120}$ | 120 | **47** | $I_h\cdot(1,1,3)$ (una sola órbita, en una esfera) |
| $X_{132}$ | 132 | **59** | $X_{120}\cup\sqrt3\,\mathrm{Ico}$ |
| $X_{140}$ | 140 | **63** | $X_{120}\cup\sqrt{\varphi+2}\,\mathrm{Dod}$ |
| $X_{150}$ | 150 | **68** | $X_{120}\cup 2\sqrt3\,\mathrm{ID}$ |
| $X_{180}$ | 180 | **85** | $X_{120}\cup\frac{\sqrt5-1}{\sqrt2}\,\mathrm{RID}'$ |

Radios al cuadrado (centro en el origen): en $X_{92}$, $11-5\varphi$ (RID), $3$ (Dod) y $25-10\sqrt5$ (Ico escalado); en $X_{102}$, $11-5\varphi$ (RID), $5-\sqrt5$ (Ico) y $12-4\sqrt5$ (ID); en los demás, $11$ para $X_{120}$ y, para la órbita añadida, $3(\varphi+2)$ en $X_{132}$ y $X_{140}$, $12$ en $X_{150}$ y $13-\sqrt5$ en $X_{180}$. Los números de puntos de cada órbita son 60+20+12, 60+12+30, 120, 120+12, 120+20, 120+30 y 120+60.

**Corolario (a + d).** Como los subconjuntos conservan la posición convexa (lema 1),
- $f_{\rm cvx}(n)\le 38$ para $n\le 92$: mejora $P(n)=45$ en $n=91,92$;
- $f_{\rm cvx}(n)\le 46$ para $n\le 102$: mejora $P(n)$ para $95\le n\le102$ (de 47–49 a 46);
- $f_{\rm cvx}(n)\le 47$ para $n\le120$: mejora $P(n)$ para $103\le n\le120$ (de 51–55 a 47; en $n=111,\dots,120$ la mejora es de 8);
- $f_{\rm cvx}(n)\le 59$ para $121\le n\le 132$, $\le63$ para $n\le140$, $\le68$ para $n\le150$: mejoran $P(n)$ para $123\le n\le150$ (en 1 a 6);
- $f_{\rm cvx}(n)\le 85$ para $n\le180$: mejora $P(n)$ (86–87) para $173\le n\le180$.

No mejoro nada para $n\le 90$, ni para $n=93,94$, $n=121,122$ o $151\le n\le172$.

**Lo nuevo es** la existencia de estos siete poliedros convexos explícitos y, con ellos, las cotas $f_{\rm cvx}(n)\le 38,46,47,59,63,68,85$ para $n\le 92,102,120,132,140,150,180$, que están por debajo de todas las cotas públicas que encontré en los rangos $n=91,92$, $95\le n\le120$, $123\le n\le150$ y $173\le n\le180$. La tabla pública (Martini/rolottr) acaba en $n=90$; más allá solo había la pirámide $\lfloor(n-1)/2\rfloor$ y los prismas coesféricos con tapas ($\approx n/2-2$, $n/2-4$, $n/2-6$). En particular $X_{120}$, una sola órbita del grupo icosaédrico en una esfera, tiene 47 distancias, frente a la mejor cota pública $f_{\rm cvx}(120)\le55$. Lo que ya era público y solo reproduzco como control: los recuentos 3, 5, 8, 17 de Ico, Dod, ID, RID, el 7 del rombicuboctaedro y los valores $(72,25),(80,28),(90,33),(42,13)$ de las uniones de dos órbitas de Martini/rolottr, que mi búsqueda vuelve a encontrar sin mejorarlos.

**Las 47 distancias de $X_{120}$** (d; cuadrados, desde el punto $(1,1,3)$; cada punto ve las mismas): $14-6\sqrt5,\ 6-2\sqrt5,\ 20-8\sqrt5,\ 12-4\sqrt5,\ 4,\ 18-6\sqrt5,\ 10-2\sqrt5,\ 24-8\sqrt5,\ 16-4\sqrt5,\ 8,\ 14-2\sqrt5,\ 6+2\sqrt5,\ 20-4\sqrt5,\ 12,\ 26-6\sqrt5,\ 10+2\sqrt5,\ 24-4\sqrt5,\ 16,\ 30-6\sqrt5,\ 14+2\sqrt5,\ 28-4\sqrt5,\ 20,\ 12+4\sqrt5,\ 32-4\sqrt5,\ 24,\ 16+4\sqrt5,\ 30-2\sqrt5,\ 14+6\sqrt5,\ 28,\ 20+4\sqrt5,\ 34-2\sqrt5,\ 18+6\sqrt5,\ 32,\ 24+4\sqrt5,\ 38-2\sqrt5,\ 30+2\sqrt5,\ 36,\ 28+4\sqrt5,\ 20+8\sqrt5,\ 34+2\sqrt5,\ 26+6\sqrt5,\ 40,\ 32+4\sqrt5,\ 24+8\sqrt5,\ 38+2\sqrt5,\ 30+6\sqrt5,\ 44$. Son de la forma $22-2\langle p,q\rangle$ con $\langle p,q\rangle\in\mathbb Z[\sqrt5]$, y cualquiera puede recalcularlas con las 120 matrices.

## 4. Pruebas de los lemas

**Lema 1 (a).** Si $X$ está en posición convexa estricta y $Y\subseteq X$ contiene cuatro puntos afínmente independientes, $Y$ es el conjunto de vértices de un poliedro convexo de $\mathbb R^3$ y determina a lo sumo tantas distancias como $X$.
*Prueba.* Si $c\cdot p>c\cdot q$ para todo $q\in X\setminus\{p\}$, la misma desigualdad vale para $q\in Y\setminus\{p\}$, así que todo $p\in Y$ es vértice de $\mathrm{conv}(Y)$; las distancias de $Y$ son un subconjunto de las de $X$. Cada $X_N$ tiene rango 3, y al quitar puntos se pueden conservar cuatro afínmente independientes. $\square$

**Lema 2 (a).** Un conjunto finito de puntos distintos de una esfera está en posición convexa estricta.
*Prueba.* Con centro $0$ y radio $r$, para $p\ne q$ es $p\cdot q<r^2=p\cdot p$, así que $c=p$ expone $p$. $\square$ Esto basta para $X_{120}$. Para las uniones con varios radios, el programa exacto encuentra para cada punto $p$ un vector racional $c$ y comprueba exactamente $c\cdot p>c\cdot q$ para los demás $q$.

**Lema 3 (a).** Los radicandos $3$, $2$ y $\varphi+2=(5+\sqrt5)/2$ no son cuadrados en $\mathbb Q(\sqrt5)$, así que cada número de $\mathbb Q(\sqrt5)(\sqrt r)$ tiene una única escritura $u+v\sqrt r$ con $u,v\in\mathbb Q(\sqrt5)$ y la igualdad de distancias se decide comparando coordenadas.
*Prueba.* $(x+y\sqrt5)^2=x^2+5y^2+2xy\sqrt5$; si es racional, $x=0$ o $y=0$, y $3,15,2,10$ no son cuadrados racionales. La norma de $\varphi+2$ es $(25-5)/4=5$, que no es un cuadrado racional, y la norma de un cuadrado sí lo es. $\square$

## 5. Método y comprobaciones

1. **Búsqueda (numérica, heurística).** Familias de uniones de órbitas de $I_h$ (y de $O_h$ como control) con parámetros de forma y escala. En familias de un parámetro, todas las raíces de $d_i(t)=d_j(t)$ entre las clases de distancias genéricas, por cambio de signo y bisección; en familias de dos parámetros, una malla con Newton en las celdas donde cambian de signo dos diferencias. Así apareció $X_{120}$: la mejor órbita genérica (120 puntos) de la malla tiene 47 distancias, y una enumeración de todas las órbitas de puntos con coordenadas $a+b\varphi$, $|a|,|b|\le4$, no encuentra ninguna con menos de 47. Las escalas de las uniones salieron de barridos exhaustivos en un parámetro (la escala de la órbita añadida) y de mallas en dos parámetros; las identifiqué como números exactos ($\lambda^2\in\mathbb Q(\sqrt5)$) y las verifiqué como se explica en 2 y 3.
2. **Verificador exacto** (`codigo/verify_exact.py`, Python, un solo fichero, solo biblioteca estándar): aritmética exacta con fracciones en $\mathbb Q(\sqrt5)$ y en $\mathbb Q(\sqrt5)(\sqrt r)$, $r\in\{3,2,\varphi+2\}$ (cada construcción usa un solo $r$); construye las 120 matrices de $I_h$ por clausura de los tres generadores de la sección 1, forma cada $X_N$, comprueba que no hay puntos repetidos, cuenta las distancias al cuadrado distintas, comprueba el rango 3 (un determinante no nulo) y la posición convexa con un vector exponente racional por punto (hallado en coma flotante con el algoritmo de Wolfe y comprobado de forma exacta). Resultado: 38, 46, 47, 59, 63, 68, 85, todo «OK».
3. **Comprobador independiente** (`codigo/chk.c`, C, `long double`, escrito por separado): genera $I_h$ de otra manera (rotación de $72^\circ$ alrededor de $(0,\varphi,1)$, de $120^\circ$ alrededor de $(1,1,1)$ y $-I$), cuenta distancias al cuadrado con tolerancia relativa $10^{-13}$ y comprueba la posición convexa por fuerza bruta (para cada punto, suma de normales de todos los planos soporte por ese punto y otros dos). Da los mismos siete recuentos. El menor hueco relativo entre valores distintos es $\ge6\cdot10^{-5}$ y la mayor dispersión dentro de un valor es $\le3\cdot10^{-15}$, así que la separación es clara; el margen convexo mínimo es $\ge2\cdot10^{-3}$.
4. **Controles:** los dos programas reproducen 12/3, 20/5, 30/8 y 60/17 para Ico, Dod, ID y RID. La búsqueda reproduce los valores públicos 24/7, 60/17, 72/25, 80/28, 90/33, 42/13 y no encuentra nada mejor en esas familias.
5. **Paso adversarial:** comprobé que las mejoras son estrictas frente a $P(n)$ con `codigo/table.py` (fórmula $P(n)$ de la sección 2), que $X_{180}$ solo mejora en 1–2 y lo marco así, y que ninguna afirmación depende de la búsqueda: cada construcción se comprueba entera con los dos programas de los puntos 2 y 3.
6. **Comprobación independiente** (Claude Opus 5.5). Escribí tres programas propios sin leer `verify_exact.py` ni `chk.c`: `codigo/comprobacion_independiente/`, con la salida en `datos/comprobacion_independiente.txt`.
   - `v660.py` genera $I_h$ con otra rotación de orden 5: la construí con la fórmula de Rodrigues alrededor del eje $(0,\varphi,1)$, con $\cos72^\circ=(\varphi-1)/2$. Comprueba que el grupo tiene 120 elementos, que son ortogonales y que conservan el icosaedro.
   - Construye las siete uniones de órbitas con aritmética exacta en $\mathbb Q(\sqrt5)(\sqrt r)$, $r\in\{2,3,\varphi+2\}$, escribiendo cada distancia al cuadrado como $A+B\sqrt r$. Cuenta 38, 46, 47, 59, 63, 68 y 85 distancias, sin puntos repetidos y con rango afín 3. Como control da 3, 5, 8 y 17 para Ico, Dod, ID y RID.
   - `cvx660.py` busca para cada punto $p$ un vector $c$ con $c\cdot p>c\cdot q$ para todo $q\ne p$ y lo recomprueba con 60 cifras decimales. Lo encuentra para todos los puntos de los siete conjuntos. El menor margen $c\cdot(p-q)$ es $1{,}2\cdot10^{-4}$, en $X_{180}$. En $X_{150}$ y $X_{180}$ el vector $c=p$ no basta para algunos puntos interiores, pero un vector cercano sí.
   - Recalculé $P(n)$ con la fórmula del §2. Las mejoras estrictas están exactamente en $n=91,92$, $95\le n\le120$, $123\le n\le150$ y $173\le n\le180$: 64 valores de $n$, con una mejora máxima de 8.
   - Comparación con un clásico (`arch660.py`): el único sólido arquimediano de 120 vértices, el icosidodecaedro truncado, tiene 61 distancias, más que las 47 de $X_{120}$.


Dos programas escritos por separado sostienen cada recuento y cada comprobación de convexidad. Descansan en un solo programa, y no se usan como prueba: la búsqueda del punto 1, la afirmación de que ninguna órbita de puntos $a+b\varphi$ con $|a|,|b|\le4$ baja de 47 (`enum120.py`) y la comparación con $P(n)$ (`table.py`, que es aritmética elemental).

## 6. Qué queda abierto

- La pregunta de Erdős (la cota inferior $(1-o(1))n/2$) sigue abierta; estos ejemplos no la contradicen.
- No afirmo optimalidad: no sé si 47 es el mínimo para 120 puntos, ni siquiera entre órbitas de $I_h$ (la búsqueda es heurística).
- Huecos sin mejora: $n\le 90$, $n=93,94$, $n=121,122$ y $151\le n\le172$.

## 7. Reproducir

```
python3 codigo/verify_exact.py          # exacto, ~25 s, solo biblioteca estándar; --list imprime las distancias
cc -O3 -o chk codigo/chk.c -lm && ./chk # independiente, < 1 s
```
Los programas de búsqueda están en `codigo/busqueda/` (necesitan numpy; se importan entre sí, así que hay que ejecutarlos desde esa carpeta con `python3`, por ejemplo `python3 enum120.py 4`). Las salidas están en `datos/`.
