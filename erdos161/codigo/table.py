# Build the step function F^(t)(n,alpha) from the exact numbers a_t(n,m) (witness file + bounds).
import sys,os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from fractions import Fraction as Fr
from math import comb
from bounds import B
vals={}
for fn in sys.argv[1:]:
    for line in open(fn):
        p=line.split(); t,n,m,a=map(int,p[:4])
        if a==B(t,n,m): vals[(t,n,m)]=a          # witness attains the proved upper bound: exact value
        else: print('open: a_%d(%d,%d) in [%d,%d]'%(t,n,m,a,B(t,n,m)))
def steps(t,n):
    r={m:Fr(vals[(t,n,m)],comb(m,t)) for m in range(t+1,n+1)}
    for m in range(t+2,n+1): assert r[m]>=r[m-1]
    out=[]; prev=None
    for m in range(t+1,n+1):
        if prev is None or r[m]>prev: out.append((m,r[m])); prev=r[m]
    return out
for (t,n) in sorted({(k[0],k[1]) for k in vals}):
    if not all((t,n,m) in vals for m in range(t+1,n+1)): continue
    s=steps(t,n)
    desc=[]; lo='0'
    for m,r in s:
        desc.append('%d on [%s,%s]'%(m,lo,r) if lo=='0' else '%d on (%s,%s]'%(m,lo,r)); lo=str(r)
    if s[-1][1]<Fr(1,2): desc.append('%d on (%s,1/2)'%(n+1,lo))
    else: desc[-1]=desc[-1].replace(',1/2]',',1/2)')
    print('t=%d n=%d: a='%(t,n)+','.join(str(vals[(t,n,m)]) for m in range(t+1,n+1))+' | F: '+'; '.join(desc))
