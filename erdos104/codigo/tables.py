import sys, json
cert=sys.argv[1]
PUB={9:20,10:25,11:28,12:31,13:34,14:38,15:42,16:47,17:51,18:55,19:59,20:64,21:69,22:76,23:80,24:86,25:92,26:100,27:103,28:106,29:111,30:116,31:122,32:128,
     40:164,50:233,61:327,80:462,100:611,120:715,140:959,160:1238,169:1350}
def pub(n):
    return max(v for m,v in PUB.items() if m<=n)
rows=[json.loads(l) for l in open(cert)]
V={r['n']:r['circles'] for r in rows}; R2={r['n']:r['R2'] for r in rows}
claimed=[n for n in sorted(V) if V[n]>pub(n)]
notcl=[n for n in sorted(V) if V[n]<=pub(n)]
print('claimed range', claimed[0], '..', claimed[-1], 'count', len(claimed), 'not claimed', notcl)
# monotonicity of our own values
bad=[n for n in sorted(V) if n-1 in V and V[n]<V[n-1]]
print('non-monotone n:', bad)
# table of published sizes
print('\n| $n$ | publicado (M–C) | este envío | mejora |\n|---|---|---|---|')
for n in [40,50,61,80,100,120,140,160,169]:
    print('| %d | %d | %d | %+d (%+.1f %%) |'%(n,PUB[n],V[n],V[n]-PUB[n],100.0*(V[n]-PUB[n])/PUB[n]))
# grid
print('\n| $n$ | +0 | +1 | +2 | +3 | +4 | +5 | +6 | +7 | +8 | +9 |\n|---|---|---|---|---|---|---|---|---|---|---|')
for d in range(30,260,10):
    cells=[]
    for k in range(10):
        n=d+k
        if n in V and n in claimed: cells.append(str(V[n]))
        elif n in V: cells.append('(%d)'%V[n])
        else: cells.append('')
    if any(cells): print('| %d | %s |'%(d,' | '.join(cells)))
# ratio over monotone public bound
mx=max(claimed,key=lambda n:V[n]/pub(n)); print('\nmax ratio over pub:', mx, V[mx], pub(mx), V[mx]/pub(mx))
for n in [35,45,55,70,90,110,130,150,165,200,250]:
    if n in V: print(n, V[n], pub(n), '%.3f'%(V[n]/pub(n)), 'ratio n^1.5 %.3f'%(V[n]/n**1.5))
# R2 used
from collections import Counter
print(Counter(R2.values()).most_common())
