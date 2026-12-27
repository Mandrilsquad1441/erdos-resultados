#!/usr/bin/env python3
# Negative controls for verif3: damaged certificates for n=12 must all be rejected (non-zero exit status).
# Run from the folder that contains the compiled ./circ1 and ./verif3.
import subprocess,sys
L=subprocess.run(['./circ1','12','30','1','1'],capture_output=True,text=True).stdout.split('\n')[:-1]
def run(lines):
    p=subprocess.run(['./verif3','12'],input='\n'.join(lines)+'\n',capture_output=True,text=True)
    return p.returncode,(p.stderr.strip().split('\n') or [''])[-1][:80]
assert run(L)[0]==0, "the undamaged file must verify"
idx=[i for i,l in enumerate(L) if ' P 0 ' not in l]
i=idx[3]; w=L[i].split(); k=int(w[3]); j=int(w[5+k]); tests=[]
M=L[:]; M[i]=' '.join(w[:5+k]+[str(j-1)]+w[6+k:-1]); tests.append(('drop one cover edge',M))
M=L[:]; M[i]=' '.join(w[:3]+[str(k+1)]+w[4:4+k]+[w[4]]+w[4+k:]); tests.append(('repeat a triangle',M))
a,b,c=map(int,w[4].split(','))
c2=next(x for x in range(12) if x not in (a,b,c)); w2=w[:]; w2[4]='%d,%d,%d'%(a,b,c2)
# make sure the replaced triple is not a triangle of the graph or reuses an edge; either way it must be rejected or still be valid
M=L[:]; M[i]=' '.join(w2); tests.append(('replace a vertex of a triangle',M))
M=L[:]; del M[i]; tests.append(('delete a certificate line',M))
for t in idx:
    w=L[t].split(); k=int(w[3]); j=int(w[5+k])
    if j==2*k:
        M=L[:]; M[t]=' '.join(w[:3]+[str(k-1)]+w[5:]); tests.append(('remove a triangle from a tight certificate',M)); break
bad=0
for name,M in tests:
    rc,msg=run(M); print('%-45s -> exit %d  %s'%(name,rc,msg)); bad+= (rc==0)
print('ALL REJECTED' if bad==0 else 'SOME DAMAGED FILE WAS ACCEPTED'); sys.exit(1 if bad else 0)
