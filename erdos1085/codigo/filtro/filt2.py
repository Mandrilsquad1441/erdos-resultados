# Independent re-implementation of the combinatorial filter (bitmasks), used to cross-check.
import sys
def dec(s):
    n=ord(s[0])-63; x=0; nb=0
    for ch in s[1:]: x=(x<<6)|(ord(ch)-63); nb+=6
    bits=[(x>>(nb-1-k))&1 for k in range(nb)]
    N=[0]*n; k=0
    for j in range(1,n):
        for i in range(j):
            if bits[k]: N[i]|=1<<j; N[j]|=1<<i
            k+=1
    return n,N
def edges_in(mask,N):
    t=0; m=mask
    while m:
        v=(m&-m).bit_length()-1; m&=m-1
        t+=bin(N[v]&mask).count('1')
    return t//2
def passes(n,N,f):
    full=(1<<n)-1
    for mask in range(1,full):
        k=bin(mask).count('1')
        if k in f and edges_in(mask,N)>f[k]: return False
    for a in range(n):
        for b in range(a+1,n):
            for c in range(b+1,n):
                if bin(N[a]&N[b]&N[c]).count('1')>=3: return False
    return True
if __name__=='__main__':
  f={4:6,5:9,6:12,7:15,8:18,9:22}
  fn=sys.argv[1]; nmax=int(sys.argv[2])
  ff={k:v for k,v in f.items() if k<nmax}
  out=[l.strip() for l in open(fn) if passes(*dec(l.strip()),ff)]
  print(fn,len(out)); print('\n'.join(out))
