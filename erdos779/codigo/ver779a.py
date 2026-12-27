"""Verifier A for Erdos #779 witnesses (independent of the search program).
For each record "n j k": P = p_1...p_n, Q = p_1...p_j, p = Q*k+1, N = P+p.
Checks p_n < p < P and proves p and N prime with the criterion:
  x odd, x-1 = F*R, F = full {p_1..p_j}-part of x-1 (so F even, 3|F, gcd(F,R)=1),
  x <= 2*F^3, and for every prime q | F a base a with a^(x-1) = 1 (mod x) and
  gcd(a^((x-1)/q) - 1, x) = 1; R = 2*F*s + r (0 <= r < 2F); s == 0 or r^2-8s not a square.
Prints one line per record with the bases used; exits nonzero on any failure."""
import sys, math
def primes_upto(m):
    s=bytearray([1])*(m+1); s[0]=s[1]=0
    for i in range(2,int(m**0.5)+1):
        if s[i]: s[i*i::i]=bytearray(len(s[i*i::i]))
    return [i for i in range(m+1) if s[i]]
PR=primes_upto(100000)

def is_square(v):
    if v<0: return False
    r=math.isqrt(v); return r*r==v

def pock_all(x, F, R, qexp, bases):
    """returns dict q->a for all q | F, or None"""
    need=set(qexp)
    used={}
    for a in bases:
        if not need: break
        if pow(a,x-1,x)!=1: return None   # x is then certainly composite
        b=pow(a,R,x)                       # b^F = a^(x-1)
        qs=sorted(need)
        # recursive tree: c = b^(F / prod_{q in S} q^e_q); want c^(F_S / q) for q in S
        def rec(c,S):
            if len(S)==1:
                q=S[0]; e=qexp[q]
                y=pow(c,q**(e-1),x)
                if math.gcd(y-1,x)==1:
                    used[q]=a
            else:
                h=len(S)//2; S1,S2=S[:h],S[h:]
                f1=1
                for q in S1: f1*=q**qexp[q]
                f2=1
                for q in S2: f2*=q**qexp[q]
                rec(pow(c,f2,x),S1); rec(pow(c,f1,x),S2)
        # c for the full set S=qs must be b^(F / prod_{q in qs} q^e) ; qs may be a subset of all primes
        Fs=1
        for q in qs: Fs*=q**qexp[q]
        rec(pow(b,F//Fs,x),qs)
        need-=set(used)
    return used if not need else None

def prove(x, smallprimes, bases):
    assert x%2==1 and x>3
    F=1; R=x-1; qexp={}
    for q in smallprimes:
        e=0
        while R%q==0: R//=q; e+=1
        if e: F*=q**e; qexp[q]=e
    assert F*R==x-1 and math.gcd(F,R)==1
    if F%2 or F%3: return None,"F not divisible by 6"
    if x>2*F**3: return None,"x > 2F^3"
    used=pock_all(x,F,R,qexp,bases)
    if used is None: return None,"Pocklington bases not found"
    s,r=divmod(R,2*F)
    if not (s==0 or not is_square(r*r-8*s)): return None,"square condition fails"
    return used,"ok"

def main():
    recs=[l.split() for l in open(sys.argv[1]) if l.strip() and not l.startswith('#')]
    bad=0
    for rec in recs:
        n,j,k=int(rec[0]),int(rec[1]),int(rec[2])
        P=math.prod(PR[:n]); Q=math.prod(PR[:j]); p=Q*k+1; N=P+p
        ok = PR[n-1] < p < P
        sp=PR[:j]
        bases=[2,3,5,7]+PR[j:j+40]
        up,mp=prove(p,sp,bases); uN,mN=prove(N,sp,bases)
        ok = ok and up is not None and uN is not None
        bp=sorted(set(up.values())) if up else None; bN=sorted(set(uN.values())) if uN else None
        print(n,j,k,"PASS" if ok else "FAIL",mp,mN,"bases_p",bp,"bases_N",bN,"bits_p",p.bit_length(),"bits_N",N.bit_length(),flush=True)
        if not ok: bad+=1
    print("records",len(recs),"failures",bad)
    sys.exit(1 if bad else 0)
if __name__=="__main__": main()
