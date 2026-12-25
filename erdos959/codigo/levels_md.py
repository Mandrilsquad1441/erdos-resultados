import sys, collections
TH={4:0,5:0,6:6,7:8,8:10,9:13,10:16,11:19,12:24}
for n in range(4,int(sys.argv[1])+1):
    lv=collections.defaultdict(list)
    for l in open('feas_%d.txt'%n):
        t=l.split()
        if len(t)==4 and t[0]=="F": lv[int(t[2])].append(int(t[3]))
    top=max(lv); parts=[]
    for e in range(top,max(TH[n],top-5)-1,-1):
        if e in lv: parts.append("$e=%d$: %d, $m\\ge%d$ (%d)"%(e,len(lv[e]),min(lv[e]),e-min(lv[e])))
    print("- $n=%d$: "%n+"; ".join(parts)+".")
