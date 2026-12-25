# coordinator's own check for #709 (written without reading the lane's codigo/*).
# (1) each configuration: steps distinct, sum of layer sizes < N;
# (2) for small k: build the CRT certificate of Lemma 1 from scratch and count, by arithmetic, the integers of the
#     block B that are multiples of some modulus; check |B| > k*M and #multiples < N (Hall fails).
import sys, math
def load(path):
    k=None; P=[]
    for l in open(path):
        l=l.split(';')[0].strip()
        if not l or l.startswith('#'): continue
        if l.startswith('k='): k=int(l[2:]); continue
        b,d=map(int,l.split()[:2]); P.append((b,d))
    return k,P
def primes_upto(n): return [p for p in range(2,n+1) if all(p%q for q in range(2,int(p**.5)+1))]
def check_config(k,P):
    N=len(P); ds=[d for b,d in P]
    distinct=len(set(ds))==N
    layers=[len({b+j*d for b,d in P}) for j in range(k)]
    return N,distinct,layers,sum(layers)<N
def certificate(k,P,extra_q=0):
    ds=[d for b,d in P]; Delta=max(ds)-min(ds); h=math.prod(primes_upto(Delta))
    C=max(b-d for b,d in P)-min(b+k*d for b,d in P)
    q=0
    while True:
        T=1+q*h
        if T+h*min(ds)>=2:
            M=T+h*max(ds); L=(k+1)*T-h*C-1
            if L>k*M: break
        q+=1
    q+=extra_q; T=1+q*h
    m=[T+h*d for b,d in P]
    assert all(math.gcd(m[i],m[j])==1 for i in range(len(m)) for j in range(i+1,len(m))), 'not coprime'
    # CRT: X = -h*beta_i mod m_i
    X,mod=0,1
    for (b,d),mi in zip(P,m):
        r=(-h*b)%mi
        t=((r-X)*pow(mod,-1,mi))%mi
        X+=mod*t; mod*=mi
    assert all((X+h*b)%mi==0 for (b,d),mi in zip(P,m))
    a=max(X+h*b-mi for (b,d),mi in zip(P,m)); bb=min(X+h*b+k*mi for (b,d),mi in zip(P,m))
    lo,hi=a+1,bb-1; L=hi-lo+1; M=max(m)
    mult=set()
    for mi in m:
        x=-(-lo//mi)*mi
        while x<=hi: mult.add(x); x+=mi
    return dict(q=q,M=M,L=L,ratio=L/M,count=len(mult),N=len(P),ok=(L>k*M and len(mult)<len(P)),digitsX=len(str(X)))
D=sys.argv[1]
for f,k_cert in (('config_k2_N6_control.txt',1),('config_k3_N17.txt',1),('config_k4_N54.txt',1),('config_k5_N190.txt',1),('config_k6_N844.txt',0),('config_k7_N3654.txt',0)):
    k,P=load(D+'/'+f); N,dist,lay,defic=check_config(k,P)
    print(f'{f}: k={k} N={N} steps distinct={dist} layers={lay} points={sum(lay)} deficient={defic}')
    if k_cert:
        r=certificate(k,P); print('   certificate:',r)
# small example 2'
a=1051357561611024729032257433130136079; A=list(range(257,338,5))
blk=range(a+1,a+1028)
cnt=len({x for x in blk if any(x%mm==0 for mm in A)})
print('example 2prime: |A|=',len(A),'block length',len(blk),'> 3*max(A)=',3*max(A),':',len(blk)>3*max(A),' multiples in block:',cnt)
