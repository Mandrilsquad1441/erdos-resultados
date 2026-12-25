# Sampled windows: the independent checker w423 recomputes [lo, lo+SIZE) from the holes below the window
# and the result is compared with the corresponding stretch of the list.
# usage: windows.py HOLESFILE KLO KHI NWIN SIZE SEED NPAR [extra lo ...]
import sys, random, subprocess, bisect
hf, klo, khi, nwin, size, seed, npar = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), int(sys.argv[4]), int(sys.argv[5]), int(sys.argv[6]), int(sys.argv[7])
H = [int(x) for x in open(hf).read().split()]
complete = 1 << khi
rnd = random.Random(seed)
los = [rnd.randrange(1 << klo, (1 << khi) - size) for _ in range(nwin)] + [int(x) for x in sys.argv[8:]]
ok = 0; tot = 0
for b in range(0, len(los), npar):
    batch = los[b:b + npar]
    ps = [(lo, subprocess.Popen(["nice", "-n", "10", "./w423", hf, str(1 << (khi - 1) if lo + size <= (1 << khi) - 64 else 1 << khi), str(lo), str(lo + size)], stdout=subprocess.PIPE, stderr=subprocess.DEVNULL)) for lo in batch]
    for lo, p in ps:
        out = [int(x) for x in p.communicate()[0].split()]
        assert p.returncode == 0
        mine = H[bisect.bisect_left(H, lo):bisect.bisect_left(H, lo + size)]
        same = (out == mine); ok += same; tot += len(mine)
        print("window [%d, %d): %d holes  %s" % (lo, lo + size, len(mine), "EQUAL" if same else "DIFFERENT"), flush=True)
print("windows: %d, equal: %d, holes compared: %d" % (len(los), ok, tot))
