# Checks x_{2k+1} = u_k v_k with exact integers for -200 <= k < 200 (two-sided sequence),
# and x_{-1} = 2q-1.
import sys
sys.path.insert(0,'.')
from terms import q, uv
K=401
x={0:1+q*q,1:q*q+2*q}
for n in range(2,K+1): x[n]=x[n-1]+x[n-2]
for n in range(-1,-K-1,-1): x[n]=x[n+2]-x[n+1]
for k in range(-200,200):
    u,v=uv(2*k+1); assert u*v==x[2*k+1], k
assert x[-1]==2*q-1 and x[-3]==-(q-1)*(q-3)
print("identity x_{2k+1}=u_k v_k holds for -200<=k<200; x_-1=2q-1; x_-3=-(q-1)(q-3); 379 | 2q-1:",(2*q-1)%379==0)
