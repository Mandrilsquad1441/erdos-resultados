# Second, separately written implementation (cross-check of forced.py).
# Formulation: unknown vertex positions p_v; linear equations
#   4-cycle a-b-c-d:  p_a - p_b + p_c - p_d = 0
#   triangle a,b,c with orientation s:  p_c - p_a - r^s (p_b - p_a) = 0
# solved modulo the prime P = 2^31-1 (P = 1 mod 6), r = primitive 6th root of unity mod P.
# Reads lines "F <graph6> <e> <m>" or bare graph6; prints its own verdict and compares when m is given.
import sys, itertools
P=2147483647
def root6():
    for g in range(2,100):
        r=pow(g,(P-1)//6,P)
        if pow(r,3,P)==P-1 and (r*r-r+1)%P==0: return r
r=root6(); RP=[pow(r,k,P) for k in range(6)]
def dec(s):
    n=ord(s[0])-63; bits=[]
    for ch in s[1:]:
        v=ord(ch)-63; bits+= [(v>>5)&1,(v>>4)&1,(v>>3)&1,(v>>2)&1,(v>>1)&1,v&1]
    A=[[0]*n for _ in range(n)]; t=0
    for j in range(1,n):
        for i in range(j):
            if bits[t]: A[i][j]=A[j][i]=1
            t+=1
    return n,A
def nf(rows,v):
    v=v[:]
    for c,row in rows:
        if v[c]:
            f=v[c]; v=[(x-f*y)%P for x,y in zip(v,row)]
    return v
def add(rows,v):
    v=nf(rows,v)
    c=next((i for i,x in enumerate(v) if x),None)
    if c is None: return rows
    iv=pow(v[c],P-2,P); v=[x*iv%P for x in v]
    new=[]
    for c2,row in rows:
        if row[c]:
            f=row[c]; row=[(x-f*y)%P for x,y in zip(row,v)]
        new.append((c2,row))
    new.append((c,v)); return new
def verdict(s):
    n,A=dec(s)
    V=range(n)
    # prefilter: K_{2,3} and K_4
    for a in V:
        for b in range(a+1,n):
            com=[c for c in V if A[a][c] and A[b][c]]
            if len(com)>=3: return ("K4/K23",None)
            if len(com)==2 and A[a][b] and A[com[0]][com[1]]: return ("K4/K23",None)
    rows=[]
    for a,b,c,d in itertools.permutations(V,4):
        if a<b and a<c and a<d and b<d and A[a][b] and A[b][c] and A[c][d] and A[d][a]:
            v=[0]*n; v[a]+=1; v[b]-=1; v[c]+=1; v[d]-=1; rows=add(rows,[x%P for x in v])
    tris=[(a,b,c) for a in V for b in range(a+1,n) for c in range(b+1,n) if A[a][b] and A[b][c] and A[a][c]]
    pairs=list(itertools.combinations(V,2))
    def coincide(rows):
        for a,b in pairs:
            v=[0]*n; v[a]=1; v[b]=P-1
            if not any(nf(rows,v)): return True
        return False
    best=[None]
    def leaf(rows):
        ekeys=set()
        nfd={}
        for a,b in pairs:
            v=[0]*n; v[a]=1; v[b]=P-1; nfd[(a,b)]=nf(rows,v)
        for (a,b),w in nfd.items():
            if A[a][b]:
                for k in range(6): ekeys.add(tuple(x*RP[k]%P for x in w))
        cl={}
        for (a,b),w in nfd.items():
            if A[a][b]: continue
            ks=[tuple(x*RP[k]%P for x in w) for k in range(6)]
            if ks[0] in ekeys: return           # forced unit non-edge
            cl.setdefault(min(ks),[]).append((a,b))
        m=max((len(x) for x in cl.values()),default=0)
        if best[0] is None or m<best[0]: best[0]=m
    def rec(i,rows):
        if coincide(rows): return
        if i==len(tris): leaf(rows); return
        a,b,c=tris[i]
        for sgn in (1,5):
            v=[0]*n; v[c]+=1; v[a]+=-1+RP[sgn]; v[b]-=RP[sgn]
            rec(i+1,add(rows,[x%P for x in v]))
    rec(0,rows)
    return ("infeasible",None) if best[0] is None else ("ok",best[0])
if __name__=="__main__":
    tot=agree=0; bad=[]
    import collections; hist=collections.Counter()
    for line in sys.stdin:
        t=line.split()
        if not t: continue
        if t[0]=="F": s=t[1]; exp=("ok",int(t[3]))
        elif t[0] in("total","LOW"): continue
        else: s=t[0]; exp=None
        v=verdict(s); tot+=1; hist[v]+=1
        if len(sys.argv)>1 and sys.argv[1]=="list" and v[0]=="ok":
            n,A=dec(s); print("F",s,sum(map(sum,A))//2,v[1])
        if exp is not None:
            if v==exp: agree+=1
            else: bad.append((s,exp,v))
    print("checked",tot,"agree",agree,"disagree",len(bad),bad[:5]); print(sorted(hist.items(),key=str))
