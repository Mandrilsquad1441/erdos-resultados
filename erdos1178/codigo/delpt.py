import sys
# delpt.py in out p1 [p2 ...]: delete points and relabel to 0..n-k-1
tok=open(sys.argv[1]).read().split(); n=int(tok[0]); v=list(map(int,tok[1:])); T=[v[i:i+3] for i in range(0,len(v),3)]
dele=set(map(int,sys.argv[3:])); keep=[x for x in range(n) if x not in dele]; mp={x:i for i,x in enumerate(keep)}
T2=[[mp[x] for x in t] for t in T if not (set(t)&dele)]
open(sys.argv[2],'w').write(f"{len(keep)}\n"+''.join(' '.join(map(str,t))+'\n' for t in T2)); print(len(keep),len(T2))
