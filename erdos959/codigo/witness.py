# Build an explicit exact witness for a graph: every direction generator is set to a rational point of the
# unit circle; coordinates are then in Q(sqrt3). Writes JSON with exact coordinates.
import sys, os, json, itertools, collections
from fractions import Fraction as F
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from g6 import parse
from forced import analyse
class K:  # a + b sqrt3
    def __init__(s,a=0,b=0): s.a=F(a); s.b=F(b)
    def __add__(s,o): return K(s.a+o.a,s.b+o.b)
    def __sub__(s,o): return K(s.a-o.a,s.b-o.b)
    def __mul__(s,o): return K(s.a*o.a+3*s.b*o.b, s.a*o.b+s.b*o.a)
    def key(s): return (s.a,s.b)
    def __repr__(s): return "%s %s"%(s.a,s.b)
UNITS=[(F(1),F(0)),(F(3,5),F(4,5)),(F(5,13),F(12,13)),(F(8,17),F(15,17)),(F(20,29),F(21,29))]
def build(s, units=UNITS):
    n,E=parse(s); out=[]; R=analyse(n,E,out=out); best=None
    for r,o in zip(R,out):
        if r[2] or o['npiv']: continue   # need: no forced unit non-edge, no linear relation among generators
        if o['G']!=o['Gu']: continue
        G=o['G']
        if G>len(units): continue
        pts=[]
        for p in o['P']:
            x=K(); y=K()
            for g in range(G):
                a,b=p[g].a,p[g].b   # coefficient a + b w , w = 1/2 + sqrt3/2 i
                cr=K(F(a)+F(b)/2,0); ci=K(0,F(b)/2)          # real, imag parts of coefficient
                ur=K(units[g][0]); ui=K(units[g][1])
                x=x+cr*ur-ci*ui; y=y+cr*ui+ci*ur
            pts.append((x,y))
        d2=collections.Counter()
        for i,j in itertools.combinations(range(n),2):
            dx=pts[i][0]-pts[j][0]; dy=pts[i][1]-pts[j][1]
            d2[(dx*dx+dy*dy).key()]+=1
        if (F(0),F(0)) in d2: continue
        prof=sorted(d2.values(),reverse=True)
        if d2.get((F(1),F(0)),0)!=len(E): continue
        if best is None or prof[1]<best[0][1]: best=(prof,pts)
    return n,E,best
if __name__=="__main__":
    s=sys.argv[1]; n,E,best=build(s)
    if best is None: print("no witness of this simple type"); sys.exit(1)
    prof,pts=best
    print("graph",s,"n",n,"e",len(E),"profile",prof,"gap",prof[0]-prof[1])
    if len(sys.argv)>2:
        json.dump(dict(graph6=s,n=n,edges=E,note="coordinate = a + b*sqrt(3); each entry is [a_x,b_x,a_y,b_y] as fractions",
            points=[[str(x.a),str(x.b),str(y.a),str(y.b)] for x,y in pts],profile=prof),open(sys.argv[2],"w"),indent=1)
