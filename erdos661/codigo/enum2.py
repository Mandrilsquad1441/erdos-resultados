import sys, itertools
n=int(sys.argv[1])
full=(1<<n)-1
pc=[bin(x).count('1') for x in range(1<<n)]
def comp(x,y):
    return pc[x&y]<=2 and pc[(~x&~y)&full]<=2 and pc[x&~y&full]<=2 and pc[~x&y&full]<=2
def cols(rows):
    return [sum(((rows[i]>>j)&1)<<i for i in range(n)) for j in range(n)]
def canon(rows):
    best=None
    for flip in (0,full):
        rr=[r^flip for r in rows]
        for p in itertools.permutations(range(n)):
            t=tuple(sorted(sum(((r>>p[j])&1)<<j for j in range(n)) for r in rr))
            if best is None or t<best: best=t
    # also transpose
    return best
res=set(); cnt=0
def rec(rows,start):
    global cnt
    if len(rows)==n:
        c=cols(rows)
        if all(comp(c[i],c[j]) for i in range(n) for j in range(i)):
            cnt+=1
            k1=canon(rows); k2=canon(c)
            res.add(min(k1,k2))
        return
    for x in range(start,1<<n):
        if all(comp(x,y) for y in rows): rec(rows+[x],x+1)
rec([],0)
print("n",n,"raw",cnt,"classes",len(res))
for r in sorted(res): print(' '.join(format(x,'0%db'%n) for x in r))
