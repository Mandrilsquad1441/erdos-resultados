# all (B,C) at a small m: compare bick's and alt2's admitted-A lists, then check by brute force a sample of the
# nonempty ones (nbrute>0) or every pair (nbrute<0).  usage: scan_adm.py m bick alt2 nbrute
import sys, random, subprocess, itertools
m=int(sys.argv[1]); bick=sys.argv[2]; alt2=sys.argv[3]; nbrute=int(sys.argv[4]); h=(m-1)//2
def tset(bits): return sum(1<<s if bits>>(s-1)&1 else 1<<(m-s) for s in range(1,h+1))
allT=[tset(b) for b in range(1<<h)]
def adm(exe,B,C): return set(int(t,16) for t in subprocess.run([exe,str(m),'4','fp','adm=%x,%x'%(B,C)],capture_output=True,text=True).stdout.split()[1:])
def brute(A,B,C):
    V=[(i,0) for i in range(m)]+[(i,1) for i in range(m)]
    def arc(u,v):
        (i,a),(j,b)=u,v; d=(j-i)%m
        if a==0 and b==0: return bool(A>>d&1)
        if a==1 and b==1: return bool(B>>d&1)
        if a==0 and b==1: return bool(C>>d&1)
        return not (C>>((i-j)%m)&1)
    W=V+['oo']
    def beats(v,s):
        if v=='oo': return s[1]==0
        return arc(v,s)
    others=[v for v in V if v!=(0,0)]
    for T in itertools.combinations(others,3):
        if not any(v[1]==1 for v in T): continue
        S=((0,0),)+T
        if not any(all(beats(v,s) for s in S) for v in W if v not in S): return False
    return True
interesting=[]; npairs=0
for B in allT:
    for C in range(1<<m):
        a=adm(bick,B,C); b=adm(alt2,B,C); assert a==b,(hex(B),hex(C)); npairs+=1
        if a: interesting.append((B,C,a))
print('m=%d: %d pairs, lists identical; %d pairs with nonempty lists (sizes %s)'%(m,npairs,len(interesting),sorted(set(len(x[2]) for x in interesting))))
random.seed(1)
if nbrute<0:   # brute force on every pair (small m only), empty lists included
    sample=[(B,C,adm(bick,B,C)) for B in allT for C in range(1<<m)]
else:
    sample=random.sample(interesting,min(nbrute,len(interesting)))
for B,C,a in sample:
    exp=set(A for A in allT if brute(A,B,C)); assert exp==a,(hex(B),hex(C),len(exp),len(a))
print('brute force agrees on %d pairs (%s; all %d A each)'%(len(sample),'every pair' if nbrute<0 else 'sampled nonempty pairs',len(allT)))
