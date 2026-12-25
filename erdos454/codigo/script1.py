# Erdos #454, comprobacion rapida (solo biblioteca estandar, ~1 s).
# Para cada fila nueva (n, p_n, M_n, i*): p_n es primo; se recorren W primos consecutivos
# a cada lado probando cada entero (Miller-Rabin determinista, valido para m < 3.3e24);
# se comprueba S(i*) = M_n y S(i) >= M_n para todo i <= W. No prueba el indice n
# (pi(p_n) = n) ni el tramo i > W: eso lo hacen los programas A y B.
B = (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41)
def is_prime(m):
    if m < 2: return False
    for q in B:
        if m % q == 0: return m == q
    d, s = m - 1, 0
    while d % 2 == 0: d //= 2; s += 1
    for a in B:
        x = pow(a, d, m)
        if x in (1, m - 1): continue
        for _ in range(s - 1):
            x = x * x % m
            if x == m - 1: break
        else: return False
    return True
def walk(p, step, W):
    out = []
    while len(out) < W:
        p += step
        while not is_prime(p): p += step
        out.append(p)
    return out
W = 2000
for n, p, M, a in ((5353210078, 131460832753, 298, 5),
                   (9339028614, 234768456199, 314, 2),
                   (14839749733, 380215809577, 388, 2)):
    assert is_prime(p)
    up, dn = walk(p, 1, W), walk(p, -1, W)
    S = [up[i] + dn[i] - 2 * p for i in range(W)]      # S[i-1] = S_n(i)
    assert S[a - 1] == M and min(S) == M
    print(f"n={n} p_n={p}: S(i) para i=1..8: {S[:8]}; minimo para i<={W}: {min(S)} en i={S.index(M)+1}")
print("OK")
