# Coordinator's check of datos/programa3_excepciones.txt against its own list of exceptional sets (my_exceptional_A.txt,
# written by comprobacion_independiente_agregado.py). Usage: python3 this.py programa3_excepciones.txt my_exceptional_A.txt part.txt
import sys,re,ast
P=61; Q={x*x%P for x in range(1,P)}; N={v for v in range(1,P) if v not in Q}
txt=open(sys.argv[1]).read().split('\n')
def valid(order,S):
    if sorted(order)!=sorted(S): return False
    s=0; seen=set()
    for x in order:
        s=(s+x)%P
        if s in seen: return False
        seen.add(s)
    return True
theirs=set(); okord=0; nord=0
for l in txt:
    m=re.match(r'exception A=\(([^)]*)\) pattern 7: S=A u N u \{-1\}, \|S\|=(\d+), ordering (\[.*\])',l)
    if m:
        A=tuple(int(x) for x in m.group(1).split(',')); theirs.add(tuple(sorted(A)))
        nord+=1; okord+= valid(ast.literal_eval(m.group(3)),set(A)|N|{60}) and 60 not in A; continue
    m=re.match(r'exception \(([^)]*)\) contains -1',l)
    if m: theirs.add(tuple(sorted(int(x) for x in m.group(1).split(','))))
mine={tuple(map(int,l.split())) for l in open(sys.argv[2]) if l.strip()}
print('exceptional sets: theirs',len(theirs),'mine',len(mine),'identical',theirs==mine,'| containing -1:',sum(60 in a for a in mine))
print('direct orderings',nord,'valid',okord)
parts=open(sys.argv[3]).read().split()
for l in txt:
    m=re.match(r'B\* walk in W_(\d): (\[.*\])',l)
    if m:
        i=int(m.group(1)); w=ast.literal_eval(m.group(2)); U=int(parts[i],16); Wset={v for v in range(2,P) if not (U>>v)&1}
        s=0; seen=set(); ok=sorted(w)==sorted(N|{1})
        for k,x in enumerate(w):
            s=(s+x)%P
            if k<len(w)-1: ok=ok and s in Wset and s not in seen; seen.add(s)
        print(f'B* walk in W_{i}: valid {ok and s==1}')
    if l.startswith('ordering of F_61^*'):
        o=[int(x) for x in re.search(r'\[([^\]]*)\]',l).group(1).split(',')]
        print('ordering of F_61^* valid:',valid(o,range(1,61)))
