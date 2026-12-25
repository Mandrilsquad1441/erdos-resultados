# Tiny literal checker: reads sequences (one per line, numbers separated by spaces), checks
# strictly increasing positive terms and that all n(n+1)/2 segment sums are pairwise distinct.
import sys
for line in sys.stdin:
    a=[int(t) for t in line.split()]
    if not a: continue
    inc = a[0]>=1 and all(a[i]<a[i+1] for i in range(len(a)-1))
    sums=[sum(a[i:k+1]) for i in range(len(a)) for k in range(i,len(a))]
    ok = inc and len(sums)==len(set(sums))
    print("n=%d max=%d sums=%d distinct=%d %s"%(len(a),a[-1],len(sums),len(set(sums)),"VALID" if ok else "INVALID"))
