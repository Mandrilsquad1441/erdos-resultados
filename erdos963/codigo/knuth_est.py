import random, sys
# Knuth estimator of number of dissociated j-subsets (DFS tree in decreasing order) of S
N=int(sys.argv[1]); K=int(sys.argv[2]); samples=int(sys.argv[3])
S=list(range(N,0,-1)); OFF=N*(K+2)
random.seed(1)
tot=[0.0]*(K+2)
for _ in range(samples):
    D=1<<OFF; start=0; w=1.0
    for d in range(K+1):
        c=[j for j in range(start,len(S)) if not (D>>(S[j]+OFF))&1]
        if not c: break
        w*=len(c); tot[d+1]+=w
        j=random.choice(c); y=S[j]; D=D|(D<<y)|(D>>y); start=j+1
print([round(t/samples) for t in tot[1:]])
