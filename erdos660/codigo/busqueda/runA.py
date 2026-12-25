import fixs2, grid2b as g, sys, time
for spec in sys.argv[1:]:
    t0=time.time(); C=fixs2.make(spec)
    r=g.grid2(C,N=int(__import__("os").environ.get("GN","90")),report=6)
    print(spec,'n=',C.n,'generic',C.k,'best',r,'%.0fs'%(time.time()-t0),flush=True)
