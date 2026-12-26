# Merge partial outputs, compare program A with program B, print the table.
# usage: python3 -I merge.py X outdir A_c_parts... -- A_p_parts... -- B_c_parts...
import sys, numpy as np, math
X=int(sys.argv[1]); out=sys.argv[2]
groups=[[]]
for a in sys.argv[3:]:
    if a=='--': groups.append([])
    else: groups[-1].append(a)
def tot(fs):
    t=np.zeros(X+1,dtype=np.uint64)
    for f in fs:
        v=np.fromfile(f,dtype=np.uint32); assert len(v)==X+1; t+=v
    return t
cA=tot(groups[0]); pA=tot(groups[1])
if len(groups)>2 and groups[2]:
    cB=tot(groups[2])
    print("program A vs program B, per-n counts c(n), n=1..%d: %s"%(X,"IDENTICAL" if np.array_equal(cA,cB) else "DIFFERENT"))
assert cA.max()<2**32
cA.astype(np.uint32).tofile(out+'/c_unordered_1e7.u32')
pA.astype(np.uint32).tofile(out+'/p_unordered_1e7.u32')
S=2*np.cumsum(cA); P=2*np.cumsum(pA)
pts=[10,100,1000,10**4,10**5,2*10**5,5*10**5]+[k*10**6 for k in range(1,11)]
with open(out+'/tabla_S.txt','w') as f:
    f.write("# x  S(x)  P(x)  S/x  S/(x log x)  P/x   (S, P: ordered pairs; P: gcd(a,b)=1)\n")
    for x in pts:
        if x<=X:
            line="%d %d %d %.6f %.6f %.6f"%(x,S[x],P[x],S[x]/x,S[x]/(x*math.log(x)),P[x]/x)
            f.write(line+"\n"); print(line)
with open(out+'/S_cada_10000.txt','w') as f:
    f.write("# x S(x) P(x)\n")
    for x in range(10000,X+1,10000): f.write("%d %d %d\n"%(x,S[x],P[x]))
print("max c(n):",int(cA.max()),"at n=",int(cA.argmax()),"; zeros of c(n) for n<=X:",int(np.count_nonzero(cA[1:]==0)), "; last n with c(n)=0:", int(np.nonzero(cA[1:]==0)[0].max()+1))
