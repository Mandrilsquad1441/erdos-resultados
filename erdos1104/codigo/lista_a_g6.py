# Convierte una lista de adyacencia "v: u1 u2 ..." a graph6 (comprueba simetria). uso: python3 lista_a_g6.py entrada > salida.g6
import sys
adj = {}
for line in open(sys.argv[1]):
    if ':' not in line: continue
    v, rest = line.split(':', 1)
    adj[int(v)] = set(int(x) for x in rest.split())
n = max(adj) + 1
for w in adj:
    for u in adj[w]:
        assert w in adj[u], ('no simetrico', w, u)
bits = [1 if i in adj[j] else 0 for j in range(1, n) for i in range(j)]
bits += [0] * (-len(bits) % 6)
s = chr(63 + n) + ''.join(chr(63 + int(''.join(map(str, bits[k:k + 6])), 2)) for k in range(0, len(bits), 6))
print(s)
