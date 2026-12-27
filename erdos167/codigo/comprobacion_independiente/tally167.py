import os, sys
C=(sys.argv[1].rstrip('/')+'/') if len(sys.argv)>1 else './'
# filters (a class is "outside" only if it passes all): has triangles; deg>=11 (Delta<=10, mad<7, planar, treewidth<=6, n<=11);
# omega>=5 (no K5 => may be triangle-3-colourable; K4 = odd wheel W3: Lakshmanan-Bujtas-Tuza 2012; also covers 4-colourable);
# not 4-colourable (redundant safety); 8deg<7n (Tuza e>=7n^2/16); K33 subgraph (Krivelevich, K33-subdivision-free);
# maxtri>=5 (Tsujimura 2611.11128); induced C4 (chordal / split classes); |P|>=5 (nu<=4 characterisation 8wxadt)
hdr='n classes withtri deg>=11 omega>=5 chi>=5 8deg<7n K33 maxtri>=5 indC4 |P|>=5'
print(hdr); tot=[0]*9; out=[]
for n in range(3,44):
    fp=C+f'p167_n{n}.txt'; fc=C+f'c{n}.txt'
    if not (os.path.exists(fp) and os.path.exists(fc)): continue
    pr={int(l.split()[1]):list(map(int,l.split())) for l in open(fp)}
    P={}
    for l in open(fc):
        t=l.split(); P[int(t[1])]=int(t[3])
    if len(pr)!=len(P): print('incomplete',n); continue
    c=[0]*9
    for S,f in pr.items():
        _,_,deg,w,al,col4,mint,maxt,k33,claw,c4=f
        if P[S]==0: continue
        c[0]+=1
        if deg<11: continue
        c[1]+=1
        if w<5: continue
        c[2]+=1
        if col4: continue
        c[3]+=1
        if 8*deg>=7*n: continue
        c[4]+=1
        if not k33: continue
        c[5]+=1
        if maxt<=4: continue
        c[6]+=1
        if not c4: continue
        c[7]+=1
        if P[S]<5: continue
        c[8]+=1
    tot=[a+b for a,b in zip(tot,c)]; out.append((n,len(pr),c[0],c[8]))
    print(n,len(pr),*c)
print('total',*tot)
with open(C+'fuera_de_teoremas.txt','w') as g:
    g.write('n clases con_triangulos fuera_de_teoremas_conocidos\n')
    for n,a,b,d in out: g.write(f'{n} {a} {b} {d}\n')
