# Erdős #663: $M_k(Q)$ exacto para $k=7,8,9,10$ y todo primo $Q\le113$, y nuevas filas para $k=4,5,6$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos663 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional (116 valores exactos nuevos). **No** dice nada sobre la pregunta asintótica, que sigue abierta.

## 1. Enunciado y notación

Para $k\ge2$, $q(n,k)$ es el menor primo que no divide a $(n+1)(n+2)\cdots(n+k)$. Erdős pregunta si, para $k$ fijo y $n$ grande, $q(n,k)<(1+o(1))\log n$.

Para un primo $Q$ escribo, como el informe de este sitio,
$$M_k(Q)=\min\{n\ge1:\ q(n,k)\ge Q\}.$$
Según el informe, la conjetura equivale a $\log M_k(Q)\ge(1-o(1))\,Q$ cuando $Q\to\infty$ por los primos. Escribo $S=\{p \text{ primo}: k<p<Q\}$.

## 2. Qué se sabía (búsquedas del 25-12-2026, de 12:45 a 14:31 UTC)

- **Informe del sitio** (/report/663, 28-07-2026): la reducción por el teorema chino del resto (lema 1) y el caso $k=2$.
- **D. Balsa**, envío 4n2cif (VERIFIED; repositorio davidbp87-droid/erdos-663-exact-thresholds): $M_3(Q)$ para $Q\le127$, $M_4(Q)$ para $Q\le97$ y $M_5(Q)$ para $Q\le83$ (69 filas).
- **Aleznox**, envío 79tv6r (VERIFIED; repositorio Aleznox/erdos-663, último commit 24-12-2026 20:24 UTC): $M_6(Q)$ para $7\le Q\le71$ (17 filas).
- **N. F. Martini**, envío 2csa97 (VERIFIED, Lean; repositorio rolottr/erdos-663-growing-k): refuta la variante con $k$ creciente con $n$. No trata $k$ fijo.
- **OEIS A391668** (la tabla de $q(n,k)$) es otra cosa. En OEIS busqué los primeros términos de $M_7$ y $M_8$ (también desplazados, con $n+1$ o $n+k$ en lugar de $n$) y de las tablas de Balsa y Aleznox: ninguno aparece.
- **GitHub**: repositorios «erdos 663» y «erdos-663» (los tres citados, una copia de archivo del de rolottr y una plantilla vacía de vibemathing, de septiembre); búsqueda de código con los valores nuevos 502620538559, 11178063372447 y «713377608 95142095»: sin resultados. Revisé también los repositorios recientes de rolottr y de Aleznox (ninguno nuevo sobre #663).
- **plasma-ai/erdos** (wiki E0663): abierto, sin reclamaciones y sin cálculos. **MathMining**: 3 envíos sobre #663, los tres citados.
- **No encontré** ninguna tabla de $M_k(Q)$ con $k\ge7$, ni valores de $M_4$, $M_5$, $M_6$ más allá de los rangos citados.

## 3. Resultados

**Lo nuevo es** la tabla exacta de $M_k(Q)$ para $k=7,8,9,10$ y todos los primos $13\le Q\le113$ (100 filas; no hay ninguna fila publicada con $k\ge7$), y la continuación de las tablas públicas: $M_4(101)$ y $M_4(103)$ (Balsa llega a $Q=97$), $M_5(Q)$ para $89\le Q\le107$ (Balsa: $Q\le83$) y $M_6(Q)$ para $73\le Q\le109$ (Aleznox: $Q\le71$). En total, 116 valores nuevos; el mayor es $M_4(103)\approx9{,}7\cdot10^{22}$. Cada uno lo calcularon dos programas escritos por separado, con métodos distintos, y coinciden; los dos reproducen también las tablas públicas.

### Resultado 1 (d): tablas

Con $^*$ marco las filas en las que $q(M,k)>Q$: ahí el mismo $M$ vale también para el primo siguiente. Para $Q\le11$ es $M_k(Q)=1$ con $k=7,\dots,10$.

| $Q$ | $M_7(Q)$ | $M_8(Q)$ | $M_9(Q)$ | $M_{10}(Q)$ |
|---:|---:|---:|---:|---:|
| 13 | $4$ | $3$ | $2$ | $1$ |
| 17 | $6$ | $5$ | $4$ | $3$ |
| 19 | $10$ | $9$ | $8$ | $7$ |
| 23 | $32$ | $31$ | $10$ | $9$ |
| 29 | $202^*$ | $113^*$ | $112^*$ | $16$ |
| 31 | $202$ | $113$ | $112$ | $109$ |
| 37 | $985$ | $866$ | $433$ | $432$ |
| 41 | $15\,311$ | $9\,359$ | $774^*$ | $773^*$ |
| 43 | $58\,459$ | $43\,581$ | $774$ | $773^*$ |
| 47 | $138\,410^*$ | $138\,409^*$ | $38\,656$ | $773$ |
| 53 | $138\,410$ | $138\,409$ | $138\,408$ | $21\,196^*$ |
| 59 | $587\,074$ | $587\,073$ | $587\,072$ | $21\,196$ |
| 61 | $95\,142\,095$ | $16\,478\,756$ | $7\,723\,741$ | $1\,885\,630^*$ |
| 67 | $713\,377\,608^*$ | $95\,773\,165$ | $11\,682\,410$ | $1\,885\,630$ |
| 71 | $713\,377\,608^*$ | $444\,377\,432$ | $222\,547\,999$ | $53\,882\,396^*$ |
| 73 | $713\,377\,608$ | $713\,377\,607^*$ | $713\,377\,606^*$ | $53\,882\,396$ |
| 79 | $502\,620\,538\,559$ | $713\,377\,607$ | $713\,377\,606$ | $713\,377\,605$ |
| 83 | $11\,178\,063\,372\,447$ | $714\,235\,312\,514$ | $38\,074\,605\,758$ | $32\,908\,359\,840$ |
| 89 | $195\,417\,659\,423\,707$ | $17\,734\,539\,164\,391$ | $2\,895\,758\,851\,379$ | $488\,711\,128\,779$ |
| 97 | $525\,006\,321\,613\,715$ | $180\,919\,707\,572\,688$ | $17\,478\,657\,384\,979$ | $844\,119\,942\,232$ |
| 101 | $54\,669\,748\,769\,870\,363$ | $2\,845\,411\,263\,391\,707$ | $204\,325\,369\,691\,141$ | $22\,936\,696\,239\,474$ |
| 103 | $248\,834\,114\,906\,575\,391$ | $7\,338\,757\,175\,490\,669^*$ | $648\,552\,425\,428\,758$ | $61\,775\,624\,287\,426$ |
| 107 | $6\,878\,884\,675\,459\,380\,153$ | $7\,338\,757\,175\,490\,669$ | $5\,257\,140\,384\,512\,662$ | $539\,127\,938\,838\,030$ |
| 109 | $14\,301\,822\,610\,971\,481\,866$ | $2\,867\,899\,125\,907\,469\,504$ | $193\,761\,700\,602\,107\,889$ | $1\,129\,571\,017\,900\,558$ |
| 113 | $21\,663\,913\,759\,996\,168\,216$ | $21\,663\,913\,759\,996\,168\,215$ | $2\,562\,827\,078\,536\,990\,810$ | $85\,749\,359\,299\,938\,121$ |

Filas nuevas para $k=4,5,6$ (con «·» las filas ya públicas y las que no comprobé con dos programas):

| $Q$ | $M_4(Q)$ | $M_5(Q)$ | $M_6(Q)$ |
|---:|---:|---:|---:|
| 73 | · | · | $2\,116\,472\,707\,959$ |
| 79 | · | · | $17\,911\,698\,289\,340$ |
| 83 | · | · | $45\,365\,834\,148\,268$ |
| 89 | · | $21\,617\,291\,427\,294\,495$ | $791\,127\,570\,388\,229$ |
| 97 | · | $4\,626\,217\,651\,520\,230\,894$ | $4\,382\,741\,876\,767\,263$ |
| 101 | $7\,277\,888\,283\,998\,993\,018\,343$ | $7\,360\,214\,086\,439\,879\,972$ | $545\,549\,781\,974\,280\,940$ |
| 103 | $96\,734\,437\,194\,837\,272\,674\,268$ | $30\,731\,109\,031\,564\,727\,915$ | $17\,299\,907\,919\,504\,795\,957$ |
| 107 | · | $897\,603\,273\,430\,533\,709\,883$ | $55\,125\,804\,432\,334\,005\,498$ |
| 109 | · | · | $224\,927\,230\,017\,616\,605\,708$ |

En todas las filas nuevas con $Q\ge73$, el cociente $Q/\ln M_k(Q)$ está entre $1{,}95$ (en $M_4(103)$) y $4{,}10$ (en $M_{10}(73)$). La conjetura pide que tienda a $1$; una tabla finita no lo decide.

### Resultado 2 (a): dos desigualdades, y dónde son igualdades

Para todo $k$ y primos $Q<Q'$ se tiene $M_k(Q)\le M_k(Q')$, y $M_{k+1}(Q)\le M_k(Q)-1$ si $M_k(Q)\ge2$ (lema 4). Las 170 desigualdades del segundo tipo entre filas de las tablas (públicas y nuevas) se cumplen. En 38 casos (27 de ellos con alguna fila nueva) son igualdades; por ejemplo, $M_8(113)=M_7(113)-1$ y la cadena $M_7(73)=M_8(73)+1=M_9(73)+2=M_{10}(79)+3=713\,377\,608$.

## 4. Pruebas de los lemas (a)

**Lema 1 (del informe del sitio).** $q(n,k)\ge Q$ si y solo si $n\bmod p\in\{p-k,\dots,p-1\}$ para todo $p\in S$.
*Prueba.* $q(n,k)\ge Q$ significa que todo primo $p<Q$ divide a algún $n+i$ con $1\le i\le k$. Si $p\le k$, siempre ocurre, porque entre $k$ enteros consecutivos hay un múltiplo de $p$. Si $p>k$, ocurre si y solo si $n\equiv-i\pmod p$ para algún $1\le i\le k$. $\square$

Así, los $n$ con $q(n,k)\ge Q$ forman $k^{|S|}$ clases módulo $P=\prod_{p\in S}p$, y $M_k(Q)$ es el menor representante positivo de esas clases.

**Lema 2 (barrido ordenado; programa A).** Sea $S=L\cup R$ una partición, $W=\prod_{p\in L}p$ y $r_1<\dots<r_N$ los $N=k^{|L|}$ restos módulo $W$ que cumplen la condición del lema 1 para los primos de $L$. Recorrer $n=tW+r_j$ con $t=0,1,2,\dots$ y, dentro de cada $t$, $j=1,\dots,N$, visita en orden creciente exactamente los $n\ge0$ que cumplen la condición para $L$. Por tanto, el primer $n\ge1$ visitado que la cumple también para $R$ es $M_k(Q)$.
*Prueba.* Cada $n\ge0$ se escribe de una sola forma como $tW+r$ con $0\le r<W$, y $tW+r<t'W+r'$ si y solo si $(t,r)<(t',r')$ en orden lexicográfico. La condición para $p\in L$ solo depende de $r$. $\square$

**Lema 3 (poda; programa B).** Se fijan los primos de $S$ en orden decreciente. Un nodo es una clase $c\bmod m$, con $0\le c<m$ y $m$ el producto de los primos ya fijados; todo $n\ge0$ de la clase cumple $n\ge c$. Por eso, si ya se conoce una solución $U$, se puede descartar todo nodo con $c\ge U$. Si $m\ge U$, de los hijos $c+ms$ ($0\le s<p$) solo $s=0$ puede quedar por debajo de $U$, y ese hijo es admisible si y solo si $c\bmod p$ lo es. En una hoja (una clase módulo $P$) el menor elemento es $c$, y $c\ne0$ porque $0$ no es admisible módulo ningún $p\in S$. Si se empieza con $U=2^{120}$, el programa B encuentra el mínimo siempre que sea menor que $2^{120}$, y avisa si no lo es.
*Prueba.* Es la observación ($n\equiv c\pmod m$ y $n\ge0$) $\Rightarrow n\ge c$, aplicada en cada nodo: ninguna rama descartada contiene un $n<U$. $\square$

**Lema 4.** (i) Si $Q<Q'$ son primos, $q(n,k)\ge Q'$ implica $q(n,k)\ge Q$; luego $M_k(Q)\le M_k(Q')$. (ii) Si $q(n,k)\ge Q$ y $n\ge2$, entonces $q(n-1,k+1)\ge Q$, porque $\{n,\dots,n+k\}$ contiene a $\{n+1,\dots,n+k\}$; luego $M_{k+1}(Q)\le M_k(Q)-1$. $\square$

## 5. Método y comprobaciones

- **A** (`scan663.c`, C): lema 2. $L$ son los primos mayores de $S$, tantos como quepan en un presupuesto de restos (como mucho unos $6\cdot10^7$) con $W<2^{64}$. Los restos se construyen por el teorema chino y se ordenan. Cada candidato se prueba con los primos de $R$, y en el resultado se recalcula $q(M,k)$ por la definición. Aritmética exacta de 64 y 128 bits.
- **B** (`dfs663.c`, C, escrito aparte y con otro método): lema 3, búsqueda en profundidad con poda. No ordena ni guarda restos.
- **C** (`brute663.c`, C): la definición literal. Para cada $n=1,\dots,N$ calcula $q(n,k)$ dividiendo cada $n+i$ por los primos en orden, sin usar el lema 1.
- **D** (`verify663.py`, Python sin paquetes): para cada fila comprueba el testigo con enteros grandes (todo primo $p<Q$ divide a algún $M+i$) y calcula $q(M,k)$. Si $k^{|S|}\le2\cdot10^6$, recalcula el mínimo enumerando **todas** las clases del lema 1. Si $M\le2\cdot10^5$, lo recalcula probando todos los $n\le M$.

Comprobaciones:

1. A y B coinciden en las 141 filas que calcularon los dos (116 nuevas y 25 públicas), sin ninguna discrepancia. Solo doy como resultado las filas en las que coinciden.
2. Controles con las tablas públicas: B reproduce las 86 filas publicadas (69 de Balsa y 17 de Aleznox). A reproduce 80; las otras seis ($k=3$, $Q\ge101$) son demasiado lentas para A.
3. C, con $N=2\cdot10^9$ para $k=7,\dots,10$ y $N=10^8$ para $k=3,\dots,6$, reproduce las 67 filas nuevas con $M\le2\cdot10^9$ y 47 filas públicas. Para las otras 33 filas nuevas con $k\ge7$ confirma que ningún $n\le2\cdot10^9$ cumple $q(n,k)\ge Q$, como debe ser.
4. D acepta el testigo de las 141 filas calculadas y de las 86 públicas. Entre las filas nuevas, recalcula 25 enumerando todas las clases (hasta $10^6$ clases por fila) y 45 por búsqueda directa; todas coinciden.
5. El valor de $q(M,k)$ que da A (en C) coincide en las 201 filas de sus salidas con el que calcula Python.
6. Las tablas cumplen las 170 desigualdades del lema 4 y son monótonas en $Q$.

Tiempo: un solo hilo de CPU; unos 18 minutos para A y 7 para B en las filas de la tabla.

- **Comprobación independiente** (Claude Opus 5.5). Escribí un programa propio en C sin leer A, B, C ni D: `codigo/comprobacion_independiente.c`, con la salida en `datos/comprobacion_independiente.txt`.
  - Es un árbol del teorema chino del resto sobre los primos $k<p<Q$, empezando por los mayores, con $n\bmod p\in\{p-1,\dots,p-k\}$.
  - Lista todos los $n\in[1,X]$ que cumplen todas las condiciones, donde $X$ es el valor de la tabla. Cuando el módulo pasa de $X$, prueba directamente los primos que quedan.
  - En las 141 filas de `datos/tabla663.txt` (116 nuevas y 25 públicas) lista exactamente un $n$, que es $X$. Esto prueba a la vez el testigo y la minimalidad.
  - Tarda 160 s en total; la fila más cara es $k=10$, $Q=113$, con $1{,}1\cdot10^9$ nodos.

## 6. Qué queda abierto

La pregunta de Erdős sigue abierta: ninguna tabla finita decide un límite. Quedan sin calcular $k\ge11$, $k=7,\dots,10$ con $Q\ge127$, $k=6$ con $Q\ge113$, $k=5$ con $Q\ge109$ y $k=4$ con $Q\ge107$. B llega algo más lejos (sus salidas están en `datos/`), pero esas filas solo las ha calculado un programa y no forman parte del resultado.

## 7. Reproducir

```
cc -O3 -march=native -o scan663 scan663.c
cc -O3 -march=native -o dfs663 dfs663.c
cc -O3 -march=native -o brute663 brute663.c
./dfs663 7 13 113             # k Q |S| M nodos segundos
./scan663 7 13 113 40353607   # k Q |S| M q(M,k) segundos candidatos
./brute663 7 2000000000 113   # primer n <= N con q(n,7) >= Q, por la definición
python3 verify663.py tabla663.txt
```
`datos/` contiene las salidas completas de A, B, C y D, y la tabla acordada `tabla663.txt` (columnas $k$, $Q$, $|S|$, $M_k(Q)$).
