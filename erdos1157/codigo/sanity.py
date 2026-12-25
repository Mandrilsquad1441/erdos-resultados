"""Sanity checks on the tables of the write-up (Erdos #1157).
For each family the list holds f(n) for consecutive n starting at n0 (n0 = k, where f = s-1).
Checks: nondecreasing in n; averaging bound f(n) <= floor(n f(n-1)/(n-r)); for r=3 (10,8)
the bound |E| <= (3/8) C(n,2).  Prints which values attain the averaging bound."""
from math import comb
tables = {  # (r,k,s): (n0, values, set of n whose value is new here)
    (4, 6, 3): (6, [2, 4, 8, 14, 22, 32, 48], {10, 11, 12}),
    (4, 7, 3): (7, [2, 4, 6, 10, 12, 15], {11, 12}),
    (4, 7, 4): (7, [3, 6, 10, 15, 21], {10, 11}),
    (4, 8, 3): (8, [2, 3, 5, 6, 9, 13, 14], {14}),
    (4, 8, 4): (8, [3, 5, 8, 12, 15, 19], {12, 13}),
    (4, 8, 5): (8, [4, 7, 11, 16, 21], {11, 12}),
    (3, 9, 7): (9, [6, 8, 11, 13, 16, 20, 22], {10, 11, 12, 13, 14, 15}),
    (3, 10, 8): (10, [7, 9, 12, 14], {11, 12, 13}),
}
bad = 0
for (r, k, s), (n0, vals, new) in tables.items():
    assert vals[0] == s - 1
    for i in range(1, len(vals)):
        n = n0 + i
        ub = n * vals[i - 1] // (n - r)
        ok = vals[i - 1] <= vals[i] <= ub
        if (r, k, s) == (3, 10, 8):
            ok = ok and 8 * vals[i] <= 3 * comb(n, 2)
        bad += not ok
        tag = 'new' if n in new else 'known'
        print(f"r={r} ({k},{s}) n={n}: f={vals[i]} avg-bound={ub} {'ATTAINED' if vals[i]==ub else ''} [{tag}] {'OK' if ok else 'FAIL'}")
print('FAILURES', bad)
