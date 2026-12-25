# final_table.py : compare best/ against tabulated public values and the derivable baseline
import json, glob, os, sys
sys.argv=[sys.argv[0],'20','70']
Z='<scratch>/lanes/Z15'
exec(open(f'{Z}/code/baseline.py').read().split("if __name__=='__main__':")[0])
tab={}
for n in range(15,51):
    d=json.load(open(f'{Z}/pub/haoge/m_best_n{n}.json')); tab[n]=(len(d['graph']),'HaogeBob')
for f in glob.glob(f'{Z}/pub/rolottr/*.json'):
    d=json.load(open(f)); n=d['n']
    if n not in tab or len(d['edges'])>tab[n][0]: tab[n]=(len(d['edges']),'rolottr')
rows=[]
for n in range(20,71):
    f=f'{Z}/best/n{n}.txt'
    if not os.path.exists(f): continue
    m=int(open(f).readline().split()[1])
    t=tab.get(n,(None,'-'))
    rows.append((n,t[0],t[1],val[n],src[n],m,m-val[n]))
with open(f'{Z}/final_table.csv','w') as fo:
    fo.write('n,tabulado_publico,fuente_tabulado,mejor_derivable,fuente_derivable,nuevo,ganancia\n')
    for r in rows: fo.write(','.join(str(x) for x in r)+'\n')
for r in rows: print(r)
print('cells strictly above baseline:', [r[0] for r in rows if r[6]>0])
