# verify_min.py : re-check, with certpy only (no list files), each claimed decade minimiser:
#   f(m0) is prime (Lucas certificate), f(m) composite for m0<m<=n (explicit witness),
#   f(n) < 2 f(m0)  => F(n) = f(m0) by Lemma 1; and prints F(n)/n^d as an exact fraction.
import sys
import os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from certpy import is_prime, composite_witness, factor
from fractions import Fraction
POL={1:(lambda m:m*m+1,2),2:(lambda m:m*m+m+1,2),3:(lambda m:m*m+2,2),4:(lambda m:m**3+2,3),5:(lambda m:m**4+1,4)}
claims=[l.split() for l in open(sys.argv[1]) if l.strip() and not l.startswith('#')]
allok=True
for c in claims:
    id_,n,m0=map(int,c[:3]); num,den=map(int,c[3].split('/'))
    f,d=POL[id_]
    if n<=2000:   # small n: F(n) by complete factorisation of every f(m), m<=n
        Fn=max(max(factor(f(m))) for m in range(1,n+1))
        ok= max(factor(f(m0)))==Fn
        fr=Fraction(Fn,n**d)
    else:
        ok=is_prime(f(m0))
        for m in range(m0+1,n+1):
            w=composite_witness(f(m))
            if w is None: ok=False; print('  no composite witness for m=',m)
        ok&= f(n)<2*f(m0)
        fr=Fraction(f(m0),n**d)
    ok&= fr==Fraction(num,den)
    print('id=%d n=%d m=%d  F(n)/n^%d=%s  %s'%(id_,n,m0,d,fr,'OK' if ok else 'FAIL'))
    allok&=ok
print('ALL OK' if allok else 'SOME FAIL')
