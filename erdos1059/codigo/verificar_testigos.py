"""Verificador independiente de los testigos de Erdos #1059 (no importa nada del
buscador).  Para cada linea del fichero JSONL comprueba:
  1. p = c*(m-j)! + 1 cumple 2*m! < p <= 3*m!  y  (m+1)! >= p, de modo que los
     k con k! < p son exactamente k = 1..m (k = 0 repite 0! = 1! = 1);
  2. p es primo: p - 1 = prod q^e con cada q primo (division por tentativa) y,
     para cada q, a^(p-1) = 1 y a^((p-1)/q) != 1 (mod p)  [criterio de Lucas en
     la forma de Brillhart-Lehmer-Selfridge 1975, Teorema 1, con F = p - 1];
  3. para cada k = 1..m, d = p - k! es compuesto: o bien un divisor q con
     1 < q < d, o bien una base b con b^(d-1) != 1 (mod d) y d no divide a b
     (si d fuese primo, el pequeno teorema de Fermat daria 1).
Ademas, como control independiente del certificado, (a) cuando p < 3.3e24
repite todo con Miller-Rabin determinista (bases = 13 primeros primos,
Sorenson-Webster 2015) y (b) siempre pasa Miller-Rabin con bases 3 y 5 a cada
d con certificado de Fermat (debe salir compuesto).
Uso: python3 -I verificar_testigos.py testigos.jsonl
"""
import sys, json
from math import factorial

def es_primo_td(n):
    if n < 2: return False
    i = 2
    while i * i <= n:
        if n % i == 0: return False
        i += 1
    return True

def mr_compuesto(n, a):
    d, s = n - 1, 0
    while d % 2 == 0: d //= 2; s += 1
    x = pow(a, d, n)
    if x == 1 or x == n - 1: return False
    for _ in range(s - 1):
        x = x * x % n
        if x == n - 1: return False
    return True

BASES13 = [2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41]
def mr_det(n):  # valido para n < 3317044064679887385961981
    if n < 2: return False
    for a in BASES13:
        if n % a == 0: return n == a
    return not any(mr_compuesto(n, a) for a in BASES13)

def main():
    ok = 0; malos = 0; ms = []
    for linea in open(sys.argv[1]):
        w = json.loads(linea)
        m = w['m']
        if w.get('fallo'): continue
        j, c = w['j'], w['c']
        p = c * factorial(m - j) + 1
        M = factorial(m)
        assert 2 * M < p <= 3 * M, m
        assert factorial(m + 1) >= p, m
        # 2. primalidad de p
        prod = 1
        for q, e in w['p_menos_1']:
            assert es_primo_td(q), (m, q)
            prod *= q ** e
        assert prod == p - 1, m
        bases = dict((q, a) for q, a in w['bases_lucas'])
        assert sorted(bases) == sorted(q for q, e in w['p_menos_1']), m
        for q, a in bases.items():
            assert pow(a, p - 1, p) == 1, (m, q)
            assert pow(a, (p - 1) // q, p) != 1, (m, q)
        # 3. compuestos
        ks = [t[0] for t in w['compuestos']]
        assert sorted(ks) == list(range(1, m + 1)), m
        nf = 0
        for k, tipo, x in w['compuestos']:
            d = p - factorial(k)
            assert d > 1, (m, k)
            if tipo == 'f':
                assert 1 < x < d and d % x == 0, (m, k)
            elif tipo == 'w':
                assert d > 2 and x % d != 0 and pow(x, d - 1, d) != 1, (m, k)
                assert mr_compuesto(d, 3) and mr_compuesto(d, 5), (m, k)
                nf += 1
            else:
                raise AssertionError((m, k, tipo))
        if p < 3317044064679887385961981:
            assert mr_det(p), m
            for k in range(1, m + 1):
                assert not mr_det(p - factorial(k)), (m, k)
        ok += 1; ms.append(m)
        print('m=%d  p=%d*(%d)!+1  (%d digitos)  OK  [%d certificados de Fermat, %d por divisor]'
              % (m, c, m - j, len(str(p)), nf, m - nf), flush=True)
    print('TOTAL verificados:', ok, ' m de', min(ms), 'a', max(ms),
          ' consecutivos:', ms == list(range(min(ms), max(ms) + 1)))

if __name__ == '__main__':
    main()
