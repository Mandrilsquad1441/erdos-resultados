import sys
sys.setrecursionlimit(10000)
def alpha_le(N,E,bound):
    # is alpha(Cay(Z_N,E)) <= bound ?  search independent set containing 0 of size bound+1
    full=(1<<N)-1
    def rot(m,v): return ((m<<v)|(m>>(N-v)))&full
    Em=0
    for d in E: Em|=1<<d
    def rec(cand,need):
        if need==0: return True
        while cand:
            if bin(cand).count('1')<need: return False
            v=(cand&-cand).bit_length()-1
            cand&=cand-1
            if rec(cand&~rot(Em,v),need-1): return True
        return False
    cand=full&~Em&~1
    return not rec(cand,bound)
def test(N,S,n):
    S=set(S)
    if any((-x)%N in S for x in S) or 0 in S: return False
    if any((a+b)%N in S for a in S for b in S): return False
    E=S|{(-x)%N for x in S}
    return alpha_le(N,E,n-1)
if __name__=="__main__":
    for m in range(2,9):
        n=2*m; N=3*m+(m-1)*(2*m+3)
        steps=[3]*m+[2*m+3]*(m-1)
        good=[]
        for a in range(N):
            S=[];x=a
            for s in steps: S.append(x%N); x+=s
            if len(set(S))==len(S) and test(N,S,n): good.append(sorted(S))
        print("m=%d n=%d N=%d: %d good starts"%(m,n,N,len(good)), good[:1], flush=True)
