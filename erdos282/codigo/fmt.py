# fmt.py -- format merged results (histogram table, record table) as Markdown
import sys, re
def abbrev(seq):
    # compress runs of +1 of length >= 5 as "x, …, y"
    out = []; i = 0
    while i < len(seq):
        j = i
        while j + 1 < len(seq) and seq[j + 1] == seq[j] + 1: j += 1
        if j - i >= 4:
            out += [str(seq[i]), str(seq[i + 1]), "…", str(seq[j])]
        else:
            out += [str(x) for x in seq[i:j + 1]]
        i = j + 1
    return ", ".join(out)

def sep(n):
    s = str(n); r = ""
    while len(s) > 3: r = "\u202f" + s[-3:] + r; s = s[:-3]
    return s + r

mode = sys.argv[1]
if mode == "hist":
    line = [l for l in open(sys.argv[2]) if l.startswith("HIST")][0]
    pairs = [tuple(map(int, t.split(":"))) for t in line.split()[1:]]
    ncol = 3
    rows = (len(pairs) + ncol - 1) // ncol
    print("| " + " | ".join(["$L$ | fracciones"] * ncol) + " |")
    print("|" + "---:|---:|" * ncol)
    for r in range(rows):
        cells = []
        for c in range(ncol):
            k = c * rows + r
            if k < len(pairs): cells += [str(pairs[k][0]), sep(pairs[k][1])]
            else: cells += ["", ""]
        print("| " + " | ".join(cells) + " |")
elif mode == "rec":
    print("| $b$ | $L$ | numeradores $a_0,a_1,\\dots$ |")
    print("|---:|---:|:---|")
    for l in open(sys.argv[2]):
        b, t, s = l.split()[:3]
        print("| %s | %s | %s |" % (sep(int(b)), t, abbrev([int(x) for x in s.split(",")])))
