# Erdos 689 -- compares the outputs of bbA and bbB line by line.
# usage: python3 -I compara.py A_output B_output
# Checks: same list of n, every verdict INFEASIBLE, and identical numbers of surviving nodes at every depth.
# (bbA tests the bound at the root too; when it cuts there it prints "0 (cut at the root ...)",
#  which corresponds to bbB's "1 1": the root is stored and none of its children survives.)
import sys
def parse(fn,isA):
    d={}
    for line in open(fn):
        t=line.split()
        if not t: continue
        n=int(t[0]); assert True; verdict=t[2]; L=int(t[1])
        if isA and "root" in line: levels=[1]
        else: levels=[int(v) for v in t[4:]]
        d[n]=(verdict,levels,L)
    return d
A=parse(sys.argv[1],True); B=parse(sys.argv[2],False)
assert sorted(A)==sorted(B), "different sets of n"
bad=0; tot=0; mx=0
for n in sorted(A):
    if A[n][0]!="INFEASIBLE" or B[n][0]!="INFEASIBLE": bad+=1; print("not infeasible:",n,A[n][0],B[n][0])
    if A[n][1]!=B[n][1]: bad+=1; print("node counts differ:",n,A[n][1],B[n][1])
    if A[n][2]!=B[n][2]: bad+=1; print("different n for m =",n)
    tot+=sum(A[n][1]); mx=max(mx,len(A[n][1])-1)
ns=sorted(A)
print("values of m compared: %d (from %d to %d); all INFEASIBLE in both: %s; per-depth node counts identical: %s; total nodes %d; deepest level reached: %d primes"
      %(len(ns),ns[0],ns[-1],bad==0,bad==0,tot,mx))
sys.exit(1 if bad else 0)
