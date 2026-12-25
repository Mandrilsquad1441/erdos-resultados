# Elementary: max tau(m) over 1<=m<=M is attained at m = 2^e1 3^e2 5^e3 ... with e1>=e2>=...
# (sorting exponents decreasingly onto the smallest primes keeps tau and does not increase m).
import sys
M=int(sys.argv[1])
ps=[2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53]
best=(1,1)
def rec(i,v,t,emax):
    global best
    if t>best[0] or (t==best[0] and v<best[1]): best=(t,v)
    if i==len(ps): return
    p=ps[i]; w=v; e=0
    while e<emax and w*p<=M:
        w*=p; e+=1
        rec(i+1,w,t*(e+1),e)
rec(0,1,1,64)
print("M=%d max_tau=%d at m=%d"%(M,best[0],best[1]))
