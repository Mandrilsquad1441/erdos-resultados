#!/usr/bin/env python3
# Erdos 124 (BEGL form): tail of the proof, exact integers only.
# usage: python3 -I tail_check.py k "a b c d" M [bits]
# D, k and the claimed M = T+1.  P_k(D) = multiset {d^e : d in D, e >= k}, a_1 <= a_2 <= ...
#  (2) Graham's step  a_{r+1} <= S_r - 2M + 1  is examined for every element up to the bound XA:
#        XA = (C_k+2M-1)/(sigma-1)  if sigma>1 (beyond it the step is automatic, Lemma 2),
#        XA = 10^300                if sigma=1 (beyond it a separation argument is used, Lemma 3).
#      m* := the least m such that a_{m+1} >= M and the step holds for every r >= m (up to XA).
#  (1) [if "bits" is given] for m = m*, m*+1, ... all subset sums of a_1..a_m are recomputed with Python
#      big integers until every n in [M, S_m-M] is a sum; it is checked that M-1 is not a sum.
#      (Any m >= m* with that property proves the claim: Lemma 2 of the write-up.)
import sys
from fractions import Fraction as F
k=int(sys.argv[1]); D=[int(x) for x in sys.argv[2].split()]; M=int(sys.argv[3]); dobits=len(sys.argv)>4
sigma=sum(F(1,d-1) for d in D); Ck=sum(F(d**k,d-1) for d in D); Q=Ck+2*M-1
XA = 10**300 if sigma==1 else int(Q/(sigma-1))+1
def gen():
    cur=[d**k for d in D]
    while True:
        i=min(range(len(D)),key=lambda j:cur[j]); yield cur[i]; cur[i]*=D[i]
els=[]; g=gen()
while True:
    a=next(g); els.append(a)
    if a>XA: break
# prefix sums: S[r] = a_1+...+a_r
S=[0]
for a in els: S.append(S[-1]+a)
mstar=0
for r in range(1,len(els)):          # element a_{r+1} = els[r], S_r = S[r]
    x=els[r]
    assert S[r] >= sigma*x-Ck         # Lemma 1 (sanity)
    if not (x>=M and x<=S[r]-2*M+1): mstar=r+1
# for r >= mstar all steps hold and a_{r+1} >= M
assert mstar<len(els)-1
assert all(els[r]>=M and els[r]<=S[r]-2*M+1 for r in range(mstar,len(els)))
res="mstar=%d a_mstar=%d S_mstar=%d next=%d steps_checked=%d up_to=%s"%(mstar,els[mstar-1],S[mstar],els[mstar],len(els)-mstar,("10^300" if sigma==1 else str(XA)))
if dobits:
    m=mstar
    while True:
        bits=1
        for a in els[:m]: bits|=bits<<a
        S2=S[m]
        assert bits.bit_length()==S2+1
        assert not (bits>>(M-1))&1, "M-1 is a sum"
        lo=M; hi=S2-M; seg=(bits>>lo)&((1<<(hi-lo+1))-1)
        if seg==(1<<(hi-lo+1))-1: break
        m+=1
        assert m<len(els)-1
    nonsums=M-bin(bits&((1<<M)-1)).count("1")
    res+=" py_bitset_ok m=%d S_m=%d nonsums_below_M=%d"%(m,S2,nonsums)
print("D=%s k=%d M=%d sigma=%s"%(",".join(map(str,D)),k,M,sigma),res)
