# Coordinator's own ER_q construction; checks each #159 witness is isomorphic to ER_q minus the listed points (+ triangles).
import sys, subprocess, itertools
NA='<scratch>/tools/nauty2_8_9/labelg'
D=sys.argv[1]
def field(q):
    if q==11: return list(range(11)), (lambda a,b:(a+b)%11), (lambda a,b:(a*b)%11)
    # GF(9)=GF(3)[t]/(t^2+1); integer a+3b <-> a+b t
    def add(x,y): return ((x%3+y%3)%3)+3*((x//3+y//3)%3)
    def mul(x,y):
        a,b,c,d=x%3,x//3,y%3,y//3   # (a+bt)(c+dt)=ac-bd+(ad+bc)t
        return ((a*c-b*d)%3)+3*((a*d+b*c)%3)
    return list(range(9)),add,mul
def ER(q):
    F,add,mul=field(q)
    pts=[(1,x,y) for x in F for y in F]+[(0,1,y) for y in F]+[(0,0,1)]
    def dot(u,v):
        s=0
        for a,b in zip(u,v): s=add(s,mul(a,b))
        return s
    n=len(pts); E=[(i,j) for i in range(n) for j in range(i+1,n) if dot(pts[i],pts[j])==0]
    absol=[i for i in range(n) if dot(pts[i],pts[i])==0]
    return pts,E,absol
def g6(n,E):
    adj=set((min(u,v),max(u,v)) for u,v in E)
    bits=[1 if (i,j) in adj else 0 for j in range(1,n) for i in range(j)]
    bits+= [0]*((-len(bits))%6)
    return chr(63+n)+''.join(chr(63+int(''.join(map(str,bits[k:k+6])),2)) for k in range(0,len(bits),6))
def canon(s): return subprocess.run([NA,'-q'],input=s+'\n',capture_output=True,text=True).stdout.strip()
rows=[('C4_K19_N78',9,[0,1,2,9,10,11,18,19,20,81,82,83,90],0),('C4_K20_N82',9,[2,3,6,10,19,27,54,81,84],0),('C4_K21_N88',9,[3,6,10],0),
 ('C4_K22_N91',9,[3,6,10],1),('C4_K23_N94',9,[3,6,10],2),
 ('C4_K24_N97',11,[2,4,6,12,19,23,29,30,31,42,43,44,46,52,54,55,60,70,72,74,84,89,91,92,93,95,96,97,102,103,108,112,118,120,125,131],0),
 ('C4_K25_N104',11,[2,4,6,19,23,29,30,31,42,43,44,46,54,55,70,72,74,84,91,92,93,95,96,97,102,118,120,125,131],0),
 ('C4_K26_N111',11,[4,6,19,23,29,30,31,42,43,46,55,70,72,74,84,91,93,95,97,102,118,120],0),
 ('C4_K27_N117',11,[6,19,23,29,30,31,42,46,55,70,93,95,97,102,118,120],0),('C4_K28_N125',11,[6,19,31,42,70,95,102,120],0),
 ('C4_K29_N132',11,[19],0),('C4_K30_N135',11,[19],1)]
cache={}
for name,q,dele,ntri in rows:
    if q not in cache: cache[q]=ER(q)
    pts,E,absol=cache[q]
    keep=[i for i in range(len(pts)) if i not in set(dele)]; idx={v:k for k,v in enumerate(keep)}
    E2=[(idx[u],idx[v]) for u,v in E if u in idx and v in idx]; n=len(keep)
    for t in range(ntri): a=n+3*t; E2+= [(a,a+1),(a+1,a+2),(a,a+2)]
    n+=3*ntri
    L=open(f'{D}/{name}.txt').read().split(); nw,mw=int(L[0]),int(L[1]); Ew=[(int(L[2+2*k]),int(L[3+2*k])) for k in range(mw)]
    same=canon(g6(n,E2))==canon(g6(nw,Ew))
    extra=''
    if name=='C4_K19_N78':
        F3={0,1,2}; extra=' deleted = points with all coords in GF(3): '+str(sorted(dele)==sorted(i for i,p in enumerate(pts) if all(c in F3 for c in p)))
    if name in('C4_K21_N88','C4_K29_N132'): extra=' deleted points absolute: '+str(all(d in absol for d in dele))+f' (|conic|={len(absol)})'
    print(f'{name}: my ER_{q} minus {len(dele)} pts + {ntri} K3 -> n={n}, edges={len(E2)}; isomorphic to witness: {same}{extra}')
