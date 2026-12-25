# Resolve the candidates my C search left "unknown": prove each one invalid on [1,a] by exhibiting
# j with sqf(j) != sqf(j+t), squarefreeness of j+t decided by complete factorization (val675.factor).
import sys, math
sys.path.insert(0,__import__('os').path.dirname(__file__))
from comprobacion_validez import factor, sqf_small
a=int(sys.argv[1]); V=int(sys.argv[2]); f=sys.argv[3]
K=int(sys.argv[4]) if len(sys.argv)>4 else 0; MM=int(sys.argv[5]) if len(sys.argv)>5 else 1
SQ=[sqf_small(j) for j in range(a+1)]
P=[p for p in range(2,1001) if all(p%q for q in range(2,int(p**.5)+1))]
cands=[]; clean=[]
for l in open(f):
    if not l.startswith('UNREFUTED'): continue
    t=int(l.split()[1][2:]); (cands if 'unknown=0 ;' not in l else clean).append(t)
def refute(t):
    # non-squarefree j first: a witness is j+t squarefree
    for j in range(1,a+1):
        if SQ[j]: continue
        n=j+t
        if any(n%(p*p)==0 for p in P): continue
        fs=factor(n)
        if all(e==1 for e in fs.values()): return ('B',j)
    for j in range(1,a+1):
        if not SQ[j]: continue
        fs=factor(j+t)
        if any(e>=2 for e in fs.values()): return ('A',j)
    return None
bad=[]; nA=nB=0
cands=cands[K::MM]
for t in cands:
    r=refute(t)
    if r is None: bad.append(t)
    elif r[0]=='A': nA+=1
    else: nB+=1
# the clean ones: must be exactly V, and V must not be refutable
cl_ok = clean==[V] and refute(V) is None
print(f"a={a} part={K}/{MM} unknown={len(cands)} refuted_by_full_factorization: typeB={nB} typeA={nA} NOT_REFUTED={len(bad)} {bad[:5]} ; clean==[V] and V unrefutable: {cl_ok}", flush=True)
