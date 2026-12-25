# Erdős #386: ninguna solución nueva con $3\le k\le 32$ y $n\le 10^{10}$

**Tipo:** resultado parcial computacional (búsqueda exhaustiva finita). **No** decide si hay infinitas soluciones. Para $3\le k\le32$ amplía la cota $n\le5\cdot10^5$ del informe del sitio y la cota $n\le2^{25}$ de la búsqueda pública más amplia para todo $k$, hasta $n\le10^{10}$.

## 1. Enunciado y notación

Sea $p_1=2<p_2=3<\cdots$ la sucesión de primos. Una solución es un par $(n,k)$ con $2\le k\le n-2$ y
$$\binom nk=p_ap_{a+1}\cdots p_b\qquad(a\le b),$$
es decir, $\binom nk$ es libre de cuadrados y sus divisores primos son primos consecutivos. #386 pregunta si hay infinitas. Por la simetría $k\mapsto n-k$ basta $2k\le n$. Llamo **bloque** a un producto $P=p_a\cdots p_b$ de primos consecutivos.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Informe del sitio** (/report/386): búsqueda exacta para todo $k$ con $n\le5000$, para $k\le32$ con $n\le5\cdot10^5$, y para $k=2$ con $n\le5\cdot10^7$. Solo aparecen las 9 soluciones $(4,2),(6,2),(7,3),(10,4),(14,4),(15,2),(15,6),(21,2),(715,2)$.
- **Repositorio `backlands420/erdos-386-all-k-2p25`** (publicado el 24-12-2026 a las 17:41 UTC; a la hora de mi búsqueda no figuraba como envío en el sitio): todo $k$ con $n\le2^{25}=33\,554\,432$, de nuevo con solo esas 9. Es la búsqueda pública más amplia para $k$ general que encontré.
- **Caso $k=2$**, mucho más avanzado: OEIS A280992, P. Martins (Zenodo 23037725), S. Mysore (`sriharimysore/erdos-386-k2`), `rolottr/erdos-386-consecutive-primes` y el envío xjcnd8 (N. F. Martini, Lean). Todos tratan solo $k=2$.
- **Para $k\ge3$ fijo** no encontré búsquedas más allá de esas cotas. Martins da identidades para $k=3$ sin cálculo. Los seis registros de Zenodo del 1 al 3-12-2026 sobre #386 (24721156, 24721162, 24765788, 24765794, 24765798, 24765801) son asintóticos. Busqué también en GitHub (repositorios «erdos 386»), plasma-ai/erdos (dos reclamaciones, ambas de $k=2$), MathMining (solo xjcnd8) y OEIS.

## 3. Resultados

**Resultado 1 (d).** Para todo $3\le k\le32$ y todo $2k\le n\le10^{10}$, $\binom nk$ es producto de primos consecutivos **solo** en $(7,3)$, $(10,4)$, $(14,4)$ y $(15,6)$. Dos programas independientes (D3 y D4) recorren los mismos 13 362 973 733 bloques y dan exactamente esta lista. Incluyen también $k=2$ como control, y encuentran las 5 soluciones conocidas con $k=2$, $n\le10^{10}$.

En particular, la mayor solución con $3\le\min(k,n-k)\le32$ sigue siendo $\binom{15}{6}=5005=5\cdot7\cdot11\cdot13$ en todo $n\le10^{10}$.

**Comprobación cruzada (d).** Para $k=3$ ($n\le10^{10}$) y $k=4$ ($n\le10^9$), dos programas más, D1 y D2, con aritmética entera exacta y sin coma flotante, dan $n=7$ para $k=3$ y $n\in\{6,7,10,14\}$ para $k=4$ (incluye las simétricas $\binom64=\binom62$ y $\binom74=\binom73$).

**Control para $n$ pequeño (d, no nuevo).** Dos búsquedas de Kummer para todo $k$ (programas 1 y 2) dan las 9 soluciones y nada más para $n\le5\cdot10^6$, y el programa 1 también para $n\le10^7$. Esto ya lo cubre la búsqueda hasta $2^{25}$ de backlands420. Lo incluyo solo como control.

## 4. Lemas

**Lema 1 (bloques) (a).** Si $\binom nk=P$ es un bloque con $2k\le n\le Y$, entonces $p_b\le n$ (todo primo que divide $\binom nk$ divide $n(n-1)\cdots(n-k+1)$) y $P\le\binom Yk$. Como $n\mapsto\binom nk$ es estrictamente creciente para $n\ge k$, cada par (bloque, $k$) da a lo sumo un $n$. Basta, pues, recorrer los bloques con $p_b\le Y$ y $P\le\binom{Y}{32}$, y para cada uno y cada $k\le32$ decidir si $\binom nk=P$ tiene solución entera con $\max(p_b,2k)\le n\le Y$. $\square$

**Lema 2 (ventana fina) (a).** Sea $g=(k!\,P)^{1/k}$ y $m=n-\frac{k-1}2$. Si $\binom nk=P$, $k\le32$ y $m\ge100$, entonces $g\le m\le g+\frac{k^2-1}{12g}$. (D3 lo usa cuando $g\ge5000$, y entonces $m\ge g$ cumple la hipótesis.)
*Prueba.* Los factores $n-i$ son $m+d_i$ con $d_i=\frac{k-1}2-i$, simétricos respecto de $0$. Agrupando $\pm d$, $\prod_i(n-i)=m^k\prod(1-d^2/m^2)$. Esto es $\le m^k$, y por la desigualdad de Weierstrass $\ge m^k(1-s)$ con $s=\sum d^2/m^2=\frac{k^3-k}{24m^2}\le\frac12$. Como $\prod_i(n-i)=g^k$, queda $m(1-s)^{1/k}\le g\le m$. Con $(1-s)^{1/k}\ge1-2s/k$ resulta $m-g\le\frac{2sm}k=\frac{k^2-1}{12m}\le\frac{k^2-1}{12g}$. $\square$

**Lema 3 (ventana gruesa y residuo) (a).** Si $\binom nk=P$, entonces $(n-k+1)^k\le k!P\le n^k$, luego $g\le n\le g+k-1$. Además, el primo $p_b$ divide $n(n-1)\cdots(n-k+1)$, luego $n\bmod p_b\le k-1$. $\square$

**Error de coma flotante.** $\log P$ es una suma de a lo sumo 123 logaritmos de doble precisión (el bloque más largo recorrido tiene 123 primos), con $\log P\le\log\binom{10^{10}}{32}<700$. Cada logaritmo tiene error $<4\cdot10^{-15}$ y cada suma redondea a menos de $6\cdot10^{-14}$, así que el error absoluto acumulado es $<10^{-11}$ y el error relativo de $g$ también. En base 2 (D4), con $\log_2P<1024$, los errores son $<8\cdot10^{-15}$ y $<6\cdot10^{-14}$, y la conclusión es la misma. Ambos programas añaden a la ventana un margen de $10^{-10}g+10^{-6}$, más de diez veces esa cota.

## 5. Método y comprobaciones

- **D3** (`bloq3.c`): recorre los bloques por su primo **menor** (criba segmentada solo de impares) y los alarga hacia arriba. Para cada $k$ calcula la ventana del lema 2 (o la del lema 3 si $g<5000$). Para cada entero de la ventana compara $\binom nk$ con $P$ módulo $2^{61}-1$ y módulo $10^9+7$. Deja de probar valores de $k$ en cuanto la ventana cae por debajo de $\max(p_b,2k)$: si $k<k'$ y $\binom{n'}{k'}=P$ con $n'\ge2k'$, entonces $\binom{n'}{k}\le\binom{n'}{k'}=P$, luego $n'\le n$, donde $n$ es la solución real para $k$.
- **D4** (`bloq4.c`, escrito aparte): recorre los bloques por su primo **mayor** (criba de todos los enteros) y los alarga hacia abajo. Usa logaritmos en base 2, la ventana gruesa del lema 3 y el filtro $n\bmod p_b\le k-1$, sin el lema 2. Compara módulo $2^{64}-59$ y módulo $998\,244\,353$.
- Los pares que pasan ambos módulos se escriben como candidatos. `verifica_cand.py` los recalcula con enteros exactos (`math.comb` y el producto de los primos del bloque). Una congruencia distinta prueba $\binom nk\ne P$, así que el filtro modular no puede perder soluciones.
- **D1/D2** (`deepk.c`, `deepk2.c`, $k\in\{3,4\}$): bloques con producto exacto en 128 bits. D1 resuelve $6P=m^3-m$ ($m=n-1$) o $24P+1=u^2$, $(2n-3)^2=4u+5$; D2 usa búsqueda binaria entera de $n$.
- **Programas 1 y 2** (`scan2.c`, `scan3.c`): para todo $k$, generan solo los $k$ con a lo sumo un acarreo en base 2 (o en base 3), por Kummer ($v_p\binom nk$ = número de acarreos), y factorizan los supervivientes por completo.
- **Fuerza bruta** (`fuerza_bruta.py`): `math.comb` y división por todos los primos $\le n$, para todo $k$.

Comprobaciones:
1. D3 y D4, con $Y=10^{10}$ y $2\le k\le32$: el mismo número de bloques (13 362 973 733) y los mismos 9 candidatos; `verifica_cand.py` confirma que los 9 son soluciones exactas y no hay falsos candidatos. Tiempos: 775 s y 338 s. Una primera ejecución de D4 tenía el margen de $10^{-6}$ en base 2 (unos $6{,}9\cdot10^{-7}$ en logaritmo natural) y recorrió 6 bloques menos (13 362 973 727). Son bloques con producto entre $\binom{Y}{32}e^{6{,}9\cdot10^{-7}}$ y $\binom{Y}{32}e^{10^{-6}}$, que no hacen falta. Con el mismo margen que D3 (único cambio en el código), los recuentos coinciden.
2. Con $Y=10^5$, $10^7$ y $10^8$, D3 y D4 dan los mismos 9 pares e idéntico número de bloques (263 201, 18 995 112 y 166 344 616).
3. D1 y D2 recorren los mismos bloques (1 168 892 439 con $k=3$, $Y=10^{10}$; 177 111 664 con $k=4$, $Y=10^9$) y dan las mismas soluciones, que coinciden con las de D3/D4.
4. Fuerza bruta para $n\le800$ y todo $k$: exactamente los 9 pares y sus simétricos.
5. Un quinto programa, escrito aparte (`factor_check.c`, salida en `datos/factor_check_4e9.txt`), recorre todos los $n\le 4\cdot10^9$ y todos los $2\le k\le 32$ con $n\ge 2k$ de otra forma. Factoriza $n-k+1,\dots,n$ con una criba segmentada y toma el mayor primo $P$ de la ventana. Desde $P$ baja por los primos consecutivos mientras cada uno divida algún $n-i$, comparando con $\log\binom nk$ con margen $0{,}5$ (solo descarta). Los supervivientes, 164 en total, pasan una comprobación exacta: factorización completa de $\binom nk$ en enteros, libre de cuadrados y primos consecutivos (con un mapa de bits de primos hasta $4\cdot10^9$). Salen exactamente las 9 soluciones conocidas, nada más. Esto cubre de forma independiente el tramo nuevo $2^{25}<n\le 4\cdot10^9$; el tramo $4\cdot10^9<n\le10^{10}$ descansa en D3/D4 (y en D1/D2 para $k=3$).
6. Programas 1 y 2 hasta $n\le5\cdot10^6$: exactamente los 9 pares. Sus generadores coinciden con un recuento directo de acarreos (`gencheck.c`: para $n\le20\,000$, 6 859 943 valores de $k$ en base 2 y 15 110 728 en base 3).

## 6. Qué queda abierto

Todo el problema. Esto solo excluye soluciones nuevas con $3\le k\le32$ y $n\le10^{10}$. No dice nada de $k>32$ con $n>2^{25}$, ni de $n>10^{10}$, y para $k=2$ queda por debajo de lo conocido.

## 7. Reproducir

```
cc -O3 -o bloq3 codigo/bloq3.c && ./bloq3 10000000000 2 32 > d3.txt
cc -O3 -o bloq4 codigo/bloq4.c && ./bloq4 10000000000 2 32 > d4.txt
python3 -I codigo/verifica_cand.py d3.txt d4.txt
cc -O3 -o deepk codigo/deepk.c && ./deepk 3 10000000000 && ./deepk 4 1000000000
cc -O3 -o deepk2 codigo/deepk2.c && ./deepk2 3 10000000000 && ./deepk2 4 1000000000
python3 -I codigo/fuerza_bruta.py 800
```
Las salidas de las ejecuciones están en `datos/`.
