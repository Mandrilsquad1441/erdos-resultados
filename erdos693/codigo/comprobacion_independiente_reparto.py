# run693.py K N PIECES PROCS LOGS OUTTABLE -- split [1, N^K] into pieces of about equal work, run m693 on them
# in parallel, merge in order, write "n a s" lines (s = -1 when a = 0).
import sys, os, math, struct, subprocess
from concurrent.futures import ThreadPoolExecutor
K, N, PIECES, PROCS, LOGS = map(int, sys.argv[1:6]); OUT = sys.argv[6]
here = os.path.dirname(os.path.abspath(__file__))
TOP = N ** K; S = 2 ** LOGS
def w(M):  # rough work density: updates ~ 2 ln(N / M^(1/K)) + ln 2 per integer, plus per-n overhead per block
    r = M ** (1.0 / K)
    return max(0.0, 2 * math.log(N / r)) + 0.7 + 5.0 * max(0.0, N - r) / S
# cumulative work on a log-spaced grid
grid = [1]
while grid[-1] < TOP: grid.append(min(TOP, max(grid[-1] + 1, int(grid[-1] * 1.01))))
cum = [0.0]
for a, b in zip(grid, grid[1:]): cum.append(cum[-1] + w((a + b) / 2) * (b - a))
cuts = [1]
for j in range(1, PIECES):
    t = cum[-1] * j / PIECES
    i = next(i for i, c in enumerate(cum) if c >= t)
    c = grid[i]
    if c > cuts[-1]: cuts.append(c)
cuts.append(TOP + 1)
pieces = [(cuts[i], cuts[i + 1] - 1) for i in range(len(cuts) - 1)]
tmp = os.path.join(here, f"pieces_k{K}_N{N}"); os.makedirs(tmp, exist_ok=True)
def run(ix):
    lo, hi = pieces[ix]; f = os.path.join(tmp, f"p{ix:04d}.bin")
    subprocess.run([os.path.join(here, "m693"), str(K), str(N), str(lo), str(hi), str(LOGS), f], check=True)
    return f
with ThreadPoolExecutor(PROCS) as ex: files = list(ex.map(run, range(len(pieces))))
first = [0] * (N + 1); last = [0] * (N + 1); g = [0] * (N + 1); pos = [0] * (N + 1)
for f in files:
    with open(f, "rb") as h:
        nstart, nn = struct.unpack("<QQ", h.read(16)); assert nn == N
        data = h.read()
    for i in range(N - nstart + 1):
        F, L, G, P = struct.unpack_from("<QQQQ", data, 32 * i); n = nstart + i
        if not F: continue
        if not first[n]: first[n], last[n], g[n], pos[n] = F, L, G, P; continue
        cross = F - last[n]
        if cross > g[n]: g[n], pos[n] = cross, last[n]
        if G > g[n]: g[n], pos[n] = G, P
        last[n] = L
with open(OUT, "w") as o:
    for n in range(2, N + 1): o.write(f"{n} {g[n]} {pos[n] if g[n] else -1}\n")
print("pieces", len(pieces), "written", OUT)
