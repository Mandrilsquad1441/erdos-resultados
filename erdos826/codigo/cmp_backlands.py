# cmp_backlands.py -- compares Program A's chunk outputs with the public data of
# github.com/backlands420/erdos-826-constant-3-census (C=3, n <= 1e11) and
# github.com/backlands420/erdos-826-sharp-census-1e12 (C=2 quarter table, n <= 1e12).
# Usage: python3 -I cmp_backlands.py c3_survivors_1e11.txt bl3_census_by_k.tsv bl2_census_by_k.tsv A_chunk1.txt ... A_chunk5.txt
# (the chunks must be [1,1e11], (1e11,2.5e11], (2.5e11,5e11], (5e11,7.5e11], (7.5e11,1e12])
import sys
bl_list, bl3, bl2 = sys.argv[1:4]; files = sys.argv[4:]
def readA(fn):
    d = {'sol3': []}
    for l in open(fn):
        f = l.split()
        if not f: continue
        if f[0] == 'SOL3': d['sol3'].append(int(f[1]))
        elif f[0] == 'RANGE': d['lo'] = int(f[1]); d['hi'] = int(f[2])
        elif f[0] == 'SURV3': d['s3'] = [int(x) for x in f[1:]]
        elif f[0] == 'SURV2': d['s2'] = [int(x) for x in f[1:]]
    return d
ch = sorted((readA(f) for f in files), key=lambda d: d['lo'])
assert [(d['lo'], d['hi']) for d in ch] == [(1, 10**11), (10**11 + 1, 25 * 10**10), (25 * 10**10 + 1, 5 * 10**11), (5 * 10**11 + 1, 75 * 10**10), (75 * 10**10 + 1, 10**12)]
bl = sorted(int(l.split()[0]) for l in open(bl_list) if l.strip() and not l.startswith('#'))
mine = sorted(ch[0]['sol3'])
print('C=3 list up to 1e11: backlands %d, A %d, equal=%s' % (len(bl), len(mine), bl == mine))
ok3 = True; js = []
for l in open(bl3):
    f = l.split()
    if f and f[0].isdigit():
        j = int(f[0]); js.append(j); ok3 &= ch[0]['s3'][j - 1] == int(f[1])
print('C=3 survivor table up to 1e11, j=%d..%d: equal=%s' % (min(js), max(js), ok3))
ok2 = True; js = []
quarters = [[ch[0], ch[1]], [ch[2]], [ch[3]], [ch[4]]]
for l in open(bl2):
    f = l.split()
    if f and f[0].isdigit():
        j = int(f[0]); js.append(j)
        for i, qq in enumerate(quarters): ok2 &= sum(d['s2'][j - 1] for d in qq) == int(f[1 + i])
print('C=2 survivor table, four quarters of [1,1e12], j=%d..%d: equal=%s' % (min(js), max(js), ok2))
