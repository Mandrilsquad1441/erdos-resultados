# Exclusion by extension: G realizable => G-v realizable; enumerate all realizations of G-v
# (exact propagation, complete when not stuck) and test whether v can be added exactly.
import sys, itertools
from fractions import Fraction as Fr
import exact
from exact import d2, sub, dot, cross, U
from filt import g6dec
def rank_solve(rows, rhs):
    # Gaussian elimination over Q; returns ('none'|'unique'|'affine', data)
    M=[list(r)+[b] for r,b in zip(rows,rhs)]
    m=len(M); ncol=3; piv=[]; r=0
    for c in range(ncol):
        p=next((i for i in range(r,m) if M[i][c]!=0),None)
        if p is None: continue
        M[r],M[p]=M[p],M[r]
        for i in range(m):
            if i!=r and M[i][c]!=0:
                f=M[i][c]/M[r][c]; M[i]=[x-f*y for x,y in zip(M[i],M[r])]
        piv.append(c); r+=1
    for i in range(r,m):
        if M[i][3]!=0: return ('none',None)
    return ('rank',r,M[:r],piv)
def unit_common(points):
    # all x in R^3 with d2(x,p)=U for all p in points (len>=3); returns list of exact points or 'line' info
    a=points[0]
    rows=[tuple(2*(pi-ai) for pi,ai in zip(p,a)) for p in points[1:]]
    rhs=[dot(p,p)-dot(a,a) for p in points[1:]]
    res=rank_solve(rows,rhs)
    if res[0]=='none': return []
    _,r,M,piv=res
    if r==3:
        x=[None]*3
        for row,c in zip(M,piv): x[c]=row[3]/row[c]
        x=tuple(x)
        return [x] if d2(x,a)==U else []
    return ('degenerate rank',r)
def extend_check(line):
    n,adj=g6dec(line)
    for v in range(n):
        rest=[u for u in range(n) if u!=v]
        idx={u:i for i,u in enumerate(rest)}
        adjH=[[adj[a][b] for b in rest] for a in rest]
        sols=None
        for name,pl in exact.start_configs(adjH,n-1):
            exact.log.clear()
            r=exact.solve(pl,adjH,n-1)
            if r is not None: sols=r; break
        if sols is None: continue
        Nv=[idx[u] for u in rest if adj[v][u]]
        ok_any=False; details=[]
        for s in sols:
            pts=[s[i] for i in Nv]
            X=unit_common(pts)
            if isinstance(X,tuple): details.append(X); ok_any=None; break
            X=[x for x in X if all(x!=s[i] for i in range(n-1))]
            if X: ok_any=True; details.append(X)
        if ok_any is False:
            return 'EXCLUDED via v=%d: G-v has %d realizations (start %s), none extends'%(v,len(sols),name)
        if ok_any: return 'REALIZED via v=%d %s'%(v,details[:1])
    return 'UNDECIDED'
if __name__=='__main__':
    for line in open(sys.argv[1]):
        print(line.strip(), extend_check(line.strip()), flush=True)
