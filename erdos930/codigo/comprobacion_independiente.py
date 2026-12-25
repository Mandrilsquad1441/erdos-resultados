# Coordinator's own check of #930 witnesses (written without reading verifica.py / verifica2.py).
# Line format: r d a1 b1 ... ar br.  Checks: exactly r intervals, 1<=a_i<=b_i, b_i-a_i+1>=d, b_i<a_{i+1};
# product of all integers in all intervals is a perfect square, two ways:
#  (1) parity of every prime exponent via a smallest-prime-factor sieve; (2) big-integer product and math.isqrt.
import sys, math
rows=[list(map(int,l.split())) for l in open(sys.argv[1]) if l.strip() and not l.startswith('#')]
M=max(max(r[2:]) for r in rows)
spf=list(range(M+1))
for p in range(2,int(M**0.5)+1):
    if spf[p]==p:
        for q in range(p*p,M+1,p):
            if spf[q]==q: spf[q]=p
allok=True
for row in rows:
    r,d,iv=row[0],row[1],row[2:]
    I=[(iv[2*i],iv[2*i+1]) for i in range(len(iv)//2)]
    ok=len(iv)%2==0 and len(I)==r and all(1<=a<=b and b-a+1>=d for a,b in I) and all(I[i][1]<I[i+1][0] for i in range(len(I)-1))
    odd=set()
    for a,b in I:
        for m in range(a,b+1):
            while m>1:
                p=spf[m]; m//=p; odd^={p}
    prod=1
    for a,b in I:
        for m in range(a,b+1): prod*=m
    s=math.isqrt(prod); sq=(s*s==prod)
    minlen=min(b-a+1 for a,b in I); gaps=sum(1 for i in range(len(I)-1) if I[i+1][0]==I[i][1]+1)
    good=ok and not odd and sq
    allok&=good
    print(f"r={r} d={d} intervals={len(I)} minlen={minlen} max={I[-1][1]} contiguous_pairs={gaps} structure={'ok' if ok else 'BAD'} odd_primes={len(odd)} isqrt_square={sq} -> {'OK' if good else 'FAIL'}")
# negative control: drop the last integer of the last interval of each row; must not be a square
neg=0
for row in rows:
    iv=row[2:]; iv=iv[:-1]+[iv[-1]-1]; prod=1
    for i in range(0,len(iv),2):
        for m in range(iv[i],iv[i+1]+1): prod*=m
    s=math.isqrt(prod); neg+= (s*s!=prod)
print(f"negative control: {neg}/{len(rows)} perturbed families are not squares")
print("ALL OK" if allok else "SOME FAILED")
