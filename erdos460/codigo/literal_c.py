# Programa C (literal, definiciones de Formal Conjectures Erdos460, con mcd y fracciones exactas).
# Uso: python3 literal_c.py NMAX  -> imprime, para cada n<=NMAX, roughSum exacto (como float) y comprueba
#      selected true 6 = {1,5}, selected false 6 = {1,2,3,5}. Salida: archivo lit_rough.txt "n valor"
import sys
from math import gcd
from fractions import Fraction
def is_prime(p):
    if p < 2: return False
    i = 2
    while i * i <= p:
        if p % i == 0: return False
        i += 1
    return True
def greedy_prefix(include_zero, n, t):
    s = [0] if include_zero else []
    for c in range(1, t + 1):
        if c == 1 or all(gcd(max(n - c, 0), max(n - b, 0)) == 1 for b in s):
            s.append(c)
    return s
def selected(include_zero, n):
    return sorted(a for a in greedy_prefix(include_zero, n, n - 1) if 0 < a < n)
def proper(n, a):
    return any(is_prime(p) and (n - a) % p == 0 for p in range(2, a + 1))
assert selected(True, 6) == [1, 5] and selected(False, 6) == [1, 2, 3, 5]
NMAX = int(sys.argv[1])
with open('lit_rough.txt', 'w') as f:
    for n in range(2, NMAX + 1):
        st = selected(True, n); sf = selected(False, n)
        rt = sum((Fraction(1, a) for a in st if not proper(n, a)), Fraction(0))
        rf = sum((Fraction(1, a) for a in sf if not proper(n, a)), Fraction(0))
        tt = sum((Fraction(1, a) for a in st), Fraction(0)); tf = sum((Fraction(1, a) for a in sf), Fraction(0))
        assert rt == rf      # roughSum_eq de Formal Conjectures
        f.write("%d %.15f %.15f %.15f\n" % (n, float(rt), float(tt), float(tf)))
print("ok, selected(6) coincide con los tests de Formal Conjectures; roughSum true = false para n <=", NMAX)
