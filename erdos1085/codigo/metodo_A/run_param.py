import sys, param3
for line in open(sys.argv[1]):
    g=line.strip(); out='UNDECIDED'
    for k in range(0,14):
        c=param3.certify(g,skip=k) or 'exhausted'
        if c.startswith('CERTIFIED'): out='EXCLUDED (param choice %d): %s'%(k,c[:300]); break
        if c.startswith('no param') or c=='exhausted': out='UNDECIDED after %d choices'%k; break
    print(g,out,flush=True)
