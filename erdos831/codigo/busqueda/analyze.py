import math, sys, itertools
x=[float(v) for v in sys.argv[1:]]
m=len(x)
phi=lambda z: math.log(2*math.cosh(z/2))
T=[]
for a in range(m):
 for b in range(a,m):
  for c in range(b,m):
   if a==b==c: continue
   T.append(((a,b,c), phi(x[a]+x[b])+phi(x[a]+x[c])+phi(x[b]+x[c])))
T.sort(key=lambda t:t[1])
cls=[]
for t in T:
  if cls and abs(cls[-1][-1][1]-t[1])<1e-9: cls[-1].append(t)
  else: cls.append([t])
print("classes",len(cls))
for c in cls:
  if len(c)>1: print([ ''.join(map(str,t[0])) for t in c], ["%.3e"%(t[1]-c[0][1]) for t in c])
# admissibility margins
mn=min(abs(x[i]-x[j]) for i in range(m) for j in range(i+1,m))
q=[]
for comb in itertools.combinations_with_replacement(range(m),4):
  if max(comb.count(i) for i in comb)>2: continue
  q.append(abs(sum(x[i] for i in comb)))
print("min |xi-xj|",mn," min |4-sum|",min(q))
print("u=",[math.exp(v) for v in x])
