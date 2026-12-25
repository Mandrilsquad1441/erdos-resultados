import math
x=677677355283626497800+961
# trial division by all integers d up to cbrt(x) (no prime table): d^2 | x ?
c=int(round(x**(1/3)))+2
rem=x; d=2; nonsf=False
while d<=c and d*d*d<=rem*8:
    if rem%d==0:
        rem//=d
        if rem%d==0: nonsf=True; break
    d+=1 if d==2 else 2
print('nonsf' if nonsf else 'no square of a prime <= %d divides; cofactor %d ; is square: %s'%(d,rem,math.isqrt(rem)**2==rem))
