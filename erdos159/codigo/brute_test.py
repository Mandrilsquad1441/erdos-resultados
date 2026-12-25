# Literal brute-force cross-check of checkA (C), checkB (C) and verify_py.py (Python) on random small graphs.
import random,subprocess,itertools,sys,os
random.seed(int(sys.argv[1]) if len(sys.argv)>1 else 1)
tmp='bt_tmp.txt'; bad=0; trials=int(sys.argv[2]) if len(sys.argv)>2 else 300
for trial in range(trials):
    n=random.randint(4,16); p=random.choice([0.1,0.2,0.3,0.5])
    E=[(a,b) for a in range(n) for b in range(a+1,n) if random.random()<p]
    adj=[set() for _ in range(n)]
    for a,b in E: adj[a].add(b); adj[b].add(a)
    # brute alpha
    al=0
    for mask in range(1<<n):
        vs=[v for v in range(n) if mask>>v&1]
        if len(vs)<=al: continue
        if all(b not in adj[a] for a,b in itertools.combinations(vs,2)): al=len(vs)
    # brute C4: 4 distinct vertices a,b,c,d with a-b-c-d-a
    c4=any(b in adj[a] and c in adj[b] and d in adj[c] and a in adj[d] for a,b,c,d in itertools.permutations(range(n),4))
    open(tmp,'w').write(f"{n} {len(E)}\n"+''.join(f"{a} {b}\n" for a,b in E))
    outA=subprocess.run(['./checkA',tmp,str(al+1)],capture_output=True,text=True).stdout
    alA=int(outA.split('alpha=')[1].split()[0]); c4A=('C4free=no' in outA)
    if alA!=al or c4A!=c4: bad+=1; print('MISMATCH A',n,E,al,c4,outA)
    b1=subprocess.run(['./checkB',tmp,str(al)],capture_output=True,text=True)
    if not c4:
        b0=subprocess.run(['./checkB',tmp,str(al-1)],capture_output=True,text=True)
        if b1.returncode!=0 or 'exists: True' not in b1.stdout or b0.returncode==0: bad+=1; print('MISMATCH B',n,E,al,b1.stdout,b0.stdout)
    elif b1.returncode==0 or 'C4 through' not in b1.stdout: bad+=1; print('MISMATCH B C4 not detected',n,E)
    if not c4:
        r1=subprocess.run(['python3','-I','verify_py.py',tmp,str(al)],capture_output=True,text=True)
        r0=subprocess.run(['python3','-I','verify_py.py',tmp,str(al-1)],capture_output=True,text=True)
        if r1.returncode!=0 or 'exists: True' not in r1.stdout or r0.returncode==0: bad+=1; print('MISMATCH P',n,E,al,r1.stdout,r0.stdout)
    else:
        r=subprocess.run(['python3','-I','verify_py.py',tmp,str(al)],capture_output=True,text=True)
        if r.returncode==0: bad+=1; print('MISMATCH P C4 not detected',n,E)
os.remove(tmp)
print('trials',trials,'mismatches',bad)
