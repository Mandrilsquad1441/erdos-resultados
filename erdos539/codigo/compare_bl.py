# compare_bl.py -- compares a539 logs with the published logs of backlands420 (log_q*.txt, log_second_q*.txt)
import re,sys,json,os
adir,bdir=sys.argv[1],sys.argv[2]
ok=True
for q in range(4,10):
    A={}
    for line in open(os.path.join(adir,'q%d.log'%q)):
        m=re.match(r'q=(\d+) n=(\d+) types=(\d+) modT=(\d+)(?: bylabels:(.*?)\s*\[)?',line)
        if not m: continue
        n=int(m.group(2)); bl={}
        if m.group(5):
            for t in m.group(5).split():
                l,c=t.split(':'); bl[l]=int(c.split('/')[0])
        A[n]=(int(m.group(3)),int(m.group(4)),bl)
    B={}
    f=os.path.join(bdir,'log_q%d.txt'%q)
    for line in open(f):
        m=re.match(r'q<=(\d+) n=(\d+): types=(\d+) raw=\d+ by\|D\|=(\{.*?\})',line)
        if m: B[int(m.group(2))]=[int(m.group(3)),None,json.loads(m.group(4))]
    f2=os.path.join(bdir,'log_second_q%d.txt'%q)
    if os.path.exists(f2):
        for line in open(f2):
            m=re.match(r'q=(\d+) n=(\d+) types=(\d+) \(mod transpose (\d+)\) by #labels (\{.*?\})',line)
            if m:
                n=int(m.group(2)); B.setdefault(n,[int(m.group(3)),None,json.loads(m.group(5))])
                assert B[n][0]==int(m.group(3)); B[n][1]=int(m.group(4))
    for n in sorted(B):
        if n==1: continue
        a=A.get(n); b=B[n]
        same = a is not None and a[0]==b[0] and (b[1] is None or a[1]==b[1]) and a[2]==b[2]
        ok&=same
        print('q=%d n=%2d  A: %6d (modT %5d)  backlands420: %6d (modT %s)  bylabels equal: %s  %s'%(q,n,a[0],a[1],b[0],b[1],a[2]==b[2],'OK' if same else 'DIFF'))
print('ALL EQUAL' if ok else 'DIFFERENCES')
