# Greedy chain: starting from a graph (optionally a kept set), repeatedly enumerate all maximum
# independent sets of the current induced subgraph and delete an exact minimum hitting set of them,
# so alpha drops by one at each step.  Logs (kept, alpha) and the kept set after each step.
import sys,subprocess,os
g=sys.argv[1]; steps=int(sys.argv[2]); tag=sys.argv[3]; maxr=int(sys.argv[4]) if len(sys.argv)>4 else 12
n=int(open(g).readline().split()[0])
keep=set(range(n))
if len(sys.argv)>5: keep=set(map(int,open(sys.argv[5]).read().split()))
for st in range(steps):
    kf=f'{tag}_keep{st}.txt'; open(kf,'w').write(' '.join(map(str,sorted(keep))))
    out=subprocess.run(['./mis',g,'1'],env={'KEEP':kf},capture_output=True,text=True).stdout.split('\n')[0]
    a=int(out.split()[3]); cnt=int(out.split()[5])
    print(f'step {st}: kept {len(keep)} alpha {a} maxsets {cnt}',flush=True)
    sf=f'{tag}_is{st}.txt'
    with open(sf,'w') as fo: subprocess.run(['./enumis',g,str(a)],env={'KEEP':kf},stdout=fo,stderr=subprocess.DEVNULL)
    res=None
    o=subprocess.run(['./hsg',sf,'300',str(st+1)],capture_output=True,text=True).stdout
    heur=list(map(int,o.split('D:')[1].split()))
    for r in range(1,len(heur)):
        try:
            o=subprocess.run(['./hs',sf,str(r)],capture_output=True,text=True,timeout=40).stdout
        except subprocess.TimeoutExpired:
            break
        line=[l for l in o.split('\n') if l.startswith('min r=')]
        if line: res=list(map(int,line[0].split('D:')[1].split())); break
    if res is None: res=heur
    if res is None: print('no hitting set within',maxr); break
    print(f'   delete {res}',flush=True)
    keep-=set(res)
