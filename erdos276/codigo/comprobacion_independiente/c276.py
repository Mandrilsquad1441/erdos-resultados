# Coordinator's independent check for #276 (written without looking at the lane's code).
# Certificate: with V_n = V_n(3,1) = L_{2n}, and S even, V_S - 2 = L_{2S} - 2 = 5*F_S^2.
# So gcd(V_S - 2, w) == 1 implies no prime factor of w divides F_S, i.e. (Lemma C) no prime factor of w has Y-smooth rank.
import sys, math
q=int("129511502555081082458723990740612592095319437933512025195406541068394745828231264515958532145970461367703231950382110924410768870")
assert len(str(q))==129
def fib_pair(n):            # (F_n, F_{n+1}) for n >= 0, exact
    if n==0: return (0,1)
    a,b=fib_pair(n>>1); c=a*(2*b-a); d=a*a+b*b
    return (d,c+d) if n&1 else (c,d)
def F(n):
    if n>=0: return fib_pair(n)[0]
    m=-n; return (-1)**(m+1)*fib_pair(m)[0]
def L(n): return F(n-1)+F(n+1)
def x(n): x0=1+q*q; x1=q*q+2*q; return x0*F(n-1)+x1*F(n)
def u(k): return F(k)+q*F(k+1)
def v(k): return L(k)+q*L(k+1)
for k in range(-40,40): assert x(2*k+1)==u(k)*v(k)
for n in range(-30,30): assert x(n+2)==x(n+1)+x(n)
print('identity x_{2k+1}=u_k v_k ok for -40<=k<40; |u_-31|,|v_-31| digits:',len(str(abs(u(-31)))),len(str(abs(v(-31)))), ' x_-61 digits:',len(str(abs(x(-61)))))
def primes(n):
    s=bytearray([1])*(n+1); s[0]=s[1]=0
    for i in range(2,math.isqrt(n)+1):
        if s[i]: s[i*i::i]=bytearray(len(range(i*i,n+1,i)))
    return [i for i in range(n+1) if s[i]]
def ladderV(Vm,e,w):        # V_{m*e} from V_m (Q=1): Chebyshev composition via Montgomery ladder
    a,b=2,Vm               # (V_0(V_m), V_1(V_m))
    for bit in bin(e)[2:]:
        if bit=='1': a,b=(a*b-Vm)%w,(b*b-2)%w
        else: a,b=(a*a-2)%w,(a*b-Vm)%w
    return a
def cert(w,Y,PR):
    w=abs(w); V=3
    for r in PR:
        if r>Y: break
        pe=r
        while pe*r<=w+1: pe*=r
        V=ladderV(V,pe,w)
    return math.gcd(V-2,w)
mode=sys.argv[1]
if mode=='control':
    PR=primes(1000)
    w=abs(x(-1)); print('x_-1 = 2q-1 ?',w==2*q-1,' 379 | x_-1:',w%379==0)
    for Y in (5,7):
        g=cert(w,Y,PR); print('Y=',Y,'gcd has 379:',g%379==0)
    PR=primes(10**6)
    # 439243801 | u_61 and its rank
    p=439243801; print('439243801 | u_61:',u(61)%p==0)
    z=None; a,b=0,1
    # rank via divisors of p-(5/p)
    leg=pow(5,(p-1)//2,p); t=p-1 if leg==1 else p+1
    def fmod(n,m):
        def fp(n):
            if n==0: return (0,1)
            a,b=fp(n>>1); c=a*(2*b-a)%m; d=(a*a+b*b)%m
            return (d,(c+d)%m) if n&1 else (c,d)
        return fp(n)[0]
    z=t
    for r in [r for r in PR if t%r==0]+[732073]:
        while z%r==0 and fmod(z//r,p)==0: z//=r
    print('rank of 439243801 =',z, ' =4*3*5*732073:',z==4*3*5*732073)
elif mode=='terms':
    Y=int(sys.argv[2]); PR=primes(Y)
    idx=[-61,123,-661,719,-721,735,987,1143,1383,-1585,1799,1815,1827,1887]
    T=[abs(x(n)) for n in idx]
    for n,w in zip(idx,T): print(n,'gcd(V_S-2, x_n) =',cert(w,Y,PR)); sys.stdout.flush()
    print('pairwise coprime:',all(math.gcd(T[i],T[j])==1 for i in range(14) for j in range(i+1,14)))
elif mode=='x61':
    Y=int(sys.argv[2]); PR=primes(Y)
    for name,w in (('u_-31',u(-31)),('v_-31',v(-31))):
        print(name,'Y=',Y,'gcd =',cert(w,Y,PR)); sys.stdout.flush()
