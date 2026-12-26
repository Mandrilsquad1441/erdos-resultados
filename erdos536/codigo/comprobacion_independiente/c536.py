# Coordinator's independent check for #536: sizes of the recursive sets, the exponent c*, and the counterexample to the "top half" claim.
from math import isqrt, gcd, log
import sys
sys.setrecursionlimit(10000)
def sieve(n):
    s=bytearray([1])*(n+1); s[0]=s[1]=0
    for i in range(2,isqrt(n)+1):
        if s[i]: s[i*i::i]=bytearray(len(range(i*i,n+1,i)))
    return s
LIM=10**6; S=sieve(LIM)
pi=[0]*(LIM+1)
for i in range(1,LIM+1): pi[i]=pi[i-1]+S[i]
memo={}
def E(M):            # size of the recursive set; base {1..M} for M<=5
    if M<=5: return M
    if M in memo: return memo[M]
    tot=0; lo=isqrt(M)      # primes P with P*P > M, i.e. P > isqrt(M) unless M is a square of a prime handled by P*P>M
    P=lo+1
    # group primes by q = M//P
    while P<=M:
        q=M//P; hi=M//q
        cnt=pi[hi]-pi[P-1]
        tot+=cnt*E(q); P=hi+1
    memo[M]=tot; return tot
for N in (6,10,100,656,1000,2000,3000,10**4,10**5,10**6): print(N,E(N))
# c*: I(c)=int_{1/2}^1 (1-t)^(-c) dt/t ; substitute s=1-t: int_0^{1/2} s^(-c)/(1-s) ds = sum_k int_0^{1/2} s^(k-c) ds = sum_k (1/2)^(k+1-c)/(k+1-c)
def I(c): return sum(0.5**(k+1-c)/(k+1-c) for k in range(200))
lo,hi=0.0,0.9
for _ in range(100):
    m=(lo+hi)/2
    if I(m)<1: lo=m
    else: hi=m
print('I(0)=',I(0),'log2=',log(2),' c*=',lo)
# crude numerical double-check of I by midpoint rule in s with substitution s=u^(1/(1-c)) to remove the singularity
def I2(c,n=200000):
    a=1/(1-c); tot=0.0; U=0.5**(1-c)
    for i in range(n):
        u=(i+0.5)*U/n; s=u**a
        tot+= a/(1-s)            # s^(-c) ds = a du  (since s=u^a, ds = a u^(a-1) du, s^-c = u^(-ac), a-1-ac = a(1-c)-1 = 0)
    return tot*U/n
print('I2(c*)=',I2(lo))
L=lambda a,b:a*b//gcd(a,b)
print('870,899,930 lcms:',L(870,899),L(899,930),L(870,930))
