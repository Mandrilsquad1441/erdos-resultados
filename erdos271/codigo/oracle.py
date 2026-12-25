# oracle.py - literal definition-level check of S(0,n), small K.
# Usage: python3 -I oracle.py n K file.bin
import sys, struct
n, K, fn = int(sys.argv[1]), int(sys.argv[2]), sys.argv[3]
# (A) incremental: a_{k+1} = least c > a_k such that no i<j with a_i + c = 2 a_j
seq = [0, n]; S = {0, n}
while len(seq) <= K:
    c = seq[-1] + 1
    while True:
        if not any((2 * b - c) in S and 2 * b - c < b for b in seq):
            break
        c += 1
    seq.append(c); S.add(c)
# (B) literal triple check on a shorter prefix: every triple of the set, and minimality of each term
m = min(K, 260)
pre = seq[:m + 1]
for k in range(2, m + 1):
    cur = pre[:k]
    # pre[k] must be the least c > pre[k-1] with cur+[c] free of 3-APs (all triples re-checked)
    def ap_free(T):
        T = sorted(T); st = set(T)
        return not any((T[i] + T[j]) % 2 == 0 and (T[i] + T[j]) // 2 in st and T[i] < (T[i]+T[j])//2 < T[j]
                       for i in range(len(T)) for j in range(i + 1, len(T)))
    for c in range(cur[-1] + 1, pre[k]):
        assert not ap_free(cur + [c]), (k, c)
    assert ap_free(cur + [pre[k]]), k
d = open(fn, 'rb').read()
a = struct.unpack('<%dQ' % (len(d) // 8), d)
assert list(a[:K + 1]) == seq, 'MISMATCH'
print('oracle OK: n=%d, first %d terms agree (literal triple check on first %d)' % (n, K + 1, m + 1))
