import sys
from collections import defaultdict
from fractions import Fraction as F
d0=int(sys.argv[2])
cells=defaultdict(list)
for line in open(sys.argv[1]):
    t=line.split()
    typ=t[0]; d,K,M,g=map(int,t[1:5])
    cK=K>>(d-d0); cM=M>>(d-d0)
    cells[(cK,cM)].append((typ,d,K,M,g))
full=0; const=0; uncert_cells=0; area_unc=F(0); vals=defaultdict(F)
maxdepth_cert=defaultdict(int)
for c,L in cells.items():
    if any(x[0]=='U' for x in L):
        uncert_cells+=1
        for x in L:
            if x[0]=='U': area_unc+=F(1,4**x[1])
    else:
        full+=1
        gs=set(x[4] for x in L)
        if len(gs)==1: const+=1
    for x in L:
        if x[0]=='L': vals[x[4]]+=F(1,4**x[1])
print("coarse cells",len(cells),"fully certified",full,"constant",const,"with uncertified parts",uncert_cells)
print("uncertified area",float(area_unc),"(unit square area 1 if region is the unit square at d0)")
tot=sum(vals.values())
print("certified area",float(tot), "distinct G values", len(vals))
ks=sorted(vals)
for k in ks[:30]: print(k, float(vals[k]*4**d0), "coarse-cell-units")
