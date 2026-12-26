# driver.py -- search for m(k) (least largest modulus of an irreducible covering set of size k)
# lane W12-03.  Uses coverA (C) as the coverability oracle.  Every covering claim is
# re-verified here on a full period; non-covering claims are recorded for re-checking by coverB.
import sys, subprocess, json, time
from math import lcm
from itertools import combinations
HERE='<scratch>/lanes/W12-03/'
def factors(n):
    out=[];p=2
    while p*p<=n:
        if n%p==0:
            q=1
            while n%p==0: n//=p; q*=p
            out.append((p,q))
        p+=1
    if n>1: out.append((n,n))
    return out
def universe(x):
    ds=tuple(range(2,x))
    while True:
        bad=next((q for p,q in factors(lcm(*ds)) if sum(d%q==0 for d in ds)<p),None)
        if bad is None: return ds
        ds=tuple(d for d in ds if d%bad)
def topcount_ok(M):
    n=lcm(*M)
    return all(sum(d%q==0 for d in M)>=p for p,q in factors(n))
def verify_cover(pairs):
    L=lcm(*[m for m,a in pairs]); cov=bytearray(L)
    for m,a in pairs:
        cov[a%m::m]=b'\x01'*len(range(a%m,L,m))
    return all(cov)
class Oracle:
    def __init__(s,exe): s.p=subprocess.Popen([exe],stdin=subprocess.PIPE,stdout=subprocess.PIPE,text=True,bufsize=1)
    def q(s,M):
        s.p.stdin.write(' '.join(map(str,sorted(M)))+'\n'); s.p.stdin.flush()
        line=s.p.stdout.readline().strip(); head,nodes=line.split('|')
        tok=head.split()
        if tok[0]=='1':
            pairs=[tuple(map(int,t.split(':'))) for t in tok[1:]]
            assert verify_cover(pairs), ('bad witness',M,line)
            assert set(m for m,a in pairs)<=set(M)
            return True,pairs,int(nodes)
        return False,None,int(nodes)
def main():
    k=int(sys.argv[1]); xmax=int(sys.argv[2]); state=sys.argv[3]
    try: st=json.load(open(state))
    except Exception: st={'covers':[],'noncover':[],'irred':{}}
    covers=[frozenset(m for m,a in c) for c in st['covers']]
    # public covering sets used as blockers (re-verified)
    for fn in ['dl1189/experiments_blockers.txt','dl1189/experiments_upper.txt']:
        for row in open(HERE+fn):
            pairs=[tuple(map(int,t.split(':'))) for t in row.split()]
            assert verify_cover(pairs)
            if frozenset(m for m,a in pairs) not in covers:
                st['covers'].append(pairs); covers.append(frozenset(m for m,a in pairs))
    noncov=set(frozenset(m) for m in st['noncover'])
    A=Oracle(HERE+'src/coverA')
    log=open(HERE+'runs/driver_k%d.log'%k,'a')
    def P(*a):
        print(*a,flush=True); print(*a,file=log,flush=True)
    for x in range(2,xmax+1):
        U=universe(x+1)
        if x not in U or len(U)<k: continue
        rest=[d for d in U if d!=x]
        nc=0; found=None; tot=0; kill_top=0; kill_blk=0
        for c in combinations(rest,k-1):
            M=frozenset(c)|{x}; tot+=1
            if not topcount_ok(M): kill_top+=1; continue
            if any(b<M for b in covers): kill_blk+=1; continue
            if M in noncov: continue
            t0=time.time()
            ok,w,nodes=A.q(M)
            if not ok:
                noncov.add(M); st['noncover'].append(sorted(M)); nc+=1
                P('  noncover',sorted(M),nodes,'%.1fs'%(time.time()-t0)); json.dump(st,open(state,'w')); continue
            # covering: test deletions
            red=False
            for d in sorted(M,reverse=True):
                D=M-{d}
                ok2,w2,n2=A.q(D)
                if ok2:
                    st['covers'].append(w2); covers.append(frozenset(m for m,a in w2)); red=True
                    P('  reducible via',sorted(frozenset(m for m,a in w2)),'(%d mods)'%len(w2)); break
            json.dump(st,open(state,'w'))
            if not red:
                found=(sorted(M),w); st['irred'][str(k)]={'x':x,'set':sorted(M),'cover':w}
                json.dump(st,open(state,'w'))
                P('IRREDUCIBLE k=%d x=%d'%(k,x),sorted(M),'%.1fs'%(time.time()-t0)); break
        P('k=%d x=%d |U|=%d subsets=%d kill_top=%d kill_blocker=%d noncover=%d found=%s'%(k,x,len(U),tot,kill_top,kill_blk,nc,bool(found)))
        if found: break
main()
