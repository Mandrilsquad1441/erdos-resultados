# brute.py id M outfile : literal trial division of f(m) for m<=M (independent check, small M)
import sys, struct
id_=int(sys.argv[1]); M=int(sys.argv[2])
F={1:lambda m:m*m+1,2:lambda m:m*m+m+1,3:lambda m:m*m+2,4:lambda m:m**3+2,5:lambda m:m**4+1}[id_]
def isprime_td(n):
    if n<2: return False
    if n%2==0: return n==2
    d=3
    while d*d<=n:
        if n%d==0: return False
        d+=2
    return True
L=[m for m in range(1,M+1) if isprime_td(F(m))]
open(sys.argv[3],'wb').write(struct.pack('<%dI'%len(L),*L))
print('id',id_,'M',M,'primes',len(L))
