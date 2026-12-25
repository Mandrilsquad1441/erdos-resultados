# cert338.py: residue certificate for an eventually periodic set
#   A = E u {m*q+s : q>=1, s in S}   (E = finite exceptional elements, residues not in S)
# Written independently of psearch.c/anneal.c: explicit enumeration of words.
# For every residue r it prints
#   ord(r)  = least t such that r is a sum of t residues from S u E (repetition allowed,
#             at least one from S), with a witness word;
#   rord(r) = least |D|+a over subsets D of E and a>=1 such that r = sum(D) + (a residues of S),
#             with a witness; this enumerates ALL subsets D (lower bound is exhaustive).
# By the residue-lifting lemma (White, /report/338, Thm 2) these are the ordinary and
# restricted orders of A for all sufficiently large n in residue r.
import sys, itertools
def main(m,S,E):
    S=sorted(set(x%m for x in S)); Ev=list(E)
    U=[('S',s) for s in S]+[('E',e) for e in Ev]
    # ordinary: BFS over number of terms, words must contain at least one S letter
    best={}
    for t in range(1,8):
        for w in itertools.combinations_with_replacement(range(len(U)),t):
            if not any(U[i][0]=='S' for i in w): continue
            r=sum(U[i][1] for i in w)%m
            if r not in best: best[r]=(t,[U[i][1] for i in w])
        if len(best)==m: break
    # restricted: tail with a letters reaches the residues of a-fold sums of S
    def tail(a):
        out={}
        for w in itertools.combinations_with_replacement(S,a):
            out.setdefault(sum(w)%m,list(w))
        return out
    T={a:tail(a) for a in range(1,m+2)}
    rb={}
    for k in range(len(Ev)+1):
        for D in itertools.combinations(Ev,k):
            sD=sum(D)
            for a in range(1,m+2):
                for x,w in T[a].items():
                    r=(sD+x)%m; c=k+a
                    if r not in rb or c<rb[r][0]: rb[r]=(c,list(D),w)
    ordA=max(best[r][0] for r in range(m)); rordA=max(rb[r][0] for r in range(m))
    print("m=%d S=%s E=%s : ordinary order %d, restricted order %d"%(m,S,Ev,ordA,rordA))
    for r in range(m):
        t,w=best[r]; c,D,tw=rb[r]
        print("r=%2d  ord %d via %-14s  rord %2d via D=%s + tail residues %s"%(r,t,'+'.join(map(str,w)),c,D,tw if len(tw)<=8 else (str(tw[:3])+'...(%d terms)'%len(tw))))
    return ordA,rordA
if __name__=="__main__":
    m=int(sys.argv[1]); S=[int(x) for x in sys.argv[2].split(',')]; E=[int(x) for x in sys.argv[3].split(',')]
    main(m,S,E)
