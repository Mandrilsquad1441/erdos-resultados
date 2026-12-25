# pick.py FILE NPUB COUNT SEED: print sample n for the independent direct check: every record n above NPUB,
# every n just before/at a change of a(n) is NOT included (too many); plus COUNT pseudo-random n in (NPUB, NMAX].
import sys, random
rows=[tuple(map(int,l.split())) for l in open(sys.argv[1])]; npub=int(sys.argv[2]); cnt=int(sys.argv[3]); random.seed(int(sys.argv[4]))
best=0; rec=[]
for n,a,s in rows:
    if a>best:
        best=a
        if n>npub: rec.append(n)
nmax=rows[-1][0]
smp=sorted(set(rec+[nmax]+random.sample(range(npub+1,nmax+1),cnt)))
print(" ".join(map(str,smp)))
