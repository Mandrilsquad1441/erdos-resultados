# compare Program A (tau_census) and Program B (fam_census) outputs on the same window:
# identical SOL3 lists and identical SURV3 counts for j = 2..40 (j = 1 differs by design:
# A counts every n with tau(n+1) <= 3, B only the family candidates of Lemma 2).
import sys
def read(fn):
    sol = []; surv = None
    for l in open(fn):
        if l.startswith('SOL3 '): sol.append(int(l.split()[1]))
        if l.startswith('SURV3'): surv = [int(x) for x in l.split()[1:]]
    return sorted(sol), surv
for a, b in zip(sys.argv[1::2], sys.argv[2::2]):
    sa, va = read(a); sb, vb = read(b)
    print('%s: A sols=%d B sols=%d lists equal=%s ; SURV3 j=2..40 equal=%s ; A j=2..6 %s' % (
        a.split('/')[-1], len(sa), len(sb), sa == sb, va[1:] == vb[1:], va[1:6]))
