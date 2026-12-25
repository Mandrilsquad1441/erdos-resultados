#!/usr/bin/env python3
# Sucesor por "salto de rana" (independiente de cyl.py).
# Uso: python3 -I succ_leap.py PRIMOS T [HI]  -> menor n >= T con digitos en base p <= (p-1)/2 para todo p de PRIMOS
# (si se da HI y el sucesor supera HI, imprime 'ninguno <= HI'). T, HI: enteros o 10^k.
import sys
def val(s): return 10**int(s[3:]) if s.startswith('10^') else int(s)
def digits(x, b, ch, B):
    d = []
    while x:
        x, r = divmod(x, B)
        for _ in range(ch):
            d.append(r % b); r //= b
    while d and d[-1] == 0: d.pop()
    return d
def nxt_simple(x, b):
    m = (b-1)//2
    ch = 1
    while b**(ch+1) < 2**62: ch += 1
    d = digits(x, b, ch, b**ch); n = len(d)
    i = n-1
    while i >= 0 and d[i] <= m: i -= 1
    if i < 0: return x
    j = i+1
    while j < n and d[j] >= m: j += 1
    q = b**j
    return (x//q + 1)*q
_pw = {}
def pw(b, k):
    v = _pw.get((b, k))
    if v is None: v = _pw[(b, k)] = b**k
    return v
def topbad(x, b, n, m):
    # posicion del digito mas significativo > m entre los n digitos bajos de x (x < b^n), o -1
    if x == 0: return -1
    if n <= 32:
        r = -1
        for i in range(n):
            if x % b > m: r = i
            x //= b
        return r
    h = n // 2
    hi, lo = divmod(x, pw(b, h))
    r = topbad(hi, b, n-h, m)
    if r >= 0: return r + h
    return topbad(lo, b, h, m)
def nxt(x, b):
    m = (b-1)//2
    n = 1
    while pw(b, n) <= x: n *= 2
    i = topbad(x, b, n, m)
    if i < 0: return x
    j = i+1; y = x // pw(b, j)
    while y % b >= m: y //= b; j += 1
    q = pw(b, j)
    return (x//q + 1)*q
def succ(primes, T, HI=None):
    x = T; jumps = 0; stable = 0; i = 0
    while stable < len(primes):
        y = nxt(x, primes[i]); jumps += 1
        if y != x:
            x = y; stable = 1
            if HI is not None and x > HI: return None, jumps
        else: stable += 1
        i = (i+1) % len(primes)
    return x, jumps
def prv(x, b):
    # mayor y <= x con todos los digitos en base b <= (b-1)/2
    m = (b-1)//2
    n = 1
    while pw(b, n) <= x: n *= 2
    i = topbad(x, b, n, m)
    if i < 0: return x
    q = pw(b, i+1)
    return (x//q)*q + (q-1)//2
def pred(primes, T):
    x = T; stable = 0; i = 0
    while stable < len(primes):
        y = prv(x, primes[i])
        if y != x: x = y; stable = 1
        else: stable += 1
        i = (i+1) % len(primes)
    return x
if __name__ == '__main__':
    primes = [int(t) for t in sys.argv[1].split(',')]
    T = val(sys.argv[2]); HI = val(sys.argv[3]) if len(sys.argv) > 3 else None
    x, jumps = succ(primes, T, HI)
    print(x if x is not None else 'ninguno <= HI')
    sys.stderr.write('saltos=%d\n' % jumps)
