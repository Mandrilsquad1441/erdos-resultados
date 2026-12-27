import subprocess, random
import sys
C=sys.argv[1].rstrip('/')+'/'  # carpeta con bin/eltv, mine/v628 y cert628/n24.txt
n=24; random.seed(20261227)
L=[l for l in open(C+'cert628/n24.txt').read().split('\n') if l]
cand=[i for i,l in enumerate(L) if len(l.split())>=5]
def verdict(prog, lines):
    r=subprocess.run([C+prog,str(n)],input='\n'.join(lines)+'\n',capture_output=True,text=True)
    out=r.stdout.splitlines()
    good=r.returncode==0 and any((' VERIFIED' in l and 'REJECT' not in l) or l.startswith('MINE_OK') for l in out) and not any('REJECT' in l for l in out)
    return 'OK' if good else 'REJ'
agree=rej=ok=0
for t in range(43):
    i=random.choice(cand); tok=L[i].split(); j=random.randrange(4,len(tok))
    a,A=tok[j].split(':'); m=bin(int(A,16)).count('1')
    B=sum(1<<v for v in random.sample(range(n),m)); tok[j]='%s:%x'%(a,B)
    LL=L[:]; LL[i]=' '.join(tok)
    v1=verdict('bin/eltv',LL); v2=verdict('mine/v628',LL)
    agree+=v1==v2; rej+=v2=='REJ'; ok+=v2=='OK'
print('cases 43 agree',agree,'rejected',rej,'still valid',ok)
