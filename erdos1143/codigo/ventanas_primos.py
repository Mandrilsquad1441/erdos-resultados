# Erdos #1143: T*_L = min of C(s,L) over windows contained in (-P^2, P^2), compared with the exact F_L of datos/tabla.txt.
# In (-P^2, P^2) the integers coprime to p_u# are exactly +-1 and +-q, q prime > P.
# usage: python3 ventanas_primos.py datos/tabla.txt
import sys
PR=[2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97]
rows={}
for line in open(sys.argv[1]):
    if line[0]=='#': continue
    a,b=line.split('|'); u,P=map(int,a.split()); rows[u]=list(map(int,b.split()))
print('# u P | F_L/T*_L for L = 2P+1, floor(5P/2), 3P, 4P, 5P, 6P, 8P, 10P')
lt=eq=gt=0; mx=(0,)
mono=all(rows[u+1][j]>=rows[u][j] for u in range(1,25) for j in range(8))
for u in range(9,26):
    P=PR[u-1]; Ls=[2*P+1,(5*P)//2,3*P,4*P,5*P,6*P,8*P,10*P]; lim=P*P-1
    sv=[1 if all(n%p for p in PR[:u]) else 0 for n in range(-lim,lim+1)]
    S=[0]
    for v in sv: S.append(S[-1]+v)
    out=[]
    for j,L in enumerate(Ls):
        T=L-max(S[i+L]-S[i] for i in range(0,2*lim+2-L)); F=rows[u][j]
        out.append('%d/%d'%(F,T)); lt+=F<T; eq+=F==T; gt+=F>T; mx=max(mx,(T-F,u,L))
    print(u,P,'|',' '.join(out))
print('# cells: F<T* %d, F=T* %d, F>T* %d; largest T*-F = %d at u=%d, L=%d; columns nondecreasing in u (u=1..25): %s'%(lt,eq,gt,mx[0],mx[1],mx[2],mono))
