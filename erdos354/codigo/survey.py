# Minimum of G over each integer-part class [i,i+1)x[j,j+1), 2<=i<=14, i+1<=j<=2i-1,
# from the depth-6 data of masksC (literal enumeration) and of cellsA (Dmax=6).
# min G over the class is exact when the smallest certified value <= every lower bound.
import subprocess, sys
from math import gcd
here = sys.argv[1]
print('i j gcd ij-i-j | C:min_cert C:min_lb C:ncert | A:min_cert A:min_lb A:ncert | exact_min')
for i in range(2, 15):
    for j in range(i + 1, 2 * i):
        a = [str(i * 64), str(i * 64 + 64), str(j * 64), str(j * 64 + 64)]
        oc = subprocess.run([here + '/masksC', '6'] + a, capture_output=True, text=True).stdout.split('\n')
        cert = []; lbs = []
        for l in oc:
            if not l: continue
            K, M, S, g, W, c, lb = map(int, l.split()); lbs.append(lb)
            if c: cert.append(g)
        oa = subprocess.run([here + '/cellsA', '6'] + a + ['6'], capture_output=True, text=True).stdout.split('\n')
        certA = []; lbA = []
        for l in oa:
            t = l.split()
            if not t: continue
            if t[0] == 'L': certA.append(int(t[4]))
            else: lbA.append(int(t[7]))
        mC, lC = min(cert), min(lbs)
        mA = min(certA); lA = min(lbA) if lbA else 10**18
        exact = (mC == lC == mA) and (mA <= lA) and (len(cert) == len(certA))
        fro = i * j - i - j if gcd(i, j) == 1 else '-'
        print(i, j, gcd(i, j), fro, '|', mC, lC, len(cert), '|', mA, lA if lbA else '-', len(certA), '|', mC if exact else 'NOT_EXACT')
