# per-level summary from a scan output: number of feasible graphs, min m, bound e - min m
import sys, collections
for fn in sys.argv[1:]:
    lv=collections.defaultdict(list)
    for l in open(fn):
        t=l.split()
        if len(t)==4 and t[0]=="F": lv[int(t[2])].append((int(t[3]),t[1]))
    print(fn)
    best=-1
    for e in sorted(lv,reverse=True):
        mm=min(lv[e]); best=max(best,e-mm[0])
        print("  e=%d feasible=%d min m=%d  (e-m=%d)  graphs attaining: %s"%(e,len(lv[e]),mm[0],e-mm[0]," ".join(g for m,g in sorted(lv[e]) if m==mm[0])[:90]))
    emin=min(lv); print("  max over scanned levels of e-m = %d ; unscanned levels e<=%d give at most %d"%(best,emin-1,emin-2))
