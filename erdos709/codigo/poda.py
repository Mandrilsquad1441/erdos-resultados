import sys,random
def layers(lines,c):
    cnt={}
    for b,d in lines:
        for j in range(c):
            cnt[(j,b+j*d)]=cnt.get((j,b+j*d),0)+1
    return cnt
def prune(lines,c,rng):
    lines=list(lines)
    while True:
        cnt=layers(lines,c); defi=len(lines)-len(cnt)
        assert defi>=1
        priv=[i for i,(b,d) in enumerate(lines) if any(cnt[(j,b+j*d)]==1 for j in range(c))]
        if priv:
            i=rng.choice(priv)
        elif defi>=2:
            i=rng.randrange(len(lines))
        else: break
        lines.pop(i)
    return lines
if __name__=="__main__":
    c=int(sys.argv[1]); best=None; rng=random.Random(1)
    for ln in open(sys.argv[2]):
        if not ln.startswith('FOUND'): continue
        toks=ln.split(':',1)[1].split()
        lines=[tuple(map(int,t.split(','))) for t in toks]
        assert len(set(d for b,d in lines))==len(lines)
        for r in range(200):
            p=prune(lines,c,rng)
            if best is None or len(p)<len(best): best=p
    cnt=layers(best,c)
    print(len(best),len(cnt),[sum(1 for (j,v) in cnt if j==jj) for jj in range(c)])
    print(' '.join('%d,%d'%x for x in sorted(best,key=lambda x:x[1])))
