"""Erdos #1059: busca, para cada m en [M0, M1], un primo p en (2 m!, 3 m!]
tal que p - k! es compuesto para todo k con k! < p (es decir, k = 1..m).
Forma de los candidatos: p = c*(m-j)! + 1 (j = 1, 2, 3), con c pequeno, para
poder certificar la primalidad de p por el criterio de Lucas (p - 1 factorizado
del todo).  Escribe una linea JSON por m con el certificado:
  - p-1 = c*(m-j)! factorizado, y para cada primo q | p-1 una base a_q con
    a_q^(p-1) = 1 y a_q^((p-1)/q) != 1 (mod p);
  - para cada k = 1..m: un factor primo pequeno q de p - k! (1 < q < p - k!)
    o una base b con b^(d-1) != 1 (mod d), d = p - k! (testigo de Fermat).
Uso: python3 -I buscar_testigos.py M0 M1 salida.jsonl [limite_segundos]
"""
import sys, json, math, time

B = 30000          # cota de la criba / de los factores pequenos
def primos_hasta(n):
    s = bytearray([1])*(n+1); s[0]=s[1]=0
    for i in range(2, int(n**0.5)+1):
        if s[i]: s[i*i::i] = bytearray(len(range(i*i, n+1, i)))
    return [i for i in range(n+1) if s[i]]
PR = primos_hasta(B)
PRIMORIAL = 1
for q in PR: PRIMORIAL *= q

def factor_pequeno(d):
    """menor primo q <= B que divide d con q < d, o None"""
    g = math.gcd(PRIMORIAL % d if d > 1 else 0, d)
    if g == 1: return None
    for q in PR:
        if g % q == 0 and q < d: return q
    return None

def mr(n, bases=(2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41)):
    if n < 2: return False
    for q in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41):
        if n % q == 0: return n == q
    d, s = n-1, 0
    while d % 2 == 0: d //= 2; s += 1
    for a in bases:
        x = pow(a, d, n)
        if x == 1 or x == n-1: continue
        for _ in range(s-1):
            x = x*x % n
            if x == n-1: break
        else: return False
    return True

def factoriza_pequeno(n):
    f = {}
    for q in PR:
        if q*q > n: break
        while n % q == 0: f[q] = f.get(q, 0)+1; n //= q
    if n > 1: f[n] = f.get(n, 0)+1
    return f

def certificado_lucas(p, fac):
    # Ojo: p = 1 (mod q) para todo primo q <= m-j, asi que todo a cuyos factores
    # primos sean <= m-j es residuo q-esimo para q = 2 (reciprocidad); hay que
    # probar bases a mayores.  Se prueban a = 2, 3, ..., 10^5.
    bases = {}
    for q in fac:
        for a in range(2, 100000):
            if pow(a, (p-1)//q, p) != 1:
                if pow(a, p-1, p) != 1: return None
                bases[q] = a; break
        else: return None
    return bases

def comprueba_erdos(p, m, fact):
    cert = []
    for k in range(m, 0, -1):        # k grandes primero: son los mas peligrosos
        d = p - fact[k]
        if d <= 1: return None
        q = factor_pequeno(d)
        if q is not None: cert.append([k, 'f', q]); continue
        if pow(2, d-1, d) != 1: cert.append([k, 'w', 2]); continue
        return None                  # p - k! es probable primo: p no sirve
    cert.sort()
    return cert

def busca(m, fact):
    M = fact[m]
    for j in (1, 2, 3):
        if m - j < 1: break
        F = fact[m-j]
        c0, c1 = 2*M//F, 3*M//F - 1          # p = cF+1 en (2M, 3M]
        R = c1 - c0 + 1
        malo = bytearray(R)
        for q in PR:
            if q <= m - j: continue           # q | F: cF+1 = 1 (mod q)
            if q > c1*F + 1: break
            r = (-pow(F % q, -1, q)) % q      # cF+1 = 0 (mod q)  <=>  c = r
            st = (r - c0) % q
            if c0 + st == (q - 1)//F and (c0+st)*F + 1 == q:   # p = q primo
                st += q
            if st < R: malo[st::q] = b'\x01'*len(range(st, R, q))
        for i in range(R):
            if malo[i]: continue
            c = c0 + i
            p = c*F + 1
            if pow(2, p-1, p) != 1: continue
            if not mr(p, (2, 3, 5, 7)): continue
            cert = comprueba_erdos(p, m, fact)
            if cert is None: continue
            fac = factoriza_pequeno(c)
            for q in PR:
                if q > m - j: break
                e, t = 0, q
                while t <= m - j: e += (m - j)//t; t *= q
                fac[q] = fac.get(q, 0) + e
            prod = 1
            for q, e in fac.items(): prod *= q**e
            assert prod == p - 1
            bases = certificado_lucas(p, fac)
            if bases is None: continue
            return dict(m=m, j=j, c=c, bits=p.bit_length(),
                        p_menos_1=[[q, e] for q, e in sorted(fac.items())],
                        bases_lucas=[[q, bases[q]] for q in sorted(bases)],
                        compuestos=cert)
    return None

def main():
    m0, m1, out = int(sys.argv[1]), int(sys.argv[2]), sys.argv[3]
    lim = float(sys.argv[4]) if len(sys.argv) > 4 else 1e9
    fact = [1]
    for k in range(1, m1+2): fact.append(fact[-1]*k)
    t0 = time.time()
    with open(out, 'a') as fo:
        for m in range(m0, m1+1):
            t = time.time()
            w = busca(m, fact)
            if w is None:
                fo.write(json.dumps(dict(m=m, fallo=True))+'\n'); fo.flush()
                print(m, 'SIN TESTIGO de la forma c(m-j)!+1', flush=True)
            else:
                w['seg'] = round(time.time()-t, 2)
                fo.write(json.dumps(w)+'\n'); fo.flush()
                print(m, 'j', w['j'], 'c', w['c'], 'bits', w['bits'], '%.1fs' % (time.time()-t), flush=True)
            if time.time() - t0 > lim:
                print('limite de tiempo alcanzado tras m =', m, flush=True); break

if __name__ == '__main__':
    main()
