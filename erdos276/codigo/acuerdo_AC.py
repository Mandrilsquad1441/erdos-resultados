# Program A and program C must return the same F_S mod w (random odd w, small Y).
import subprocess, random, math, sys
sys.path.insert(0,'.')
import progA
random.seed(7)
cnt=0
for trial in range(13):
    nb=random.choice([100,400,447,1000,1100])
    w=random.getrandbits(nb)|1|(1<<(nb-1))
    for Y in (2,3,10,50):
        B=w+1; f,g=1,1
        for r in progA.primes_upto(Y):
            pe=r
            while pe*r<=B: pe*=r
            f,g=progA.mul_index(f,g,pe,w)
        k=-(-w.bit_length()//64)
        o=subprocess.run(['./fibpair64',str(Y),repr(math.log2(w+1)+1e-6)],input="%d %x %x %x"%(k,w,pow(2,128*k,w),(-pow(w,-1,2**64))%(2**64)),capture_output=True,text=True)
        assert int(o.stdout.strip(),16)==f%w, (trial,Y,nb); cnt+=1
print("A and C agree on F_S mod w in",cnt,"random cases")
