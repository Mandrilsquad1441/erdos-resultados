# Minimo exacto de totalSum (convenciones B=con a_0=0, A=sin el) por bloque diadico [2^k, 2^(k+1)),
# usando la cota inferior rigurosa LB(n) <= S(n) del programa E y el valor exacto S(n) del programa D.
# Para cada bloque: se recorren los n por LB creciente; se calcula S(n) exacto; se para cuando
# LB(siguiente) > mejor S encontrado + EPS. Entonces el mejor es el minimo exacto del bloque.
# Uso: python3 driver_min.py N LB_B.bin LB_A.bin KMIN
import sys, subprocess, numpy as np
N = int(sys.argv[1]); LBB = np.fromfile(sys.argv[2]); LBA = np.fromfile(sys.argv[3]); KMIN = int(sys.argv[4])
EPS = 1e-9
def exact(ns):
    out = subprocess.run(['./greedy_d'] + [str(int(x)) for x in ns], capture_output=True, text=True, check=True).stdout
    res = {}
    for line in out.strip().splitlines():
        kv = dict(t.split('=') for t in line.split())
        res[int(kv['n'])] = (float(kv['totalB']), float(kv['totalA']), float(kv['roughB']))
    return res
k = KMIN
while (1 << k) <= N:
    b = 1 << k; e = min((1 << (k + 1)) - 1, N)
    for conv, LB, col in (('B', LBB, 0), ('A', LBA, 1)):
        blk = LB[b:e + 1]; order = np.argsort(blk, kind='stable')
        best = float('inf'); arg = None; i = 0; checked = 0; second = float('inf')
        while i < len(order) and blk[order[i]] <= best + EPS:
            batch = [b + int(o) for o in order[i:i + 40] if blk[o] <= best + EPS]
            if not batch: break
            res = exact(batch); checked += len(batch)
            for nn in batch:
                v = res[nn][col]
                if v < LB[nn] - 1e-12: raise SystemExit('COTA VIOLADA en n=%d' % nn)
                if v < best: second = best; best = v; arg = nn
                elif v < second: second = v
            i += len(batch)
        nxt = blk[order[i]] if i < len(order) else float('nan')
        print("bloque k=%d [%d,%d] conv=%s min=%.12f en n=%d  candidatos_exactos=%d  siguiente_cota=%.12f  segundo_exacto_visto=%.12f" % (k, b, e, conv, best, arg, checked, nxt, second))
        sys.stdout.flush()
    k += 1
