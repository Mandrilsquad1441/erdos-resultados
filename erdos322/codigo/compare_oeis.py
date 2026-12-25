# compare_oeis.py big_list bfile_dir : compare the list of n with u(n) >= 6
# (lines "BIG n u r" from census4b ... big=6) with OEIS b-files of the
# "sum of four fourth powers in exactly m / m or more ways" sequences,
# over the range covered by each b-file.
import sys, os
big = {}
for line in open(sys.argv[1]):
    t = line.split()
    if t and t[0] == 'BIG':
        big[int(t[1])] = int(t[2])
seqs = {  # A-number: (predicate on u, description)
    344904: (lambda u: u >= 6, '>=6'), 344921: (lambda u: u == 6, '=6'),
    344922: (lambda u: u >= 7, '>=7'), 344923: (lambda u: u == 7, '=7'),
    344924: (lambda u: u >= 8, '>=8'), 344925: (lambda u: u == 8, '=8'),
    344926: (lambda u: u >= 9, '>=9'), 344927: (lambda u: u == 9, '=9'),
    344928: (lambda u: u >= 10, '>=10'), 344929: (lambda u: u == 10, '=10'),
}
allok = True
for a, (pred, desc) in sorted(seqs.items()):
    fn = os.path.join(sys.argv[2], 'b%d.txt' % a)
    terms = [int(l.split()[1]) for l in open(fn) if l.strip() and not l.startswith('#')]
    hi = terms[-1]
    ours = sorted(n for n, u in big.items() if pred(u) and n <= hi)
    ok = ours == terms
    allok &= ok
    print('A%06d (u%s): %d terms up to %d; ours %d; identical: %s' % (a, desc, len(terms), hi, len(ours), ok))
print('ALL IDENTICAL' if allok else 'DIFFERENCES')
