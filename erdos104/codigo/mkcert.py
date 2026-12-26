import sys, json
from fractions import Fraction as F
# build certificate jsonl (true units) taking best per n from given scan files; report monotonicity issues
out=sys.argv[1]; files=sys.argv[2:]
best={}
for fn in files:
    for line in open(fn):
        r=json.loads(line)
        if r['n'] not in best or r['circles']>best[r['n']]['circles']: best[r['n']]=r
rows=[]
for n in sorted(best):
    r=best[n]; a,b=map(int,r['R2'].split('/')); R=F(a,b)/2  # eis gram -> true
    pts=r['pts'].split(); pts=pts[1:] if pts[0]=='PTS' else pts
    assert len(pts)==n
    rows.append({'n':n,'lattice':'eis','R2':'%d/%d'%(R.numerator,R.denominator),'circles':r['circles'],'pts':' '.join(pts)})
with open(out,'w') as f:
    for x in rows: f.write(json.dumps(x)+'\n')
prev=None
for x in rows:
    if prev and x['circles']<prev['circles'] and x['n']==prev['n']+1: print('non-monotone at',x['n'],prev['circles'],x['circles'])
    prev=x
print(len(rows),'rows written')
