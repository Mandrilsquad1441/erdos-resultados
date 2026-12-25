# coordinator's own check for #155 (written without reading the lane's verify155.py).
# For a 2-row difference triangle set (two rulers), check the DTS property, then try every placement as a pair (B, C):
# each row in either orientation, either row as B, any relative shift; keep the ordered ones (b_i <= c_i for all i)
# and report the smallest span max(B u C) - min(B u C) and the placements reaching a given span.
import sys, itertools
def is_dts(rows):
    d=[b-a for r in rows for a,b in itertools.combinations(r,2)]
    return len(d)==len(set(d)) and all(x>0 for x in d)
def refl(r): L=max(r); return sorted(L-x for x in r)
def placements(R,Q):
    out=set()
    for X,Y in ((R,Q),(Q,R)):
        for B in (X,refl(X)):
            for C0 in (Y,refl(Y)):
                for t in range(-200,201):
                    C=[c+t for c in C0]
                    if all(b<=c for b,c in zip(B,C)):
                        lo=min(B[0],C[0]); out.add((max(B[-1],C[-1])-lo, tuple(b-lo for b in B), tuple(c-lo for c in C)))
    return out
EX={'(2,8) ej. 1':([0,10,15,29,45,51,77,85,94],[0,1,3,24,28,61,74,81,92]),
    '(2,8) ej. 2':([0,14,16,22,34,43,62,79,94],[0,4,7,37,42,68,81,91,92]),
    '(2,9) unico':([0,4,13,45,46,69,94,109,116,121],[0,3,19,21,29,57,87,101,107,118])}
for name,(R,Q) in EX.items():
    P=placements(R,Q); mn=min(p[0] for p in P)
    print(name,'DTS:',is_dts([R,Q]),'scope',max(R[-1],Q[-1]),'| min span of an ordered placement:',mn)
    for p in sorted(P):
        if p[0]<=max(mn,94) : print('   span',p[0],'B=',list(p[1]),'C=',list(p[2]))
# negative controls: break each property once
bad=[[0,10,15,29,45,51,77,85,94],[0,1,3,24,28,61,74,81,93]]
print('control (changed last mark 92->93) DTS:',is_dts(bad))
print('control (ruler with repeated difference) DTS:',is_dts([[0,1,2],[0,4,9]]))
