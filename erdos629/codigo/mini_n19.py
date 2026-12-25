#!/usr/bin/env python3
# Small model of the composition used for n(19): the same shape SW(P0, X, flip X), X = OR(AND(Y,Y), AND(OR(h,h),OR(h,h))),
# Y = OR(flip(w), h), with tiny blocks: P0 = Fano (3,3), w = AND(p,p) a (2,1)-pair of type (1,2), h = p a (1,1)-pair.
# Result: a (5,5)-pair of type (95,95) on 27 colours, written in the pair-file format for the exhaustive checkers.
import importlib.util, sys
spec=importlib.util.spec_from_file_location('vt','verify_tree.py'); vt=importlib.util.module_from_spec(spec); spec.loader.exec_module(vt)
p=([frozenset([0])],[frozenset([0])]); fano=[frozenset(s) for s in [(0,1,2),(0,3,4),(0,5,6),(1,3,5),(1,4,6),(2,3,6),(2,4,5)]]; F=(fano,fano)
w=vt.AND(p,p); h=p
Y=vt.OR(vt.flip(w),h); B=vt.AND(vt.OR(h,h),vt.OR(h,h)); X=vt.OR(vt.AND(Y,Y),B)
P=vt.SW(F,X,vt.flip(X))
cols=sorted(set().union(*P[0],*P[1]),key=repr); idx={c:i for i,c in enumerate(cols)}
A=sorted({tuple(sorted(idx[c] for c in S)) for S in P[0]}); Bs=sorted({tuple(sorted(idx[c] for c in S)) for S in P[1]})
print('type',vt.typ(P),'colours',len(cols))
with open(sys.argv[1],'w') as f:
    f.write('%d %d %d %d %d\n'%(len(cols),5,5,len(A),len(Bs)))
    for S in A+Bs: f.write(' '.join(map(str,S))+'\n')
