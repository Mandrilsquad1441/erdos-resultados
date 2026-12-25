import sys,re
# usage: cmp.py n t L fileA fileB   -> compares deficient sets mod L (B closed under reflection)
n,t,L=int(sys.argv[1]),int(sys.argv[2]),int(sys.argv[3])
A=set(); B=set()
for line in open(sys.argv[4]):
    m=re.match(r'DEFICIENT a=(\d+)',line)
    if m: A.add(int(m.group(1))%L)
for line in open(sys.argv[5]):
    m=re.match(r'DEFICIENT s=(\d+)',line)
    if m:
        s=int(m.group(1)); B.add(s%L); B.add((1-t-s)%L)
print("A:",len(A),"B(closed):",len(B),"equal:",A==B)
