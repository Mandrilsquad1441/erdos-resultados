#!/usr/bin/env python3
"""Compare the logs of program A and program B: same (k1,k2) pairs, same x-ranges,
contiguous coverage of [1, X_k1] across stages, same exact equalities.
usage: compara.py E  A_log [A_log ...] -- B_log [B_log ...]"""
import sys, re
from math import prod
E=int(sys.argv[1]); N=10**E
i=sys.argv.index('--'); fa=sys.argv[2:i]; fb=sys.argv[i+1:]
def load(files,endtag):
    rng={}; hits=set(); stats=dict(progs=0,t=0,surv=0)
    for f in files:
        for l in open(f):
            if l.startswith(endtag):
                m=re.search(r'k1=(\d+) k2=(\d+) Xlo=(\d+) Xhi=(\d+)',l)
                k=(int(m.group(1)),int(m.group(2))); rng.setdefault(k,[]).append((int(m.group(3)),int(m.group(4))))
                stats['progs']+=int(re.search(r'prog\w*=(\d+)',l).group(1)); stats['t']+=int(re.search(r't(?:count|values)=(\d+)',l).group(1)); stats['surv']+=int(re.search(r'surv\w*=(\d+)',l).group(1))
            elif l.startswith('HIT'):
                m=re.match(r'HIT \[(\d+)\.\.(\d+)\] = \[(\d+)\.\.(\d+)\]  k1=(\d+) k2=(\d+) product=(\d+) (\w+)',l)
                x,x2,y,y2,k1,k2,p=map(int,m.groups()[:7])
                assert x2-x+1==k1 and y2-y+1==k2 and prod(range(x,x2+1))==p==prod(range(y,y2+1)) and p<=N
                assert (m.group(8)=='DISJOINT')==(x2<y)
                hits.add((p,x,k1,y,k2,m.group(8)))
    return rng,hits,stats
def xmax(k):
    lo,hi=0,1
    while prod(range(hi,hi+k))<=N: hi*=2
    while hi-lo>1:
        m=(lo+hi)//2
        if prod(range(m,m+k))<=N: lo=m
        else: hi=m
    return lo
def check(rng,name):
    kmax=4
    while prod(range(1,kmax+2))<=N: kmax+=1
    tot=0
    for k1 in range(5,kmax+1):
        X=xmax(k1); tot+=X
        for k2 in range(4,k1):
            segs=sorted(rng[(k1,k2)]); pos=1
            for a,b in segs:
                assert a==pos, (name,k1,k2,segs); pos=b+1
            assert pos==X+1,(name,k1,k2,segs,X)
    assert set(rng)=={(k1,k2) for k1 in range(5,kmax+1) for k2 in range(4,k1)}
    print(name,': coverage complete for all',len(rng),'pairs, k1 = 5 ..',kmax,', blocks =',tot)
ra,ha,sa=load(fa,'END'); rb,hb,sb=load(fb,'FIN')
check(ra,'A'); check(rb,'B')
print('A stats',sa); print('B stats',sb)
print('hits A',len(ha),'hits B',len(hb),'identical',ha==hb)
dj=[h for h in ha if h[5]=='DISJOINT']; print('disjoint:',dj)
print('nontrivial overlaps:',sorted((x,x+k1-1,y,y+k2-1) for p,x,k1,y,k2,t in ha if t!='DISJOINT' and not (x==1 and y==2)))
