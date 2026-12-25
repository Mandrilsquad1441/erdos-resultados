# Erdős #1108 (ii): los números potentes que son suma de factoriales distintos, búsqueda exhaustiva hasta $33!$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos1108 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional, con dos lemas elementales. **No** decide si hay finitos potentes. Amplía la búsqueda exhaustiva pública de índice máximo $N\le26$ (cndoin, v3.2.1) a $N\le32$, es decir, de todos los elementos de $A$ menores que $27!\approx1{,}09\cdot10^{28}$ a todos los menores que $33!\approx8{,}68\cdot10^{36}$.

## 1. Enunciado y notación

$A=\{\sum_{n\in S}n!:\ S\subset\mathbb{N}_{\ge1}\text{ finito y no vacío}\}$. Uso índices positivos, como la formalización de Formal Conjectures que muestra este sitio, Brindza y Erdős (1991), cndoin y OEIS A115645 («0! y 1! no cuentan como distintos»). Un entero $m\ge1$ es *potente* si $p\mid m$ implica $p^2\mid m$ para todo primo $p$. El 1 cuenta como potente, igual que en A115645.

Erdős pregunta (i) si, para cada $k\ge2$, $A$ contiene solo un número finito de potencias $k$-ésimas, y (ii) si contiene solo un número finito de potentes. Toda potencia perfecta es potente, así que (ii) con respuesta sí implica (i).

Para $N\ge1$ escribo $A_N=\{\sum_{n\in S}n!:\ \emptyset\ne S\subseteq\{1,\dots,N\}\}$.

## 2. Qué se sabía (búsqueda del 25-12-2026, 14:55–15:00 CET, repetida a las 15:32 CET)

- **Brindza y Erdős (1991)**: si el número $r$ de sumandos está fijo y la suma es potente, el menor índice está acotado en función de $r$ (lo cito según las notas de przchojecki/agentic-erdos y el README de rolottr; no leí el artículo).
- **OEIS A115645** (G. Resta, 2006) da 26 potentes en $A$, de $1$ a $1\,401\,602\,635\,449=3^2\cdot394631^2$. Un comentario de A. Eldar (2024) dice que $a(27)>10^{18}$ si existe.
- **cndoin/erdos-1108-certs** (v3.2.1, diciembre de 2026; Zenodo 24953013, 24982309 y 24982447) clasifica en Lean los subconjuntos potentes para $N=8,10,12$ (20, 23 y 24). Su búsqueda determinista llega a índice máximo $N\le26$ para potentes (26 aciertos, todos con $N\le15$) y a $N\le45$ para potencias perfectas. Usa el mismo criterio del resto que el lema 2 de abajo (su `PowerfulReduction.lean`).
- **Dossymbek281078/erdos-1108-factorial-powers** trata potencias perfectas (cuadrados hasta $81!$, potencias de primo impar hasta $101!$) y dice expresamente que no cubre los potentes.
- **rolottr/erdos-1108-factorial-power-counts** (envío j6fucq de este sitio, VERIFIED) da una cota en Lean del número de potencias $k$-ésimas. No trata potentes.
- **El informe de este sitio** (24-07-2026) recorre los $2^{20}-1$ subconjuntos de $\{1!,\dots,20!\}$: 18 potencias perfectas y 7 potentes que no lo son.
- **No encontré** ninguna búsqueda de potentes con $N>26$. Busqué en GitHub (repositorios y código: «erdos 1108», «sums of distinct factorials» powerful, A115645, factorial powerful; las cuentas rolottr, davidbp87-droid, backlands420, jartox11, Aleznox, Javilop, viftode4, cndoin y Dossymbek281078). También en MathMining (para #1108 solo figura j6fucq), en /problem/1108, en /submission/j6fucq y en el informe del sitio, en la wiki de plasma-ai/erdos (E1108 da el enunciado y la referencia [BrEr91], con «Progress: not yet compiled») y en OEIS A115645, A051761 y A025494. El atlas techno-optimist/erdos-frontier-atlas marca «A115645(27)» como frontera abierta, con cota inferior $10^{18}$.

## 3. Resultados

### Resultado 1 (d): $A_{32}$ completo

Entre los $2^{32}-1=4\,294\,967\,295$ elementos de $A_{32}$ hay **exactamente 26 potentes**: los 26 de A115645. Ninguno usa un índice mayor que 15. Lo comprueban dos programas escritos por separado (sección 5).

### Corolario (a + d)

Los únicos potentes de $A$ menores que $33!=8\,683\,317\,618\,811\,886\,495\,518\,194\,401\,280\,000\,000$ son los 26 de A115645. Por tanto, si A115645 tiene un término 27, este es mayor que $33!\approx8{,}68\cdot10^{36}$. Antes se sabía que era mayor que $10^{18}$ (OEIS) y, por la búsqueda de cndoin, mayor que $27!$.

*Prueba.* Por el lema 1, $A\cap[1,33!)=A_{32}$. Aplico el resultado 1. $\square$

### La lista (ya pública: A115645, cndoin)

| valor | $S$ | factorización |
|---|---|---|
| 1 | {1} | 1 |
| 8 | {2,3} | $2^3$ |
| 9 | {1,2,3} | $3^2$ |
| 25 | {1,4} | $5^2$ |
| 27 | {1,2,4} | $3^3$ |
| 32 | {2,3,4} | $2^5$ |
| 121 | {1,5} | $11^2$ |
| 128 | {2,3,5} | $2^7$ |
| 144 | {4,5} | $2^4 3^2$ |
| 729 | {1,2,3,6} | $3^6$ |
| 841 | {1,5,6} | $29^2$ |
| 864 | {4,5,6} | $2^5 3^3$ |
| 5041 | {1,7} | $71^2$ |
| 5184 | {4,5,7} | $2^6 3^4$ |
| 40328 | {2,3,8} | $2^3 71^2$ |
| 41067 | {1,2,4,6,8} | $3^5 13^2$ |
| 45369 | {1,2,3,7,8} | $3^2 71^2$ |
| 45387 | {1,2,4,7,8} | $3^3 41^2$ |
| 46208 | {2,3,5,6,7,8} | $2^7 19^2$ |
| 46225 | {1,4,5,6,7,8} | $5^2 43^2$ |
| 363609 | {1,2,3,6,9} | $3^4 67^2$ |
| 403225 | {1,4,8,9} | $5^2 127^2$ |
| 3674889 | {1,2,3,6,7,8,10} | $3^6 71^2$ |
| 43954688 | {2,3,5,6,7,8,9,10,11} | $2^9 293^2$ |
| 6230694987 | {1,2,4,7,8,10,13} | $3^3 11^2 1381^2$ |
| 1401602635449 | {1,2,3,7,8,…,15} | $3^2 394631^2$ |

**Lo nuevo es** la búsqueda exhaustiva de los índices máximos $27\le N\le32$: ningún $S$ con $\max S$ entre 27 y 32 da un potente. Por tanto, los 26 potentes conocidos son todos los de $A$ por debajo de $33!\approx8{,}68\cdot10^{36}$; antes solo se sabía por debajo de $27!\approx1{,}09\cdot10^{28}$ (cndoin) y de $10^{18}$ (OEIS). La lista de 26, los dos lemas (el 2 es el criterio de cndoin) y los casos $N\le26$ ya eran públicos. Aquí los reproduzco solo como controles. No afirmo nada nuevo sobre potencias perfectas: cndoin y Dossymbek281078 ya llegan más lejos.

## 4. Pruebas (a)

**Lema 1.** Para $m\ge1$, $\sum_{i=1}^{m}i!<(m+1)!$. Por tanto, si $\max S=m$, entonces $m!\le\sum_{n\in S}n!<(m+1)!$; conjuntos distintos dan sumas distintas, y $A\cap[1,(N+1)!)=A_N$, con $|A_N|=2^N-1$.

*Prueba.* Para $m=1$: $1<2$. Si vale para $m$, entonces $\sum_{i\le m+1}i!<(m+1)!+(m+1)!=2(m+1)!\le(m+2)!$. Si $S\ne S'$, sea $m$ el mayor índice que está en uno solo, digamos en $S$. Quitando los índices comunes mayores que $m$, la diferencia es $\ge m!-\sum_{i<m}i!>0$, por la desigualdad aplicada a $m-1$ (para $m=1$, la diferencia es $1>0$). $\square$

**Lema 2 (criterio del resto; es el de cndoin).** Sean $1\le s<B^5$, con $B\ge2$ entero, y sea $R$ el mayor divisor de $s$ sin factores primos $\le B$. Entonces $s$ es potente si y solo si (i) ningún primo $p\le B$ cumple $v_p(s)=1$, y (ii) $R$ es 1, un cuadrado o un cubo.

*Prueba.* $s$ es potente si y solo si se cumple (i) y $R$ es potente. Todos los factores primos de $R$ son $>B$ y $R\le s<B^5$, así que $R$ tiene a lo sumo 4 factores primos contados con multiplicidad. Un potente así es $1$, $p^2$, $p^3$, $p^4$ o $p^2q^2$, y cada uno es un cuadrado o un cubo. Recíprocamente, todo cuadrado y todo cubo es potente. $\square$

Para $N=32$ tomo el menor $B$ con $B^5>\sum_{n\le32}n!$, que es $B=12\,212\,229$. Todas las sumas de $A_{32}$ son $<B^5$.

## 5. Método y comprobaciones

**Criba de encuentro a mitad de camino.** Parto los índices en dos mitades (de 16 cada una para $N=32$). Para cada primo $p\le B$ (hay 801 043) calculo los restos módulo $p^2$ de las $2^{16}$ sumas de cada mitad. Emparejo las sumas cuyos restos módulo $p$ suman $0$, sin recorrer los $2^{32}$ pares. Así, cada primo cuesta unos $2^{17}$ pasos más el número de aciertos, que es de unos $2^{32}/p$. Una suma con $p\mid s$ y $p^2\nmid s$ queda descartada; ese $p$ es su certificado. En cada suma que sobrevive calculo $s$ exacto en 128 bits, quito los primos $\le B$ (división por tentativa para los pequeños; para los grandes, los $p$ con $p^2\mid s$ registrados en la criba) y aplico el lema 2 al resto $R$.

- **A** (`powA.c`): mitad baja $\{1,\dots,\lfloor N/2\rfloor\}$. Calcula los restos por recursión sobre el bit más alto y empareja con una tabla hash encadenada. Usa división por tentativa para $p\le200$ y raíces por Newton.
- **B** (`powB.c`, escrito por separado): mitad baja $\{1,\dots,\lceil N/2\rceil\}$. Recorre los restos en código Gray y empareja con cubetas ordenadas (ordenación por conteo según $\lfloor rn_b/p\rfloor$). Usa división por tentativa para $p\le100$, con una prueba previa del resto en 64 bits, y raíces por búsqueda binaria. Rehace cada suma bit a bit.
- **C** (`brute.py`, Python con enteros exactos): (1) recorre todos los subconjuntos para $N\le12$ y factoriza por tentativa, aplicando la definición literal; (2) para $N\le20$ aplica el lema 2 a cada subconjunto, sin encuentro a mitad de camino.

**Comprobaciones.**

| $N$ | sumas que pasan la criba (A = B) | potentes (A = B) |
|---|---|---|
| 8 | 101 | 20 |
| 10 | 318 | 23 |
| 12 | 1 019 | 24 |
| 16 | 10 553 | 26 |
| 20 | 123 764 | 26 |
| 24 | 1 533 866 | 26 |
| 26 | 5 483 435 | 26 |
| 28 | 19 799 916 | 26 |
| 30 | 72 056 397 | 26 |
| 32 | 263 874 567 | 26 |

- A y B dan las mismas sumas supervivientes y los mismos 26 potentes, con los mismos conjuntos $S$, en todas las filas. También coinciden en $N=21,22,23,25$ y, en cada $N$, en el número de pares (suma, primo $p\le B$) con $p\mid s$ que encuentra la criba (por ejemplo 805 346 110 para $N=28$ y 13 672 610 429 para $N=32$). Para $N\le12$, la columna «sumas que pasan la criba» cuenta solo los primos $\le B$, y $B$ es pequeño ahí; los primos entre $B$ y 200 (o 100) se eliminan después. Por eso, en esas filas, los descartes de la segunda fase difieren entre A y B, aunque el resultado coincide. Para $N\ge16$, $B>200$ y ninguna superviviente tiene un primo $\le B$ con exponente 1 (0 casos en A y en B), como debe ser.
- **Controles.** Para $N=8,10,12$: 20, 23 y 24 potentes, igual que la clasificación en Lean de cndoin. C por definición literal da los mismos 24 valores para $N=12$. Para $N=20$, C (lema 2 suma a suma) da 123 764 supervivientes y los 26 potentes, como A y B. Desde $N=16$ los programas recuperan los 26 términos de A115645, uno a uno, y entre ellos $1\,401\,602\,635\,449$ con $S=\{1,2,3,7,8,\dots,15\}$.
- **Comprobación independiente** (Claude Opus 5.5).
  - Escribí un programa propio en C sin leer A, B ni C: `codigo/comprobacion_independiente.c`, con la salida en `datos/comprobacion_independiente.txt`. No usa el encuentro a mitad de camino.
  - Para cada primo $p\le B$ recorre los $2^N$ subconjuntos en código Gray y lleva $s\bmod p^2$. Después divide cada superviviente por todos los primos $p\le B$ con aritmética de 128 bits y aplica el lema 2.
  - Con los mismos $B$ obtiene exactamente los mismos supervivientes que A y B: 1\,019 ($N=12$), 10\,553 ($N=16$), 123\,764 ($N=20$), 433\,511 ($N=22$) y 1\,533\,866 ($N=24$). Las 26 líneas de potentes son idénticas a las de A.
  - Comprobé con enteros exactos que $12\,212\,229^5$ supera la mayor suma de $A_{32}$ y que $12\,212\,228^5$ no la supera, así que el lema 2 se aplica en $N=32$.
  - Releí a mano las pruebas de los lemas 1 y 2.
  - Mi programa no llega a $N\ge27$ en un tiempo razonable: su coste es $2^N\pi(B)$. El tramo nuevo descansa en A y B.

- **Tiempos** (un hilo, `nice -n 10`): $N=32$, A 1042 s con unos 610 MB; B 1193 s con unos 670 MB. $N=30$: A 207 s.

## 6. Qué queda abierto

- Las preguntas (i) y (ii) siguen abiertas; la (ii) equivale a que A115645 sea finita.
- Llegar más lejos es cuestión de cálculo: pasar de $N$ a $N+2$ multiplica el coste por unas 5 (de 207 s en $N=30$ a 1042 s en $N=32$), así que $N=34$ costaría hora y media de un hilo con este programa, y $N=36$ unas 7 horas.
- No cubro la otra convención, que cuenta $0!$ y $1!$ como sumandos distintos (la de Dossymbek281078). Con ella los valores son $A\cup(A+1)$, y la búsqueda pide otra ejecución con un sumando más.

## 7. Reproducir

```
cc -O3 -march=native -o powA powA.c -lm && ./powA 32 > A_N32.txt
cc -O3 -march=native -o powB powB.c && ./powB 32 > B_N32.txt
python3 brute.py def 12 ; python3 brute.py lemma 20
```

Cada programa imprime las líneas `POWERFUL valor set índices` y una línea final con $B$, el número de primos, las supervivientes y los potentes. Los ficheros de `datos/` son las salidas de A y de B para los $N$ de la tabla y para $N=21,22,23,25$, más las dos de C.
