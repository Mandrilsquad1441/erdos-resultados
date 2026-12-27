#!/usr/bin/env python3
"""controles_negativos.py — damaged certificates that the verifier seiv must reject.
Usage (from the folder with the compiled ./sei1 and ./seiv): python3 -I controles_negativos.py [n]"""
import subprocess, sys
n = int(sys.argv[1]) if len(sys.argv) > 1 else 16
lines = subprocess.run(["./sei1", str(n)], capture_output=True, text=True).stdout.strip().split("\n")
def run(ls):
    r = subprocess.run(["./seiv", str(n)], input="\n".join(ls) + "\n", capture_output=True, text=True)
    return r.stdout.strip().split("\n")[0]
def edges(S):
    E = []
    for d in range(1, n // 2 + 1):
        if S >> (d - 1) & 1:
            for x in range(n // 2 if 2 * d == n else n): E.append((x, (x + d) % n))
    return E
def adj(S, a, b):
    d = min((a - b) % n, (b - a) % n); return d > 0 and (S >> (d - 1)) & 1
print("0 original:", run(lines)[:60])
assert run(lines).startswith("VERIFIED")
# pick a certificate with degree >= 4
idx = max(range(len(lines)), key=lambda i: int(lines[i].split()[2]))
p = lines[idx].split(); S = int(p[1]); E = edges(S); cols = p[6:]
tests = []
q = p[:]; q[7] = q[6]; tests.append(("two edges sharing a vertex get the same colour", q))
# two disjoint edges joined by an edge
for i in range(len(E)):
    j = next((j for j in range(len(E)) if len(set(E[i]) | set(E[j])) == 4 and any(adj(S, a, b) for a in E[i] for b in E[j])), None)
    if j is not None: break
q = p[:]; q[6 + j] = q[6 + i]; tests.append(("two disjoint edges joined by an edge get the same colour", q))
q = p[:]; q[5] = str(int(p[3]) + 1); tests.append(("declared k larger than the bound", q))
q = p[:]; q[3] = str(int(p[3]) + 5); tests.append(("bound B inflated", q))
q = p[:]; q[6] = p[5]; tests.append(("a colour equal to k (out of range)", q))
q = p[:-1]; tests.append(("one colour missing", q))
q = p[:]; q[2] = str(int(p[2]) + 1); tests.append(("wrong degree", q))
ok = True
for name, q in tests:
    ls = lines[:]; ls[idx] = " ".join(q); out = run(ls)
    print("-", name, "->", out[:70]); ok &= out.startswith("REJECT")
ls = lines[:idx] + lines[idx + 1:]; out = run(ls)
print("- a certificate line removed ->", out[:70]); ok &= out.startswith("REJECT")
ls = lines[:]; ls[idx] = "%d %d %s %s FAIL 99" % (n, S, p[2], p[3]); out = run(ls)
print("- a FAIL line ->", out[:70]); ok &= out.startswith("REJECT")
print("ALL CONTROLS REJECTED" if ok else "SOME CONTROL WAS ACCEPTED")
