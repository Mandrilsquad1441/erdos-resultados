#!/usr/bin/env python3
# Pruebas de fuerza bruta de los sucesores/predecesores (cyl.py y succ_leap.py). Uso: python3 -I pruebas.py
import sys, os, bisect, random
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import succ_leap as S, cyl
def okb(n, b):
    m = (b-1)//2
    while n:
        if n % b > m: return False
        n //= b
    return True
def ok(n): return okb(n,3) and okb(n,5) and okb(n,7)
random.seed(1)
for b in (3,5,7,11):
    m = (b-1)//2
    for x in range(5000):
        y = x
        while not okb(y,b): y += 1
        z = x
        while not okb(z,b): z -= 1
        assert S.nxt(x,b) == y == S.nxt_simple(x,b) and S.prv(x,b) == z
    for t in range(3000):
        x = random.getrandbits(random.choice([5,20,64,300,2000]))
        if t % 2: x = sum(random.randint(0, m if random.random()<0.97 else b-1)*b**i for i in range(random.randint(1,300)))
        assert S.nxt(x,b) == S.nxt_simple(x,b)
        p = S.prv(x,b); assert p <= x and okb(p,b) and (p == x or S.nxt(p+1,b) > x)
sol = [n for n in range(70000) if ok(n)]
for T in range(0, 60000):
    p = sol[bisect.bisect_right(sol,T)-1]
    assert S.pred([3,5,7],T) == p
    if T <= 20007: assert S.succ([3,5,7],T)[0] == sol[bisect.bisect_left(sol,T)]
    if T % 53 == 0:
        assert cyl.search([3,5,7],0,T,1,True)[0][0] == p
        if T <= 20007: assert cyl.search([3,5,7],T,10**6,1)[0][0] == sol[bisect.bisect_left(sol,T)]
assert cyl.search([3,5,7],0,69999)[0] == sol
print('pruebas OK; soluciones < 70000:', sol)
