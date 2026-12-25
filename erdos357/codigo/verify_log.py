# Checks a "none" log of engine Q for (n,N): every task listed by engine B (independent enumeration of the
# depth-2 prefixes kept by the rules) appears exactly once with verdict none; prints the node total.
# usage: python3 verify_log.py n N logfile path_to_segB_binary
import sys, subprocess
n,N,log,segb=sys.argv[1],sys.argv[2],sys.argv[3],sys.argv[4]
out=subprocess.run([segb,n,N,'3','list'],capture_output=True,text=True).stdout.split('\n')
want=set()
for l in out:
    p=l.split()
    if p and p[0]=='pair': want.add((int(p[1]),int(p[2])))
seen={}; bad=0; res=None
for l in open(log):
    p=l.split()
    if not p: continue
    if p[0]=='task':
        k=(int(p[1]),int(p[2]))
        if k in seen or p[5]!='none' or p[4]!='0': bad+=1
        seen[k]=int(p[3])
    if p[0]=='RESULT': res=l.strip()
top=int([x for x in out[0].split() if x.startswith('top_nodes=')][0].split('=')[1])
tot=sum(seen.values())+top
ok = bad==0 and set(seen)==want and res is not None and res.startswith('RESULT none') and ('nodes=%d '%tot) in res+' '
print("n=%s N=%s tasks expected %d, in log %d, missing %d, extra %d, bad lines %d, nodes %d, result line: %s => %s"%(
    n,N,len(want),len(seen),len(want-set(seen)),len(set(seen)-want),bad,tot,res,"OK" if ok else "FAIL"))
