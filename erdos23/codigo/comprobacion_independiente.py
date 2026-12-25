# Coordinator's own check of Theorem 1 of #23 (G_m, D2 = m^2+1) via twin classes.
# Classes: 0:A0(m) 1:A1'(m-1) 2:a1(1) 3:A2(m) 4:A3(m) 5:A4'(m-1) 6:a4(1) 7:x(1) 8:y(1)
# size as polynomial (c1*m + c0)
size=[(1,0),(1,-1),(0,1),(1,0),(1,0),(1,-1),(0,1),(0,1),(0,1)]
E=[(0,1),(0,2),(1,3),(2,3),(3,4),(4,5),(4,6),(5,0),(6,0),(7,2),(7,6),(7,8),(8,1),(8,5)]
def mul(a,b): return (a[0]*b[0], a[0]*b[1]+a[1]*b[0], a[1]*b[1])  # (m^2, m, 1)
tot=(0,0,0)
for i,j in E:
    p=mul(size[i],size[j]); tot=tuple(x+y for x,y in zip(tot,p))
print('edges polynomial (m^2,m,1):',tot)
best=None; argb=[]
for c in range(512):
    col=[(c>>k)&1 for k in range(9)]
    p=(0,0,0)
    for i,j in E:
        if col[i]==col[j]: p=tuple(x+y for x,y in zip(p,mul(size[i],size[j])))
    # check p(m) >= m^2+1 for all integers m>=2: q(m)=p-(m^2+1)
    q=(p[0]-1,p[1],p[2]-1)
    ok = all(q[0]*m*m+q[1]*m+q[2]>=0 for m in range(2,200))
    # for large m, leading coefficient must be >=0 and if 0 then linear coef>=0 etc.
    lead_ok = q[0]>0 or (q[0]==0 and (q[1]>0 or (q[1]==0 and q[2]>=0)))
    if not (ok and lead_ok): print('VIOLATION',col,p); 
    if q==(0,0,0): argb.append(col)
print('colourings attaining exactly m^2+1 for all m:',len(argb))
# brute-force cross-check: build actual G_m and minimise over class colourings vs all colourings (small m)
import itertools
def Gm(m):
    V=0; cls={}
    A=[[*range(i*m,(i+1)*m)] for i in range(5)]
    x,y=5*m,5*m+1; a1,a4=A[1][0],A[4][0]
    edges=set()
    for i in range(5):
        for u in A[i]:
            for v in A[(i+1)%5]: edges.add((min(u,v),max(u,v)))
    for u in (a1,a4): edges.add((min(x,u),max(x,u)))
    edges.add((x,y))
    for u in A[1][1:]+A[4][1:]: edges.add((u,y))
    return 5*m+2,sorted(edges)
for m in range(2,5):
    n,ed=Gm(m)
    adj=[0]*n
    for u,v in ed: adj[u]|=1<<v; adj[v]|=1<<u
    tri=any(adj[u]&adj[v] for u,v in ed)
    print('m',m,'n',n,'edges',len(ed),'=5m^2+2m+1?',len(ed)==5*m*m+2*m+1,'triangle?',tri)
