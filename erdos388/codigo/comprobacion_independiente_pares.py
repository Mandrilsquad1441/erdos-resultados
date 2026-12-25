# run BIN (default ./m388) over every pair (k1,k2), 4 <= k2 < k1, with products <= 10^E
# usage: run_all.py E out [skip-list|-] [part nparts]   (pairs are dealt round-robin to parts)
import sys,subprocess,os
BIN=os.environ.get("BIN","./m388")
E=int(sys.argv[1]); out=sys.argv[2]; skip=set(sys.argv[3].split(',')) if len(sys.argv)>3 and sys.argv[3]!='-' else set()
part,nparts=(int(sys.argv[4]),int(sys.argv[5])) if len(sys.argv)>5 else (0,1)
N=10**E
def P(x,k):
    p=1
    for i in range(k): p*=x+i
    return p
open(out,'w').close()
k1=5; idx=0
while P(1,k1)<=N:
    lo,hi=1,1
    while P(hi,k1)<=N: hi*=2
    while hi-lo>1:
        m=(lo+hi)//2
        if P(m,k1)<=N: lo=m
        else: hi=m
    for k2 in range(4,k1):
        if f'{k1}-{k2}' in skip: continue
        idx+=1
        if (idx-1)%nparts!=part: continue
        r=subprocess.run([BIN,str(k1),str(k2),str(lo),'0','1',out],capture_output=True,text=True)
        if r.returncode!=0: print('ERROR',k1,k2,r.stderr.strip(),flush=True); sys.exit(1)
        print(r.stdout.strip(), flush=True)
    k1+=1
print("DONE BIN",BIN)
