# Ma-Zhao (arXiv:2612.29241) k=5 template at small n: classes X1,X2,X3,Y1,P,Q,S,U2,V2,Z2,U3,V3,Z3.
# score = (#mono triples of R) - |X1||X2||X3|  (the triples X1X2X3 are removed from the Turan system)
import random,sys,time
N=int(sys.argv[1]); secs=float(sys.argv[2]); seed=int(sys.argv[3]) if len(sys.argv)>3 else 1
random.seed(seed)
names=['X1','X2','X3','Y1','P','Q','S','U2','V2','Z2','U3','V3','Z3']
idx={a:i for i,a in enumerate(names)}
RED=set(); FREE=set()
def red(a,b): RED.add((idx[a],idx[b])); RED.add((idx[b],idx[a]))
def free(a,b): FREE.add((idx[a],idx[b])); FREE.add((idx[b],idx[a]))
X=['X1','X2','X3']; Y={1:['Y1'],2:['U2','V2'],3:['U3','V3']}; Z={1:['P','Q','S'],2:['Z2'],3:['Z3']}
W={i:Y[i]+Z[i] for i in (1,2,3)}
for a in X:
    for b in X: red(a,b)            # within X (incl. same class)
for a in ['Y1','Q','S']: red(a,a)
for i in (1,2,3):
    for y in Y[i]: red('X%d'%i,y)
    for j in (1,2,3):
        if j!=i:
            for z in Z[i]: red('X%d'%j,z)
for z in Z[1]:
    for w in W[2]+W[3]: red(z,w)
for y in Y[2]:
    for z in Z[3]: red(y,z)
for z in Z[2]:
    for y in Y[3]: red(z,y)
for b in ['Q','S']: red('P',b)
for i in (2,3):
    for b in ['U%d'%i]+Z[i]: red('V%d'%i,b)
free('Y1','Q'); free('Q','S'); free('U2','Z2'); free('U3','Z3')
FREEONLY=FREE-RED
def build(sz):
    cls=[]; 
    for c,s in enumerate(sz): cls+= [c]*s
    n=len(cls); A=[[0]*n for _ in range(n)]; fr=[]
    for i in range(n):
        for j in range(i+1,n):
            p=(cls[i],cls[j])
            if p in FREEONLY: fr.append((i,j))
            elif p in RED: A[i][j]=A[j][i]=1
    return cls,A,fr
def score(sz,tries=3):
    cls,A,fr=build(sz); n=len(cls); D=(n-1)/2.0
    best=None
    for t in range(tries):
        for (i,j) in fr:
            v=random.randint(0,1); A[i][j]=A[j][i]=v
        deg=[sum(r) for r in A]
        imp=True
        while imp:
            imp=False
            random.shuffle(fr)
            for (i,j) in fr:
                # flipping changes deg i, j by +-1
                dlt=1 if A[i][j]==0 else -1
                old=(deg[i]-D)**2+(deg[j]-D)**2; new=(deg[i]+dlt-D)**2+(deg[j]+dlt-D)**2
                if new<old: A[i][j]=A[j][i]=1-A[i][j]; deg[i]+=dlt; deg[j]+=dlt; imp=True
        mixed2=sum(d*(n-1-d) for d in deg)
        mono=n*(n-1)*(n-2)//6-mixed2//2
        sc=mono-sz[0]*sz[1]*sz[2]
        if best is None or sc<best[0]: best=(sc,mono,[r[:] for r in A])
    return best
def randsz():
    while True:
        cuts=sorted(random.sample(range(1,N+13),12)); parts=[b-a-1 for a,b in zip([0]+cuts,cuts+[N+13])]
        if min(parts[:3])>=1: return parts
t0=time.time(); gbest=None
while time.time()-t0<secs:
    sz=randsz(); cur=score(sz,1)
    stall=0
    while stall<60:
        i,j=random.sample(range(13),2)
        if sz[i]==0 or (i<3 and sz[i]==1): stall+=1; continue
        s2=sz[:]; s2[i]-=1; s2[j]+=1
        c2=score(s2,1)
        if c2[0]<=cur[0]:
            if c2[0]<cur[0]: stall=0
            else: stall+=1
            sz,cur=s2,c2
        else: stall+=1
    cur=score(sz,6)
    if gbest is None or cur[0]<gbest[0]:
        gbest=(cur[0],cur[1],sz[:],cur[2]); print("best score",cur[0],"mono",cur[1],"sizes",dict(zip(names,sz)),flush=True)
        f=open("mz_best_%d.txt"%N,"w"); A=cur[2]; f.write("%d\n"%N); f.write(" ".join("%x"%sum(A[i][j]<<j for j in range(N)) for i in range(N))+"\n"); f.write("# sizes "+str(sz)+"\n"); f.close()
print("FINAL",N,gbest[0],gbest[1],gbest[2])
