import sys
# build the per-decade markdown table from verify932.py output
V = {}
for l in open(sys.argv[1]):
    if not l.startswith('GOOD'): continue
    head, fs = l.rstrip('\n').split(' :: ')
    d = dict(kv.split('=') for kv in head.split()[1:])
    V[int(d['p'])] = (int(d['q']), int(d['g']), int(d['count']), fs)

def tex(fs):
    parts = []
    for item in fs.split(' ; '):
        n, f = item.split(' = ')
        f = f.replace('*', r'\cdot ')
        f = ''.join(('^{' + x[1:] + '}') if False else x for x in [f])
        # exponents: a^b -> a^{b}
        out, i = '', 0
        while i < len(f):
            if f[i] == '^':
                j = i + 1
                while j < len(f) and f[j].isdigit(): j += 1
                out += '^{' + f[i+1:j] + '}'; i = j
            else:
                out += f[i]; i += 1
        parts.append('$' + out + '$')
    return '; '.join(parts)

def sp(n):
    s = str(n); g = []
    while s: g.append(s[-3:]); s = s[:-3]
    return r'\,'.join(reversed(g))

dec = {}
for p in V: dec.setdefault(len(str(p)) - 1, []).append(p)
for k in sorted(dec):
    p = min(dec[k]); q, g, c, fs = V[p]
    print(f'| {k} | {len(dec[k])} | ${sp(p)}$ | {g} | {tex(fs)} |')
print('TOTAL', len(V), 'max', max(V))
