# driver for program C (fibpair64), written separately from runB.py
import sys, subprocess, math
Y=int(sys.argv[1]); w=int(sys.argv[2])
k=-(-w.bit_length()//64)
RR=pow(2,128*k,w); ninv=(-pow(w,-1,2**64))%(2**64)
L2=math.log2(w+1)+1e-6
o=subprocess.run(['./fibpair64',str(Y),repr(L2)],input="%d %x %x %x"%(k,w,RR,ninv),capture_output=True,text=True)
FS=int(o.stdout.strip(),16)
print("Y=%d gcd(F_S,w)=%d"%(Y,math.gcd(FS,w)),o.stderr.strip())
