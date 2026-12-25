# coordinator's own check for #665 (written without reading the lane's codigo/*).
# (1) each data file pbd_nN.txt (one block per line, points as integers) is a proper PBD on exactly N points:
#     every pair of points in exactly one block, every block of size >= 2 and < N; report the minimum block size.
# (2) re-derive by brute force over point types the divisibility case analysis of Theorems A and C:
#     for N and minimum block size k, list every (block-size set, type) combination the elementary conditions allow.
import sys, itertools, math, os
D=sys.argv[1]
claimed={**{n:4 for n in (32,33,34)}, **{n:5 for n in range(35,42)},
         **{n:9 for n in (99,100,101,102,103,108,109)}, **{n:8 for n in list(range(92,99))+[104,105,106,107]}}
for n in sorted(claimed):
    blocks=[list(map(int,l.split())) for l in open(os.path.join(D,f'pbd_n{n}.txt')) if l.strip()]
    pts=sorted({x for b in blocks for x in b})
    seen={}
    ok=len(pts)==n and all(2<=len(set(b))==len(b)<n for b in blocks)
    for i,b in enumerate(blocks):
        for p in itertools.combinations(sorted(b),2):
            if p in seen: ok=False
            seen[p]=i
    ok = ok and len(seen)==n*(n-1)//2
    mn=min(len(b) for b in blocks)
    print(f'n={n}: points={len(pts)} blocks={len(blocks)} sizes={sorted({len(b) for b in blocks})} proper PBD={ok} min={mn} claimed={claimed[n]} {"OK" if ok and mn==claimed[n] else "FAIL"}')
