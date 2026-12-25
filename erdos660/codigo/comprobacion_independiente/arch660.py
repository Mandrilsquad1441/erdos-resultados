# Distinct-distance count of the truncated icosidodecahedron (the only 120-vertex Archimedean solid), as an orbit
# of my own I_h: base point (1/phi, 1/phi, 3+phi) in both coordinate orientations.  Also the snub-free 60-vertex
# truncated icosahedron and truncated dodecahedron for comparison.
import runpy
ns=runpy.run_path('v660.py', run_name='lib')
phi=ns['phi']; Q5=ns['Q5']; orbit=ns['orbit']; count=ns['count']; O=ns['O']; dot=ns['dot']
ip=phi-1
for name,v in [("trunc. icosidodecahedron a",(ip,ip,3+phi)),("trunc. icosidodecahedron b",(ip,3+phi,ip)),
               ("trunc. icosahedron a",(0,1,3*phi)),("trunc. icosahedron b",(0,3*phi,1)),
               ("trunc. dodecahedron a",(0,ip,2+phi)),("trunc. dodecahedron b",(0,2+phi,ip))]:
    L=orbit(v); d=sorted({dot([a-b for a,b in zip(p,L[0])],[a-b for a,b in zip(p,L[0])]).dec() for p in L[1:]})
    print(f"{name}: {len(L)} points, {count(O(L),1)} distances, edge^2 = {float(d[0]):.6f}, second = {float(d[1]):.6f}")
