# p and N (hexadecimal) for the published proved witnesses n = 999, 1000 (jartox11) and 1001-1003 (Balsa)
import math
def primes(m):
    s=bytearray([1])*(m+1); s[0]=s[1]=0
    for i in range(2,int(m**0.5)+1):
        if s[i]: s[i*i::i]=bytearray(len(s[i*i::i]))
    return [i for i in range(m+1) if s[i]]
PR=primes(20000)
for n,j,k in [(999,389,328514),(1000,389,389862),(1001,390,408104),(1002,390,528497),(1003,390,506833)]:
    Q=math.prod(PR[:j]); P=math.prod(PR[:n]); p=Q*k+1
    print(format(p,'x')); print(format(P+p,'x'))
