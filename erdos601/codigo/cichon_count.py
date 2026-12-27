# Count aleph_1/aleph_2 assignments to Cichon's diagram (values 1,2) respecting
# the ZFC relations, and classify them for Erdos #601 below omega_2.
from itertools import product
names = ["addN","covN","nonN","cofN","addM","covM","nonM","cofM","b","d"]
le = [("addN","addM"),("addN","covN"),("addM","b"),("addM","covM"),
      ("covN","nonM"),("covM","nonN"),("covM","d"),("b","d"),("b","nonM"),
      ("nonM","cofM"),("d","cofM"),("nonN","cofN"),("cofM","cofN")]
ok = []
for vals in product([1,2], repeat=len(names)):
    v = dict(zip(names, vals))
    if any(v[a] > v[b] for a, b in le): continue
    if v["addM"] != min(v["b"], v["covM"]): continue
    if v["cofM"] != max(v["d"], v["nonM"]): continue
    ok.append(v)
print("consistent assignments:", len(ok))
old_pos = [v for v in ok if v["d"] == 2 or v["covN"] == 2]
old_neg = [v for v in ok if v["cofN"] == 1]
new_pos = [v for v in ok if v["cofM"] == 2 and not (v["d"] == 2 or v["covN"] == 2)]
undec = [v for v in ok if v["cofM"] == 1 and v["cofN"] == 2]
print("decided before (d=2 or covN=2 -> holds):", len(old_pos))
print("decided before (cofN=1 -> fails):", len(old_neg))
print("newly decided (cofM=2, d=covN=1 -> holds):", len(new_pos))
for v in new_pos: print("   ", {k: v[k] for k in names})
print("still open (cofM=1<cofN=2):", len(undec))
for v in undec: print("   ", {k: v[k] for k in names})
assert len(old_pos) + len(old_neg) + len(new_pos) + len(undec) == len(ok)
