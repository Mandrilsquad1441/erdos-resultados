# Compares the upper bounds of bounds.py with (1) exact values from brute.c (all colourings)
# and (2) the public t=3 table of backlands420 (fq74c6) for 7 <= n <= 11.
import sys,os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from bounds import B
ok=True
for line in open(sys.argv[1]):
    t,n,m,a=map(int,line.split()); b=B(t,n,m)
    print('brute t=%d n=%d m=%d exact=%d bound=%d %s'%(t,n,m,a,b,'tight' if a==b else ('valid' if b>a else 'VIOLATED')))
    ok&= b>=a
known={7:[1,4,9,17],8:[1,4,9,17,28],9:[1,4,9,17,28,42],10:[1,4,9,17,28,42,60],11:[1,3,8,16,26,41,59,82]}
for n,v in known.items():
    for m,a in zip(range(4,n+1),v):
        b=B(3,n,m); ok&= b>=a
        print('fq74c6 t=3 n=%d m=%d public=%d bound=%d %s'%(n,m,a,b,'tight' if a==b else ('valid' if b>a else 'VIOLATED')))
print('BOUNDS VALID' if ok else 'BOUND VIOLATED')
