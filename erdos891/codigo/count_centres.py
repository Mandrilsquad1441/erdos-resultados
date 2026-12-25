# count R = p1^a1...pk^ak (all a_i >= 1) with R <= X, exact integer recursion
import sys
def count(ps, X):
    def rec(i, v):
        if i == len(ps): return 1
        c = 0; v *= ps[i]
        while v <= X:
            c += rec(i+1, v); v *= ps[i]
        return c
    return rec(0, 1)
ps = [2,3,5,7,11,13,17,19,23,29]
for k, X in [(int(a), int(b)) for a, b in (s.split(':') for s in sys.argv[1:])]:
    print(k, X, count(ps[:k], X))
