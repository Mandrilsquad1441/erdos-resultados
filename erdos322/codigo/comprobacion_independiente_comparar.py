# merge my m322 parts and compare with the lane's tables (tablas.txt, B_1e13.txt, verify_big20.txt)
import sys, glob, re
parts, lanedir = sys.argv[1], sys.argv[2]
sumU={}; sumR={}; cnt={}; hU={}; hR={}; fU={}; fR={}; big={}; inc=0
for f in sorted(glob.glob(parts)):
    for line in open(f):
        p=line.split()
        if p[0]=='B':
            k=int(p[1]); sumU[k]=sumU.get(k,0)+int(p[2]); sumR[k]=sumR.get(k,0)+int(p[3]); cnt[k]=cnt.get(k,0)+int(p[4])
        elif p[0]=='HU': k,u,c=map(int,p[1:]); hU.setdefault(k,{}); hU[k][u]=hU[k].get(u,0)+c
        elif p[0]=='HR': k,r,c=map(int,p[1:]); hR.setdefault(k,{}); hR[k][r]=hR[k].get(r,0)+c
        elif p[0]=='FU': u,n=int(p[1]),int(p[2]); fU[u]=min(fU.get(u,n),n)
        elif p[0]=='FR': r,n=int(p[1]),int(p[2]); fR[r]=min(fR.get(r,n),n)
        elif p[0]=='BIG': big[int(p[1])]=(int(p[2]),int(p[3]))
        elif p[0]=='RANGE': inc+=int(p[4])
ok=True
def check(name,a,b):
    global ok
    good = a==b; ok &= good
    print(('OK   ' if good else 'DIFF ')+name+('' if good else f'   mine={a}  lane={b}'))
T=open(lanedir+'/tablas.txt').read(); B=open(lanedir+'/B_1e13.txt').read()
cu=cr=cc=0; cumH={}; cumHR={}
for k in range(0,14):
    cu+=sumU.get(k,0); cr+=sumR.get(k,0); cc+=cnt.get(k,0)
    for u,c in hU.get(k,{}).items(): cumH[u]=cumH.get(u,0)+c
    for r,c in hR.get(k,{}).items(): cumHR[r]=cumHR.get(r,0)+c
    if k==0: continue
    X=10**k
    m=re.search(rf'^X={X} quads=(\d+) ordered=(\d+) distinct=(\d+)',T,re.M)
    check(f'totals X=10^{k} (sum u, sum r, represented n)',(cu,cr,cc),tuple(map(int,m.groups())))
    m=re.search(rf'^B-HISTU X={X} (.*)$',B,re.M)
    lane={int(a):int(b) for a,b in (x.split(':') for x in m.group(1).split())}
    check(f'u-histogram X=10^{k}',dict(sorted(cumH.items())),dict(sorted(lane.items())))
    mu=max(cumH); mr=max(cumHR)
    m=re.search(rf'^X={X} maxu=(\d+) \(first at (\d+)\) maxr=(\d+) \(first at (\d+)\)',T,re.M)
    check(f'max u, max r and where, X=10^{k}',(mu,fU[mu],mr,fR[mr]),tuple(map(int,m.groups())))
m=re.search(r'^B-HISTR (.*)$',B,re.M)
lane={int(a):int(b) for a,b in (x.split(':') for x in m.group(1).split())}
check('r-histogram X=10^13',dict(sorted(cumHR.items())),dict(sorted(lane.items())))
m=re.search(r'^B-FIRSTU (.*)$',B,re.M); lane={int(a):int(b) for a,b in (x.split(':') for x in m.group(1).split())}
check('first n with u(n)=m, every m',dict(sorted(fU.items())),dict(sorted(lane.items())))
m=re.search(r'^B-FIRSTR (.*)$',B,re.M); lane={int(a):int(b) for a,b in (x.split(':') for x in m.group(1).split())}
check('first n with r(n)=v, every v',dict(sorted(fR.items())),dict(sorted(lane.items())))
def records(f):
    out=[];
    for v,n in sorted(f.items(), key=lambda t:t[1]):
        if not out or v>out[-1][1]: out.append((n,v))
    return out
sec=T.split('record-setters of r(n)')[1].split('record-setters of u(n)')[0]
laneR=[tuple(map(int,l.split())) for l in sec.splitlines() if re.match(r'^\d+ \d+$',l)]
check('records of r',records(fR),laneR)
sec=T.split('record-setters of u(n)')[1].split('histogram')[0]
laneU=[tuple(map(int,l.split())) for l in sec.splitlines() if re.match(r'^\d+ \d+$',l)]
check('records of u',records(fU),laneU)
lane20={}
for l in open(lanedir+'/verify_big20.txt'):
    m=re.match(r'n=(\d+) u=(\d+) r=(\d+)',l)
    if m: lane20[int(m.group(1))]=(int(m.group(2)),int(m.group(3)))
mine20={n:v for n,v in big.items() if v[0]>=20}
check(f'all n with u>=20 (mine {len(mine20)}, lane {len(lane20)})',mine20,lane20)
print('pair-partition increments:',inc)
print('ALL MATCH' if ok else 'MISMATCH')
