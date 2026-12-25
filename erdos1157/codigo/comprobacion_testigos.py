# coordinator's own witness check for #1157: each line of each file is an r-graph (hex vertices); check edge count, size n,
# and that every set of min(k,n) points spans at most s-1 edges. File names: (ext|wit)_r{r}_k{k}_s{s}_n{n}_m{m}[...].txt
import sys, os, re, itertools
tot=0; bad=0
for f in sorted(os.listdir(sys.argv[1])):
    r,k,s,n,m=map(int,re.match(r'\w+?_r(\d+)_k(\d+)_s(\d+)_n(\d+)_m(\d+)',f).groups())
    lines=[l.split() for l in open(os.path.join(sys.argv[1],f)) if l.strip()]
    nb=0
    for E in lines:
        es=[sum(1<<int(c,16) for c in w) for w in E]
        ok=len(es)==m and len(set(es))==m and all(len(w)==r and len(set(w))==r for w in E) and max(int(c,16) for w in E for c in w)<n
        kk=min(k,n)
        if ok:
            for Kset in itertools.combinations(range(n),kk):
                Km=sum(1<<v for v in Kset)
                if sum(1 for e in es if e&~Km==0)>s-1: ok=False; break
        nb+= not ok
    tot+=len(lines); bad+=nb
    print(f'{f}: {len(lines)} systems, failures {nb}')
print('TOTAL systems',tot,'failures',bad)
