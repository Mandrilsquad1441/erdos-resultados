# plus_edge.py : for a witness graph G, write G + e for one non-edge e (chosen with a fixed
# random seed), as a control: on a maximal Q3-free witness every such G + e must contain Q3.
# Usage: python3 -I plus_edge.py witness.txt out.txt [seed]
import sys, random
fn, out = sys.argv[1], sys.argv[2]
seed = int(sys.argv[3]) if len(sys.argv) > 3 else 1
with open(fn) as f:
    tok = f.read().split()
n, m = int(tok[0]), int(tok[1])
E = set()
for k in range(m):
    u, v = int(tok[2 + 2 * k]), int(tok[3 + 2 * k])
    E.add((min(u, v), max(u, v)))
non = [(u, v) for u in range(n) for v in range(u + 1, n) if (u, v) not in E]
rng = random.Random(seed)
e = rng.choice(non)
with open(out, "w") as f:
    f.write("%d %d\n" % (n, m + 1))
    for u, v in sorted(E | {e}):
        f.write("%d %d\n" % (u, v))
print("added non-edge", e)
