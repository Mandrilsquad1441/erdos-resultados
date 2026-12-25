# baseline.py : best value derivable from public material for each n (20..72)
#  (1) tabulated: OEIS A402951 (n<=19), HaogeBob m_best (15..50), rolottr (43,44,49,51..60), Aleznox (20)
#  (2) HaogeBob Prop. A/B with ex(N;C4) from OEIS A006855 (N<=40): A: n=2N, 4e+N ; B: n=2N+1, 4e+2N
#  (3) HaogeBob Prop. C on explicit graphs: ER_2, ER_3, ER_4, ER_5, ER_5 minus k vertices, ER_5 plus vertices
#  (4) K2 v tK5: n=5t+2, 20t+1
#  closure: v(n+1) >= v(n)+2 ; for explicit graphs also v(n-1) >= m - mindeg (iterated greedily)
import json, glob, sys, os
Z='<scratch>/lanes/Z15'
exC4=[0,1,3,4,6,7,9,11,13,16,18,21,24,27,30,33,36,39,42,46,50,52,56,59,63,67,71,76,80,85,90,92,96,102,106,110,113,117,122,127]
ex=lambda N: exC4[N-1]
oeis=[0,1,3,6,10,15,21,23,27,31,35,41,45,50,55,60,65,71,76]
src={}
val={}
def upd(n,m,s):
    if n<1 or n>80: return
    if m>val.get(n,-1): val[n]=m; src[n]=s
for n in range(1,20): upd(n,oeis[n-1],'OEIS A402951')
def load(fn):
    tok=open(fn).read().split(); n,m=int(tok[0]),int(tok[1])
    E=[(int(tok[2+2*k]),int(tok[3+2*k])) for k in range(m)]
    return n,E
explicit=[]
for n in range(15,51):
    d=json.load(open(f'{Z}/pub/haoge/m_best_n{n}.json')); explicit.append((n,[tuple(e) for e in d['graph']],'HaogeBob'))
for f in glob.glob(f'{Z}/pub/rolottr/*.json'):
    d=json.load(open(f)); explicit.append((d['n'],[tuple(e) for e in d['edges']],'rolottr'))
for f in glob.glob(f'{Z}/struct/famC_*.txt'):
    n,E=load(f); explicit.append((n,E,'Prop.C '+os.path.basename(f).split('_n')[0]))
for N in range(2,41):
    upd(2*N,4*ex(N)+N,f'Prop.A ex({N};C4)'); upd(2*N+1,4*ex(N)+2*N,f'Prop.B ex({N};C4)')
for t in range(1,16): upd(5*t+2,20*t+1,'K2vtK5')
for n,E,s in explicit:
    upd(n,len(E),s)
    # iterated min-degree deletion
    adj={}
    for u,v in E: adj.setdefault(u,set()).add(v); adj.setdefault(v,set()).add(u)
    V=set(range(n)); m=len(E); k=0
    while len(V)>8 and k<12:
        x=min(V,key=lambda i: len(adj.get(i,set())&V))
        m-=len(adj.get(x,set())&V); V.discard(x); k+=1
        upd(len(V),m,f'{s} minus {k} vertices')
# closure upward (+2 per vertex)
for n in range(2,81):
    if n-1 in val and val[n-1]+2>val.get(n,-1): upd(n,val[n-1]+2,f'({src[n-1]}) + vertex of degree 2')
if __name__=='__main__':
    lo,hi=int(sys.argv[1]),int(sys.argv[2])
    for n in range(lo,hi+1): print(n,val[n],src[n])
