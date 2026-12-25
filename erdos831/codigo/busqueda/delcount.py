import math, sys, itertools
x=[float(v) for v in sys.argv[1:]]; m=len(x)
phi=lambda z: math.log(2*math.cosh(z/2))
def count(mult):
    V=[]
    for t in itertools.combinations_with_replacement(range(m),3):
        if any(t.count(i)>mult[i] for i in t): continue
        a,b,c=t; V.append(phi(x[a]+x[b])+phi(x[a]+x[c])+phi(x[b]+x[c]))
    V.sort(); n=1
    for i in range(1,len(V)):
        if V[i]-V[i-1]>1e-9: n+=1
    return n
print("full",count([2]*m))
for k in range(m):
    mult=[2]*m; mult[k]=1; print("delete one point of index",k,"->",count(mult))
