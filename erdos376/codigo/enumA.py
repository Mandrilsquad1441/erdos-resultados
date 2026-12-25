#!/usr/bin/env python3
# Enumerador A (Erdos #376): arbol de cilindros simultaneo en bases 3, 5 y 7.
# Uso: python3 -I enumA.py E [salida]   -> todos los n con 0 <= n <= 10^E tales que
# los digitos de n en base 3 son <=1, en base 5 <=2 y en base 7 <=3. Orden creciente.
import sys
def main():
    E = int(sys.argv[1]); X = 10**E
    out = open(sys.argv[2], 'w') if len(sys.argv) > 2 else sys.stdout
    def pw(b):
        P = [1]
        while P[-1] <= X: P.append(P[-1]*b)
        return P
    P3, P5, P7 = pw(3), pw(5), pw(7)
    # nodo: (l3,k3,l5,k5,l7,k7): cilindros [l_b, l_b + b^k_b - 1]
    stack = [(0, len(P3)-1, 0, len(P5)-1, 0, len(P7)-1)]
    nodes = 0; cnt = 0
    while stack:
        l3, k3, l5, k5, l7, k7 = stack.pop()
        nodes += 1
        s3 = P3[k3]; s5 = P5[k5]; s7 = P7[k7]
        if k3 == 0 and k5 == 0 and k7 == 0:
            assert l3 == l5 == l7
            out.write('%d\n' % l3); cnt += 1
            continue
        if s3 >= s5 and s3 >= s7:
            q = P3[k3-1]
            lo = l5 if l5 > l7 else l7
            h5 = l5 + s5; h7 = l7 + s7
            hi = h5 if h5 < h7 else h7          # exclusivo
            if hi > X + 1: hi = X + 1
            for d in (1, 0):
                a = l3 + d*q
                if a < hi and a + q > lo:
                    stack.append((a, k3-1, l5, k5, l7, k7))
        elif s5 >= s7:
            q = P5[k5-1]
            lo = l3 if l3 > l7 else l7
            h3 = l3 + s3; h7 = l7 + s7
            hi = h3 if h3 < h7 else h7
            if hi > X + 1: hi = X + 1
            for d in (2, 1, 0):
                a = l5 + d*q
                if a < hi and a + q > lo:
                    stack.append((l3, k3, a, k5-1, l7, k7))
        else:
            q = P7[k7-1]
            lo = l3 if l3 > l5 else l5
            h3 = l3 + s3; h5 = l5 + s5
            hi = h3 if h3 < h5 else h5
            if hi > X + 1: hi = X + 1
            for d in (3, 2, 1, 0):
                a = l7 + d*q
                if a < hi and a + q > lo:
                    stack.append((l3, k3, l5, k5, a, k7-1))
    sys.stderr.write('E=%d terminos(incl. 0)=%d nodos=%d\n' % (E, cnt, nodes))
main()
