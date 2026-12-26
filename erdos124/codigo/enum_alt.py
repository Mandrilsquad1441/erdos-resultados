#!/usr/bin/env python3
# Second enumeration of minimal five-base sets, written differently from enum_min.py:
# work with u_i = d_i - 1 (2 <= u1 < u2 < u3 < u4 < u5), explicit nested loops over u1..u4 with the
# crude bounds u_j <= (6-j)/(1 - sum_{i<j} 1/u_i), and u5 ranging over all integers > u4 with
# 1/u5 >= 1 - (1/u1+..+1/u4) > 0.
from fractions import Fraction as F
out=[]
for u1 in range(2,6):
    s1=F(1,u1)
    for u2 in range(u1+1, int(4/(1-s1))+2):
        s2=s1+F(1,u2)
        if s2>=1: continue
        for u3 in range(u2+1, int(3/(1-s2))+2):
            s3=s2+F(1,u3)
            if s3>=1: continue
            for u4 in range(u3+1, int(2/(1-s3))+2):
                s4=s3+F(1,u4)
                if s4>=1: continue
                gap=1-s4                      # need 1/u5 >= gap  <=>  u5 <= 1/gap
                for u5 in range(u4+1, int(1/gap)+1):
                    assert s4+F(1,u5)>=1
                    out.append((u1+1,u2+1,u3+1,u4+1,u5+1))
out.sort()
for D in out: print(*D, sum(F(1,x-1) for x in D))
