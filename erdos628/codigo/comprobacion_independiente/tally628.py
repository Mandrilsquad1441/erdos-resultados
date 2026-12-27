# Final conservative tally for #628 from mine/k628_n*.txt; writes the per-n table for the repo.
import os, collections, sys, json
D=(sys.argv[1].rstrip('/')+'/') if len(sys.argv)>1 else './'
tot=collections.Counter(); lines=['n clases_no_triviales pares pares_no_cubiertos clases_con_algun_par_no_cubierto clases_sin_exclusion_doblemente_critico']
for n in range(3,42):
    f=D+f'k628_n{n}.txt'
    if not os.path.exists(f): sys.exit(f'missing {n}')
    c=collections.Counter()
    for l in open(f):
        left,right=l.split('|'); t=right.split(); L=left.split(); k=int(L[2]); al=int(L[5]); anynew=False
        c['nontriv']+=1
        for x in t:
            a,rest=x.split(':'); a=int(a)
            mk,dm=(map(int,rest.split('/')) if '/' in rest else (int(rest),None))
            b=k+1-a; c['pairs']+=1
            if mk&16: c['budget']+=1
            balanced_known = (a==b) and (n%2==0 or a==4)   # Foundation-0/math0 (s,s) even order, (4,4) odd order
            eriksson = al<=3 and (a,b) in ((4,4),(4,5))     # lluiseriksson Lean repos (unrefereed), alpha<=3
            if mk==0 and not balanced_known and not eriksson:
                c['new']+=1; anynew=True
                if a==2: c['new_a2']+=1
            if a==2 and mk==0 and dm==0: c['dc']+=1
        if anynew: c['newcls']+=1
    tot+=c; lines.append(f"{n} {c['nontriv']} {c['pairs']} {c['new']} {c['newcls']} {c['dc']}")
lines.append(f"total {tot['nontriv']} {tot['pairs']} {tot['new']} {tot['newcls']} {tot['dc']}")
open(D+'pares_no_cubiertos.txt','w').write('\n'.join(lines)+'\n')
print(json.dumps(dict(tot)))
