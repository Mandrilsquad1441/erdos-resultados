"""Brute-force F_r(n) from the definition only (no lemma): depth-first search over subsets of {1..n}
in decreasing order, keeping the products of all j-subsets (j<=r) of the chosen elements; a new element x is
rejected iff some r-subset containing x has the product of an r-subset already present, or two r-subsets
containing x have equal products.  Uses F(n) in {F(n-1), F(n-1)+1}.
Usage: python3 -I brute.py r N"""
import sys
def table(r, N):
    F = [0]
    for n in range(1, N + 1):
        target = F[-1] + 1
        # search a set of size target inside {1..n} that contains n (else F(n-1) would be >= target)
        found = False
        # Q[j] = set of products of j-subsets of chosen (j=0..r-1 as lists), PR = set of r-subset products
        def rec(x, need, Q, PR):
            nonlocal found
            if need == 0:
                return True
            if x < need:  # not enough numbers left
                return False
            if x < len(F) and F[x] < need:  # {1..x} cannot contain need elements
                return False
            # r-subset products that contain x: x * (products of (r-1)-subsets)
            new = [x * q for q in Q[r - 1]]
            if len(set(new)) == len(new) and not PR.intersection(new):
                Q2 = [Q[0]] + [Q[j] + [x * q for q in Q[j - 1]] for j in range(1, r)]
                if rec(x - 1, need - 1, Q2, PR.union(new)):
                    return True
            return rec(x - 1, need, Q, PR)
        # force n in the set
        Q = [[1]] + [[] for _ in range(1, r)]
        new = [n * q for q in Q[r - 1]]
        Q2 = [Q[0]] + [Q[j] + [n * q for q in Q[j - 1]] for j in range(1, r)]
        ok = rec(n - 1, target - 1, Q2, set(new))
        F.append(F[-1] + (1 if ok else 0))
    return F[1:]
if __name__ == '__main__':
    r = int(sys.argv[1]); N = int(sys.argv[2])
    print(' '.join(map(str, table(r, N))))
