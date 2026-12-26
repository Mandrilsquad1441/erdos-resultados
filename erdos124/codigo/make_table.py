import re,sys
def load(f):
    d={}
    for line in open(f):
        D=re.search(r'D=([\d,]+)',line).group(1); M=int(re.search(r' M=(\d+)',line).group(1))
        assert 'verdict=OK' in line and 'mstar:1' in line
        ms=int(re.search(r'mstar=(\d+)',line).group(1)); mB=int(re.search(r'B: m=(\d+)',line).group(1))
        d[D]=(M-1,ms,mB)
    return d
k1=load('k1_table.txt');k2=load('k2_table.txt');k3=load('k3_table.txt')
sig={}
for l in open('sets.txt'):
    p=l.split(); sig[",".join(p[:4])]=p[4]
pub=set("3,5,6,%d"%d for d in [7,8,10,11,12,13,14,15,16,17,18,19,20])|{"3,5,7,8","3,5,7,10","3,5,7,11","3,5,7,12","3,5,8,10","3,6,7,8","3,4,8,9","3,4,8,27","3,4,9,16"}
assert len(pub)==22
with open('tabla_k1_k2_k3.csv','w') as f:
    f.write("D,sigma,T1,T2,T3,publico_antes_k2_k3\n")
    for D in sig: f.write('"%s",%s,%d,%d,%d,%s\n'%(D,sig[D],k1[D][0],k2[D][0],k3[D][0],"si" if D in pub else "no"))
rows=[]
for D in sig:
    rows.append("| %s%s | %s | %d | %d |"%(D.replace(","," "),"†" if D in pub else "",sig[D],k2[D][0],k3[D][0]))
open('tabla.md','w').write("\n".join(rows)+"\n")
for k,t in ((1,k1),(2,k2),(3,k3)):
    mx=sorted(((v[0],D) for D,v in t.items()),reverse=True)[:3]; mn=min((v[0],D) for D,v in t.items())
    print(k,"max",mx,"min",mn)
print(len(rows))
