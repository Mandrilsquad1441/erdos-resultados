import re,sys,glob
ext={}; nonef={}
for f in sorted(glob.glob('cross_new*.txt')):
    for l in open(f):
        m=re.match(r'k=(\d+) n=(\d+) N=(\d+) .*AGREE extremal=(\d+)',l)
        if m: ext[(int(m[1]),int(m[2]))]=(int(m[3]),int(m[4]))
        m=re.match(r'k=(\d+) n=(\d+) N=(\d+) .*AGREE none',l)
        if m: nonef[(int(m[1]),int(m[2]))]=int(m[3])
rows={}
for l in open('table_all.txt'):
    p=l.split(); k,n,g=map(int,p[:3]); rows[(k,n)]=(g,p[3:])
# every row must be certified by both programs at g-1 (none) and g (extremal>0)
for (k,n),(g,w) in rows.items():
    assert ext[(k,n)][0]==g and ext[(k,n)][1]>0, (k,n)
    assert n==1 or nonef[(k,n)]==g-1, (k,n)
ks=sorted({k for k,n in rows}); nmax=max(n for k,n in rows)
triv=lambda k,n: n*(n+1)//2<=k-2
T=sum(1 for (k,n) in rows if triv(k,n)); 
print('<!-- total %d trivial %d nontrivial %d -->'%(len(rows),T,len(rows)-T))
print('| $k$ \\ $n$ | '+' | '.join(str(n) for n in range(1,nmax+1))+' |'); print('|---|'+'---|'*nmax)
for k in ks:
    cells=[]
    for n in range(1,nmax+1):
        if (k,n) in rows: cells.append(('%d°' if triv(k,n) else '**%d**')%rows[(k,n)][0])
        else: cells.append('—')
    print('| %d | '%k+' | '.join(cells)+' |')
print('@@SPLIT@@')
print('| $k$ | $n$ | $g_k(n)$ | extremales | un conjunto extremal |'); print('|---|---|---|---|---|')
for (k,n) in sorted(rows):
    g,w=rows[(k,n)]
    if triv(k,n): continue
    print('| %d | %d | %d | %d | %s |'%(k,n,g,ext[(k,n)][1],' '.join(w)))
