# Python reference for the fixed-j search of s779c (used as a control, j = 30, 40 <= n <= 70).
# usage: python3 ref779_fixedj.py plist_out.txt nsearch_out.txt
# (1) recomputes the list of k <= 200000 with p = Q_30 k + 1 a strong probable prime to the bases
#     p_31..p_38 with some base giving a^((p-1)/2) = -1 (same rule as s779c plist), and compares;
# (2) for each n, the first k of that list with N = P_n + p a strong probable prime to p_31, p_32.
import sys, math
def primes(m):
    s=bytearray([1])*(m+1); s[0]=s[1]=0
    for i in range(2,int(m**0.5)+1):
        if s[i]: s[i*i::i]=bytearray(len(s[i*i::i]))
    return [i for i in range(m+1) if s[i]]
PR=primes(2000)
j=30; Q=math.prod(PR[:j])
def sprp(x,a):
    """0: composite witness, 1: passes, 2: passes with a^((x-1)/2) = -1"""
    d=x-1;s=0
    while d%2==0: d//=2;s+=1
    y=pow(a,d,x)
    if y==1: return 1
    if y==x-1: return 2 if s==1 else 1
    for r in range(1,s):
        y=y*y%x
        if y==x-1: return 2 if r==s-1 else 1
        if y==1: return 0
    return 0
mine=[]
for k in range(1,200001):
    p=Q*k+1
    if pow(PR[j],p-1,p)!=1: continue
    eu=0; ok=True
    for t in range(8):
        r=sprp(p,PR[j+t])
        if r==0: ok=False;break
        if r==2:
            eu=1
            if t>=3: break
    if ok and eu: mine.append(k)
got=[int(l) for l in open(sys.argv[1])]
print("plist: C",len(got),"Python",len(mine),"identical",got==mine)
out=[]
for n in range(40,71):
    P=math.prod(PR[:n])
    for k in mine:
        N=P+Q*k+1
        if sprp(N,PR[j]) and sprp(N,PR[j+1]): out.append("%d %d %d"%(n,j,k)); break
    else: out.append("%d %d NONE"%(n,j))
gotn=[l.strip() for l in open(sys.argv[2])]
print("nsearch: identical",out==gotn,"records",len(out))
