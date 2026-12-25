"""Build Kirkman triple systems KTS(9), KTS(15), KTS(21) and write them to kts_M.txt
(one parallel class per line, triples separated by spaces, points 0..M-1)."""
import sys, itertools, random
sys.setrecursionlimit(10000)
def kts9():
    P=[(a,b) for a in range(3) for b in range(3)]; idx={p:i for i,p in enumerate(P)}
    cls=[]
    for (da,db) in [(0,1),(1,0),(1,1),(1,2)]:
        seen=set(); c=[]
        for p in P:
            if p in seen: continue
            line=[((p[0]+k*da)%3,(p[1]+k*db)%3) for k in range(3)]
            seen.update(line); c.append(tuple(sorted(idx[q] for q in line)))
        cls.append(c)
    return cls
def kts15():
    # lines of PG(3,2): points 1..15, lines {a,b,a^b}; find a partition into 7 spreads
    lines=sorted({tuple(sorted((a,b,a^b))) for a in range(1,16) for b in range(1,16) if a!=b})
    assert len(lines)==35
    spreads=[]
    def sp(cur,used,start):
        if len(cur)==5: spreads.append(tuple(cur)); return
        low=min(x for x in range(1,16) if x not in used)
        for l in lines:
            if l[0]==low and not (set(l)&used): sp(cur+[l],used|set(l),0)
    sp([],set(),0)
    # exact cover of the 35 lines by 7 spreads
    res=[]
    def cov(chosen,usedl):
        if len(chosen)==7: res.append(list(chosen)); return True
        l0=next(l for l in lines if l not in usedl)
        for s in spreads:
            if l0 in s and not (set(s)&usedl):
                if cov(chosen+[s],usedl|set(s)): return True
        return False
    assert cov([],set())
    return [[tuple(x-1 for x in t) for t in s] for s in res[0]]
def kts21(seed=1):
    # points (x,i), x in Z_7, i in Z_3 -> 3x... index 3*x+i ; automorphism x->x+1.
    # 3 classes that are single orbits of a "transversal" triple {(0,0),(a,1),(b,2)}, plus one base class developed mod 7.
    rnd=random.Random(seed)
    pt=lambda x,i:3*(x%7)+i
    def orbit(t): return [tuple(sorted(pt(p//3+k,p%3) for p in t)) for k in range(7)]
    pairs_all=set(itertools.combinations(range(21),2))
    trans=[(pt(0,0),pt(a,1),pt(b,2)) for a in range(7) for b in range(7)]
    alltri=list(itertools.combinations(range(21),3))
    def pairs_of_orbit(t):
        s=set()
        for u in orbit(t):
            for e in itertools.combinations(u,2):
                if e in s: return None
                s.add(e)
        return s if len(s)==21 else None
    for T3 in itertools.combinations(trans,3):
        cov=set(); ok=True
        for t in T3:
            p=pairs_of_orbit(t)
            if p is None or (p&cov): ok=False;break
            cov|=p
        if not ok: continue
        # base class: 7 disjoint triples covering 21 points, their 7 orbits (49 triples) cover the remaining 147 pairs exactly
        cand=[]
        for t in alltri:
            p=pairs_of_orbit(t)
            if p is not None and not (p&cov): cand.append((t,p))
        def rec(cur,usedpts,usedpairs,start):
            if len(cur)==7: return cur
            low=min(x for x in range(21) if x not in usedpts)
            for (t,p) in cand:
                if t[0]==low and not (set(t)&usedpts) and not (p&usedpairs):
                    r=rec(cur+[t],usedpts|set(t),usedpairs|p,0)
                    if r: return r
            return None
        base=rec([],set(),set(),0)
        if base:
            cls=[orbit(t) for t in T3]
            for k in range(7): cls.append([tuple(sorted(pt(p//3+k,p%3) for p in t)) for t in base])
            return cls
    return None
def check(cls,M):
    assert len(cls)==(M-1)//2
    pairs=set()
    for c in cls:
        assert len(c)==M//3 and sorted(x for t in c for x in t)==list(range(M))
        for t in c:
            for e in itertools.combinations(t,2):
                assert e not in pairs; pairs.add(e)
    assert len(pairs)==M*(M-1)//2
for M,f in ((9,kts9),(15,kts15),(21,kts21)):
    cls=f()
    if cls is None: print('no KTS found for',M); continue
    check(cls,M)
    with open('kts_%d.txt'%M,'w') as fh:
        for c in cls: fh.write(' '.join(','.join(map(str,t)) for t in sorted(c))+'\n')
    print('KTS(%d) written and checked: %d parallel classes of %d triples'%(M,len(cls),M//3))
