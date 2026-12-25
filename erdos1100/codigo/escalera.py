#!/usr/bin/env python3
# ladder.py tag kfrom kto seedfile(k-1 vector lines "k val : w...") iters restarts
import sys, subprocess, random, os
tag, kf, kt, seedf, iters, R = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), sys.argv[4], int(sys.argv[5]), int(sys.argv[6])
def readbest(fn, k, top=1):
    L=[]
    if os.path.exists(fn):
        for l in open(fn):
            h,ws=l.split(":"); kk,v=map(int,h.split())
            if kk==k: L.append((v,[int(x) for x in ws.split()]))
    L.sort(key=lambda t:-t[0]); return L[:top]
random.seed(hash(tag)&0xffff)
prev = readbest(seedf, kf-1, 3)
for k in range(kf, kt+1):
    out=f"L_{tag}_{k}.txt"
    for r in range(R):
        v,w = prev[r % len(prev)]
        x0 = random.randint(min(w), 2*max(w))
        sf=f"seed_{tag}_{k}_{r}.txt"; open(sf,"w").write(" ".join(map(str,w+[x0])))
        it = iters if k<=15 else iters//2
        subprocess.run(["./busca_sa",str(k),sf,str(random.randint(1,10**6)),str(it),"1.2","0.15","1",out],stderr=subprocess.DEVNULL)
        b=readbest(out,k); open(f"L_{tag}.log","a").write(f"k={k} r={r} from {v}: best so far {b[0][0] if b else None}\n")
    # refinement from the best
    b=readbest(out,k)[0]; sf=f"seed_{tag}_{k}_ref.txt"; open(sf,"w").write(" ".join(map(str,b[1])))
    subprocess.run(["./busca_sa",str(k),sf,str(random.randint(1,10**6)),str(iters),"0.6","0.1","1",out],stderr=subprocess.DEVNULL)
    prev=readbest(out,k,3); open(f"L_{tag}.log","a").write(f"k={k} refined best {prev[0][0]}\n")
