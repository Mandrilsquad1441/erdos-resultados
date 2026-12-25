# Erdős #653: $g(16)=13$, con una configuración exacta de 16 puntos, y $n-4\le g(n)\le n-3$ para $17\le n\le 20$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos653 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial (un valor exacto nuevo y cuatro cotas inferiores, con certificados exactos). **No** trata la pregunta asintótica $g(n)\ge(1-o(1))n$, que según el corpus plasma-ai/erdos ya tiene respuesta afirmativa (prueba en Lean de «gus», septiembre de 2026). Continúa la tabla de valores pequeños de este sitio y de los envíos kt2uvq, jceumc, 4jdnds y ewcr94, que llegaba a $n=15$ (el quinto envío, h9c3f2, es asintótico).

## 1. Enunciado y notación

Para un conjunto $P$ de $n$ puntos distintos del plano y $x\in P$, $R(x)$ es el número de distancias distintas de $x$ a los demás puntos de $P$. $g(n)$ es el máximo, sobre todos los $P$ de $n$ puntos, del número de valores distintos que toma $R$. Llamo *espectro* de $P$ al conjunto de valores de $R$.

Todos los puntos de esta nota están en $\mathbb Z[\zeta]$, $\zeta=e^{i\pi/6}$. Escribo el punto $a+b\zeta+c\zeta^2+d\zeta^3$ como $(a,b,c,d)$; sus coordenadas son $x=a+\tfrac{\sqrt3}{2}b+\tfrac12c$, $y=\tfrac12b+\tfrac{\sqrt3}{2}c+d$.

## 2. Qué se sabía (búsqueda del 25-12-2026)

- **Informe del sitio** (/report/653, 28-07-2026): $g(n)\le n-2$ para $n\ge7$; $g(7)=5$, $g(8)=6$, $g(9)=7$. Cita a Csizmadia–Ismailescu (1997): $g(n)=n-1$ para $n\le5$, $g(6)=4$.
- **kt2uvq** (jartox11, 21-12-2026, VERIFIED): lema A (abajo) y su caso de igualdad; $g(n)\le n-k$ para $2k(k-1)+2\le n\le 2k(k+1)+1$, en particular $g(n)\le n-3$ para $14\le n\le25$; $g(10)=8$, $g(14)=11$, $g(15)=12$ con puntos en $\tfrac12\mathbb Z[\sqrt3]$.
- **jceumc** (jartox11, VERIFIED): $g(11)=9$. **4jdnds** y **ewcr94** (N. Iglesias, PARTIAL): $g(12)=9$ y $g(13)=10$ (cotas superiores asistidas por ordenador).
- **h9c3f2** (Javi López, 23-12-2026, PARTIAL): cota asintótica $n-g(n)\le n\,e^{-c(\log\log n)^{1/3}}$ (repositorio Javilop/erdos-653-shifted-grids); no da valores para $n$ concretos.
- **Para $n\ge16$** lo público es: $12\le g(16)\le13$ (el fichero PRUEBA.md de jartox11 lo deduce de $g(15)=12$ y de la monotonía $g(n+1)\ge g(n)$) y, en su cuaderno RESEARCH.md, la frase «para $n\ge16$ el recocido no llega a $n-3$ (llega a $n-4$)», sin configuraciones ni rango de $n$, y «valores exactos para $16\le n\le25$» como tarea pendiente.
- **No encontré** ninguna configuración de 16 puntos con 13 valores ni el valor $g(16)$. Busqué en: la página del problema y sus cinco envíos; las filas de MathMining (data.json de las 04:29 UTC del 25-12); los repositorios jartox11/erdos-mining (problems/653, último cambio del 21-12), nicogarrr/erdos-653-ggonc, Javilop/erdos-653-shifted-grids y jaredwilder/erdos653-distance-map; la búsqueda de repositorios de GitHub «erdos 653» y dos búsquedas de código («g(16)» con «erdos 653»; «g(16) = 13» con «distances»); los issues de teorth/erdosproblems; la ficha E0653 de plasma-ai/erdos; OEIS (la sucesión $1,2,3,4,4,5,\dots,12$ y dos ventanas desplazadas: solo salen sucesiones sin relación); arXiv («distance counts» y Erdős, sin resultados) y una búsqueda web. No leí erdosproblems.com. No abrí los artículos de 1997.

**Lo nuevo es** (i) una configuración explícita de 16 puntos con 13 valores de $R$, que con la cota superior ya pública da el valor exacto $g(16)=13$; (ii) configuraciones explícitas de 18, 19 y 20 puntos con $n-4$ valores, que dan $14\le g(18)\le15$, $15\le g(19)\le16$ y $16\le g(20)\le17$ (y $13\le g(17)\le14$); (iii) el registro de búsquedas que no encuentran 14 valores con 17 puntos. Las cotas superiores **no** son nuevas: son el teorema 1 de kt2uvq; en la sección 4 doy la prueba corta que basta para $n\ge15$, para que la nota se pueda leer sola.

## 3. Resultados

**Teorema 1** — (a) para la cota superior, (d) con certificado exacto para la inferior. $g(16)=13$.

La configuración $P_{16}$ (fichero `datos/config16.txt`), con $2x$ y $2y$:

| $i$ | $(a,b,c,d)$ | $2x$ | $2y$ | $R$ |
|---|---|---|---|---|
| 1 | $(0,0,0,0)$ | $0$ | $0$ | 3 |
| 2 | $(1,0,0,0)$ | $2$ | $0$ | 4 |
| 3 | $(0,-1,1,2)$ | $1-\sqrt3$ | $3+\sqrt3$ | 14 |
| 4 | $(1,-1,-2,0)$ | $-\sqrt3$ | $-1-2\sqrt3$ | 15 |
| 5 | $(1,-1,-1,-1)$ | $1-\sqrt3$ | $-3-\sqrt3$ | 13 |
| 6 | $(1,0,1,1)$ | $3$ | $2+\sqrt3$ | 11 |
| 7 | $(-1,-1,0,0)$ | $-2-\sqrt3$ | $-1$ | 12 |
| 8 | $(-1,-1,1,1)$ | $-1-\sqrt3$ | $1+\sqrt3$ | 9 |
| 9 | $(0,-1,-1,0)$ | $-1-\sqrt3$ | $-1-\sqrt3$ | 9 |
| 10 | $(0,0,1,1)$ | $1$ | $2+\sqrt3$ | 6 |
| 11 | $(1,0,-1,-1)$ | $1$ | $-2-\sqrt3$ | 7 |
| 12 | $(1,1,0,-1)$ | $2+\sqrt3$ | $-1$ | 10 |
| 13 | $(1,1,0,0)$ | $2+\sqrt3$ | $1$ | 9 |
| 14 | $(0,-1,0,1)$ | $-\sqrt3$ | $1$ | 5 |
| 15 | $(0,0,1,0)$ | $1$ | $\sqrt3$ | 8 |
| 16 | $(1,0,-1,0)$ | $1$ | $-\sqrt3$ | 8 |

El espectro es $\{3,4,\dots,15\}$: 13 valores (el 8 aparece dos veces y el 9 tres). Estructura: desde el punto 1 solo hay tres distancias al cuadrado, $1$ (puntos 2, 14, 15, 16), $2+\sqrt3$ (puntos 7 a 13) y $4+\sqrt3$ (puntos 3 a 6); desde el punto 2 hay cuatro, $1$ (1, 12, 13, 15, 16), $2+\sqrt3$ (6, 10, 11, 14), $4+2\sqrt3$ (3, 5, 8, 9) y $5+2\sqrt3$ (4, 7). El punto 4 ve quince distancias distintas. La tabla completa de clases de distancia de los 16 puntos está en `datos/clases16.txt`.

**Proposición 2** — (d) con certificados exactos, más la cota superior conocida. Hay configuraciones de 17, 18, 19 y 20 puntos de $\mathbb Z[\zeta]$ con espectros $\{4,\dots,16\}$, $\{4,\dots,17\}$, $\{4,\dots,18\}$ y $\{4,\dots,19\}$ (ficheros `datos/config17.txt` a `config20.txt`). Por tanto

| $n$ | 16 | 17 | 18 | 19 | 20 |
|---|---|---|---|---|---|
| cota inferior de $g(n)$ | **13** | 13 | **14** | **15** | **16** |
| cota superior (kt2uvq) | 13 | 14 | 15 | 16 | 17 |

En negrita, lo que aporta esta nota. La cota $g(17)\ge13$ ya se seguía de $g(16)\ge13$ por monotonía; doy una configuración para no depender de ese lema.

Las cuatro configuraciones, en el formato $(a,b,c,d)$:

- $n=17$ (`datos/config17.txt`): (0,0,-1,0) (0,0,0,0) (2,-1,-1,0) (2,-1,-2,0) (1,0,-1,0) (1,0,0,-1) (-2,1,1,-2) (0,0,-1,1) (1,-1,-1,1) (1,-1,-1,0) (0,0,0,-1) (1,0,-2,0) (1,-2,0,1) (-2,1,0,-2) (2,0,-2,0) (1,0,-1,-1) (0,1,0,-1). $R$ en ese orden: 8, 11, 11, 12, 6, 10, 14, 13, 10, 5, 4, 11, 16, 15, 12, 7, 9.
- $n=18$ (`datos/config18.txt`): (0,-1,-2,0) (0,0,-2,-1) (-2,-1,0,0) (0,1,-1,-1) (1,1,0,-1) (1,1,-2,-1) (1,1,-2,-2) (0,1,-2,-2) (1,2,-2,-1) (0,0,-2,0) (-1,0,-1,1) (-1,-1,-2,0) (0,0,-1,0) (0,0,-1,-1) (1,0,-2,-1) (-1,0,-1,0) (2,1,-2,-1) (0,1,-2,-1). $R$ en ese orden: 11, 4, 17, 6, 14, 8, 11, 13, 16, 10, 14, 12, 5, 7, 9, 8, 15, 9.
- $n=19$ (`datos/config19.txt`): (0,0,1,-1) (1,-1,0,1) (1,-1,-1,1) (0,-1,-1,1) (1,0,-1,0) (0,0,-1,1) (1,-1,-2,1) (1,0,-2,1) (0,1,-2,0) (1,-1,-1,0) (1,-2,-1,2) (-2,0,1,-1) (0,0,-2,2) (0,0,-1,0) (-2,1,0,0) (0,0,0,0) (0,0,-2,1) (0,2,-2,0) (-1,0,0,0). $R$ en ese orden: 14, 14, 5, 11, 11, 6, 10, 9, 12, 13, 13, 17, 16, 4, 15, 7, 10, 18, 8.
- $n=20$ (`datos/config20.txt`): (-1,-1,1,1) (0,0,0,0) (-1,1,1,0) (0,-1,-1,-1) (-1,0,1,0) (-2,0,2,0) (0,-1,-1,0) (0,-2,-1,0) (1,0,0,0) (0,-1,0,0) (-1,-2,0,1) (-1,-1,0,0) (0,1,-1,-2) (1,-1,-1,-1) (0,0,0,-1) (-1,-1,0,-1) (-1,-2,0,0) (-2,-1,0,-1) (0,0,-1,-1) (1,0,0,-1). $R$ en ese orden: 11, 8, 18, 7, 9, 19, 10, 14, 15, 4, 13, 5, 17, 14, 6, 11, 12, 16, 10, 14.

**Observación 3** — (a). Una configuración de 16 puntos con 13 valores tiene espectro $\{3,4,\dots,15\}$ o $\{2,4,5,\dots,15\}$; una de 17 puntos con 14 valores, $\{3,\dots,16\}$ o $\{2,4,\dots,16\}$; para $18\le n\le25$, una con $n-3$ valores tiene espectro exactamente $\{3,\dots,n-1\}$. (Se deduce del lema A como en la sección 4; jartox11 ya lo señala para $n\le17$.) $P_{16}$ realiza el primer tipo.

**Evidencia negativa** — (d), no es un teorema. No encontré 14 valores con 17 puntos (sección 5, comprobaciones 6 y 7). No sé si $g(17)$ es 13 o 14.

## 4. Pruebas

**Lema A** (del informe del sitio y de kt2uvq) — (a). Si $p\ne q$ están en $P$, $|P|=n$, $R(p)=\alpha$ y $R(q)=\beta$, entonces $n-2\le2\alpha\beta$.

*Prueba.* Los otros $n-2$ puntos están cada uno en una de las $\alpha$ circunferencias de centro $p$ que contienen a $P\setminus\{p\}$ y en una de las $\beta$ de centro $q$. Dos circunferencias de centros distintos se cortan en dos puntos como mucho. $\square$

**Cota superior $g(n)\le n-3$ para $n\ge15$** (caso particular del teorema 1 de kt2uvq) — (a). $R$ toma valores en $\{1,\dots,n-1\}$. Supongamos $n-2$ valores distintos y sean $\alpha<\beta$ los dos menores, alcanzados en $p$ y $q$. Los otros $n-4$ valores están en $\{\beta+1,\dots,n-1\}$, así que $n-4\le n-1-\beta$, es decir $\beta\le3$ y $\alpha\le2$. El lema A da $n-2\le2\alpha\beta\le12$, falso si $n\ge15$. $\square$

Para $n=16$ esto da $g(16)\le13$ y, con $P_{16}$, el teorema 1.

**Observación 3.** Con $n-3$ valores y $\alpha<\beta$ los dos menores, los otros $n-5$ están en $\{\beta+1,\dots,n-1\}$, luego $\beta\le4$. El lema A exige $2\alpha\beta\ge n-2$. Para $n=16,17$: $(\alpha,\beta)=(3,4)$ o $(2,4)$, y en ambos casos el recuento obliga a que el espectro sea $\{\alpha\}\cup\{4,\dots,n-1\}$. Para $n\ge18$, $(2,4)$ da $16\ge n-2$ solo si $n=18$, con igualdad; en el caso de igualdad el lema B de kt2uvq dice que $P$ es simétrico respecto de la recta $pq$ y $R$ toma como mucho $\alpha\beta+2=10$ valores. Queda $(3,4)$, que vale hasta $n=26$ y con desigualdad estricta hasta $n=25$. $\square$

**Por qué la igualdad de distancias se decide exactamente** — (a). La distancia al cuadrado entre dos puntos de $\mathbb Z[\zeta]$ es $(U+V\sqrt3)/4$ con $U,V$ enteros: si $2\Delta x=X_0+X_1\sqrt3$ y $2\Delta y=Y_0+Y_1\sqrt3$ con $X_0=2a+c$, $X_1=b$, $Y_0=b+2d$, $Y_1=c$ (diferencias), entonces $U=X_0^2+3X_1^2+Y_0^2+3Y_1^2$ y $V=2X_0X_1+2Y_0Y_1$. Como $\sqrt3$ es irracional, dos distancias coinciden si y solo si coinciden los pares $(U,V)$. Contar distancias al cuadrado distintas es lo mismo que contar distancias distintas.

## 5. Método y comprobaciones

**Cómo se encontró.** (1) Recocido simulado sobre subconjuntos de $n$ puntos de un «universo» finito de $\mathbb Z[\zeta]$ (coeficientes en $[-2,2]$, $|z|\le6$: 619 puntos), maximizando el número de valores de $R$ (`codigo/busca_recocido.c`). Encuentra 13 valores con 16 puntos en menos de un segundo. (2) Búsqueda estructurada (`codigo/busca_celdas.c`): $p$ en el origen con a lo sumo 3 distancias, $q$ con a lo sumo 4, y los demás puntos entre los puntos del universo que caen en las $\le24$ intersecciones de las circunferencias; para cada estructura se recorren todos los subconjuntos. $P_{16}$ sale de aquí.

**Comprobaciones hechas** (salidas en `datos/`):

1. **Programa 1** (`verifica_ciclotomico.py`, Python, enteros): aritmética en $\mathbb Z[x]/(x^4-x^2+1)$; la norma $z\bar z$ se compara como vector entero. Da para $n=16,\dots,20$ los espectros de la sección 3 (13, 13, 14, 15, 16 valores) y comprueba que no hay puntos repetidos.
2. **Programa 2** (`verifica_q3.c`, C, enteros, escrito aparte y con otra representación): pares $(U,V)$ de la sección 4. Mismos vectores $R$, punto por punto, para los cinco ficheros. Separación mínima entre clases distintas de $4d^2$ en $P_{16}$: 1,07.
3. **Programa 3** (`verifica_decimal.py`, 60 cifras, sin usar la estructura algebraica): mismos vectores $R$. En $P_{16}$, las distancias al cuadrado contadas como iguales difieren en menos de $10^{-58}$ y las contadas como distintas en al menos $0{,}2679$.
4. **Fuerza bruta en casos pequeños** (`fuerza_bruta.c`): sobre los 55 puntos de $\mathbb Z[\zeta]$ con coeficientes en $\{-1,0,1\}$ y $|z|^2\le3$, recorre todos los subconjuntos de $n=3,\dots,7$ puntos (hasta 202 927 725 para $n=7$). Máximos de valores distintos: 2, 3, 4, 4, 5, que son los valores conocidos $g(3),\dots,g(7)$; ninguna violación del lema A en ningún subconjunto. Esto prueba el contador de $R$ contra valores publicados, no es parte de la demostración.
5. **Control con datos públicos** (`control_publicos.py`): el mismo recuento por pares $(U,V)$ aplicado a las configuraciones de `certificados.json` de jartox11 ($n=7,\dots,15$) da 5, 6, 7, 8, 8, 9, 10, 11, 12, como en su fichero (su configuración de $n=11$ con 9 valores está en otro cuerpo y no la recalculo).
6. **Búsqueda de 14 valores con 17 puntos, puntos del retículo** (`busca_celdas.c`; detalle en `datos/busquedas_negativas.txt`): estructuras $(3,4)$ y $(2,4)$ en $\mathbb Z[\zeta_{12}]$ (universos de 439, 619 y 1889 puntos), $\mathbb Z[\zeta_8]$ (2345 puntos) y $\mathbb Z[\zeta_{10}]$ (607 puntos): máximo 13. Con el mismo programa, $n=18,\dots,25$ en el universo de 619 puntos: nunca se llega a $n-3$. En el universo de 439 puntos hay 16 soluciones para $n=16$ (`datos/soluciones16_universo_pequeno.txt`). Limitaciones: $p$ es el origen, $q$ se toma con $0\le\arg q\le\pi/m$ y todas las celdas han de ser puntos del universo; no es una exclusión.
7. **Extensión con puntos fuera del retículo** (`extiende_celdas_reales.py`, coma flotante): añadir a cada una de esas 16 soluciones una de las intersecciones reales libres, o dos a cada uno de los 268 conjuntos de 15 puntos con 12 valores: máximo 13. También probé (`busca_circunferencia_libre.c`, coma flotante) configuraciones con $p=(0,0)$, $q=(1,0)$, todos los radios al cuadrado menos uno tomados de una lista de 19 normas pequeñas de $\mathbb Z[\zeta]$ y el restante como parámetro real $t$, evaluando los $t$ en que coinciden al menos seis condiciones de equidistancia. Como control, con $n=11$ reencuentra $t=(9\pm\sqrt{33})/6$, la configuración de jceumc. Con $n=17$: 51 870 combinaciones de radios y unos 444 000 valores de $t$, máximo 13.
8. **Segunda pasada adversarial**: releí las definiciones (puntos distintos; $R$ cuenta distancias a los *demás* puntos; $g$ cuenta valores distintos de $R$, no su suma) y comparé las filas de los puntos 1 y 2 de $P_{16}$ de la tabla de la sección 3 con la tabla de clases `datos/clases16.txt` (comparación con la salida del programa, no cálculo a mano).
9. **Comprobación independiente** (`codigo/comprobacion_independiente.py`, escrito aparte de los programas 1-3): coordenadas como pares exactos de racionales $(r,s)$ para $r+s\sqrt3$ y distancias al cuadrado como pares exactos; comprueba que los puntos son distintos y recalcula los cinco vectores $R$. Coinciden punto por punto con la sección 3 (salida en `datos/salida_comprobacion_independiente.txt`).

## 6. Qué queda abierto

- $g(17)\in\{13,14\}$, $g(18)\in\{14,15\}$, $g(19)\in\{15,16\}$, $g(20)\in\{16,17\}$. Para $21\le n\le25$ solo tengo $g(n)\ge16$ por monotonía; el recocido se queda en $n-5$ o menos.
- Si $g(17)=14$, la configuración no está entre las que recorren las comprobaciones 6 y 7. El precedente de $g(11)$ (coordenadas en $\mathbb Q(\sqrt3,\sqrt{11})$) sugiere mirar fuera de los retículos ciclotómicos.
- Los valores exactos a partir de $n=26$ (donde la cota pública es $n-4$).
- La pregunta de Erdős es asintótica y esta nota no dice nada sobre ella.

## 7. Reproducir

```
python3 codigo/verifica_ciclotomico.py datos/config16.txt -v     # R, espectro y clases de distancia
cc -O2 -o vq3 codigo/verifica_q3.c -lm && ./vq3 datos/config16.txt
python3 codigo/verifica_decimal.py datos/config16.txt
python3 codigo/comprobacion_independiente.py datos/config16.txt datos/config17.txt datos/config18.txt datos/config19.txt datos/config20.txt
cc -O3 -o fb codigo/fuerza_bruta.c -lm && ./fb 3 7               # unos 25 s
python3 codigo/genera_universo.py 12 2 3.2 u.txt                 # universo de 439 puntos
cc -O3 -o celdas codigo/busca_celdas.c -lm && ./celdas u.txt 16 13 3 4 100000000   # 16 soluciones, unos 70 s
cc -O3 -o recocido codigo/busca_recocido.c -lm
python3 codigo/genera_universo.py 12 2 6 u2.txt && ./recocido u2.txt 16 13 2000000 3 1.5
```

Lo mismo con `config17.txt`, …, `config20.txt`. Solo hace falta Python 3 (biblioteca estándar) y un compilador de C. Las salidas que obtuve están en `datos/salida_verificacion.txt`, `datos/salida_fuerza_bruta.txt` y `datos/salida_control_publicos.txt`.
