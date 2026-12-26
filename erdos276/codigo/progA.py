# Program A (pure Python, independent): for modulus N and bound Y, computes F_S mod N
# with S = prod_{r<=Y prime} r^{e_r}, r^{e_r} <= N+1 maximal, by Fibonacci "index multiplication"
# using pairs (F_m, F_{m+1}) and exact integer exponent computation; returns gcd(F_S, N).
import sys, math
def primes_upto(Y):
    s=bytearray([1])*(Y+1); s[0]=s[1]=0
    for i in range(2,int(Y**0.5)+1):
        if s[i]: s[i*i::i]=bytearray(len(range(i*i,Y+1,i)))
    return [i for i in range(Y+1) if s[i]]
def mul_index(f,g,k,N):
    # given (F_m,F_{m+1}) = (f,g), return (F_{km},F_{km+1}) mod N by binary powering of M^m
    rf,rg=0,1   # identity: (F_0,F_1)
    for bit in bin(k)[2:]:
        # square: (F_2a, F_2a+1)
        rf,rg=(rf*(2*rg-rf))%N,(rf*rf+rg*rg)%N
        if bit=='1':
            # add m: F_{a+m}=F_a F_{m+1}+F_{a+1}F_m-F_aF_m ; F_{a+m+1}=F_{a+1}F_{m+1}+F_aF_m
            t=rf*f
            rf,rg=(rf*g+rg*f-t)%N,(rg*g+t)%N
    return rf,rg
def test(N,Y):
    B=N+1; f,g=1,1  # (F_1,F_2): m=1
    for r in primes_upto(Y):
        pe=r
        while pe*r<=B: pe*=r
        f,g=mul_index(f,g,pe,N)
    return math.gcd(f,N)
if __name__=="__main__":
    Y=int(sys.argv[1]); N=int(sys.argv[2]); print("Y=%d gcd(F_S,N)=%d"%(Y,test(N,Y)))
