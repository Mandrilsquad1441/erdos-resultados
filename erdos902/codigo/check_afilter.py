# Literal re-computation of bick's fp-mode A-filter: for given B, C (residue masks) the admissible A are exactly those for
# which every 4-set containing (0,0), with at least one orbit-1 vertex and without oo, has a dominator in the whole tournament.
import sys, random, subprocess, itertools
m=int(sys.argv[1]); trials=int(sys.argv[2]); exe=sys.argv[3]; random.seed(int(sys.argv[4]) if len(sys.argv)>4 else 1)
h=(m-1)//2
def tset(bits): return sum(1<<s if bits>>(s-1)&1 else 1<<(m-s) for s in range(1,h+1))
allA=[tset(a) for a in range(1<<h)]
for _ in range(trials):
    B=tset(random.randrange(1<<h)); C=random.randrange(1<<m)
    out=subprocess.run([exe,str(m),'4','fp','adm=%x,%x'%(B,C)],capture_output=True,text=True).stdout.split()
    got=set(int(t,16) for t in out[1:])
    exp=set()
    for A in allA:
        V=[(i,0) for i in range(m)]+[(i,1) for i in range(m)]+['oo']
        def arc(u,v):
            if u=='oo': return v[1]==0
            if v=='oo': return u[1]==1
            (i,a),(j,b)=u,v; d=(j-i)%m
            if a==0 and b==0: return bool(A>>d&1)
            if a==1 and b==1: return bool(B>>d&1)
            if a==0 and b==1: return bool(C>>d&1)
            return not (C>>((i-j)%m)&1)
        ok=True
        others=[v for v in V if v!=(0,0) and v!='oo']
        for T in itertools.combinations(others,3):
            if not any(v[1]==1 for v in T): continue
            S=((0,0),)+T
            if not any(all(arc(v,s) for s in S) for v in V if v not in S): ok=False; break
        if ok: exp.add(A)
    assert got==exp, (B,C,len(got),len(exp))
print('afilter literal check OK', m, trials)
