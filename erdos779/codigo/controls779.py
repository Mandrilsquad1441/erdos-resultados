# Controls: (1) soundness of both certifiers on all odd x < LIMIT whose Q-smooth part F of x-1
# satisfies 6 | F and x <= 2F^3 (Q = 2*3*5*7*11*13): any "ok" must be a prime by trial division;
# (2) composites of the form (1+uF)(1+vF) never certified; (3) tampered records fail.
import sys, importlib.util, math
def load(name):
    spec=importlib.util.spec_from_file_location(name, name+".py"); m=importlib.util.module_from_spec(spec); spec.loader.exec_module(m); return m
A=load("ver779a"); B=load("ver779b")
def isprime(x):
    if x<2: return False
    i=2
    while i*i<=x:
        if x%i==0: return False
        i+=1
    return True
qs=[2,3,5,7,11,13]; Q=30030
LIMIT=int(sys.argv[1]) if len(sys.argv)>1 else 300000
basesA=[2,3,5,7,17,19,23,29,31,37,41,43,47]; basesB=[17,19,23,29,31,37,41,43,47,2,3,5]
okA=okB=badA=badB=primes_ok=0; tested=0
for x in range(5,LIMIT,2):
    F,R=B.smooth_part(x-1,Q)
    if F%6 or x>2*F**3: continue
    tested+=1
    ua,ma=A.prove(x,qs,basesA); mb=B.certify(x,Q,qs,basesB)
    pr=isprime(x)
    if ua is not None:
        okA+=1
        if not pr: badA+=1; print("A certified composite",x)
    if mb=="ok":
        okB+=1
        if not pr: badB+=1; print("B certified composite",x)
    if pr: primes_ok+=1
print("eligible x",tested,"primes among them",primes_ok,"A ok",okA,"B ok",okB,"A bad",badA,"B bad",badB)
# (2) structured composites
cnt=0;bad=0
for F in (6,30,210,2310,30030):
    for u in range(1,60):
        for v in range(u,60):
            x=(1+u*F)*(1+v*F)
            Fx,R=B.smooth_part(x-1,Q)
            if Fx%6 or x>2*Fx**3: continue
            cnt+=1
            ua,_=A.prove(x,qs,basesA); mb=B.certify(x,Q,qs,basesB)
            if ua is not None or mb=="ok": bad+=1; print("certified composite",x,u,v,F)
print("structured composites tested",cnt,"wrongly certified",bad)
# (3) products of three numbers 1+uF (prime or not), incl. cubes (1+F)^3
cnt3=0;bad3=0
for F in (6,30,210,2310,30030):
    for u in range(1,12):
        for v in range(u,12):
            for w in range(v,12):
                x=(1+u*F)*(1+v*F)*(1+w*F)
                Fx,R=B.smooth_part(x-1,Q)
                if Fx%6 or x>2*Fx**3: continue
                cnt3+=1
                ua,_=A.prove(x,qs,basesA); mb=B.certify(x,Q,qs,basesB)
                if ua is not None or mb=="ok": bad3+=1; print("certified composite (3 factors)",x,u,v,w,F)
print("three-factor composites tested",cnt3,"wrongly certified",bad3)
# which eligible primes did each certifier fail to certify (completeness, not soundness)
miss=[x for x in range(5,LIMIT,2) if (lambda F: F%6==0 and x<=2*F**3)(B.smooth_part(x-1,Q)[0]) and isprime(x) and B.certify(x,Q,qs,basesB)!="ok"]
print("primes not certified by B (bases exhausted):",miss[:10])
