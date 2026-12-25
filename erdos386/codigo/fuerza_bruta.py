# Literal brute force (standard library): for every 4 <= n <= NMAX and 2 <= k <= n-2,
# computes C(n,k) with math.comb, factors it by trial division over the primes <= n
# (every prime factor of C(n,k) is <= n), and accepts it when it is squarefree and its prime
# factors are consecutive primes.  Prints the accepted pairs.
import sys, math

def main():
    NMAX = int(sys.argv[1])
    primes = [p for p in range(2, NMAX + 1) if all(p % d for d in range(2, int(p ** 0.5) + 1))]
    found = []
    for n in range(4, NMAX + 1):
        ps = [p for p in primes if p <= n]
        for k in range(2, n - 1):
            b = math.comb(n, k)
            sup = []
            ok = True
            for i, p in enumerate(ps):
                if b % p == 0:
                    b //= p
                    if b % p == 0:
                        ok = False
                        break
                    sup.append(i)
                if b == 1:
                    break
            if ok and b == 1 and sup and sup[-1] - sup[0] + 1 == len(sup):
                found.append((n, k))
    for n, k in found:
        print(n, k)
    print('pairs with k<=n/2:', [(n, k) for n, k in found if 2 * k <= n])

main()
