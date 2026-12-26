# driver for program B (C, Lucas V ladder). usage: python3 -I runB.py Y modulus_decimal
import sys, subprocess, math
Y=int(sys.argv[1]); N=int(sys.argv[2]); exe=sys.argv[3] if len(sys.argv)>3 else './lucasv'
assert N%2==1 and N>1
n=(N.bit_length()+63)//64
R2=pow(2,128*n,N); ninv=(-pow(N,-1,2**64))%2**64
inp="%d %x %x %x\n"%(n,N,R2,ninv)
bb=N.bit_length()+1
out=subprocess.run([exe,str(Y),str(bb)],input=inp,capture_output=True,text=True)
V=int(out.stdout.strip(),16)
g=math.gcd((V*V-4)%N,N)
print("Y=%d bits=%d gcd(V^2-4,N)=%d"%(Y,N.bit_length(),g), out.stderr.strip())
