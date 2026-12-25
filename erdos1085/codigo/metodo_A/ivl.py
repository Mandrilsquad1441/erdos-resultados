# Minimal rigorous interval arithmetic (outward rounding via nextafter).
import math
from fractions import Fraction as Fr
inf=math.inf
def dn(x): return math.nextafter(x,-inf)
def up(x): return math.nextafter(x,inf)
class I:
    __slots__=('lo','hi')
    def __init__(s,lo,hi=None):
        if hi is None:
            if isinstance(lo,I): s.lo,s.hi=lo.lo,lo.hi; return
            if isinstance(lo,Fr):
                f=float(lo); s.lo=f if Fr(f)<=lo else dn(f); s.hi=f if Fr(f)>=lo else up(f); return
            hi=lo
        s.lo,s.hi=float(lo),float(hi)
    def __add__(s,o): o=I(o) if not isinstance(o,I) else o; return I(dn(s.lo+o.lo),up(s.hi+o.hi))
    __radd__=__add__
    def __neg__(s): return I(-s.hi,-s.lo)
    def __sub__(s,o): o=I(o) if not isinstance(o,I) else o; return I(dn(s.lo-o.hi),up(s.hi-o.lo))
    def __rsub__(s,o): return I(o)-s
    def __mul__(s,o):
        o=I(o) if not isinstance(o,I) else o
        p=[s.lo*o.lo,s.lo*o.hi,s.hi*o.lo,s.hi*o.hi]
        return I(dn(min(p)),up(max(p)))
    __rmul__=__mul__
    def __truediv__(s,o):
        o=I(o) if not isinstance(o,I) else o
        if o.lo<=0<=o.hi: raise ZeroDivisionError('interval division by interval containing 0')
        q=[s.lo/o.lo,s.lo/o.hi,s.hi/o.lo,s.hi/o.hi]
        return I(dn(min(q)),up(max(q)))
    def __rtruediv__(s,o): return I(o)/s
    def sqrt(s):
        if s.lo<0: raise ValueError('sqrt of interval with negative part')
        return I(dn(math.sqrt(s.lo)),up(math.sqrt(s.hi)))
    def contains0(s): return s.lo<=0<=s.hi
    def __repr__(s): return '[%.6g,%.6g]'%(s.lo,s.hi)
def sq(s):
    if s.lo>=0: return I(dn(s.lo*s.lo),up(s.hi*s.hi))
    if s.hi<=0: return I(dn(s.hi*s.hi),up(s.lo*s.lo))
    return I(0.0,up(max(s.lo*s.lo,s.hi*s.hi)))
