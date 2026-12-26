import sys, math, itertools
sys.path.insert(0,'.')
from terms import uv
T=[-61,123,-661,719,-721,735,987,1143,1383,-1585,1799,1815,1827,1887]
X={}
for n in T:
    u,v=uv(n); X[n]=abs(u*v)
bad=[(a,b) for a,b in itertools.combinations(T,2) if math.gcd(X[a],X[b])!=1]
print("pairs",len(T)*(len(T)-1)//2,"non-coprime:",bad)
# also gcd(u,v) within each term
print("gcd(u,v):",[math.gcd(*map(abs,uv(n))) for n in T])
