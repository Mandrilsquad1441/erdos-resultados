# Expand FOUND lines (from bick or alt) to the full set of labeled triples (A,B,C) under the group
# (A,B,C) -> (uA, uB, uC + t), u unit of Z_m, t in Z_m, and print the total count.
import sys, re, math
def parse(line, m):
    if 'A=' not in line: return None
    if re.search(r'A=[0-9a-f]+ B=', line) and ',' not in line:   # bick: hex element masks
        A=int(re.search(r'A=([0-9a-f]+)',line).group(1),16); B=int(re.search(r'B=([0-9a-f]+)',line).group(1),16); C=int(re.search(r'C=([0-9a-f]+)',line).group(1),16)
        f=lambda x: frozenset(j for j in range(m) if x>>j&1)
        return f(A),f(B),f(C)
    g=lambda key: frozenset(int(t) for t in re.search(key+r'=([0-9,]*)',line).group(1).split(',') if t!='')
    return g('A'),g('B'),g('C')
def main():
    m=int(sys.argv[1]); files=sys.argv[2:]
    units=[u for u in range(1,m) if math.gcd(u,m)==1]
    for fn in files:
        tri=set()
        for line in open(fn):
            if not line.startswith('FOUND'): continue
            if '(C=Z_m)' in line: raise SystemExit('C=Z_m solution: handle manually')
            A,B,C=parse(line,m)
            for u in units:
                uA=frozenset(u*x%m for x in A); uB=frozenset(u*x%m for x in B)
                for t in range(m):
                    tri.add((uA,uB,frozenset((u*x+t)%m for x in C)))
        print(fn, 'labeled triples:', len(tri))
main()
