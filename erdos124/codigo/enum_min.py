# minimal r-base sets (r=5): 3<=d1<..<d5, sum>=1, every proper subset <1 (equivalently: dropping the largest gives <1)
from fractions import Fraction as F
import sys
res=[]
def rec(D,s,r):
    # D chosen so far (increasing), s = sum so far (<1), need r more
    lo=(D[-1]+1) if D else 3
    if r==1:
        # last base d: s+1/(d-1)>=1  -> d-1 <= 1/(1-s)
        hi=int(1/(1-s))+1
        for d in range(lo,hi+1):
            if s+F(1,d-1)>=1: res.append(tuple(D)+(d,))
        return
    d=lo
    while True:
        t=F(1,d-1)
        if s+r*t<1: break      # even r copies of this term cannot reach 1
        if s+t<1: rec(D+[d],s+t,r-1)
        d+=1
rec([],F(0),int(sys.argv[1]))
for D in res: print(*D, sum(F(1,x-1) for x in D))
print(len(res), sum(1 for D in res if sum(F(1,x-1) for x in D)==1), max(D[-1] for D in res), file=sys.stderr)
