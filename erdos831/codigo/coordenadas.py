#!/usr/bin/env python3
# Prints s_i = sqrt(u_i) (40 digits) and the points of each configuration. Decimal only; for orientation, not part of the proof.
from decimal import Decimal as D, getcontext
getcontext().prec=80
def newton(fun,x0):
    x=D(x0)
    for _ in range(200):
        h=D(10)**-40; nx=x-fun(x)/((fun(x+h)-fun(x-h))/(2*h))
        if abs(nx-x)<D(10)**-75: return nx
        x=nx
    return x
z=newton(lambda t:3*t**3-34*t**2+148*t-248,"4.377"); c=z.sqrt(); d=(z-4).sqrt()
F=[(1,0,0),(D(77)/6,D(-29)/6,D(5)/8),(D(50)/3,-6,D(3)/4),(D(22)/3,D(-19)/6,D(1)/2),(5,D(-11)/6,D(1)/4)]
G=[(1,0,0),(D(-211)/6,D(27)/2,D(-15)/8),(32,D(-34)/3,D(7)/4),(D(65)/3,D(-49)/6,D(5)/4),(D(-28)/3,D(19)/6,D(-1)/2)]
ev=lambda q:D(q[0])+D(q[1])*z+D(q[2])*z*z
u=[(c*ev(F[i])+d*ev(G[i]))/2 for i in range(5)]
R4=lambda a,b,cc,u: (u[a]*u[b]+1)*(u[a]*u[cc]+1)*(u[b]*u[cc]+1)/(u[a]*u[b]*u[cc])
def bis(f,lo,hi):
    lo,hi=D(lo),D(hi); fl=f(lo)
    for _ in range(260):
        mid=(lo+hi)/2; fm=f(mid)
        if (fm<0)==(fl<0): lo,fl=mid,fm
        else: hi=mid
    return (lo+hi)/2
u.append(bis(lambda v:R4(3,3,5,u[:5]+[v])-R4(2,3,4,u[:5]+[v]),"0.0431","0.0433"))
u.append(bis(lambda v:R4(0,1,6,u[:6]+[v])-R4(2,3,3,u[:6]+[v]),"0.0165","0.01655"))
u.append(bis(lambda v:R4(4,4,7,u[:7]+[v])-R4(3,5,6,u[:7]+[v]),"0.04078","0.04084"))
print("z  =",str(z)[:45]); print("c=sqrt(z) =",str(c)[:45]); print("d=sqrt(z-4) =",str(d)[:45])
for i,x in enumerate(u): print("u_%d = %s   s_%d = sqrt(u_%d) = %s"%(i,str(x)[:42],i,i,str(x.sqrt())[:42]))
