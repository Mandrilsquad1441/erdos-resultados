# Independent verifier for the #1059 certificates (Claude Opus 5.5, my own code; not derived from verificar_testigos.py).
# For each record: p = c*(m-j)!+1 with j in {1,2,3}; 2*m! < p <= 3*m!; the factorization of p-1 is complete,
# its factors are prime (trial division), and for each prime q | p-1 the given base a has a^(p-1)=1 and
# a^((p-1)/q) != 1 mod p  => p prime (Brillhart-Lehmer-Selfridge).  The k to check are recomputed here
# (all k>=1 with k! < p); each d = p-k! must be > 1 and shown composite by a proper divisor or a Fermat witness.
import json, sys, math, time
def isprime_small(n):
    if n<2: return False
    if n%2==0: return n==2
    i=3
    while i*i<=n:
        if n%i==0: return False
        i+=2
    return True
fact=[1]
for i in range(1,400): fact.append(fact[-1]*i)
t0=time.time(); ms=[]; ndiv=nfer=0; extra=0
for line in open(sys.argv[1]):
    r=json.loads(line); m=int(r['m']); j=int(r['j']); c=int(r['c'])
    assert j in (1,2,3) and c>0
    p=c*fact[m-j]+1
    assert 2*fact[m] < p <= 3*fact[m], ('interval',m)
    fac=json.loads(r['p_menos_1']) if isinstance(r['p_menos_1'],str) else r['p_menos_1']
    prod=1
    for q,e in fac:
        assert isprime_small(q), ('factor not prime',m,q); prod*=q**e
    assert prod==p-1, ('factorization',m)
    bases=dict((int(q),int(a)) for q,a in (json.loads(r['bases_lucas']) if isinstance(r['bases_lucas'],str) else r['bases_lucas']))
    assert set(bases)==set(q for q,_ in fac), ('bases',m)
    for q,a in bases.items():
        assert pow(a,p-1,p)==1 and pow(a,(p-1)//q,p)!=1, ('lucas',m,q)
    comp=r['compuestos']
    comp=json.loads(comp.replace("'",'"')) if isinstance(comp,str) else comp
    ks=[k for k in range(1,m+2) if fact[k]<p]
    assert [int(x[0]) for x in comp]==ks, ('k list',m)
    for k,kind,w in comp:
        d=p-fact[k]; assert d>1
        if kind=='f': assert 1<w<d and d%w==0, ('divisor',m,k); ndiv+=1
        elif kind=='w': assert 1<w<d and pow(w,d-1,d)!=1, ('fermat',m,k); nfer+=1
        else: raise SystemExit('unknown kind')
    # my own extra control: a Fermat test base 3 on p itself (must pass, p is prime)
    assert pow(3,p-1,p)==1; extra+=1
    ms.append(m)
assert ms==list(range(6,320)), 'm range'
print(f'OK: {len(ms)} records, m=6..319; differences by divisor {ndiv}, by Fermat witness {nfer}; max digits {len(str(p))}; {time.time()-t0:.0f}s')
# m <= 5: brute force, no Erdos prime in (2 m!, 3 m!]
def erdos(p):
    if not isprime_small(p): return False
    k=1
    while fact[k]<p:
        d=p-fact[k]
        if d<4 or isprime_small(d): return False
        k+=1
    return True
for m in range(1,6):
    hits=[p for p in range(2*fact[m]+1,3*fact[m]+1) if erdos(p)]
    print('m',m,'interval',(2*fact[m],3*fact[m]),'Erdos primes:',hits)
print('Erdos primes <= 500:',[p for p in range(2,501) if erdos(p)])
