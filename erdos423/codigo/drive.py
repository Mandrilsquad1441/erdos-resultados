import sys, subprocess, os, time
# usage: drive.py HOLESFILE START TARGET V0 MAXCHUNK NPAR
hf, start, target, v0, maxchunk, npar = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), sys.argv[4], int(sys.argv[5]), int(sys.argv[6])
AL = 1 << 20
known = start
while known < target:
    # chunks [known + i*d, known+(i+1)*d), need (hi+16)/2 <= known
    top = min(target, 2 * known - 2 * AL)
    d = min(maxchunk, ((top - known) // npar) // AL * AL)
    k = npar
    if d < AL:
        d = (top - known) // AL * AL; k = 1
    chunks = []
    for i in range(k):
        lo = known + i * d; hi = min(lo + d, top)
        if lo < hi: chunks.append((lo, hi))
    procs = []
    for lo, hi in chunks:
        out = open(f"chunks/c_{lo}_{hi}.txt", "w"); err = open(f"chunks/c_{lo}_{hi}.log", "w")
        procs.append((subprocess.Popen(["nice", "-n", "10", "./h423", "range", hf, str(known), str(lo), str(hi), v0], stdout=out, stderr=err), out, err, lo, hi))
    for p, out, err, lo, hi in procs:
        rc = p.wait(); out.close(); err.close()
        if rc != 0: sys.exit(f"chunk {lo} {hi} failed rc={rc}")
    with open(hf, "a") as f:
        for lo, hi in chunks:
            f.write(open(f"chunks/c_{lo}_{hi}.txt").read())
    known = chunks[-1][1]
    open(hf+".known","w").write(str(known))
    print(time.strftime("%H:%M:%S"), "known", known, flush=True)
