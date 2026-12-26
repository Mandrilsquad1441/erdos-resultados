import sys
# usage: gen.py kind N out ; kind in eis, sq ; take N lattice points nearest to a centre (ties broken deterministically)
kind=sys.argv[1]; N=int(sys.argv[2]); out=sys.argv[3]
cx,cy = (float(sys.argv[4]),float(sys.argv[5])) if len(sys.argv)>5 else (0.0,0.0)
R=int(N**0.5)+6
pts=[]
for x in range(-R,R+1):
    for y in range(-R,R+1):
        if kind=='eis':
            # basis 1, e^{i pi/3}: Q = 2(x^2+xy+y^2) (Gram 2,1,2), true |.|^2 = x^2+xy+y^2
            dx,dy=x-cx,y-cy; d=dx*dx+dx*dy+dy*dy
        else:
            dx,dy=x-cx,y-cy; d=dx*dx+dy*dy
        pts.append((d,x,y))
pts.sort()
pts=pts[:N]
g = '2 1 2' if kind=='eis' else '1 0 1'
with open(out,'w') as f:
    f.write('%s %d\n'%(g,N)); f.write('\n'.join('%d %d'%(p[1],p[2]) for p in pts)+'\n')
