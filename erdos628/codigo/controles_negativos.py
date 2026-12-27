#!/usr/bin/env python3
# Negative controls for eltv: damaged certificates for n=14 must all be rejected (non-zero exit status).
# Run from the folder that contains the compiled ./elt1 and ./eltv.
import subprocess,sys
L=subprocess.run(['./elt1','14'],capture_output=True,text=True).stdout.split('\n')[:-1]
def run(lines):
    p=subprocess.run(['./eltv','14'],input='\n'.join(lines)+'\n',capture_output=True,text=True)
    return p.returncode,(p.stderr.strip().split('\n') or [''])[-1][:80]
assert run(L)[0]==0, "the undamaged file must verify"
i=[t for t,l in enumerate(L) if len(l.split())>5][2]; w=L[i].split(); T=[]
def mod(f):
    w2=w[:]; f(w2); M=L[:]; M[i]=' '.join(w2); return M
T.append(('chi+1',mod(lambda x: x.__setitem__(2,str(int(x[2])+1)))))
T.append(('chi-1',mod(lambda x: x.__setitem__(2,str(int(x[2])-1)))))
T.append(('omega+1',mod(lambda x: x.__setitem__(3,str(int(x[3])+1)))))
T.append(('A = one vertex',mod(lambda x: x.__setitem__(4,x[4].split(':')[0]+':1'))))
T.append(('A = all vertices',mod(lambda x: x.__setitem__(5,x[5].split(':')[0]+':'+format((1<<14)-1,'x')))))
T.append(('drop the last pair',mod(lambda x: x.pop())))
M=L[:]; del M[i]; T.append(('delete a line',M))
bad=0
for name,M in T:
    rc,msg=run(M); print('%-22s -> exit %d  %s'%(name,rc,msg)); bad+=(rc==0)
print('ALL REJECTED' if bad==0 else 'SOME DAMAGED FILE WAS ACCEPTED'); sys.exit(1 if bad else 0)
