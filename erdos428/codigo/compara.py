# Erdos #428: compares the outputs of the independent programs.
#   python3 compara.py DATOS_DIR
# Small H (10..400, 500, 1000, 2000): m1, m2 all, m2 cand and quick.py (M4) against the literal brute force m3.
# Large H: m1 against m2 cand (and m2 all where present): R(H), maximiser, pi(2H) and the total sum S must agree.
import re, sys, os
D = sys.argv[1] if len(sys.argv) > 1 else "."
KEY = re.compile(r"H=(\d+) .*?R=(\d+)/(\d+)=\S+ m=(\d+) n=(\d+) d=(\d+)")
FULL = re.compile(r"H=(\d+) pi\(2H\)=(\d+) R=(\d+)/(\d+)=\S+ m=(\d+) n=(\d+) d=(\d+) S=(\d+)")
def load(fn, rx):
    out = {}
    for line in open(os.path.join(D, fn)):
        g = rx.search(line)
        if g: v = tuple(map(int, g.groups())); out[v[0]] = v
    return out
ok = True
ref = load("m3_small.txt", KEY)
for fn in ("m1_small.txt", "m2all_small.txt", "m2cand_small.txt", "m4_small.txt"):
    x = load(fn, KEY)
    same = (x == ref)
    ok &= same
    print("%-18s %3d values  %s m3 (literal)" % (fn, len(x), "==" if same else "!="))
x = load("m3py_small.txt", KEY)
same = all(ref.get(H) == v for H, v in x.items())
ok &= same
print("%-18s %3d values  %s m3 (literal, C)" % ("m3py_small.txt", len(x), "==" if same else "!="))
big1 = load("m1.txt", FULL)
for fn in ("m2cand.txt", "m2all.txt"):
    x = load(fn, FULL)
    common = sorted(set(x) & set(big1))
    bad = [H for H in common if x[H] != big1[H]]
    ok &= not bad
    print("%-18s agrees with m1.txt (R, m, n, d, pi(2H), S) on H in %s%s" % (fn, common, "  MISMATCH %s" % bad if bad else ""))
print("ALL EQUAL" if ok else "DIFFERENCES FOUND")
sys.exit(0 if ok else 1)
