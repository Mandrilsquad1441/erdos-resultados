# Erdős #236: $f(n)$ para todo $n\le10^{12}$: máximo 25, y los menores $n$ con $f(n)=23,24,25$

**Tipo:** resultado parcial computacional (datos finitos exactos). **No** dice nada sobre si $f(n)=o(\log n)$. Amplía de $10^{11}$ a $10^{12}$ la búsqueda exhaustiva publicada y da tres términos de A109926 que no están en OEIS.

## 1. Enunciado y notación

$f(n)=\#\{k\ge0:\ n-2^k \text{ es primo}\}$. Erdős pregunta si $f(n)=o(\log n)$. Escribo $K(n)=\max\{k: 2^k<n\}$ y $a(m)=\min\{n: f(n)=m\}$ (es OEIS A109926; la sucesión no es monótona).

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Erdős (1950)**, según el informe del sitio: $f(n)>c\log\log n$ para infinitos $n$, y $\limsup_x x^{-1}\sum_{n\le x}f(n)^r<\infty$ para cada $r$ fijo. La conjetura $f(n)=o(\log n)$ sigue abierta.
- **Informe del sitio** (/report/236, 26-07-2026): $\max_{n\le10^9}f(n)=19$, con 4 maximizadores.
- **OEIS A109926** (revisión de 2025): $a(0),\dots,a(20)$, con $a(20)=2\,282\,745\,465$, y el comentario de D. Johnson (2009) de que $a(m)>10^{10}$ para $m\ge21$. A109925 solo tabula $n\le10^4$.
- **Envío n6wee9** (David Balsa, 24-12-2026): censo hasta $10^{10}$, máximo 20 con 19 maximizadores.
- **Envío jmg4aa** (backlands420, 23-12-2026; repositorio `backlands420/erdos-236-first-occurrences`): búsqueda exhaustiva hasta $10^{11}$: máximo 22 con 9 maximizadores, $a(21)=20\,120\,840\,025$, $a(22)=14\,333\,278\,245$, y los recuentos de $f=18,\dots,22$.
- **Envío qus7j9** (Nicolas Fernando Martini; repositorio `rolottr/erdos-236-prime-plus-power-of-two`): $f(397\,765\,703\,540\,370\,165)=26$ con certificado de Pratt comprobado en Lean (un valor aislado, sin minimalidad) y cotas periódicas en Lean, entre ellas `f_le_of_not_three_dvd`: $f(n)\le\lfloor L/2\rfloor+2$ si $3\nmid n$, con $L=\lfloor\log_2 n\rfloor$.
- **lefttosolve2/open-math-agents**, fichero `reductions/oeis-a109926.R1.lean` (crédito @para1lel): para cada $3\le m\le30$ da un $n$ con exactamente $m$ representaciones, con certificados. Son cotas superiores de $a(m)$, no mínimos. Para $m=23,24,25$ da $15\,782\,884\,450\,905$, $16\,215\,587\,051\,235$ y $275\,860\,947\,191\,115$ (he recalculado esos tres valores de $f$). El mismo fichero prueba en Lean el lema `dyadic_pair`: si $6\le n\le4^t$ y $3\nmid n$, entonces $f(n)\le t$.
- **No encontré** ningún cálculo exhaustivo por encima de $10^{11}$, ni los valores nuevos de abajo. Busqué en los envíos de este sitio sobre #236, en MathMining, en la wiki de plasma-ai/erdos (#236 abierto y sin reclamaciones), en los issues de teorth/erdosproblems, en GitHub (repositorios «erdos 236», «A109926»; código con A109926 y con cada uno de los valores nuevos) y en OEIS (los valores nuevos no aparecen).

## 3. Resultados

### Lema 1 (a, conocido): fuera de los múltiplos de 3, $f$ es pequeño

Sea $n>3$ impar con $3\nmid n$. Entonces $f(n)\le\lfloor K(n)/2\rfloor+1$. La cota es óptima: hay igualdad, por ejemplo, en $n=19$ y $n=35$.

**Corolario (a).** Si $n<2^{40}$ (en particular si $n\le10^{12}$) y $f(n)\ge21$, entonces $3\mid n$. Si $n<2^{37}$ y $f(n)\ge20$, entonces $3\mid n$.

**No es nuevo.** Como $\lfloor K/2\rfloor+1$ es el menor $t$ con $n\le4^t$, es exactamente el lema `dyadic_pair` de lefttosolve2. Es un poco más fina que la cota del §2.3 del informe del sitio con $q=3$ y una unidad mejor que la de rolottr. Lo uso solo para reducir el programa A a los múltiplos de 3; el programa B no lo usa. Doy la prueba en el §4 por completitud.

### Resultado 1 (d): búsqueda exhaustiva hasta $10^{12}$

Para todo entero $1\le n\le10^{12}$:

- $\max f(n)=25$, y se alcanza **solo** en $n=479\,434\,718\,685$.
- Hay exactamente **1372** enteros $n\le10^{12}$ con $f(n)\ge21$, y **223** con $f(n)\ge22$ (lista completa, con los exponentes, en `datos/`):

| $m$ | número de $n\le10^{11}$ con $f(n)=m$ | número de $n\le10^{12}$ con $f(n)=m$ | menor $n$, $a(m)$ |
|---|---|---|---|
| 20 | 334 | (no contado) | 2 282 745 465 |
| 21 | 53 | 1149 | 20 120 840 025 |
| 22 | 9 | 195 | 14 333 278 245 |
| 23 | 0 | 23 | **175 903 906 365** * |
| 24 | 0 | 4 | **344 040 621 375** * |
| 25 | 0 | 1 | **479 434 718 685** * |
| $\ge26$ | 0 | 0 | — |

Con * marco lo que no encontré publicado. La columna $\le10^{11}$ coincide exactamente con jmg4aa. Como la búsqueda cubre todo $n\le10^{12}$, los mínimos de la última columna son exactos:

$$a(23)=175\,903\,906\,365,\qquad a(24)=344\,040\,621\,375,\qquad a(25)=479\,434\,718\,685,$$

y $a(m)>10^{12}$ para todo $m\ge26$. El récord pasa de 22 (hasta $10^{11}$) a 25 (hasta $10^{12}$).

Los 25 exponentes de $n=479\,434\,718\,685$ son $k=2,3,4,6,7,8,9,10,11,13,16,17,18,19,21,22,23,24,28,29,32,33,36,37,38$ (de los 39 posibles $k\le38$).

### Observación (d)

Los 1372 valores con $f(n)\ge21$ son múltiplos de 3, como exige el lema 1. Los 223 con $f(n)\ge22$ son todos múltiplos de 15 (56 de ellos también de 7), pero entre los de $f=21$ hay 5 que no son múltiplos de 5; el menor es $193\,699\,028\,523$. Es solo una regularidad observada, que coincide con el comentario de T. D. Noe (2005) en A109926 de que $3$ y $5$ parecen dividir $a(m)$ para $m>4$; no la demuestro.

## 4. Pruebas (a)

**Lema 0 (conocido).** Si $n$ es par, $f(n)\le2$: para $k\ge1$, $n-2^k$ es par y solo puede ser primo si vale 2, lo que ocurre para un $k$ como mucho; y $k=0$ aporta a lo sumo uno. Si $n>3$ es impar, $k=0$ no aporta: $n-1$ es par y mayor que 2.

**Prueba del lema 1.** Sea $n>3$ impar, $3\nmid n$, $K=K(n)$. Como $2^k\equiv1\pmod 3$ si $k$ es par y $2^k\equiv2$ si $k$ es impar, existe una paridad $e\in\{0,1\}$ tal que $3\mid n-2^k$ para todo $k\equiv e\pmod2$ (es $e=0$ si $n\equiv1$, y $e=1$ si $n\equiv2\pmod3$). Para esos $k\in[1,K]$, $n-2^k$ es primo solo si $n-2^k=3$, lo que pasa para un $k$ como mucho. Como $k=0$ no aporta (lema 0), $f(n)\le N+1$, donde $N$ es el número de $k\in[1,K]$ con $k\not\equiv e$.

- Si $n\equiv2\pmod3$: $N=\#\{k\in[1,K]\text{ par}\}=\lfloor K/2\rfloor$, y queda $f(n)\le\lfloor K/2\rfloor+1$.
- Si $n\equiv1\pmod3$: $N=\lceil K/2\rceil$. Si $K$ es par, $N=K/2$ y vale la cota. Si $K$ es impar, el término extra exigiría $n=3+2^k$ con $k$ par y $k\le K$, luego $k\le K-1$ y $n\le 2^{K-1}+3<2^K$, contra $2^K<n$. (La desigualdad $2^{K-1}+3<2^K$ vale porque $K\ge3$: $K=1$ solo ocurre para $n\le4$.) Así que no hay término extra y $f(n)\le\lceil K/2\rceil=\lfloor K/2\rfloor+1$. $\square$

**Corolario.** Si $n<2^{40}$ entonces $K\le39$ y $f(n)\le20$ cuando $3\nmid n$. Si $n<2^{37}$, $K\le36$ y $f(n)\le19$. $\square$

**Reducción exacta usada por el programa A.** Para $n=6t+3>3$ y $k\ge1$: si $k$ es impar, $2^k=6j+2$ y $n-2^k=6(t-j)+1$; si $k$ es par, $2^k=6j+4$ y $n-2^k=6(t-j-1)+5$. Así $f(6t+3)$ es una suma de bits de dos mapas, $P_1[s]=[6s+1\text{ primo}]$ y $P_5[s]=[6s+5\text{ primo}]$, desplazados. El programa B usa en cambio $n=2i+1$ y $n-2^k=2(i-2^{k-1})+1$, para todos los $n$ impares.

## 5. Método y comprobaciones

- **A** (C, 1 hilo, unos 680 s de CPU; dos anillos de $2^{31}$ bits, unos 512 MB): solo $n=6t+3$ (corolario). Criba segmentada de Eratóstenes de los números $6s+1$ y $6s+5$, escrita en un anillo de $2^{31}$ bits por clase, que guarda todos los desplazamientos con $k\le33$. Suma los 33 mapas desplazados en contadores de 6 bits en paralelo de bits (sumador en cascada). Para los $k=34,\dots,39$ termina cada candidato con $c(n)\ge T-F$ ($F$ = número de esos $k$ con $2^k<n$) con Miller–Rabin determinista (bases primas hasta 37). Recalcula desde cero, con Miller–Rabin y todos los $k$, cada $n$ que informa.
- **B** (C, 1 hilo, escrito por separado, unos 1020 s de CPU, unos 540 MB): **todos** los $n$ impares, sin usar el lema 1. Criba de bytes con patrón precribado para 3, 5, 7, 11, 13, empaquetada en bits con un truco de multiplicación, en un anillo de $2^{32}$ bits ($k\le32$). Suma los 32 mapas con una red de sumadores con acarreo guardado (Harley–Seal) y compara con el umbral sumando una constante. Para $k=33,\dots,39$ usa otro Miller–Rabin (aritmética de Montgomery, las 7 bases de Sinclair). También recalcula cada $n$ informado.
- **C** (Python): `brute236.py` (división por tentativa literal para todo $n\le2\cdot10^5$, y criba de numpy para el histograma completo de $f(6t+3)$, $n\le10^8$); `brute_list.py` (todos los $n$ impares $\le10^7$ con $f\ge9$); `window_check.py` (criba de numpy de cada intervalo $[lo-2^k,hi-2^k]$); `verify_list.py` (Miller–Rabin propio y división por tentativa).

(El informe del sitio estimaba de 6 a 15 horas-núcleo para llegar a $10^{12}$ con una versión segmentada de su método; con mapas de bits desplazados en un anillo bastan entre 11 y 17 minutos por programa.)

Comprobaciones:
1. A y B dan **la misma lista**, con los mismos $f$, de los 1706 enteros con $f(n)\ge20$ y $n\le10^{11}$ o con $f(n)\ge21$ y $10^{11}<n\le10^{12}$. La primera pasada de A (umbral 22 por encima de $10^{11}$) dio también los mismos 610 valores.
2. B, que recorre todos los impares, no encuentra ningún $n\le10^{12}$ con $3\nmid n$ y $f(n)\ge21$, ni ninguno $\le10^{11}$ con $3\nmid n$ y $f(n)\ge20$, como predice el lema 1.
3. Los dos obtienen $\pi(10^{12})=37\,607\,912\,018$, el valor conocido (y $\pi(10^8)$, $\pi(10^{10})$).
4. **Datos publicados.** Hasta $10^{11}$, los recuentos 334, 53, 9 para $f=20,21,22$ coinciden con jmg4aa, y la lista de los 62 valores con $f\ge21$ coincide valor a valor con `values_f_ge_21_upto_1e11.txt` de backlands420. Hasta $10^{10}$, los 111 valores con $f\ge19$ coinciden con el registro `census_1e10.txt` de davidbp87 (n6wee9). Hasta $10^9$ salen los 4 maximizadores del informe. Los dos programas reproducen $a(14),\dots,a(20)$ de A109926.
5. El histograma completo de $f(6t+3)$ para $n\le10^8$ de A coincide con el de numpy (C). Para todos los impares $n\le10^7$ con $f(n)\ge9$ (42 483 valores), A (los múltiplos de 3) y B coinciden con C. La división por tentativa hasta $2\cdot10^5$ no encuentra ninguna violación de los lemas 0 y 1.
6. **Ventanas a escala grande.** En tres ventanas de $2\cdot10^6$ enteros (alrededor de $2^{37}$, de $2^{39}$ y al final, $[10^{12}-2\cdot10^6,10^{12}]$), B lista todos los impares con $f\ge8$ y A los múltiplos de 3; C recalcula esas ventanas con su propia criba. B y C coinciden en los 90 937 impares con $f\ge8$, y A y C en los 82 788 múltiplos de 3. Además `sample_windows.py` comparó 9000 impares al azar de las ventanas con un cálculo directo por Miller–Rabin: 0 diferencias.
7. Cada valor informado se recalculó dentro de A y de B, con todos los $k$ (0 discrepancias). Además `verify_list.py` recalculó con su propio Miller–Rabin los 1706 valores informados por B, y por división por tentativa literal (todos los primos $\le10^6$) los 28 con $f\ge23$: 0 discrepancias.

## 6. Qué queda abierto

La pregunta de Erdős ($f(n)=o(\log n)$) no se toca: el resultado es finito. Quedan $a(m)$ para $m\ge26$: ahora se sabe que $10^{12}<a(26)\le 69\,904\,743\,992\,655$ (la cota superior es de lefttosolve2; recalculé que ese $n$ tiene $f=26$), y en general cualquier dato por encima de $10^{12}$. Tampoco está demostrado que $15\mid a(m)$ para $m$ grande.

## 7. Reproducir

```
cc -O3 -march=native -o a236 a236.c -lm
cc -O3 -march=native -o b236 b236.c -lm
W="137438000001:137440000000,549755000001:549757000000,999998000001:1000000000000"
./a236 1000000000000 100000000000 20 21 0 "$W" 8 > A_1e12.txt
./b236 1000000000000 100000000000 20 21 "$W" 8 > B_1e12.txt
python3 window_check.py "$W" 8 > C_ventanas_1e12.txt
python3 sample_windows.py C_ventanas_1e12.txt
python3 compare.py A_1e12.txt B_1e12.txt C_ventanas_1e12.txt A_1e12.txt
python3 verify_list.py B_1e12.txt 23
python3 make_list.py B_1e12.txt 21 > lista_f_ge21_hasta_1e12.txt
python3 brute236.py 200000 100000000
python3 brute_list.py 10000000 9
```

Argumentos de A y B: $X$, $X_1$, $T_1$, $T_2$ (informan todo $n\le X$ con $f\ge T_1$ si $n\le X_1$, y con $f\ge T_2$ si $n>X_1$); A lleva además un tope de histograma (0 = sin histograma); después, las ventanas y su umbral. En un núcleo de un Apple M6 compartido, A tardó unos 11 minutos y B unos 17. `a236_v1.c` es la primera versión de A, sin ventanas, que dio `A_1e12_primera_pasada.txt` (umbral 22 por encima de $10^{11}$). El código y todas las salidas están en `codigo/` y `datos/`.
