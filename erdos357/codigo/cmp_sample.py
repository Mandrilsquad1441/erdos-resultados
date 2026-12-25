# compare the per-task node counts of an engine-B sample log with the engine-Q log of the same (n,N)
import sys
q={}
for l in open(sys.argv[1]):
    p=l.split()
    if p and p[0]=='task': q[(p[1],p[2])]=(p[3],p[5])
n=0; bad=0; nodes=0
for l in open(sys.argv[2]):
    p=l.split()
    if p and p[0]=='task':
        n+=1; nodes+=int(p[3])
        if q.get((p[1],p[2]))!=(p[3],p[5]): bad+=1; print('MISMATCH',l.strip(),q.get((p[1],p[2])))
print("tasks compared %d, mismatches %d, nodes in sample %d"%(n,bad,nodes))
