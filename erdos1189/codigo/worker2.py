# worker2.py -- resolve candidate k-sets: reducible (covering proper subset found, certificate),
# irreducible (covers; every deletion non-coverable by coverA), or non-coverable (coverA).
import sys, json, time, os
exec(open('<scratch>/lanes/W12-03/driver.py').read().split('def main')[0])
os.environ['NODELIM']=sys.argv[3] if len(sys.argv)>3 else '200000'
class OracleP(Oracle):
    def q(s,M):
        s.p.stdin.write(' '.join(map(str,sorted(M)))+'\n'); s.p.stdin.flush()
        line=s.p.stdout.readline().strip(); head,nodes=line.split('|'); tok=head.split()
        if tok[0]=='1':
            pairs=[tuple(map(int,t.split(':'))) for t in tok[1:]]
            assert verify_cover(pairs) and set(m for m,a in pairs)<=set(M)
            return True,pairs
        return (None if tok[0]=='?' else False),None
cands=[list(map(int,l.split())) for l in open(sys.argv[1]) if l.strip()]
out=open(sys.argv[2],'a')
A=Oracle(HERE+'src/coverA'); Pq=OracleP(HERE+'src/coverP')
known=[]
for fn in sys.argv[4:]:
    for l in open(fn):
        if l.strip(): known.append(frozenset(int(t.split(':')[0]) for t in l.split()))
for M in cands:
    M=frozenset(M)
    if any(b<M for b in known): continue
    t0=time.time(); red=None
    dels=sorted(M,reverse=True)
    for d in dels:                       # quick search for a covering deletion
        ok,w=Pq.q(M-{d})
        if ok: red=w; break
    if not red:
        res={}
        for d in dels:                   # complete test of each deletion
            ok,w,nd=A.q(M-{d}); res[d]=nd
            if ok: red=w; break
    if red:
        known.append(frozenset(m for m,a in red))
        print(json.dumps({'M':sorted(M),'reducible':red,'t':round(time.time()-t0,1)}),file=out,flush=True); continue
    ok,w=Pq.q(M)
    if ok is None:
        ok,w,nd=A.q(M)
    print(json.dumps({'M':sorted(M),('irreducible' if ok else 'noncover'):w,'delnodes':res,'t':round(time.time()-t0,1)}),file=out,flush=True)
