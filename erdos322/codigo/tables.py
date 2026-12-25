# tables.py outA outB outC : parse the outputs of census4a, census4b, totals4c,
# check that they agree, and print the tables used in the write-up.
import sys

def parse(fn, pre):
    dec, histu, first = {}, {}, {}
    for line in open(fn):
        t = line.split()
        if not t:
            continue
        if t[0] == pre + 'DECADE':
            kv = dict(x.split('=') for x in t[1:] if '=' in x)
            X = int(kv['X'])
            dec[X] = (int(kv['quads']), int(kv['ordered']), int(kv['distinct']))
        elif t[0] == pre + 'HISTU':
            X = int(t[1].split('=')[1])
            histu[X] = {int(a): int(b) for a, b in (z.split(':') for z in t[2:]) if int(a) > 0}
        elif t[0] in (pre + 'FIRSTU', pre + 'FIRSTR', pre + 'HISTR'):
            first[t[0][len(pre):]] = {int(a): int(b) for a, b in (z.split(':') for z in t[1:]) if int(a) > 0}
    return dec, histu, first

A = parse(sys.argv[1], '')
B = parse(sys.argv[2], 'B-')
C = {}
for line in open(sys.argv[3]):
    t = line.split()
    kv = dict(x.split('=') for x in t[1:])
    C[int(kv['X'])] = (int(kv['quads']), int(kv['ordered']))

ok = True
for X in sorted(A[0]):
    a, b = A[0][X], B[0].get(X)
    c = C.get(X)
    agree = (a == b) and (c is None or (a[0], a[1]) == c)
    ok &= agree and (A[1][X] == B[1][X])
    print("X=%d quads=%d ordered=%d distinct=%d  A==B:%s  C:%s histu A==B:%s" % (
        X, a[0], a[1], a[2], a == b, 'n/a' if c is None else ((a[0], a[1]) == c), A[1][X] == B[1][X]))
for k in ('FIRSTU', 'FIRSTR', 'HISTR'):
    e = A[2][k] == B[2][k]
    ok &= e
    print(k, 'A==B:', e)
print('ALL AGREE' if ok else 'MISMATCH')

fu, fr = A[2]['FIRSTU'], A[2]['FIRSTR']
Xmax = max(A[0])
print('\nmax u and max r for n <= X:')
for X in sorted(A[0]):
    mu = max(v for v, n in fu.items() if n <= X)
    mr = max(v for v, n in fr.items() if n <= X)
    nu = fu[mu]; nr = fr[mr]
    print("X=%d maxu=%d (first at %d) maxr=%d (first at %d)" % (X, mu, nu, mr, nr))

print('\nfirst occurrence of u(n)=m (n <= %d):' % Xmax)
for m in range(1, max(fu) + 1):
    print("m=%d %s" % (m, fu.get(m, 'none')))

def records(first):
    out, best = [], None
    for v in sorted(first, key=lambda v: first[v]):
        if best is None or v > best:
            out.append((first[v], v)); best = v
    return out

print('\nrecord-setters of r(n) (r(n) > r(k) for all k < n):')
for n, v in records(fr):
    print(n, v)
print('\nrecord-setters of u(n):')
for n, v in records(fu):
    print(n, v)
print('\nhistogram of u for n <=', Xmax, ':', A[1][Xmax])
