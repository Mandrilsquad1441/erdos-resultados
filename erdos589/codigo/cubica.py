# Collinear triples of the cubic configuration of Bitmatico (2zjdeg, section 1): points j = 0..N-1,
# {i,j,k} collinear iff i+j+k = s (mod N). Output in the input format of alpha.c: "V L", then "3 a b c".
import sys, itertools
N=int(sys.argv[1]); s=int(sys.argv[2])
T=[t for t in itertools.combinations(range(N),3) if (sum(t)-s)%N==0]
print(N,len(T))
for t in T: print(3,*t)
