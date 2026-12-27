# Erdős #1072: $f(p)$ exacto para todo primo $p\le3\cdot10^7$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos1072 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional. **No** decide ninguna de las dos preguntas. Amplía de $10^7$ a $3\cdot10^7$ el rango en que se conoce $f(p)$ para todo primo. Son 1 193 280 primos nuevos, y cada valor lo calculan dos programas distintos que coinciden.

## 1. Enunciado y notación

Para un primo $p$, $f(p)=\min\{n\ge1:\ p\mid n!+1\}$. Por el teorema de Wilson, $f(p)\le p-1$. Erdős pregunta (i) si $f(p)=p-1$ para infinitos primos y (ii) si $f(p)/p\to0$ en un conjunto de primos de densidad relativa 1. Formal Conjectures toma el mínimo sobre $n\ge0$; eso solo cambia $f(2)$ y no afecta a nada de lo que sigue. Escribo $m=(p-1)/2$.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **rolottr/erdos-1072-f-values-2e7** (GitHub, 25-12-2026, 09:22 UTC; lo vi después de escribir esto): $f(p)$ para todo primo $p\le2\cdot10^7$, con dos programas. Su fila de $2\cdot10^7$ coincide con la mía columna por columna (1 270 607 primos; 450 086 con $f(p)=p-1$; 149 878; 281 671; 693 010; 760 570), y también su menor $p-f(p)$ por encima de $10^7$ (199, en $p=15\,347\,741$). Así el tramo $(10^7,2\cdot10^7]$ ya es público, y lo nuevo de este envío empieza en $2\cdot10^7$.
- **Envío `zn4yx6` de este sitio** (backlands420, 24-12-2026, PARTIAL; revisado después de escribir esto): es la tabla hasta $10^7$ del repositorio de backlands420 citado abajo. Lo nuevo de este envío empieza por encima de $10^7$.
- **Informe del sitio** (/report/1072): $f(p)$ para todo $p\le5\cdot10^5$, con el SHA-256 de la tabla «p,f» y una tabla de recuentos; la reflexión de Wilson (lema 1) y la separación del extremo, $f(p)=p-1$ o $p-f(p)\ge L(p)+1\sim\log p/\log\log p$.
- **Bitmatico** (envío hs8nb3, VERIFIED; Zenodo 25578344): tabla hasta $10^6$ con su SHA-256, y una cota inferior para $\#\{p\le Y: f(p)<cp\}$ si $c>1/(1+9\log2)$.
- **Yi Yu** (Zenodo 25015701, 09-12-2026): $f(p)$ para todo $p\le10^7$ (664 579 primos, 235 289 con $f(p)=p-1$) y la **fórmula de media pasada** que uso aquí (corolario del lema 1).
- **backlands420** (repositorio GitHub `backlands420/erdos-1072-f-values-1e7`, subido el 24-12-2026 y sin envío en este sitio cuando lo consulté): tabla hasta $10^7$ y recuentos acumulados en $10^5,\dots,10^7$. Su segundo programa cubre todos los $p\le2\cdot10^6$ y una muestra del 3,3 % del resto. Por encima de $10^6$, su menor $p-f(p)$ (con $f(p)<p-1$) es 91.
- **Beeren, Harvey y Trudgian** (arXiv:1310.2691) estudian, para todo $p<10^8$, las soluciones de $n!\equiv+1\pmod p$, que es otro suceso: no dan $f(p)$. Su modelo aleatorio, trasladado al residuo $-1$, predice que la proporción de primos con $f(p)=p-1$ tiende a $\tfrac34e^{-3/4}=0{,}354275$. También dicen que no conocen ningún algoritmo asintóticamente más rápido que recorrer $n$ uno a uno.
- OEIS A073944 (b-file: los primeros 10 000 primos) y A154554 (1000 términos).
- **No encontré** $f(p)$ para ningún primo $p>10^7$. Busqué en los envíos de este sitio sobre #1072 (solo hs8nb3), en MathMining (solo esa fila), en la wiki de plasma-ai/erdos (#1072 abierto y sin reclamaciones), en los issues de teorth/erdosproblems (solo el #233, que añade enlaces a OEIS), en GitHub (repositorios «erdos 1072» y código con «A154554», «erdos1072» y «"1072" factorial "f(p)"»), en Zenodo, en OEIS y en arXiv.

**Lo nuevo es** el valor exacto de $f(p)$ para los $587\,252$ primos $2\cdot10^7<p\le3\cdot10^7$, calculado por dos programas que coinciden (resultado 1); las filas $2{,}5\cdot10^7$ y $3\cdot10^7$ de los recuentos (resultado 2); y los extremos del resultado 3 que caen en ese tramo. **Ya era público**: $f(p)$ para todo $p\le2\cdot10^7$ (rolottr, envío k4bm63 de Nicolas Fernando Martini; antes, hasta $10^7$, Yi Yu y backlands420), y antes hasta $10^6$ (Bitmatico) y $5\cdot10^5$ (informe), que aquí solo reproduzco como control; la reflexión de Wilson y la fórmula de media pasada (informe y Yi Yu); y el modelo aleatorio de Beeren, Harvey y Trudgian.

## 3. Resultados

### Resultado 1 (d): la tabla

`datos/f_1e7_3e7.txt.gz` tiene una línea «p f» por cada primo $10^7<p\le3\cdot10^7$. Descomprimido, su SHA-256 es `4ca3e2204628f9fae769378fa7ed5e761a60ab641cb0d57a6897cf7414e86fb6`. En el formato del sitio y de Bitmatico (una línea «p,f» por primo, con $p=2$, $f(2)=1$), las tablas de todos los primos $p\le X$ tienen estos SHA-256:
- $X=10^7$: `fe339e3a9967804df3fd592d6213738e83551488f1a67065cf4de5e53daa39ef`
- $X=2\cdot10^7$: `e2c97af89d09438a0fdaa1959b75eea713dba3c5b6844df1cbad4b61f9d36036`
- $X=3\cdot10^7$: `03d6dac914269c93557455301ca87ce06580e1ef6c68f9cb1201cfe60d76007d`

### Resultado 2 (d): recuentos acumulados

Las desigualdades se evalúan con enteros ($8f\le p$, etc.). Con * marco las filas nuevas; las demás reproducen valores publicados.

| $X$ | $\pi(X)$ | $f=p-1$ | $f\le p/8$ | $f\le p/4$ | $f\le p/2$ | $f\le3p/4$ |
|---|---|---|---|---|---|---|
| $10^5$ | 9 592 | 3 433 (35,790 %) | 1 106 | 2 071 | 5 224 | 5 727 |
| $5\cdot10^5$ | 41 538 | 14 774 (35,567 %) | 4 893 | 9 202 | 22 639 | 24 842 |
| $10^6$ | 78 498 | 27 771 (35,378 %) | 9 200 | 17 283 | 42 787 | 46 975 |
| $10^7$ | 664 579 | 235 289 (35,404 %) | 78 209 | 146 864 | 362 275 | 397 878 |
| $1{,}5\cdot10^7$ * | 970 704 | 343 746 (35,412 %) | 114 480 | 214 981 | 529 471 | 581 080 |
| $2\cdot10^7$ * | 1 270 607 | 450 086 (35,423 %) | 149 878 | 281 671 | 693 010 | 760 570 |
| $2{,}5\cdot10^7$ * | 1 565 927 | 554 621 (35,418 %) | 184 579 | 347 162 | 854 031 | 937 314 |
| $3\cdot10^7$ * | 1 857 859 | 658 103 (35,423 %) | 218 735 | 411 809 | 1 013 289 | 1 111 959 |

Las filas $10^5$ y $5\cdot10^5$ son las del informe del sitio. Las filas hasta $10^7$ coinciden columna por columna con las de backlands420 (que incluyen también $2\cdot10^6$ y $5\cdot10^6$, y que también reproduzco). El total en $10^7$ coincide con el de Yi Yu.

Por clases módulo 4, hasta $3\cdot10^7$: $f(p)=p-1$ para 438 532 de los 928 779 primos $p\equiv1$ (0,4722) y para 219 570 de los 929 079 primos $p\equiv3$ (0,2363). Además, 240 231 primos cumplen $f(p)<p/(1+9\log2)$, el umbral del envío hs8nb3.

### Resultado 3 (d): extremos del tramo nuevo

Entre los primos $10^7<p\le3\cdot10^7$:
- $f(p)=p-1$ para 422 814 de los 1 193 280 primos (35,433 %). Los mayores son 29 999 777, 29 999 839, 29 999 881, 29 999 887 y 29 999 989.
- Con $f(p)<p-1$, el menor valor de $p-f(p)$ es $199$, en $p=15\,347\,741$. Le siguen 291 ($p=23\,604\,827$) y 343 ($p=13\,916\,473$). La cota del informe da aquí $p-f(p)\ge L(p)+1=12$. Como comprobación, $p\mid198!-1$, que es lo que exige la ec. (5) del informe con $a=199$.
- El menor $f(p)$ es $f(20\,639\,383)=20$; en efecto $20!+1=20\,639\,383\cdot117\,876\,683\,047$.

### Observación (c): comparación con el modelo aleatorio

El modelo trata $n!$, para $n\le m$, como residuos uniformes independientes. Para $n>m$, por la reflexión, $n!\equiv-1$ solo si $k=p-1-n$ es par y $k!\equiv1$, lo que da una tasa de $1/(2p)$ por paso. Para $p\equiv3\pmod4$ se tiene $m!\equiv\pm1$ (Mordell), cada signo con probabilidad $1/2$. Así, $P(f(p)>xp)$ vale $e^{-x}$ si $x<\tfrac12$ y $e^{-(x+1/2)/2}$ si $\tfrac12\le x<1$ cuando $p\equiv1\pmod4$; cuando $p\equiv3\pmod4$ es igual, pero multiplicado por $\tfrac12$ si $x\ge\tfrac12$. Comparación en los 1 193 280 primos nuevos, con $z=(\text{obs}-E)/\sqrt{\sum q(1-q)}$:

| suceso | observado | modelo | $z$ |
|---|---|---|---|
| $f\le p/8$ | 140 526 (0,11776) | 140 214 (0,11750) | +0,89 |
| $f\le p/4$ | 264 945 (0,22203) | 263 953 (0,22120) | +2,19 |
| $f<p/(1+9\log2)$ | 154 511 (0,12948) | 153 975 (0,12904) | +1,46 |
| $f\le p/2$ | 651 014 (0,54557) | 650 472 (0,54511) | +1,05 |
| $f\le3p/4$ | 714 081 (0,59842) | 714 253 (0,59856) | −0,33 |
| $f=p-1$ | 422 814 (0,35433) | 422 740 (0,35427) | +0,15 |

El acuerdo es bueno. La mayor desviación ($z=+2{,}19$) aparece entre seis comparaciones correlacionadas y no la considero significativa. Si el modelo fuera correcto, la respuesta a (i) sería sí y la respuesta a (ii) sería no. Nada de esto está probado.

## 4. El lema que usa el programa A (a)

**Lema 1 (reflexión de Wilson; informe del sitio).** Si $p$ es un primo impar y $0\le k\le p-1$, entonces $k!\,(p-1-k)!\equiv(-1)^{k+1}\pmod p$.
*Prueba.* $(p-1)!=(p-1-k)!\prod_{j=1}^{k}(p-j)\equiv(p-1-k)!\,(-1)^kk!$, y $(p-1)!\equiv-1$. $\square$

**Corolario (media pasada; Yi Yu).** Sea $p\ge5$. Si algún $k\in[1,m]$ cumple $k!\equiv-1$, entonces $f(p)$ es el menor de ellos. Si no, $f(p)=p-1-K$, donde $K$ es el mayor $k$ **par** de $[0,m-1]$ con $k!\equiv1$ (como $0!=1$, existe y $K\ge0$).
*Prueba.* Para $m<n\le p-1$ sea $k=p-1-n\in[0,m-1]$. Por el lema, $n!\equiv-1$ si y solo si $k!\equiv(-1)^k$. Si $k$ es impar, eso dice $k!\equiv-1$ con $1\le k<m$, lo que lleva al primer caso. Si no hay ninguna solución en $[1,m]$, las soluciones en $(m,p-1]$ son exactamente los $n=p-1-k$ con $k$ par, $k\le m-1$ y $k!\equiv1$, y la menor corresponde al mayor $k$. $\square$

El programa A recorre $k=1,\dots,m$ y apunta los $k$ pares con $k!\equiv1$. Que incluya $k=m$ no causa ningún error: si $m$ es par, el lema con $k=m$ da $(m!)^2\equiv-1$, así que $m!\not\equiv1$.

## 5. Método y comprobaciones

- **A** (C, `progA.c`): aplica el corolario con multiplicación de Montgomery de 32 bits ($R=2^{32}$; $k!$ y $k$ en forma de Montgomery). Usa NEON con 32 primos a la vez, en bloques de 512 pasos. Cada bloque acumula una marca si aparece $-1$ en un paso impar o $\pm1$ en uno par; un bloque marcado, o que llega a $m$, se repite paso a paso en escalar desde el estado guardado. Los primos salen de una criba de Eratóstenes. A calculó todos los $p\le3\cdot10^7$ en unas 1,3 horas de CPU.
- **B** (C, `progB.c`, escrito por separado): la **definición literal**, sin el lema. Recorre $n=1,2,\dots$ y para en el primer $n$ con $n!\equiv p-1$. Usa aritmética IEEE de doble precisión con FMA, exacta porque los productos son $<2^{52}$ para $p<2^{26}$. Los primos salen de un Miller–Rabin determinista (bases 2, 7 y 61), sin criba. B calculó todos los primos de $(10^7,3\cdot10^7]$ en unas 2,6 horas de CPU.
- **C** (Python): la definición con factoriales **exactos**, en enteros grandes y sin aritmética modular, para $p<3000$. Un cuarto script (`spot1072.py`) hace en Python el recorrido modular directo de 8 primos del tramo nuevo, entre ellos los tres extremos del resultado 3 y el último primo, 29 999 999.

Comprobaciones:
1. A y B dan exactamente el mismo $f(p)$ para los 1 193 280 primos de $(10^7,3\cdot10^7]$, y la misma lista de primos (criba frente a Miller–Rabin).
2. La tabla de A tiene exactamente los SHA-256 publicados: el del informe del sitio para $p\le5\cdot10^5$ (`56ea5fb0…`), el de Bitmatico para $p\le10^6$ (`6d16e444…`) y el que da backlands420 para $p\le10^5$ (`546f4a39…`).
3. Los recuentos de A en $10^5,\dots,10^7$ coinciden con los publicados (resultado 2).
4. A coincide con los 10 000 términos del b-file de A073944 y con los 1000 de A154554.
5. A, B y C coinciden en los 430 primos $p<3000$. `spot1072.py` coincide con A en sus 8 primos.
6. $\pi(3\cdot10^7)=1\,857\,859$ y $\pi(10^7)=664\,579$ son los valores conocidos.

## 6. Qué queda abierto

Las dos preguntas. Ningún cálculo finito las decide. Estos datos amplían el rango en que se puede contrastar el modelo, que sigue sin demostrar.

## 7. Reproducir

```
cc -O3 -march=native -o progA progA.c -lm
cc -O3 -march=native -fno-math-errno -o progB progB.c -lm
./progA 0 30000000 > A.txt                 # o por tramos: ./progA lo hi
./progB 10000000 30000000 > B.txt          # por tramos de 10^6 en la práctica
awk '$1>10000000' A.txt | cmp - B.txt      # sin salida: idénticos
awk '{print $1","$2}' A.txt | shasum -a 256          # 03d6dac9...
python3 analyze1072.py A.txt; python3 model1072.py 10000000 30000000 A.txt
python3 literal1072.py 3000 A.txt B_small.txt        # B_small: ./progB 0 100000
```

Los programas están en `codigo/` (`progA.c`, `progB.c`, `literal1072.py`, `analyze1072.py`, `model1072.py`, `spot1072.py`), y las salidas, en `datos/`. Abajo copio B y C.

### progB.c
```c
/* Program B (Erdos #1072), written independently of program A.
   f(p) = min{n >= 1 : n! = -1 mod p} by a plain FORWARD scan n = 1, 2, ... (no Wilson reflection),
   stopping at the first n with n! = p-1 (mod p).  Arithmetic: IEEE double with fused multiply-add
   (exact for p < 2^26: products < 2^52).  Primes: deterministic Miller-Rabin (bases 2,7,61; exact
   for n < 4,759,123,141), no sieve.  Output: "p f" per prime p in (lo, hi].  Usage: progB lo hi */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#define NL 16
#define BLK 1024

static uint64_t mulmod64(uint64_t a, uint64_t b, uint64_t m) { return (uint64_t)((__uint128_t)a * b % m); }
static uint64_t powmod64(uint64_t a, uint64_t e, uint64_t m) {
  uint64_t r = 1 % m; a %= m;
  while (e) { if (e & 1) r = mulmod64(r, a, m); a = mulmod64(a, a, m); e >>= 1; }
  return r;
}
static int is_prime_mr(uint64_t n) {
  if (n < 2) return 0;
  static const uint64_t sp[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
  for (int i = 0; i < 12; i++) { if (n == sp[i]) return 1; if (n % sp[i] == 0) return 0; }
  uint64_t d = n - 1; int s = 0; while (!(d & 1)) { d >>= 1; s++; }
  static const uint64_t bases[] = {2, 7, 61};
  for (int i = 0; i < 3; i++) {
    uint64_t a = bases[i] % n; if (a == 0) continue;
    uint64_t x = powmod64(a, d, n);
    if (x == 1 || x == n - 1) continue;
    int comp = 1;
    for (int r = 1; r < s; r++) { x = mulmod64(x, x, n); if (x == n - 1) { comp = 0; break; } }
    if (comp) return 0;
  }
  return 1;
}

int main(int argc, char **argv) {
  if (argc < 3) { fprintf(stderr, "usage: progB lo hi\n"); return 1; }
  uint64_t lo = strtoull(argv[1], 0, 10), hi = strtoull(argv[2], 0, 10);
  if (hi >= (1ull << 26)) { fprintf(stderr, "hi too large for exact double arithmetic\n"); return 1; }
  size_t cap = 1024, np = 0; uint64_t *P = malloc(cap * sizeof(uint64_t));
  for (uint64_t n = lo + 1; n <= hi; n++) if (is_prime_mr(n)) { if (np == cap) { cap *= 2; P = realloc(P, cap * sizeof(uint64_t)); } P[np++] = n; }
  uint64_t *F = calloc(np + 1, sizeof(uint64_t));
  double x[NL], n[NL], p[NL], ip[NL], pm1[NL], fh[NL]; long idx[NL];
  size_t next = 0, done = 0;
  for (int i = 0; i < NL; i++) { idx[i] = -1; x[i] = 1; n[i] = 0; p[i] = 3; ip[i] = 1.0 / 3; pm1[i] = 2; fh[i] = 1; }
  while (done < np) {
    for (int i = 0; i < NL; i++) if (idx[i] < 0 && next < np) {
      uint64_t q = P[next];
      if (q == 2) { F[next] = 1; next++; done++; i--; continue; } /* 1!+1 = 2 */
      idx[i] = (long)next++; p[i] = (double)q; ip[i] = 1.0 / (double)q; pm1[i] = (double)(q - 1);
      x[i] = 1.0; n[i] = 0.0; fh[i] = 0.0;
    }
    for (int s = 0; s < BLK; s++) {
      for (int i = 0; i < NL; i++) {
        double nn = n[i] + 1.0;
        double prod = x[i] * nn;                      /* exact: < 2^52 */
        double q = __builtin_rint(prod * ip[i]);      /* nearest integer to prod/p (up to 1 ulp) */
        double r = __builtin_fma(-q, p[i], prod);    /* exact integer, |r| < p */
        r = (r < 0.0) ? r + p[i] : r;
        x[i] = r; n[i] = nn;
        fh[i] = (fh[i] == 0.0 && r == pm1[i]) ? nn : fh[i];
      }
    }
    for (int i = 0; i < NL; i++) if (idx[i] >= 0 && fh[i] != 0.0) { F[idx[i]] = (uint64_t)fh[i]; idx[i] = -1; done++; fh[i] = 1; }
  }
  for (size_t i = 0; i < np; i++) printf("%llu %llu\n", (unsigned long long)P[i], (unsigned long long)F[i]);
  return 0;
}
```

### literal1072.py
```python
# Literal check of f(p) = min{n >= 1 : p | n! + 1} with exact (non-modular) factorials, p < LIMIT.
import sys
LIMIT = int(sys.argv[1]); tab = {}
for fn in sys.argv[2:]:
    for line in open(fn):
        p, f = map(int, line.split()); tab.setdefault(fn, {})[p] = f
primes = [p for p in range(2, LIMIT) if all(p % d for d in range(2, int(p**0.5) + 1))]
fact = [1]
for n in range(1, LIMIT): fact.append(fact[-1] * n)   # exact n!
bad = 0
for p in primes:
    f = next(n for n in range(1, p) if (fact[n] + 1) % p == 0)
    for fn, t in tab.items():
        if t.get(p) != f: bad += 1; print('MISMATCH', fn, p, t.get(p), f)
for fn, t in tab.items():
    extra = [p for p in t if p < LIMIT and p not in set(primes)]
    if extra: bad += len(extra); print('NOT PRIME OR EXTRA', fn, extra[:5])
print('primes checked:', len(primes), 'max p:', primes[-1], 'mismatches:', bad)
```
