#!/usr/bin/env python3
# builds cuerpo_envio.md from the result file (lines "n A nodes sec colouring") ; usage: mk_writeup.py results NMAX out
import sys
res={}
for line in open(sys.argv[1]):
    p=line.split()
    if len(p)>=5 and p[0].isdigit(): res[int(p[0])]=(int(p[1]),p[4])
NMAX=int(sys.argv[2])
A={n:res[n][0] for n in res if n<=NMAX}
def row(lo,hi):
    ns=list(range(lo,hi+1))
    return "| $n$ | "+" | ".join(str(n) for n in ns)+" |\n|"+"---|"*(len(ns)+1)+"\n| $A(n;4)$ | "+" | ".join(("**%d**"%A[n]) if (n>=50 or 44<=n<=46) else str(A[n]) for n in ns)+" |\n"
tabla=row(35,49)+"\n"+row(50,NMAX)
wit="\n".join("%d: `%s`"%(n,res[n][1]) for n in range(44,NMAX+1))
jumps2=[n for n in range(36,NMAX+1) if A[n]-A[n-1]==2]
plateaus=[n for n in range(36,NMAX+1) if A[n]==A[n-1]]
txt=open('plantilla.md').read()
txt=txt.replace('{NMAX}',str(NMAX)).replace('{TABLA}',tabla).replace('{WIT}',wit).replace('{ANMAX}',str(A[NMAX]))
txt=txt.replace('{JUMPS2}',", ".join(str(n) for n in jumps2)).replace('{PLATEAUS}',", ".join(str(n) for n in plateaus))
txt=txt.replace('{NNEW}',str(NMAX-50))
open(sys.argv[3],'w').write(txt)
print(len(txt),'chars')
