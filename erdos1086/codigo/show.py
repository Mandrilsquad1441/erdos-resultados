import sys,re
for line in sys.stdin:
    m=re.match(r'n=(\d+) D=(\d+) .*best=(\d+) pts: (.*)',line)
    if not m: continue
    n,D,b=map(int,m.groups()[:3]); pts=[tuple(map(int,p.split(','))) for p in m.group(4).split()]
    xs=[p[0] for p in pts]; ys=[p[1] for p in pts]
    print(f"n={n} D={D} best={b}")
    for y in range(max(ys),min(ys)-1,-1):
        print('  '+''.join('#' if (x,y) in pts else '.' for x in range(min(xs),max(xs)+1)))
