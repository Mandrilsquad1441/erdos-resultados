# Numerical check (random points) of the algebraic steps in the proof of Theorem 1.
# delta = sqrt(1-a) - sqrt(a), gamma = 1 + delta.
import random, math
random.seed(1)
worst = 0.0
for _ in range(200000):
    a = random.uniform(0, 0.5); s = random.uniform(1, 1000); rho = random.uniform(0, s); kp = random.uniform(0, rho)
    sig2 = s*(s-1); sig = math.sqrt(sig2); A = a*sig2; d = math.sqrt(1-a) - math.sqrt(a)
    t = s + rho - kp                     # since k' = s - beta and beta = t - rho
    k = s - rho; R2 = rho*(rho-1); K2 = kp*(kp-1)
    # (a) k(k-1) + 2k rho = sigma^2 - R2
    e1 = abs(k*(k-1) + 2*k*rho - (sig2 - R2))
    # (b) k'*(sigma^2 - R2 + K2 - 2A) - (A - K2)(t - s) = Psi(k')
    psi = lambda x: x*((1-a)*sig2 - rho**2 + rho*x) - a*sig2*rho
    e2 = abs(kp*(sig2 - R2 + K2 - 2*A) - (A - K2)*(t - s) - psi(kp))
    # (c) Psi(rho - delta*sigma) = -delta*sigma*(rho - sqrt(1-a)*sigma)^2
    e3 = abs(psi(rho - d*sig) + d*sig*(rho - math.sqrt(1-a)*sig)**2)
    # (d) delta*(sqrt(a)+sqrt(1-a)) = 1-2a ;  1-2a+delta^2 = 2 delta sqrt(1-a)
    e4 = abs(d*(math.sqrt(a)+math.sqrt(1-a)) - (1-2*a)) + abs(1-2*a+d*d - 2*d*math.sqrt(1-a))
    # (e) R2 - K2 = (rho-k')(rho+k'-1)
    e5 = abs(R2 - K2 - (rho-kp)*(rho+kp-1))
    scale = 1 + s**3
    worst = max(worst, e1/scale, e2/(scale*s), e3/(scale*s), e4, e5/scale)
print("max relative residual over 200000 random points: %.3e" % worst)
