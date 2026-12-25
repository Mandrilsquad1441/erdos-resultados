# Compara, caso por caso y centro por centro, los recuentos de núcleos válidos de dos salidas.
import sys, re
def load(fn):
    d = {}
    for line in open(fn):
        m = re.match(r'\s*r=(\d+) T=(\d+) cores=(\d+)', line)
        if m: d[(int(m.group(1)), int(m.group(2)))] = int(m.group(3))
    return d
a, b = load(sys.argv[1]), load(sys.argv[2])
keys = sorted(set(a) | set(b))
bad = [k for k in keys if a.get(k, 0) != b.get(k, 0)]
tot = {}
for (r, T), v in a.items(): tot[r] = tot.get(r, 0) + v
print("pares (r,T) con nucleos:", len(keys), " discrepancias:", len(bad))
for k in bad[:20]: print("  ", k, a.get(k), b.get(k))
print("totales por r (fichero 1):", dict(sorted(tot.items())))
