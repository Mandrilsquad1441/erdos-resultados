"""Independent Python re-check of the sample witnesses printed by gen_a ("W ...")
and gen_b ("S ..."). Usage: python3 -I check_samples.py p k file..."""
import sys
p, k = int(sys.argv[1]), int(sys.argv[2])
n_ok = n_bad = 0
for fn in sys.argv[3:]:
    for line in open(fn):
        if not (line.startswith("W ") or line.startswith("S ")):
            continue
        parts = dict(tok.split("=", 1) for tok in line.split()[1:])
        C = [int(x) for x in parts["C"].split(",")]
        order = [int(x) for x in parts["ord"].split(",")]
        A = sorted(set(range(1, p)) - set(C))
        ok = (len(set(C)) == k and all(1 <= c < p for c in C) and sorted(order) == A)
        s, seen = 0, set()
        for x in order:
            s = (s + x) % p
            if s in seen:
                ok = False
            seen.add(s)
        if ok:
            n_ok += 1
        else:
            n_bad += 1
            print("BAD", line.strip()[:200])
print(f"p={p} k={k} witnesses_ok={n_ok} bad={n_bad}")
