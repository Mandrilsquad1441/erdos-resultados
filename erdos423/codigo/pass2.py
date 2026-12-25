# second pass with other parameters: pass2.py HOLESFILE LO HI CHUNK V0 SB ; compares each chunk with the list
import sys, subprocess, bisect
hf, lo0, hi0, d, v0, sb = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), int(sys.argv[4]), sys.argv[5], sys.argv[6]
H = [int(x) for x in open(hf).read().split()]
lo = lo0; tot = 0
while lo < hi0:
    hi = min(lo + d, hi0); known = (hi + 16) // 2 + (1 << 20)
    p = subprocess.run(["nice", "-n", "10", "./final/h423", "range", hf, str(known), str(lo), str(hi), v0, sb], stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    assert p.returncode == 0, p.stderr
    out = [int(x) for x in p.stdout.split()]
    mine = H[bisect.bisect_left(H, lo):bisect.bisect_left(H, hi)]
    tot += len(out)
    print("[%d, %d) V0=%s: %d holes %s | %s" % (lo, hi, v0, len(out), "EQUAL" if out == mine else "DIFFERENT", p.stderr.decode().strip().split("\n")[-1]), flush=True)
    lo = hi
print("total holes", tot)
