# records.py FILE [NPUB]: record values of a(n) (first n exceeding all earlier values), ratio a/log^2 n,
# value distribution above NPUB, and SHA-256 of the file.
import sys, math, hashlib, collections
fn=sys.argv[1]; npub=int(sys.argv[2]) if len(sys.argv)>2 else 0
rows=[tuple(map(int,l.split())) for l in open(fn)]
print("rows",len(rows),"n from",rows[0][0],"to",rows[-1][0],"sha256",hashlib.sha256(open(fn,'rb').read()).hexdigest())
best=0
print("records (n, a, s, a/log^2 n, s/n):")
for n,a,s in rows:
    if a>best:
        best=a
        if n>=3: print("  %d %d %d %.4f %.1f %s"%(n,a,s,a/math.log(n)**2, s/n, "NEW" if n>npub else ""))
mx=max(((a/math.log(n)**2,n,a) for n,a,s in rows if n>npub and n>=100),default=None); print("max ratio a/log^2 n for n>max(NPUB,99):",mx)
mn=min(((a/math.log(n)**2,n,a) for n,a,s in rows if n>npub and n>=100),default=None); print("min ratio:",mn)
c=collections.Counter(a for n,a,s in rows if n>npub); print("value counts for n>NPUB:",sorted(c.items()))
ch=sum(1 for i in range(1,len(rows)) if rows[i][1]!=rows[i-1][1] and rows[i][0]>npub); print("changes of a above NPUB:",ch)
g=len(set((a,s) for n,a,s in rows if n>npub)); print("distinct (a,s) above NPUB:",g)
