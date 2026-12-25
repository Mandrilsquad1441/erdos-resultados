# Literal check of the witnesses from the definition (no shared code with the search programs).
# usage: check_witness.py table.txt     lines: k n g a1 a2 ... an
import sys
def has_kap(H,k):
    m=max(H)
    for x in H:
        d=1
        while x+(k-1)*d<=m:
            if all((x+j*d) in H for j in range(1,k)): return (x,d)
            d+=1
    return None
ok=True
for line in open(sys.argv[1]):
    p=line.split()
    if not p or p[0].startswith('#'): continue
    k,n,g=map(int,p[:3]); A=list(map(int,p[3:]))
    H={0}
    for a in A: H|={h+a for h in H}
    good=(len(A)==n and len(set(A))==n and min(A)>=1 and max(A)==g and has_kap(H,k) is None)
    # control: the same set must fail for k-1 or be trivially small -> just report |H|
    print('k=%d n=%d g=%d A=%s |H|=%d %s'%(k,n,g,A,len(H),'OK' if good else 'FAIL')); ok&=good
print('ALL OK' if ok else 'SOME FAIL')
