# candido_base.py X : number of triples (x, y, w) with 1 <= x <= y, w >= 1 and
# x^4 + y^4 + (x+y)^4 + w^4 = 2(x^2+xy+y^2)^2 + w^4 <= X. This bounds from above
# the number of quadruples a<=b<=c<=d with sum <= X of the form {x, y, x+y, w}.
import sys
X = int(sys.argv[1])
def r4(m):
    w = int(round(m ** 0.25))
    while w ** 4 > m: w -= 1
    while (w + 1) ** 4 <= m: w += 1
    return w
tot, x = 0, 1
while 2 * (3 * x * x) ** 2 + 1 <= X:
    y = x
    while True:
        s = x * x + x * y + y * y; rem = X - 2 * s * s
        if rem < 1: break
        tot += r4(rem); y += 1
    x += 1
print(X, tot)
