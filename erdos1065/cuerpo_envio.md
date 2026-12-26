# Erdős #1065: recuentos exactos de $\mathcal A_1$ y $\mathcal A_2$ en seis ventanas $(10^k,\,10^k+10^9]$, $k=13,\dots,18$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos1065 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional. **No** decide si alguno de los dos conjuntos es infinito. Son los primeros recuentos exactos por encima de $10^{12}$, que es hasta donde llega el censo completo publicado. Cada recuento lo dan dos programas independientes, que coinciden.

## 1. Enunciado y notación

$\mathcal A_1=\{p \text{ primo}: p=2^kq+1,\ q \text{ primo},\ k\ge0\}$ y $\mathcal A_2=\{p \text{ primo}: p=2^k3^lq+1,\ q \text{ primo},\ k,l\ge0\}$; son las definiciones del informe del sitio. Erdős pregunta si son infinitos. Para una ventana $W=(N,N+H]$ escribo $\pi_W$, $A_1(W)$ y $A_2(W)$ para el número de primos, de elementos de $\mathcal A_1$ y de elementos de $\mathcal A_2$ en $W$. Para un primo impar $p$ escribo $p-1=2^um=2^u3^vr$, con $m$ impar y $\gcd(r,6)=1$.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Envío `mcm5fd` de este sitio** (thealex9817, PARTIAL el 26-12-2026; lo vi a las 23:37 CET): recuentos completos de $\mathcal A_1$ y $\mathcal A_2$ en $x=1,\dots,5\cdot10^{11}$, dentro del censo completo hasta $10^{12}$ ya citado. Mis ventanas están por encima de $10^{13}$; no se solapan.
- **Informe del sitio** (/report/1065): las caracterizaciones de abajo (lemas 1 y 2), la cota $\ll x/\log^2x$ (módulo la criba superior de Selberg), el censo exacto hasta $10^8$ y la predicción de Bateman–Horn (BH).
- **backlands420** (envío m7kqt7, 23-12-2026; repositorio `backlands420/erdos-1065-counts-1e12`): censo exacto con dos métodos de $A_1(x)$ y $A_2(x)$ para $x=10^9,\dots,10^{12}$; por ejemplo $A_1(10^{12})=1\,977\,140\,703$ y $A_2(10^{12})=4\,097\,719\,992$. Incluye la comparación con BH hasta $10^{12}$.
- **David Balsa** (envío 2bsg8l, 24-12-2026, VERIFIED; repositorio `davidbp87-droid/erdos-1065-census-1e11`): el mismo censo hasta $10^{11}$.
- OEIS A074781 ($\mathcal A_1$; b-file de 2000 términos) y A339465 (la parte nueva de $\mathcal A_2$; b-file de 10 000 términos).
- **No encontré** recuentos exactos de $\mathcal A_1$ o $\mathcal A_2$ en ningún intervalo por encima de $10^{12}$. Busqué en los envíos de este sitio sobre #1065 (solo m7kqt7 y 2bsg8l), en MathMining (solo esas dos filas), en la wiki de plasma-ai/erdos (#1065 abierto y sin reclamaciones), en los issues de teorth/erdosproblems (solo el #132, que enlaza las dos sucesiones de OEIS), en GitHub (repositorios «erdos 1065» y los dos repositorios de arriba, cuyos ficheros llegan a $10^{12}$), en Zenodo y en OEIS.

**Lo nuevo es** el recuento exacto de primos, de elementos de $\mathcal A_1$ y de elementos de $\mathcal A_2$ en las seis ventanas $(10^k,\,10^k+10^9]$, $k=13,\dots,18$ (resultado 1), por encima de $10^{12}$, donde termina el censo completo publicado; y la comparación de esos recuentos con Bateman–Horn en ese rango (observación (c)). **Ya era público**: el censo completo hasta $10^{12}$ (backlands420, m7kqt7) y hasta $10^{11}$ (Balsa, 2bsg8l), con su comparación con BH; las caracterizaciones de los lemas 1 y 2 y la predicción BH, que son del informe del sitio.

## 3. Resultados

### Resultado 1 (d): recuentos exactos en seis ventanas de longitud $10^9$

| ventana $W$ | $\pi_W$ | $A_1(W)$ | $A_2(W)$ | $A_1/\pi_W$ | $A_2/\pi_W$ |
|---|---|---|---|---|---|
| $(10^{13},10^{13}+10^9]$ | 33 405 006 | 1 547 411 | 3 192 422 | 0,04632 | 0,09557 |
| $(10^{14},10^{14}+10^9]$ | 31 019 409 | 1 328 642 | 2 735 534 | 0,04283 | 0,08819 |
| $(10^{15},10^{15}+10^9]$ | 28 946 421 | 1 155 248 | 2 369 053 | 0,03991 | 0,08184 |
| $(10^{16},10^{16}+10^9]$ | 27 153 205 | 1 011 576 | 2 072 915 | 0,03725 | 0,07634 |
| $(10^{17},10^{17}+10^9]$ | 25 549 226 | 893 926 | 1 830 421 | 0,03499 | 0,07164 |
| $(10^{18},10^{18}+10^9]$ | 24 127 085 | 795 616 | 1 626 190 | 0,03298 | 0,06740 |

Las seis subventanas $(10^k,10^k+10^7]$ dan, en el mismo orden ($\pi$, $A_1$, $A_2$): (334 312; 15 406; 31 898), (310 582; 13 239; 27 421), (289 394; 11 664; 23 766), (271 897; 10 121; 20 764), (255 085; 8 851; 18 291) y (241 295; 7 877; 16 196). En estas subventanas los tres programas coinciden (comprobación 2).

En particular (d), hay elementos de $\mathcal A_1$ (y por tanto de $\mathcal A_2$) en cada una de esas ventanas. Esto no dice nada sobre la infinitud.

### Observación (c): comparación con Bateman–Horn

BH aplicado a los pares $(q,\,aq+1)$ predice, para cada $a=2^u$ o $a=2^u3^v$, unos $C(a)\int_{N/a}^{(N+H)/a}\frac{dt}{\log t\,\log(at+1)}$ primos $p=aq+1$ en $W$. Aquí $C(a)=2C_2$ si $3\nmid a$ y $C(a)=4C_2$ si $3\mid a$, con $C_2=0{,}6601618\ldots$. Sumando sobre $a$ (programa `bh1065.py`, integración de Simpson) salen estos valores; entre paréntesis va $z=(\text{obs}-E)/\sqrt E$:

| ventana | $E[A_1]$ | $z$ | $E[A_2]$ | $z$ |
|---|---|---|---|---|
| $10^{13}$ | 1 547 072 | +0,27 | 3 191 476 | +0,53 |
| $10^{14}$ | 1 329 094 | −0,39 | 2 735 011 | +0,32 |
| $10^{15}$ | 1 154 156 | +1,02 | 2 370 014 | −0,62 |
| $10^{16}$ | 1 011 627 | −0,05 | 2 073 563 | −0,45 |
| $10^{17}$ | 893 967 | −0,04 | 1 829 494 | +0,69 |
| $10^{18}$ | 795 708 | −0,10 | 1 626 145 | +0,04 |

Hasta $10^{18}$ los recuentos exactos concuerdan con BH dentro de la fluctuación esperable: $|z|\le1{,}02$ en las doce comparaciones. Es un dato, no una prueba: BH es una conjetura.

## 4. Las caracterizaciones que usa W1 (a)

(Son las ecuaciones (1)–(2) del informe del sitio; las repito porque el programa W1 depende de ellas.) Sea $p$ un primo impar.

**Lema 1.** $p\in\mathcal A_1$ si y solo si $m=1$ o $m$ es primo.
*Prueba.* Si $p-1=2^kq$ con $q$ primo impar, la unicidad de la factorización da $m=q$; si $q=2$, entonces $p-1=2^{k+1}$ y $m=1$. Recíprocamente, si $m$ es primo se toman $q=m$ y $k=u$; si $m=1$, entonces $p-1=2^u$ con $u\ge1$ y se toman $q=2$ y $k=u-1$. $\square$

**Lema 2.** $p\in\mathcal A_2$ si y solo si $r=1$ o $r$ es primo.
*Prueba.* Igual: si $q\ge5$, entonces $r=q$; si $q\in\{2,3\}$, entonces $r=1$. Recíprocamente, si $r$ es primo se toma $q=r$; si $r=1$, entonces $p-1=2^u3^v$ con $u\ge1$ y se toma $q=2$. $\square$

El primo $2$ no está en ninguno de los dos conjuntos, porque $2^kq\ge2$. Por la misma unicidad, cada $p\in\mathcal A_2$ tiene exactamente una representación $p=aq+1$ con $a=2^u3^v$ y $q\ge5$ primo, salvo que $p-1$ sea de la forma $2^u3^v$. Por eso W2 puede contar sumando sobre los pares $(a,q)$ sin repetir ningún primo.

## 5. Método y comprobaciones

- **W1** (C, lado de $p$): criba segmentada de Eratóstenes en $W$ con todos los primos $\le\sqrt{N+H}$. Para cada primo $p$ aplica los lemas 1 y 2. Prueba la primalidad de $m$ y de $r$ con Miller–Rabin determinista de 64 bits (bases 2, 325, 9375, 28178, 450775, 9780504, 1795265022), con aritmética de 128 bits.
- **W2** (C, lado de $q$, escrito por separado y sin usar los lemas): para cada $a=2^u3^v<N+H$ ($u\ge1$, $v\ge0$) recorre los $q$ con $aq+1\in W$. Criba antes $q$ y $aq+1$ con los primos $<2^{17}$ y prueba los supervivientes con Miller–Rabin en aritmética de Montgomery de 64 bits, con los 12 primeros primos como bases (determinista por debajo de $3{,}3\cdot10^{24}$). Para $\mathcal A_1$ usa $a=2^u$ y $q$ impar, y suma los primos $2^u+1$ de $W$; para $\mathcal A_2$ usa $q\ge5$ y suma los primos $2^u3^v+1$ de $W$.
- **C** (Python, definición literal): primos por Miller–Rabin (12 bases). Para cada primo prueba **todas** las descomposiciones $p-1=2^k3^lq$ y busca un $q$ primo. Solo en las subventanas $(N,N+10^7]$.

Comprobaciones:
1. W1 y W2 dan los mismos $A_1(W)$ y $A_2(W)$ en las seis ventanas.
2. W1, W2 y C dan los mismos números en las seis subventanas $(N,N+10^7]$ ($\pi$, $A_1$ y $A_2$; W2 no calcula $\pi$).
3. W1 reproduce el censo del informe del sitio en $x=10,10^2,\dots,10^8$ (por ejemplo $A_1(10^8)=481\,051$ y $A_2(10^8)=1\,021\,854$) y el de backlands420 en $10^9$ ($\pi=50\,847\,534$, $A_1=3\,699\,082$, $A_2=7\,787\,021$). W1 y W2 coinciden también en $(2\cdot10^6,10^7]$, en $(10^7,10^8]$ y en $(10^{15},10^{15}+10^8]$.
4. Los $\pi_W$ son coherentes con $H/\log N$ (por ejemplo $10^9/\log10^{18}\approx2{,}41\cdot10^7$). Esto es solo un control de orden de magnitud.

## 6. Qué queda abierto

Las dos preguntas de infinitud. Para demostrarlas haría falta una cota inferior para primos simultáneos $q$ y $aq+1$, y eso choca con la barrera de paridad de la criba. Ningún recuento finito toca ese obstáculo. Estos datos solo amplían de $10^{12}$ a $10^{18}$ la zona en que se ha contrastado BH.

## 7. Reproducir

```
cc -O3 -march=native -o w1 w1.c -lm && cc -O3 -march=native -o w2 w2.c
for k in 13 14 15 16 17 18; do N=$((10**k)); ./w1 $N 1000000000; ./w2 $N 1000000000; \
  python3 check1065.py $N 10000000; python3 bh1065.py $N 1000000000; done
./w1 0 1000000000      # censo hasta 10^9: 0 1000000000 50847534 3699082 7787021
```

Cada ventana de $10^9$ tardó del orden de un minuto con cada programa, en un núcleo de un Mac con procesador Apple. W1 necesita unos 0,7 GB en $10^{18}$. Los cuatro programas están en `codigo/` (W2 no cabe aquí). Las salidas completas están en `datos/ventanas.txt`.

### w1.c
```c
/* W1 (Erdos #1065), p-side.  For every prime p in (N, N+H] (segmented sieve of Eratosthenes with all
   primes <= sqrt(N+H)), write p-1 = 2^u * m (m odd) and p-1 = 2^u 3^v r (gcd(r,6)=1).
   A1: p = 2^k q + 1 (q prime, k >= 0)       <=>  p odd and (m == 1 or m prime)
   A2: p = 2^k 3^l q + 1 (q prime, k,l >= 0)  <=>  p odd and (r == 1 or r prime)
   Primality of m, r: deterministic Miller-Rabin for 64-bit (bases 2,325,9375,28178,450775,9780504,1795265022).
   Output: N H pi A1 A2   (counts of primes, A1, A2 in (N, N+H]).  Usage: w1 N H */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef unsigned __int128 u128;
static uint64_t mulm(uint64_t a, uint64_t b, uint64_t m) { return (uint64_t)((u128)a * b % m); }
static uint64_t powm(uint64_t a, uint64_t e, uint64_t m) { uint64_t r = 1; a %= m; while (e) { if (e & 1) r = mulm(r, a, m); a = mulm(a, a, m); e >>= 1; } return r; }
static const uint32_t SMALLP[] = {3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97};
static int isprime64(uint64_t n) {
  if (n < 2) return 0;
  if (n % 2 == 0) return n == 2;
  for (int i = 0; i < 24; i++) { if (n == SMALLP[i]) return 1; if (n % SMALLP[i] == 0) return 0; }
  if (n < 10000) return 1; /* no prime factor <= 97 and n < 101^2 */
  static const uint64_t B[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
  uint64_t d = n - 1; int s = 0; while (!(d & 1)) { d >>= 1; s++; }
  for (int i = 0; i < 7; i++) {
    uint64_t a = B[i] % n; if (a == 0) continue;
    uint64_t x = powm(a, d, n);
    if (x == 1 || x == n - 1) continue;
    int c = 1; for (int j = 1; j < s; j++) { x = mulm(x, x, n); if (x == n - 1) { c = 0; break; } }
    if (c) return 0;
  }
  return 1;
}
int main(int argc, char **argv) {
  uint64_t N = strtoull(argv[1], 0, 10), H = strtoull(argv[2], 0, 10), T = N + H;
  uint64_t R = (uint64_t)sqrtl((long double)T); while ((R + 1) * (R + 1) <= T) R++; while (R * R > T) R--;
  /* base primes <= R by simple sieve (odd only) */
  uint8_t *bs = calloc(R / 2 + 2, 1); /* bs[i] -> 2i+1 */
  for (uint64_t i = 3; i * i <= R; i += 2) if (!bs[i / 2]) for (uint64_t j = i * i; j <= R; j += 2 * i) bs[j / 2] = 1;
  size_t nb = 0; uint32_t *bp = malloc(sizeof(uint32_t) * (size_t)(1.3 * R / (R > 100 ? log((double)R) - 1.1 : 1.0) + 100));
  for (uint64_t i = 3; i <= R; i += 2) if (!bs[i / 2]) bp[nb++] = (uint32_t)i;
  free(bs);
  /* segments over odd numbers in (N, T] */
  const uint64_t SEG = 1ull << 24; /* odd numbers per segment */
  uint8_t *seg = malloc(SEG);
  uint64_t first = (N + 1) | 1; /* first odd > N */
  if (first < 3) first = 3;
  uint64_t cntp = 0, a1 = 0, a2 = 0;
  if (N < 2 && T >= 2) cntp++; /* p = 2 is prime, in neither set */
  for (uint64_t lo = first; lo <= T; lo += 2 * SEG) {
    uint64_t hi = lo + 2 * (SEG - 1); if (hi > T) hi = T | 1; if (hi > T) hi -= 2;
    uint64_t len = (hi - lo) / 2 + 1;
    memset(seg, 0, len);
    for (size_t i = 0; i < nb; i++) {
      uint64_t q = bp[i]; if (q * q > hi) break;
      uint64_t s = q * q; if (s < lo) { s = ((lo + q - 1) / q) * q; if (!(s & 1)) s += q; }
      for (uint64_t j = (s - lo) / 2; j < len; j += q) seg[j] = 1;
    }
    for (uint64_t j = 0; j < len; j++) if (!seg[j]) {
      uint64_t p = lo + 2 * j; if (p < 3) continue;
      cntp++;
      uint64_t n = p - 1; int u = __builtin_ctzll(n); uint64_t m = n >> u;
      if (m == 1 || isprime64(m)) a1++;
      uint64_t r = m; while (r % 3 == 0) r /= 3;
      if (r == 1 || isprime64(r)) a2++;
    }
  }
  printf("%llu %llu %llu %llu %llu\n", (unsigned long long)N, (unsigned long long)H, (unsigned long long)cntp, (unsigned long long)a1, (unsigned long long)a2);
  return 0;
}
```

### check1065.py
```python
# Third, pure-Python check of the #1065 window counts: primes p in (N, N+H] by Miller-Rabin
# (first 12 prime bases, deterministic below 3.3e24), then the classification from the definition:
# A1 iff p-1 = 2^k*q with q prime (k >= 0); A2 iff p-1 = 2^k*3^l*q with q prime (k,l >= 0).
import sys
def isprime(n):
    if n < 2: return False
    P = [2,3,5,7,11,13,17,19,23,29,31,37]
    for q in P:
        if n % q == 0: return n == q
    d, s = n - 1, 0
    while d % 2 == 0: d //= 2; s += 1
    for a in P:
        x = pow(a, d, n)
        if x in (1, n - 1): continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1: break
        else: return False
    return True
def in_A1(p):  # exists k >= 0, q prime with p = 2^k q + 1
    n = p - 1; k = 0
    while n % 2 == 0:
        if isprime(n): return True   # q = n (n = 2 allowed)
        n //= 2; k += 1
    return isprime(n)
def in_A2(p):
    n = p - 1
    t = n
    # try all 2^k 3^l dividing p-1
    k2 = 1
    while n % k2 == 0:
        k3 = 1
        while n % (k2 * k3) == 0:
            if isprime(n // (k2 * k3)): return True
            k3 *= 3
        k2 *= 2
    return False
N, H = int(sys.argv[1]), int(sys.argv[2])
c = a1 = a2 = 0
for p in range(N + 1, N + H + 1):
    if isprime(p):
        c += 1; a1 += in_A1(p); a2 += in_A2(p)
print(N, H, c, a1, a2)
```
