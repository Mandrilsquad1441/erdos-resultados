import glob, struct, collections
P=61
Q=sorted({x*x%P for x in range(1,P)}); N1=[v for v in range(1,P) if v not in Q or v==1]
cnt={'A':collections.Counter(),'B':collections.Counter()}; tot={'A':0,'B':0}
for f in glob.glob('out_*.cnt'):
    for line in open(f):
        w=line.split()
        if w[0]=='TOTAL': tot[w[1]]+=int(w[3]); continue
        cnt[w[0]][(int(w[1]),int(w[2]))]+=int(w[3])
print('family sizes',tot)
for fam in 'AB':
    pops=collections.Counter(); 
    for (s,k),c in cnt[fam].items(): pops[bin(k).count('1')]+=c
    print(fam,'sets by number of partitions with a path:',dict(sorted(pops.items())))
minsize={f:{} for f in 'AB'}
for f in 'AB':
    for (s,k),c in cnt[f].items(): minsize[f][k]=min(minsize[f].get(k,99),s)
viol=[]
for ka,sa in minsize['A'].items():
    for kb,sb in minsize['B'].items():
        if ka&kb==0 and sa+sb<=54: viol.append((ka,kb))
print('violating key pairs (patternA, patternB):',viol)
# collect violating sets
def load(f):
    out=[]
    for fn in glob.glob(f'out_{f}_*.bin'):
        part=int(fn.split('_')[-1].split('.')[0]); nparts=8 if f=='A' else 16
        b=open(fn,'rb').read()
        for i in range(0,len(b),6):
            mask,key,size=struct.unpack('<IBB',b[i:i+6]); out.append((mask,key,size))
    return out
G={'A':Q,'B':N1}
VA=collections.defaultdict(list); VB=collections.defaultdict(list)
recA=load('A'); recB=load('B')
for ka,kb in viol:
    lim_a=54-min(s for (m,k,s) in recB if k==kb); lim_b=54-min(s for (m,k,s) in recA if k==ka)
    for m,k,s in recA:
        if k==ka and s<=lim_a: VA[(ka,kb)].append(tuple(G['A'][j] for j in range(30) if m>>j&1))
    for m,k,s in recB:
        if k==kb and s<=lim_b: VB[(ka,kb)].append(tuple(G['B'][j] for j in range(31) if m>>j&1))
allA=set(); allB=set()
for key in viol:
    print('pair',key,'#A sets',len(VA[key]),'sizes',collections.Counter(len(x) for x in VA[key]),'#B sets',len(VB[key]),'B sizes',[len(x) for x in VB[key]])
    allA|=set(VA[key]); allB|=set(VB[key])
print('distinct A sets in violations:',len(allA),' distinct B sets:',len(allB),' B == N1:',[sorted(b)==N1 for b in allB])
print('A sets containing -1 (=60):',sum(1 for a in allA if 60 in a))
open('my_exceptional_A.txt','w').write('\n'.join(' '.join(map(str,sorted(a))) for a in sorted(allA))+'\n')
