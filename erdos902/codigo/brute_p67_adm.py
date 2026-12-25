# m=33: admitted-A list of both filters for P_67's (B,C) and (A0,C0); brute-force check of admitted A and of
# random non-admitted A (mixed 4-sets containing (0,0), oo excluded, dominators anywhere incl. oo)
import sys, random, subprocess, itertools
bick, alt2 = sys.argv[1], sys.argv[2]; m=33; h=16; random.seed(3)
A0,B0,C0=[int(x,16) for x in subprocess.run(['python3','-I','paley_bic.py','67'],capture_output=True,text=True).stdout.split()]
def tset(bits): return sum(1<<s if bits>>(s-1)&1 else 1<<(m-s) for s in range(1,h+1))
def adm(exe,B,C): return set(int(t,16) for t in subprocess.run([exe,'33','4','fp','adm=%x,%x'%(B,C)],capture_output=True,text=True).stdout.split()[1:])
def ok(A,B,C):
    n=2*m+1; inm=[0]*n
    for i in range(m):
        for j in range(m):
            d=(j-i)%m
            if i!=j and A>>d&1: inm[j]|=1<<i
            if i!=j and B>>d&1: inm[m+j]|=1<<(m+i)
            if C>>d&1: inm[m+j]|=1<<i
            else: inm[i]|=1<<(m+j)
    for i in range(m): inm[i]|=1<<(2*m); inm[2*m]|=1<<(m+i)
    for T in itertools.combinations(range(1,2*m),3):
        if T[-1]<m: continue
        if not (inm[0]&inm[T[0]]&inm[T[1]]&inm[T[2]]): return False
    return True
for B,C in [(B0,C0),(A0,C0)]:
    a=adm(bick,B,C); b=adm(alt2,B,C); assert a==b
    sample=list(a)[:4]+[tset(random.randrange(1<<h)) for _ in range(4)]
    res=[(A in a, ok(A,B,C)) for A in sample]
    assert all(x==y for x,y in res), res
    print('B=%x C=%x: admitted %d of %d; brute force agrees on %d A (%d admitted, %d not)'%(B,C,len(a),1<<h,len(sample),sum(x for x,_ in res),sum(not x for x,_ in res)))
