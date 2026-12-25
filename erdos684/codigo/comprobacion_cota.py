# Coordinator's own computation of the explicit lower bound B of Proposition 6 with real primes (own code).
# Y=floor(C*L^2), H=ceil(3Y/L), l=floor(yY)+H, N=Y-floor(yY), lambda'=L.  c'_p=#{j>=2: l<jp<=Y};
# theta_t = sum of log p over p<=Y with c'_p>=t;  B = (1/N) sum_t sum_{i=1..H} (theta_t - i L)_+ .
import sys, math
L=float(sys.argv[1]); C=float(sys.argv[2]); ya,yb=int(sys.argv[3]),int(sys.argv[4])
Y=int(C*L*L); H=math.ceil(3*Y/L); fy=(ya*Y)//yb; l=fy+H; N=Y-fy
sv=bytearray([1])*(Y+1); sv[0]=sv[1]=0
for p in range(2,int(Y**0.5)+1):
    if sv[p]: sv[p*p::p]=bytearray(len(range(p*p,Y+1,p)))
th={}
for p in range(2,Y//2+1):
    if sv[p]:
        c=max(0, Y//p - max(1, l//p))
        if c: th[c]=th.get(c,0.0)+math.log(p)
tmax=max(th); theta=[0.0]*(tmax+2)
for c in range(tmax,0,-1): theta[c]=theta[c+1]+th.get(c,0.0)
tot=0.0
for t in range(1,tmax+1):
    m=min(H,int(theta[t]/L)); tot+=m*theta[t]-L*m*(m+1)/2
B=tot/N
print(f"L={L:g} y={ya}/{yb} C={C} Y={Y} H={H} B/(2L)={B/(2*L):.4f}")
