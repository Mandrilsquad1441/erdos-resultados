# Literal checker: reads a colouring (digits, optionally separated by spaces) and checks
# every 4-term AP {a, a+d, a+2d, a+3d} in {1..N}, d >= 1, receives >= 3 distinct colours.
import sys
def parse(s):
    s = s.strip()
    if ' ' in s or ',' in s:
        return [int(t) for t in s.replace(',', ' ').split()]
    return [int(ch, 36) for ch in s]
def check(c):
    N = len(c)
    col = {i + 1: c[i] for i in range(N)}   # 1-based
    bad = []; n = 0
    for d in range(1, N):
        for a in range(1, N + 1):
            if a + 3 * d > N: break
            n += 1
            if len({col[a], col[a + d], col[a + 2 * d], col[a + 3 * d]}) < 3:
                bad.append((a, d))
    return n, bad
for fn in sys.argv[1:]:
    c = parse(open(fn).read())
    n, bad = check(c)
    print(f"{fn}: N={len(c)} colours_used={len(set(c))} APs={n} bad={len(bad)}" + (f" first_bad={bad[:3]}" if bad else " OK"))
