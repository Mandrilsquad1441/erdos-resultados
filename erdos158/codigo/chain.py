import subprocess,sys,time
# computes L(k) for k=1.. from scratch using solver given
solver=sys.argv[1]; kmax=int(sys.argv[2])
tab=[0,1,2]  # L(1),L(2),L(3): {0},{0,1},{0,1,2} (trivially B_2[2]; spans are minimal possible)
for k in range(4,kmax+1):
    L=tab[-1]+1; tot=0; t0=time.time()
    while True:
        out=subprocess.run([solver,str(k),str(L)],input=' '.join(map(str,tab)),capture_output=True,text=True).stdout
        last=out.strip().split('\n')[-1]
        n=int(last.split('nodes=')[1].split()[0]); s=int(last.split('sols=')[1]); tot+=n
        if s>0: break
        L+=1
    sols=set()
    for line in out.split('\n'):
        if line.startswith('SOL'):
            A=tuple(eval(line.split(' ',3)[3])); B=tuple(sorted(L-x for x in A)); sols.add(min(A,B))
    tab.append(L)
    print(f"k={k} L={L} canon={len(sols)} unsat_nodes={tot-n} sat_nodes={n} t={time.time()-t0:.1f}s",flush=True)
    if len(sols)<=3:
        for A in sorted(sols): print("   ",list(A))
print(tab)
