# verify_identities.py: exact check of the prime power identities used in the
# lemma (Python big integers, deterministic trial-division primality).
def isprime(n):
    if n<2: return False
    if n%2==0: return n==2
    i=3
    while i*i<=n:
        if n%i==0: return False
        i+=2
    return True
IDS=[ # (k, left primes, right primes)
 (4,[7,239],[157,227]),
 (4,[7,31,101],[61,73,89]),
 (5,[13,59,67,101],[29,31,83,97]),
 (6,[23,151,433,521],[89,179,467,503]),
 (6,[23,31,61,73,103],[29,37,43,83,101]),
 (6,[19,29,41,71,79],[53,53,67,67,73]),
 (7,[31,79,173,227,257],[19,101,157,239,251]),
 (7,[43,113,113,191,199,229],[17,71,181,197,211,211]),
 (7,[2,31,79,173,227,257],[2,19,101,157,239,251]),
 (8,[19,97,101,103,137,139,379],[157,173,191,193,257,269,373]),
 (8,[19,67,89,173,173,197,307],[109,109,151,157,157,269,293]),
]
ok=True
for k,L,R in IDS:
    sL=sum(p**k for p in L); sR=sum(p**k for p in R)
    pr=all(isprime(p) for p in L+R)
    diff=sorted(L)!=sorted(R)
    distinct_each=len(set(L))==len(L) and len(set(R))==len(R)
    disjoint=not (set(L)&set(R))
    good= sL==sR and pr and diff and len(L)==len(R)
    ok&=good
    print("k=%d j=%d value=%d equal=%s allprime=%s distinct_multisets=%s each_side_distinct=%s disjoint=%s"%(k,len(L),sL,sL==sR,pr,diff,distinct_each,disjoint))
print("ALL IDENTITIES OK" if ok else "FAILURE")
