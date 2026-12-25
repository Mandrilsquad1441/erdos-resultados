# coordinator's own check for #311 (written without reading the lane's programs).
# argv: table.json  iis_minima_1_200.jsonl  cl_exact_gaps.tsv  outA_files...  --B outB_files...
import sys, json, re, ast
from fractions import Fraction as F
tab, iis, cl = sys.argv[1:4]
rest = sys.argv[4:]; i = rest.index('--B'); Afiles, Bfiles = rest[:i], rest[i+1:]
rows = json.load(open(tab))['rows']
prev = None; bad = 0; D = {}
for r in rows:
    N = int(r['N']); d = F(int(r['num']), int(r['den']))
    w = r['witness']; w = ast.literal_eval(w) if isinstance(w, str) else w
    ok = len(set(w)) == len(w) and all(2 <= x <= N for x in w)
    e = 1 - sum(F(1, x) for x in w)
    side = 'under' if e > 0 else 'over'
    ok = ok and abs(e) == d and side == r['side'] and e != 0
    if prev is not None: ok = ok and d <= prev
    if not ok: bad += 1; print('FAIL', N)
    prev = d; D[N] = d
print(f'table rows {len(rows)} N={min(D)}..{max(D)}: witness errors exact and equal to delta, distinct in [2,N], nonincreasing; failures={bad}')
# public tables
P = {}
for l in open(iis):
    o = json.loads(l); P[o['n']] = F(o['delta'])
m1 = [N for N in D if N in P]; print('iis minima: compared', len(m1), 'mismatches', sum(D[N] != P[N] for N in m1), 'range', min(m1), max(m1))
C = {}
for l in open(cl).read().splitlines()[1:]:
    a, b, s, _ = l.split('\t'); 
    for N in range(int(a), int(b)+1): C[N] = abs(F(s))
m2 = [N for N in D if N in C]; print('Cameron-Lyons: compared', len(m2), 'mismatches', sum(D[N] != C[N] for N in m2))
# also: is the public delta(200) the value our table continues from
print('delta(201) < delta(200)?', D[201] < P[200], ' delta(200) public == table', D[200] == P[200])
# program outputs: A non-comment lines have no fraction; take fraction lines from B outputs and A '#' lines min per N
def parse(files, pat):
    out = {}
    for f in files:
        for l in open(f):
            m = re.match(pat, l)
            if m:
                N = int(m.group(1)); v = F(m.group(2)); out[N] = min(out.get(N, v), v)
    return out
A = parse(Afiles, r'# N=(\d+) forced=\[[^\]]*\] error=(\d+/\d+)')
B = parse(Bfiles, r'N=(\d+) delta=(\d+/\d+)')
new = range(201, 221)
print('A has', sum(N in A for N in new), 'of 20; B has', sum(N in B for N in new), 'of 20')
print('A==table', all(A.get(N) == D[N] for N in new), ' B==table', all(B.get(N) == D[N] for N in new))
