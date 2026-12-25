#!/usr/bin/env python3
# Independent re-computation of composition trees (exact integers), plus exhaustive tests of every rule on small pairs.
# Tree file: lines "<indent>(a,b) type (M,N) RULE [name]" as printed by dp/dp2 (children indented by two more spaces).
# Rules (pairs on disjoint palettes; "type (M,N)" = M sets of size a on the blue side, N sets of size b on the red side):
#   flip: (b,a)-pair of type (N,M)            -> (a,b) of type (M,N)
#   OR  : (a,b1) (M1,N1), (a,b2) (M2,N2)      -> (a,b1+b2) of type (M1+M2, N1*N2)
#   AND : (a1,b) (M1,N1), (a2,b) (M2,N2)      -> (a1+a2,b) of type (M1*M2, N1+N2)
#   SW  : (a0,b0) (M0,N0), (a-a0,b) (M1,N1), (a,b-b0) (M2,N2) -> (a,b) of type (M0*M1+M2, N0*N2+N1)
#   R3  : outer (r,t) (P,Q), inner (a',b') (M,N) -> (r a', t b') of type (P*M^r, Q*N^t)
#   R4  : (k-2,k-2) (M,N)                     -> (k,k) of type (k*M+2^(k-1), k*N+2^(k-1))
import sys, re, itertools
def parse(fn):
    nodes=[]
    for line in open(fn):
        m=re.match(r'^( *)\((\d+),(\d+)\) type \((\d+),(\d+)\) (\w+) ?(\S*)',line)
        if not m: continue
        nodes.append((len(m.group(1))//2,int(m.group(2)),int(m.group(3)),int(m.group(4)),int(m.group(5)),m.group(6),m.group(7)))
    # split into trees at depth 0
    def build(i):
        d,a,b,M,N,rule,name=nodes[i]; ch=[]; j=i+1
        while j<len(nodes) and nodes[j][0]>d:
            if nodes[j][0]==d+1:
                c,j2=build(j); ch.append(c); j=j2
            else: j+=1
        return {'a':a,'b':b,'M':M,'N':N,'rule':rule,'name':name,'ch':ch}, j
    trees=[]; i=0
    while i<len(nodes):
        t,i=build(i); trees.append(t)
    return trees
PRIMS={}
def check(t):
    a,b,M,N,r,ch=t['a'],t['b'],t['M'],t['N'],t['rule'],t['ch']
    for c in ch: check(c)
    if r=='prim':
        nm=t['name']; fl=nm.endswith('^T'); nm=nm[:-2] if fl else nm
        key=(b,a,N,M) if fl else (a,b,M,N)
        assert key in PRIMS, ('unknown primitive',key,nm)
        PRIMS[key]+=1; return
    c=ch
    if r=='flip': ok=(c[0]['a'],c[0]['b'],c[0]['M'],c[0]['N'])==(b,a,N,M)
    elif r=='OR': ok=c[0]['a']==a==c[1]['a'] and c[0]['b']+c[1]['b']==b and M==c[0]['M']+c[1]['M'] and N==c[0]['N']*c[1]['N']
    elif r=='AND': ok=c[0]['b']==b==c[1]['b'] and c[0]['a']+c[1]['a']==a and M==c[0]['M']*c[1]['M'] and N==c[0]['N']+c[1]['N']
    elif r=='SW':
        a0,b0=c[0]['a'],c[0]['b']
        ok=(c[1]['a'],c[1]['b'])==(a-a0,b) and (c[2]['a'],c[2]['b'])==(a,b-b0) and a0>=1 and b0>=1 and M==c[0]['M']*c[1]['M']+c[2]['M'] and N==c[0]['N']*c[2]['N']+c[1]['N']
    elif r=='R3':
        rr,tt=c[0]['a'],c[0]['b']
        ok=c[1]['a']*rr==a and c[1]['b']*tt==b and M==c[0]['M']*c[1]['M']**rr and N==c[0]['N']*c[1]['N']**tt
    elif r=='R4':
        ok=a==b and (c[0]['a'],c[0]['b'])==(a-2,a-2) and M==a*c[0]['M']+2**(a-1) and N==a*c[0]['N']+2**(a-1)
    else: ok=False
    assert ok, ('bad step',a,b,M,N,r)
# ---------- set-level rules, for exhaustive tests on small pairs ----------
def is_pair(A,B):
    cols=sorted(set().union(*A,*B),key=repr); idx={c:i for i,c in enumerate(cols)}
    am=[sum(1<<idx[c] for c in X) for X in A]; bm=[sum(1<<idx[c] for c in X) for X in B]
    for red in range(1<<len(cols)):
        if not any(x&red==0 for x in am) and not any(y&red==y for y in bm): return False
    return True
def tag(P,t): return ([frozenset((t,c) for c in X) for X in P[0]],[frozenset((t,c) for c in X) for X in P[1]])
def join(F,G): return [x|y for x in F for y in G]
def flip(P): return (P[1],P[0])
def OR(P,Q): P,Q=tag(P,0),tag(Q,1); return (P[0]+Q[0], join(P[1],Q[1]))
def AND(P,Q): return flip(OR(flip(P),flip(Q)))
def SW(P0,P1,P2): P0,P1,P2=tag(P0,0),tag(P1,1),tag(P2,2); return (join(P0[0],P1[0])+P2[0], join(P0[1],P2[1])+P1[1])
def R3(O,I):
    cols=sorted(set().union(*O[0],*O[1]),key=repr); cp={c:tag(I,c) for c in cols}
    def ex(S,side):
        out=[frozenset()]
        for c in S: out=join(out,cp[c][side])
        return out
    return ([x for S in O[0] for x in ex(S,0)],[x for S in O[1] for x in ex(S,1)])
def R4(P,k):
    A=[X|{('x',i),('y',i)} for X in P[0] for i in range(k)]; B=[X|{('x',i),('y',i)} for X in P[1] for i in range(k)]
    for bits in itertools.product((0,1),repeat=k):
        T=frozenset((('y' if bt else 'x'),i) for i,bt in enumerate(bits)); par=sum(bits)%2
        if par==0: A.append(T)
        if par==(1 if k%2==0 else 0): B.append(T)
    return (A,B)
def typ(P): return (len(set(P[0])),len(set(P[1])),{len(x) for x in P[0]},{len(x) for x in P[1]})
def selftest():
    p=([frozenset([0])],[frozenset([0])]); assert is_pair(*p)
    tri=([frozenset(c) for c in itertools.combinations(range(3),2)],)*2; assert is_pair(*tri)
    fano=[frozenset(s) for s in [(0,1,2),(0,3,4),(0,5,6),(1,3,5),(1,4,6),(2,3,6),(2,4,5)]]; F=(fano,fano); assert is_pair(*F)
    d=AND(p,p); dd=OR(p,p); q=OR(d,d); r=flip(q)
    tests=[('OR(d,d)',q,(2,4,{2},{2})),('OR(F,F)',OR(F,F),(14,49,{3},{6})),('AND(dd,q)',AND(dd,q),(4,5,{3},{2})),
           ('SW(p,(2,3),(3,2))',SW(p,OR(d,OR(d,d)),flip(OR(d,OR(d,d)))),(11,11,{3},{3})),('SW(d,dd,(3,1))',SW(d,dd,AND(p,AND(p,p))),(3,7,{3},{2})),
           ('R3(q,dd)',R3(q,dd),(2*2**2,4*1,{2},{4})),('R3(dd,F) asym',R3(dd,F),(2*7,1*49,{3},{6})),('R3(tri,d)',R3(tri,d),(3,3*4,{4},{2})),
           ('R4(q)',R4(q,4),(16,24,{4},{4})),('R4(tri)',R4(tri,4),(20,20,{4},{4})),('R4(F)',R4(F,5),(51,51,{5},{5})),('R4(p)',R4(p,3),(7,7,{3},{3}))]
    for name,P,exp in tests:
        t=typ(P); assert len(t[2])==1 and len(t[3])==1,(name,t)
        assert exp is None or t==exp,(name,t,exp)
        assert is_pair(*P),name
        # negative control: drop one set from each side -> must fail for these minimal examples except possibly SW test
        print('  rule test %-22s type (%d,%d) sizes (%d,%d): all paintings covered'%(name,t[0],t[1],min(t[2]),min(t[3])))
    # negative controls: a broken rule must be detected
    bad=(OR(F,F)[0][:-1],OR(F,F)[1]); assert not is_pair(*bad)
    bad=(R4(q,4)[0],R4(q,4)[1][:-1]); assert not is_pair(*bad)
    print('  negative controls: damaged constructions are rejected')
if __name__=='__main__':
    primfile,treefile=sys.argv[1],sys.argv[2]
    for l in open(primfile):
        a,b,M,N,nm=l.split(); PRIMS[(int(a),int(b),int(M),int(N))]=0
    selftest()
    for t in parse(treefile):
        check(t); print('tree OK: (%d,%d)-pair of type (%d,%d), total %d'%(t['a'],t['b'],t['M'],t['N'],t['M']+t['N']))
    print('primitives used:',sorted(k for k,v in PRIMS.items() if v))
