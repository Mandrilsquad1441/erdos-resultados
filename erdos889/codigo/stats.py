import sys,re,os
d=sys.argv[1]; lo=int(sys.argv[2]); hi=int(sys.argv[3])
n=b=h=t=o=0
for f in sorted(os.listdir(d)):
    s=open(os.path.join(d,f)).read()
    m=re.search(r"A=(\d+) B=(\d+)",s)
    if not m: continue
    a,bb=int(m.group(1)),int(m.group(2))
    if a<lo or a>=hi: continue
    r=re.search(r"blocks=(\d+) (?:hits|marks)=(\d+) (?:tier2_blocks|local_blocks)=(\d+) open=(\d+)",s)
    n+=1; b+=int(r.group(1)); h+=int(r.group(2)); t+=int(r.group(3)); o+=int(r.group(4))
print("strips=%d blocks=%d witnesses=%d local=%d open=%d"%(n,b,h,t,o))
