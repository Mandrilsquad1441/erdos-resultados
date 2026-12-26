# Genera las 402 ventanas del muestreo independiente (semilla fija) usadas con v889.c.
import random
random.seed(889_20261226)
lo,hi=10**13,10**15; W=10**8
wins=[(lo,10**9),(hi-10**9+1,10**9)]
for i in range(200): wins.append((random.randrange(lo,hi-W),W))
for i in range(200):
    x=int(10**random.uniform(13,15)); x=min(max(x,lo),hi-W); wins.append((x,W))
for a,w in wins: print(a,w)
