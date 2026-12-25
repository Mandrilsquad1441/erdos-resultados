import random, sys
src, dst, nflip, seed = sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4])
s = list(''.join(ch for ch in open(src).read() if ch in '01'))
r = random.Random(seed)
for q in r.sample(range(len(s)), nflip):
    s[q] = '1' if s[q] == '0' else '0'
open(dst, 'w').write(''.join(s) + '\n')
